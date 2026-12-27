#include <block_image_factory.hpp>

#include <cassert> // assert
#include <stdio.h> // fprintf
#include <atomic>  // std::atomic

#include <opencv2/imgproc.hpp> // cv::cvtColor
#include <opencv2/videoio.hpp> // cv::VideoWriter

#include <image_utilities.hpp>
#include "format_string.hpp"
#include "fs_utils.hpp"
#include "frame_pipeline.hpp"

BlockImageFactory::BlockImageFactory(
    const BlockDataMap&          blocks,
    BlockSurface                 targetSurface,
    const std::filesystem::path& texturesDirPath)
    : BaseFactory(blocks, targetSurface), texturesDirPath_(texturesDirPath)
{}

BaseFactory::ResultType BlockImageFactory::generateBlockImage(SingleImageOStream& stream, cv::Mat& outImage)
{
    reinitializeState();
    return generateBlockImageHelper(stream, callback_, userdata_, blockUsageMap_, texturesCache_, false, outImage);
}

std::filesystem::path BlockImageFactory::createTexturePath(const std::string& path)
{
    return texturesDirPath_ / fs_utils::pathFromUtf8(path);
}

BaseFactory::ResultType BlockImageFactory::generateBlockVideo(
    VideoImageOStream& stream, const std::filesystem::path& outFilePath, int numThreads)
{
    reinitializeState();

    if (!validatePreconditions(stream, "BlockImageFactory::generateBlockVideo()", numThreads))
        return Fail;

    // 确保输出路径的父目录存在。
    const std::filesystem::path outParentPath =
        outFilePath.has_parent_path() ? outFilePath.parent_path() : std::filesystem::current_path();
    if (!ensureDirectoryExists(outParentPath, "BlockImageFactory::generateBlockVideo()"))
        return Fail;

    int fps = stream.fps();
    fps = fps > 0 ? fps : 25;

    cv::Size frameSize = stream.frameSize();
    if (frameSize.empty())
    {
        errorMessage_ = formatString(
            "BlockImageFactory::generateBlockVideo() The frame size ({} * {}) got from stream is invalid",
            frameSize.width, frameSize.height
        );
        fprintf(stderr, "%s\n", errorMessage_.c_str());
        return Fail;
    }

    // 限制输入流的画面尺寸。
    if (frameSize.width > kMaxVideoFrameWidth || frameSize.height > kMaxVideoFrameHeight)
    {
        errorMessage_ = formatString(
            "BlockImageFactory::generateBlockVideo() The frame size ({} * {}) is too large for block video, "
            "the maximum acceptable size is ({} * {})",
            frameSize.width, frameSize.height, kMaxVideoFrameWidth, kMaxVideoFrameHeight
        );
        fprintf(stderr, "%s\n", errorMessage_.c_str());
        return Fail;
    }

    frameSize *= 16;

    // 输出文件实际先存放在临时路径，如果任务正常完成再移动到目标路径下，无论成功与否都会清理临时路径。
    // 可以防止失败的任务对已存在文件进行覆盖，避免造成损失。
    const std::filesystem::path tempVideoPath =
        outParentPath / fs_utils::pathFromUtf8(fs_utils::generateUuid4() + outFilePath.extension().u8string());
    const fs_utils::ScopedPathRemover tempVideoRemover(tempVideoPath);

    // 优先使用 H264 编码，若打不开（例如系统未注册对应的硬件/软件编码器），
    // 尝试改用 avc1 标签，输出文件名应该以 .mp4 为后缀。
    const int fourccCandidates[] = {
        cv::VideoWriter::fourcc('H', '2', '6', '4'),
        cv::VideoWriter::fourcc('a', 'v', 'c', '1'),
    };

    // 创建 OpenCV 视频写入器。
    cv::VideoWriter writer;
    for (const int fourcc : fourccCandidates)
    {
        writer.open(tempVideoPath.string(), DEFAULT_VIDEO_BACKEND, fourcc, fps, frameSize);
        if (writer.isOpened())
            break;
    }
    if (!writer.isOpened())
    {
        errorMessage_ = formatString(
            "BlockImageFactory::generateBlockVideo() Failed to open the video writer created by file '{}' "
            "with all attempted codecs, please check whether a H264 video encoder is available on this system",
            outFilePath.u8string()
        );
        fprintf(stderr, "%s\n", errorMessage_.c_str());
        return Fail;
    }

    // 用于回报任务进度。
    const auto numFrames = stream.frameCount();

    using TaskResult = std::pair<cv::Mat, BlockUsageMap>;

    // 任务并行处理管线。
    bool cancelled = false;
    const bool pipelineOk = runFramePipeline<TaskResult>(
        stream,
        numThreads,
        kTaskWindowSizeFactor,
        "BlockImageFactory::generateBlockVideo()",
        // 每一帧画面的处理函数：生成方块图，再将图片与方块用量信息传给消费函数。
        [this](const cv::Mat& frame, std::atomic<bool>& shouldStop)
        {
            SingleImageOStream imageStream(frame);
            BlockUsageMap      localUsageCount;
            BlockTextureMap    localTexturesCache;
            cv::Mat blockImage;
            generateBlockImageHelper(
                imageStream, [](std::size_t, std::size_t, bool& stop, void* userdata) -> void
                { stop = static_cast<std::atomic<bool>*>(userdata)->load(std::memory_order_relaxed); },
                static_cast<void*>(&shouldStop), localUsageCount, localTexturesCache, true, blockImage
            );
            return TaskResult(std::move(blockImage), std::move(localUsageCount));
        },
        [this, numFrames](std::size_t current)
        {
            return invokeProgressCallback(current, numFrames);
        },
        // 处理结果的消费函数：将图片写入视频文件并更新全局方块用量信息。
        [this, &writer](TaskResult&& result)
        {
            auto& [blockImage, localUsageCount] = result;
            if (blockImage.empty())
            {
                fprintf(stderr, "BlockImageFactory::generateBlockVideo() Got a unexpected empty block image\n");
                return false;
            }

            for (auto& [id, count] : localUsageCount)
                updateBlockUsageMap(id, count);

            cv::Mat image;
            cv::cvtColor(blockImage, image, cv::COLOR_BGRA2BGR);
            writer.write(image);
            return true;
        },
        &cancelled
    );

    writer.release();

    if (!pipelineOk)
    {
        if (cancelled)
            return Cancel;
        if (errorMessage_.empty())
        {
            errorMessage_ = "BlockImageFactory::generateBlockVideo() Failed to process one or more frames";
            fprintf(stderr, "%s\n", errorMessage_.c_str());
        }
        return Fail;
    }

    // 移动视频文件至目标路径。
    if (!fs_utils::moveFileReplacing(tempVideoPath, outFilePath))
    {
        errorMessage_ = formatString(
            "BlockImageFactory::generateBlockVideo() Failed to move the temporary file to '{}'",
            outFilePath.u8string()
        );
        fprintf(stderr, "%s\n", errorMessage_.c_str());
        return Fail;
    }

    return Success;
}

BaseFactory::ResultType BlockImageFactory::generateBlockImageHelper(
    ImageOStream&    stream,
    ProgressCallback callback,
    void*            userdata,
    BlockUsageMap&   blockUsageMap,
    BlockTextureMap& texturesCache,
    bool             callbackPerFrame,
    cv::Mat&         outImage)
{
    if (!validatePreconditions(stream, "BlockImageFactory::generateBlockImageHelper()"))
        return Fail;

    cv::Mat image = stream.nextFrame();
    if (image.empty())
    {
        errorMessage_ = "BlockImageFactory::generateBlockImageHelper() The frame got from stream is empty";
        fprintf(stderr, "%s\n", errorMessage_.c_str());
        return Fail;
    }

    assert(image.type() == CV_8UC4);

    // 用于回报任务进度。
    std::size_t current = 0;
    const std::size_t total = static_cast<std::size_t>(image.rows) * static_cast<std::size_t>(image.cols);

    // 假定所有材质图片尺寸为 16*16，所以每个像素对应 16*16 的方块材质区域。
    cv::Mat ret(image.rows * 16, image.cols * 16, CV_8UC4, cv::Scalar(0.0, 0.0, 0.0, 0.0));
    for (int row = 0; row < image.rows; ++row)
    {
        for (int col = 0; col < image.cols; ++col)
        {
            const auto color = image.at<cv::Vec4b>(row, col);
            // 获取与指定颜色最匹配的方块数据。
            auto [id, block] = retrieveAppropriateBlock(color);

            if (block)
            {
                const auto surfaceData = block->surfaceData.get(targetSurface_);
                if (!surfaceData.first.empty())
                {
                    const std::filesystem::path texturePath = createTexturePath(surfaceData.first);
                    const std::string           textureKey  = texturePath.u8string();

                    // 如果当前材质还未被加载则将其加载至缓存中。
                    if (texturesCache.find(textureKey) == texturesCache.end())
                    {
                        // 此处使用 imread() 而不是 imreadUnicode()。（假定材质文件路径总是 ASCII-safe 的）
                        cv::Mat texture = imread(texturePath.string(), cv::IMREAD_UNCHANGED);
                        if (!texture.empty())
                            texture = convertColorToBgra(texture);
                        if (texture.empty())
                            texture = cv::Mat(16, 16, CV_8UC4, cv::Scalar(0.0, 0.0, 0.0, 0.0));
                        if (texture.cols != 16 || texture.rows != 16)
                        {
                            errorMessage_ = formatString(
                                "BlockImageFactory::generateBlockImageHelper() "
                                "The block texture '{}' size is not 16*16",
                                surfaceData.first
                            );
                            fprintf(stderr, "%s\n", errorMessage_.c_str());
                            return Fail;
                        }
                        texturesCache[textureKey] = texture;
                    }

                    // 直接从缓存中加载方块材质。
                    const cv::Mat texture = texturesCache[textureKey];
                    // 复制方块材质至像素映射区域。
                    texture.copyTo(ret(
                        cv::Range(row * 16, row * 16 + 16),
                        cv::Range(col * 16, col * 16 + 16)
                    ));
                }

                // 更新方块用量信息
                updateBlockUsageMap(blockUsageMap, id, 1);
            }

            if (!callbackPerFrame)
            {
                ++current;
                if (invokeProgressCallback(callback, current, total, userdata))
                    return Cancel;
            }
        }
    }

    if (callbackPerFrame)
    {
        if (invokeProgressCallback(callback, 1, 1, userdata))
            return Cancel;
    }

    outImage = std::move(ret);
    return Success;
}
