// AIGO

#pragma once

#include <qstring.h>

/** 更新程序工具，支持打开后退出当前程序以及 Windows 下程序结束后删除文件。 */
class UpdateInstaller
{
public:
    UpdateInstaller() = default;

    void setFilePath(const QString& filePath);
    QString filePath() const;

    /** 打开已设置的文件；未设置路径或文件不存在时返回 false，否则返回 true。 */
    bool run();

    /** 设置打开文件后是否退出当前程序（默认 false）。 */
    void setQuitAfterRun(bool quitAfterRun);
    bool quitAfterRun() const;

    /** 设置打开的程序结束后是否自动删除文件（默认 false，仅 Windows 可用）。 */
    void setDeleteAfterFinish(bool deleteAfterFinish);
    bool deleteAfterFinish() const;

private:
    QString filePath_;
    bool    quitAfterRun_      = false;
    bool    deleteAfterFinish_ = false;
};
