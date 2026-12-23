#pragma once

#include <filesystem>

#include <qstring.h>

inline std::filesystem::path toFsPath(const QString& str)
{
#ifdef Q_OS_WIN
    return std::filesystem::path(str.toStdWString());
#else
    return std::filesystem::path(str.toStdString());
#endif // Q_OS_WIN
}
