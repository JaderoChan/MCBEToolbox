#pragma once

#include <atomic>     // std::atomic
#include <filesystem> // std::filesystem::path
#include <string>     // std::string
#include <utility>    // std::pair
#include <vector>     // std::vector

#include <opencv2/core/mat.hpp> // cv::Mat

#include "base_factory.hpp"
#include "single_image_ostream.hpp"
#include "video_image_ostream.hpp"

class MCFunctionFactory : public BaseFactory
{
public:
    // 每个 .mcfunction 文件最多包含 10000 条指令，此处预留 1000 条以支持一定程度的链式调用。
    static constexpr std::size_t kMaxCommandCountPerFunction = 9000;

    using MCFunction = std::vector<std::string>;

    MCFunctionFactory(const BlockDataMap& blocks, BlockSurface targetSurface);

    /** 根据给定输入流生成单个 MCFunction；不考虑 MCFunction 的指令数量上限。 */
    ResultType generateSingleMCFunction(
        ImageOStream& stream, bool callbackPerFrame, MCFunction& outFunction);

    /** 根据给定输入流生成若干个 MCFunction；不考虑 MCFunction 的指令数量上限；每一帧画面对应一个 MCFunction。 */
    ResultType generateDetachMCFunction(
        ImageOStream& stream, int numThreads, std::vector<MCFunction>& outFunctions);

    /**
     * 根据给定输入流在 \p outDirPath 路径下生成若干个 .mcfunction 文件；
     * 每个 .mcfunction 文件内的指令数量上限为 #kMaxCommandCountPerFunction。
     *
     * 生成的 .mcfunction 文件名结构为 {fileName}_{frameIdx}_{subIdx}.mcfunction，
     * 其中 {frameIdx} 是帧索引，{subIdx} 是分块索引。
     *
     * 对于画面尺寸过大的输入流，每一帧都会对应多个 .mcfunction 文件，它们通过 {subIdx} 进行区分。
     */
    ResultType generateDetachMCFunction(
        ImageOStream& stream, const std::filesystem::path& outDirPath,
        const std::filesystem::path& fileName, int numThreads = 4);

private:
    ResultType generateSingleMCFunctionHelper(
        ImageOStream&    stream,
        ProgressCallback callback,
        void*            userdata,
        BlockUsageMap&   blockUsageMap,
        bool             callbackPerFrame,
        MCFunction&      outFunction);

    std::pair<MCFunction, BlockUsageMap> processDetachFrame(const cv::Mat& frame, std::atomic<bool>& shouldStop);
};
