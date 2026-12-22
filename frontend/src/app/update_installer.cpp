// AIGO

#include "update_installer.h"

#include <qbytearray.h>
#include <qcoreapplication.h>
#include <qdesktopservices.h>
#include <qdir.h>
#include <qfileinfo.h>
#include <qglobal.h>
#include <qprocess.h>
#include <qurl.h>

#if defined(Q_OS_WIN)
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #include <windows.h>
    #include <shellapi.h>
#endif

namespace
{

#if defined(Q_OS_WIN)
bool openFileWithShell(const QString& filePath, qint64* processId)
{
    const QString nativePath = QDir::toNativeSeparators(filePath);
    SHELLEXECUTEINFOW info = {};
    info.cbSize = sizeof(info);
    info.fMask  = SEE_MASK_NOCLOSEPROCESS;
    info.lpVerb = L"open";
    info.lpFile = reinterpret_cast<LPCWSTR>(nativePath.utf16());
    info.nShow  = SW_SHOWNORMAL;

    if (!ShellExecuteExW(&info))
        return false;

    if (processId)
        *processId = info.hProcess ? static_cast<qint64>(GetProcessId(info.hProcess)) : 0;

    if (info.hProcess)
        CloseHandle(info.hProcess);

    return true;
}

QString quotePowerShell(const QString& value)
{
    QString escaped = value;
    escaped.replace(QLatin1Char('\''), QStringLiteral("''"));
    return QStringLiteral("'") + escaped + QStringLiteral("'");
}

void startDeleteWatcher(qint64 processId, const QString& filePath)
{
    // 等待程序退出后循环重试删除文件，直到删除成功或超时。
    const QString script = QStringLiteral(
        "$ErrorActionPreference = 'SilentlyContinue'\n"
        "if (%1 -gt 0) { Wait-Process -Id %1 -ErrorAction SilentlyContinue }\n"
        "$target = %2\n"
        "for ($i = 0; $i -lt 7200; $i++) {\n"
        "    if (Test-Path -LiteralPath $target -PathType Container) {\n"
        "        Remove-Item -LiteralPath $target -Recurse -Force -ErrorAction SilentlyContinue\n"
        "    } else {\n"
        "        Remove-Item -LiteralPath $target -Force -ErrorAction SilentlyContinue\n"
        "    }\n"
        "    if (-not (Test-Path -LiteralPath $target)) { break }\n"
        "    Start-Sleep -Milliseconds 500\n"
        "}\n")
        .arg(processId)
        .arg(quotePowerShell(filePath));

    QByteArray utf16le;
    utf16le.reserve(script.size() * 2);
    for (const QChar ch : script)
    {
        utf16le.append(static_cast<char>(ch.unicode() & 0xFF));
        utf16le.append(static_cast<char>((ch.unicode() >> 8) & 0xFF));
    }

    QProcess::startDetached(
        QStringLiteral("powershell.exe"),
        {
            QStringLiteral("-NoLogo"),
            QStringLiteral("-NoProfile"),
            QStringLiteral("-NonInteractive"),
            QStringLiteral("-ExecutionPolicy"), QStringLiteral("Bypass"),
            QStringLiteral("-WindowStyle"), QStringLiteral("Hidden"),
            QStringLiteral("-EncodedCommand"), QString::fromLatin1(utf16le.toBase64())
        }
    );
}
#endif

} // namespace

void UpdateInstaller::setFilePath(const QString& filePath)
{
    filePath_ = filePath;
}

QString UpdateInstaller::filePath() const
{
    return filePath_;
}

bool UpdateInstaller::run()
{
    if (filePath_.isEmpty())
        return false;

    const QFileInfo info(filePath_);
    if (!info.exists())
        return false;

    const QString absolutePath = info.absoluteFilePath();
    bool opened = false;

#if defined(Q_OS_WIN)
    qint64 processId = 0;
    opened = openFileWithShell(absolutePath, &processId);
#else
    opened = QDesktopServices::openUrl(QUrl::fromLocalFile(absolutePath));
#endif

    if (!opened)
        return false;

#if defined(Q_OS_WIN)
    if (deleteAfterFinish_ && processId > 0)
        startDeleteWatcher(processId, absolutePath);
#endif

    if (quitAfterRun_)
        QCoreApplication::quit();

    return true;
}

void UpdateInstaller::setQuitAfterRun(bool quitAfterRun)
{
    quitAfterRun_ = quitAfterRun;
}

bool UpdateInstaller::quitAfterRun() const
{
    return quitAfterRun_;
}

void UpdateInstaller::setDeleteAfterFinish(bool deleteAfterFinish)
{
    deleteAfterFinish_ = deleteAfterFinish;
}

bool UpdateInstaller::deleteAfterFinish() const
{
    return deleteAfterFinish_;
}
