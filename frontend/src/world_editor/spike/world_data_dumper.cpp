#include "world_data_dumper.h"

#include <cassert>

#include <qdir.h>

#include <leveldb/db.h>
#include <mcnbt/mcnbt.hpp>

#include <utils/debug_output.h>
#include <utils/file_io.h>

namespace
{

#define LOCAL_PLAYER_KEY     "~local_player"
#define FLATWORLD_LAYERS_KEY "game_flatworldlayers"
#define REMOTE_PLAYER_PREFIX "player_"
#define STRUCTURE_PREFIX     "structuretemplate_"
#define VILLAGE_PREFIX       "VILLAGE_"

inline bool isSingleByteLabel(const leveldb::Slice& key)
{
    if (key.size() != 1) return false;
    const char byte = key[0];
    return (byte > 42 && byte < 66) || byte == 118 || byte == 119;
}

inline bool isNbtLabel(const leveldb::Slice& key)
{
    if (isSingleByteLabel(key))
    {
        const char byte = key[0];
        return (byte > 48 && byte < 52) || (byte == 58);
    }

    return
        key.compare(LOCAL_PLAYER_KEY) == 0    ||
        key.starts_with(REMOTE_PLAYER_PREFIX) ||
        key.starts_with(STRUCTURE_PREFIX);
}

const char* getSingleByteLabelName(const leveldb::Slice& key)
{
    assert(isSingleByteLabel(key));
    const char byte = key[0];

    switch (byte)
    {
        case 43:  return "Data3D";
        case 44:  return "Version";
        case 45:  return "Data2D";
        case 46:  return "Data2DLegacy";
        case 47:  return "SubChunkPrefix";
        case 48:  return "LegacyTerrain";
        case 49:  return "BlockEntity";
        case 50:  return "Entity";
        case 51:  return "PendingTicks";
        case 52:  return "LegacyBlockExtraData";
        case 53:  return "BiomeState";
        case 54:  return "FinalizedState";
        case 55:  return "ConversionData";
        case 56:  return "BorderBlocks";
        case 57:  return "HardcodedSpawners";
        case 58:  return "RandomTicks";
        case 59:  return "Checksums";
        case 60:  return "GenerationSeed";
        case 61:  return "GeneratedPreCavesAndCliffsBlending";
        case 62:  return "BlendingBiomeHeight";
        case 63:  return "MetaDataHash";
        case 64:  return "BlendingData";
        case 65:  return "ActorDigestVersion";
        case 118: return "LegacyVersion";
        case 119: return "AabbVolumes";
        default:  return "";
    }
}

std::string getLabelName(const leveldb::Slice& key)
{
    if (isSingleByteLabel(key)) return getSingleByteLabelName(key);
    const bool useKeyName =
        key.compare(LOCAL_PLAYER_KEY) == 0    || key.compare(FLATWORLD_LAYERS_KEY) ||
        key.starts_with(REMOTE_PLAYER_PREFIX) || key.starts_with(STRUCTURE_PREFIX) ||
        key.starts_with(VILLAGE_PREFIX);
    if (useKeyName) return key.ToString();
    return key.ToString();
}

} // namespace

void WorldDataDumper::setWorldDirectory(QString dir)
{
    worldDir_ = std::move(dir);
}

void WorldDataDumper::setOutputDirectory(QString dir)
{
    outputDir_ = std::move(dir);
}

bool WorldDataDumper::dump()
{
    if (worldDir_.isEmpty() || outputDir_.isEmpty())
    {
        debugOut(qDebug(), "WorldDataDumper::dump(): 'worldDir' or 'outputDir' is empty.");
        return false;
    }

    QDir qdir(worldDir_);
    if (qdir.dirName() != QStringLiteral("db"))
        qdir = QDir(qdir.filePath("db"));

    if (!qdir.exists())
    {
        debugOut(qDebug(), "WorldDataDumper::dump(): 'worldDir' is not exists.");
        return false;
    }

    const QDir outDir(outputDir_);
    if (!outDir.exists() && !outDir.mkpath(QStringLiteral(".")))
    {
        debugOut(qDebug(), "WorldDataDumper::dump(): Failed to create directory '%1'.", outputDir_);
        return false;
    }

    leveldb::DB* db = nullptr;
    const leveldb::Options opt;

    const auto status = leveldb::DB::Open(opt, qdir.path().toStdString(), &db);
    if (!status.ok())
    {
        debugOut(
            qDebug(),
            "WorldDataDumper::dump(): Failed to open the LevelDB '%1'.",
            QString::fromStdString(status.ToString())
        );
        return false;
    }

    auto* it = db->NewIterator(leveldb::ReadOptions());
    for (it->SeekToFirst(); it->Valid(); it->Next())
    {
        const bool isNbt       = isNbtLabel(it->key());
        const auto name        = getLabelName(it->key());
        const auto outFilePath = outDir.filePath(QString::fromStdString(name)) +
            (isNbt ? QStringLiteral(".nbt") : QString());
        try
        {
            writeFileContent<false>(outFilePath, QByteArray::fromRawData(it->value().data(), it->value().size()));
            if (isNbt)
            {
                const auto snbtFilePath = outDir.filePath(QString::fromStdString(name)) + QStringLiteral(".snbt");
                try
                {
                    const auto tag = nbt::Tag::parse(it->value().data(), it->value().size(), false).second;
                    writeFileContent<true>(snbtFilePath, QString::fromStdString(tag.toSnbt(2, true, true)));
                }
                catch (std::exception& e)
                {
                    debugOut(
                        qDebug(),
                        "WorldDataDumper::dump(): Failed to write SNBT to file '%1', error: '%2'.",
                        snbtFilePath, e.what()
                    );
                }
            }
        }
        catch (std::exception& e)
        {
            debugOut(
                qDebug(),
                "WorldDataDumper::dump(): Failed to dump data to file '%1', error: '%2'.",
                outFilePath, e.what()
            );
        }
    }

    delete it;
    delete db;
    return true;
}
