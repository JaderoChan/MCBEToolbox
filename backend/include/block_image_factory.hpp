#pragma once

#include <string>        // std::string
#include <unordered_map> // std::unordered_map

#include <opencv2/core/mat.hpp> // cv::Mat

#include "base_factory.hpp"
#include "single_image_ostream.hpp"
#include "video_image_ostream.hpp"

class BlockImageFactory : public BaseFactory
{
public:
    using BlockTextureMap = std::unordered_map<std::string, cv::Mat>;

    static constexpr const char* kDefaultTexturesDirPath = "./textures";
    // 生成方块视频时，输入视频帧的最大尺寸。
    static constexpr int kMaxVideoFrameWidth  = 4096 / 16;
    static constexpr int kMaxVideoFrameHeight = 2048 / 16;

    BlockImageFactory(
        const BlockDataMap&          blocks,
        BlockSurface                 targetSurface,
        const std::filesystem::path& texturesDirPath = kDefaultTexturesDirPath);

    void setTexturesDirPath(const std::filesystem::path& texturesDirPath) { texturesDirPath_ = texturesDirPath; }
    std::filesystem::path getTexturesDirPath() const                      { return texturesDirPath_;            }

    ResultType generateBlockImage(
        SingleImageOStream& stream, cv::Mat& outImage);

    /** 根据给定输入流生成“方块视频”；输出文件位于 \p outFilePath ，文件后缀名为 .mp4。 */
    ResultType generateBlockVideo(
        VideoImageOStream& stream, const std::filesystem::path& outFilePath, int numThreads = 4);

private:
    /** 便利函数：将 \p path 作为文件名与 #texturesDirPath_ 路径拼接得到完整的材质文件路径。 */
    std::filesystem::path createTexturePath(const std::string& path);

    ResultType generateBlockImageHelper(
        ImageOStream&    stream,
        ProgressCallback callback,
        void*            userdata,
        BlockUsageMap&   blockUsageMap,
        BlockTextureMap& texturesCache,
        bool             callbackPerFrame,
        cv::Mat&         outImage);

    std::filesystem::path texturesDirPath_;
    BlockTextureMap       texturesCache_;   ///< 对已载入的方块材质进行缓存，避免频繁加载磁盘文件造成性能浪费。
};
