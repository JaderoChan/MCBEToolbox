#include "block_textures_extractor.h"

#include <memory>

#include <qdir.h>
#include <qdiriterator.h>
#include <qfileinfo.h>
#include <qtemporarydir.h>

#include <app_defines.h>
#include <utils/debug_output.h>
#include <utils/file_io.h>

namespace
{

bool extractDirectory(const QString& srcDirPath, const QDir& dstDir)
{
    QDirIterator it(srcDirPath, QDir::Files, QDirIterator::Subdirectories);
    while (it.hasNext())
    {
        const auto srcFilePath = it.next();
        const auto dstFilePath = dstDir.filePath(srcFilePath.mid(srcDirPath.size() + 1));

        if (!QDir().mkpath(QFileInfo(dstFilePath).absolutePath()))
            return false;

        try
        {
            writeFileContent<false>(dstFilePath, readFileContent<false>(srcFilePath));
        }
        catch (const std::exception& e)
        {
            debugOut(qWarning(), "extractDirectory() %1", e.what());
            return false;
        }
    }
    return true;
}

} // namespace

QString getExtractedBlockTexturesDirPath()
{
    static std::unique_ptr<QTemporaryDir> tempDir;
    static QString                        dirPath;

    if (!dirPath.isEmpty())
        return dirPath;

    auto dir = std::make_unique<QTemporaryDir>();
    if (!dir->isValid())
    {
        debugOut(qWarning(), "getExtractedBlockTexturesDirPath() Failed to create the temporary directory.");
        return QString();
    }

    const QDir texturesDir(dir->filePath(QStringLiteral("textures")));
    if (!extractDirectory(QStringLiteral(APP_BLOCK_TEXTURES_DIRPATH), texturesDir))
        return QString();

    tempDir = std::move(dir);
    dirPath = texturesDir.absolutePath();
    return dirPath;
}
