#include <image_utilities.hpp>

#include <stdio.h>   // fprintf
#include <algorithm> // std::min
#include <memory>    // std::make_unique

#include <fs_utils.hpp>

cv::Mat imreadUnicode(const std::filesystem::path& path, int flags)
{
#ifdef _WIN32
    std::unique_ptr<fs_utils::AsciiSafeAlias> alias = std::make_unique<fs_utils::AsciiSafeAlias>(path);
    return cv::imread(alias->path().string(), flags);
#else
    return cv::imread(path.string(), flags);
#endif // _WIN32
}

bool imwriteUnicode(const std::filesystem::path& path, const cv::Mat& image, const std::vector<int>& params)
{
    if (image.empty())
        return false;

#ifdef _WIN32
    const std::filesystem::path& parentDir =
        path.has_parent_path() ? path.parent_path() : std::filesystem::current_path();
    std::unique_ptr<fs_utils::AsciiSafeAlias> alias = std::make_unique<fs_utils::AsciiSafeAlias>(parentDir);
    if (!alias->ok())
        return cv::imwrite(path.string(), image, params);

    const std::filesystem::path& tempFilePath =
        alias->path() / (fs_utils::generateUuid4() + path.extension().string());
    if (!cv::imwrite(tempFilePath.string(), image, params))
        return false;
    return fs_utils::moveFileReplacing(tempFilePath, path);
#else
    return cv::imwrite(path.string(), image, params);
#endif // _WIN32
}

cv::Mat convertColorToBgra(const cv::Mat& image)
{
    cv::Mat ret;
    if (image.empty())
        return ret;

    switch (image.type())
    {
        case CV_8UC1: cv::cvtColor(image, ret, cv::COLOR_GRAY2BGRA); return ret;
        case CV_8UC3: cv::cvtColor(image, ret, cv::COLOR_BGR2BGRA);  return ret;
        case CV_8UC4: ret = image; return ret;
        default:
            fprintf(
                stderr,
                "convertColorToBgra() The type (%d) of image be passed is not support\n",
                image.type()
            );
            return ret;
    }
}

cv::Mat resizeImage(const cv::Mat& image, const cv::Size& size, int interpolation)
{
    cv::Mat ret;
    if (image.empty() || size.empty()) return ret;
    if (image.size() == size)          return image;
    cv::resize(image, ret, size, 0.0, 0.0, interpolation);
    return ret;
}

cv::Size limitSize(const cv::Size& size, int maxw, int maxh)
{
    if (size.empty() || (maxw == 0 || maxh == 0))
        return cv::Size();

    if ((size.width < maxw && size.height < maxh) || (maxw < 0 && maxh < 0))
        return size;

    double ratio = 1.0;
    const double w = size.width;
    const double h = size.height;
    if (maxw > 0 && maxh > 0) ratio = std::min(maxw / w, maxh / h);
    else if (maxw > 0)        ratio = maxw / w;
    else                      ratio = maxh / h;

    return cv::Size(size.width * ratio, size.height * ratio);
}

cv::Mat limitImageSize(const cv::Mat& image, int maxw, int maxh)
{
    if (image.empty())        return cv::Mat();
    if (maxw < 0 && maxh < 0) return image;
    const cv::Size size = limitSize(cv::Size(image.cols, image.rows), maxw, maxh);
    return resizeImage(image, size);
}
