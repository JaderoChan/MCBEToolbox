#include "app_configuration.h"

#include <filesystem>
#include <fstream>

#include <qdir.h>
#include <qsettings.h>
#include <qtimer.h>

#include <nlohmann/json.hpp>

#include <app_defines.h>
#include <app/fallback_block_selector.h>
#include <app/mcpack_generator_option_widget.h>
#include <components/output_file_selector.h>
#include <utils/debug_output.h>
#include <utils/directory_scope.h>
#include <utils/file_io.h>
#include <utils/qstring_path.h>

namespace
{

constexpr const char* kBlockImageConfigFilePath      = "block_image_image.config";
constexpr const char* kBlockImageVideoConfigFilePath = "block_image_video.config";
constexpr const char* kPixelArtImageConfigFilePath   = "pixel_art_image.config";
constexpr const char* kPixelArtVideoConfigFilePath   = "pixel_art_video.config";

constexpr int         kDefaultOutputFileMode         = OutputFileSelector::ToSourceDirectoryMode;
constexpr int         kDefaultFallbackSelectorMode   = FallbackBlockSelector::NoneBlockMode;
constexpr int         kDefaultCheckedBlockAttributes = kBlockAttriIsTransparent | kBlockAttriIsUnstable | kBlockAttriIsIncomplete | kBlockAttriIsUnstable | kBlockAttriHasPattern;
constexpr int         kDefaultBlockFilterMode        = static_cast<int>(BlockAttributeFilterMode::ContainsAny);
constexpr int         kDefaultMaxFrameCount          = -1;
constexpr int         kDefaultNumThreads             = 8;
constexpr int         kDefaultPackType               = MCPackGeneratorOptionWidget::StructurePackType;
constexpr const char* kDefaultSelectedCustomBlock    = "minecraft:glass_group:glass";
constexpr const char* kDefaultPackNamespace          = "jc";
constexpr Version     kDefaultPackVersion            = Version(1, 0, 0);
constexpr int         kDefaultTargetSurface          = static_cast<int>(BlockSurface::North);

BlockEntryMap loadBlockEntries()
{
    try
    {
        const auto json = readFileContent<false>(QStringLiteral(APP_BLOCK_ENTRIES_FILEPATH));
        return parseBlockEntries(std::string_view(json.constData(), static_cast<size_t>(json.size())));
    }
    catch (std::exception& e)
    {
        debugOut(
            qWarning(),
            "loadBlockEntries() Failed to parse block entries from file '%1': %2",
            APP_BLOCK_ENTRIES_FILEPATH,
            e.what()
        );
        return BlockEntryMap();
    }
}

QList<QString> getDefaultSelectedBlocks()
{
    const auto blockEntries = loadBlockEntries();
    QList<QString> blockIds;
    for (const auto& [id, entry] : blockEntries)
    {
        if (!HAS_ANY_BLOCK_ATTRIS(entry.baseBlock.attributes, kDefaultCheckedBlockAttributes))
            blockIds.append(QString::fromStdString(std::string(id)));
    }
    return blockIds;
}

AppConfiguration::CommonOptionConfig getDefaultCommonOptionConfig(const QSize& maxFrameSize)
{
    return AppConfiguration::CommonOptionConfig
    {
        kDefaultOutputFileMode,
        QString(),
        kDefaultTargetSurface,
        kDefaultFallbackSelectorMode,
        kDefaultSelectedCustomBlock,
        maxFrameSize,
        kDefaultCheckedBlockAttributes,
        kDefaultBlockFilterMode,
        false,
        getDefaultSelectedBlocks(),
        kDefaultMaxFrameCount,
        kDefaultNumThreads
    };
}

AppConfiguration::MCPackOptionConfig getDefaultMCPackOptionConfig()
{
    return AppConfiguration::MCPackOptionConfig
    {
        kDefaultPackType,
        QString(),
        QString(),
        kDefaultPackNamespace,
        kDefaultPackVersion,
        true,
        true,
        true
    };
}

AppConfiguration::CommonOptionConfig parseCommonOptionConfig(const nlohmann::json& json, const QSize& maxFrameSize)
{
    if (json.is_discarded() || !json.is_object())
        return getDefaultCommonOptionConfig(maxFrameSize);

    AppConfiguration::CommonOptionConfig config;

    config.outputFileMode        = json.value("output_file_mode",       kDefaultOutputFileMode);
    config.targetSurface         = json.value("target_surface",         kDefaultTargetSurface);
    config.fallbackSelectorMode  = json.value("fallback_selector_mode", kDefaultFallbackSelectorMode);

    config.customOutputDirectory = QString::fromStdString(json.value("custom_output_directory", std::string()));
    config.selectedCustomBlock   = QString::fromStdString(json.value("selected_custom_block",   kDefaultSelectedCustomBlock));

    config.maxFrameSize.setWidth( json.value("max_frame_size_width",  maxFrameSize.width()));
    config.maxFrameSize.setHeight(json.value("max_frame_size_height", maxFrameSize.height()));

    config.checkedBlockAttributes = json.value("checked_block_attributes", kDefaultCheckedBlockAttributes);
    config.blockFilterMode        = json.value("block_filter_mode",        kDefaultBlockFilterMode);
    config.filterPanelExpanded    = json.value("filter_panel_expanded",    false);

    if (json.contains("selected_blocks") && json["selected_blocks"].is_array())
    {
        config.selectedBlocks.clear();
        for (const auto& item : json["selected_blocks"])
            if (item.is_string())
                config.selectedBlocks.append(QString::fromStdString(item.get<std::string>()));
    }
    else
    {
        config.selectedBlocks = getDefaultSelectedBlocks();
    }

    config.maxFrameCount = json.value("max_frame_count", kDefaultMaxFrameCount);
    config.numThreads    = json.value("num_threads",     kDefaultNumThreads);

    // 处理非法值。
    if (config.outputFileMode != OutputFileSelector::ToSourceDirectoryMode &&
        config.outputFileMode != OutputFileSelector::ToCustomDirectoryMode &&
        config.outputFileMode != OutputFileSelector::ToCustomFileMode)
        config.outputFileMode = kDefaultOutputFileMode;
    if (config.targetSurface < static_cast<int>(BlockSurface::Up) ||
        config.targetSurface > static_cast<int>(BlockSurface::West))
        config.targetSurface = kDefaultTargetSurface;
    if (config.fallbackSelectorMode != FallbackBlockSelector::NoneBlockMode &&
        config.fallbackSelectorMode != FallbackBlockSelector::AirBlockMode  &&
        config.fallbackSelectorMode != FallbackBlockSelector::CustomBlockMode)
        config.fallbackSelectorMode = kDefaultFallbackSelectorMode;
    if (config.blockFilterMode != static_cast<int>(BlockAttributeFilterMode::ContainsAll) &&
        config.blockFilterMode != static_cast<int>(BlockAttributeFilterMode::ContainsAny))
        config.blockFilterMode = kDefaultBlockFilterMode;
    if (config.maxFrameCount < -1)
        config.maxFrameCount = kDefaultMaxFrameCount;
    if (config.numThreads < 0)
        config.numThreads = kDefaultNumThreads;

    return config;
}

AppConfiguration::MCPackOptionConfig parseMCPackOptionConfig(const nlohmann::json& json)
{
    if (json.is_discarded() || !json.is_object())
        return getDefaultMCPackOptionConfig();

    AppConfiguration::MCPackOptionConfig config;

    config.packType                = json.value("pack_type", kDefaultPackType);
    config.packName                = QString::fromStdString(json.value("pack_name",        std::string()));
    config.packDescription         = QString::fromStdString(json.value("pack_description", std::string()));
    config.packNamespace           = QString::fromStdString(json.value("pack_namespace",   kDefaultPackNamespace));
    config.autoFillPackName        = json.value("auto_fill_pack_name",        true);
    config.autoFillPackDescription = json.value("auto_fill_pack_description", true);
    config.assistFunctionEnabled   = json.value("assist_function_enabled",    true);

    if (!json.contains("pack_version") || !json["pack_version"].is_string())
    {
        config.packVersion = kDefaultPackVersion;
    }
    else
    {
        const std::string packVersionStr = json["pack_version"];
        try { config.packVersion = Version::fromString(packVersionStr); }
        catch (...) { config.packVersion = kDefaultPackVersion; }
    }

    // 处理非法值。
    if (config.packType != MCPackGeneratorOptionWidget::StructurePackType &&
        config.packType != MCPackGeneratorOptionWidget::FunctionPackType)
        config.packType = kDefaultPackType;

    return config;
}

nlohmann::json serializeCommonOptionConfig(const AppConfiguration::CommonOptionConfig& config)
{
    nlohmann::json json = nlohmann::json::object();

    json["output_file_mode"]         = config.outputFileMode;
    json["target_surface"]           = config.targetSurface;
    json["fallback_selector_mode"]   = config.fallbackSelectorMode;
    json["custom_output_directory"]  = config.customOutputDirectory.toStdString();
    json["selected_custom_block"]    = config.selectedCustomBlock.toStdString();
    json["max_frame_size_width"]     = config.maxFrameSize.width();
    json["max_frame_size_height"]    = config.maxFrameSize.height();
    json["checked_block_attributes"] = config.checkedBlockAttributes;
    json["block_filter_mode"]        = config.blockFilterMode;
    json["filter_panel_expanded"]    = config.filterPanelExpanded;
    json["max_frame_count"]          = config.maxFrameCount;
    json["num_threads"]              = config.numThreads;

    nlohmann::json selectedBlocksJson = nlohmann::json::array();
    for (const auto& id : config.selectedBlocks)
        selectedBlocksJson.push_back(id.toStdString());
    json["selected_blocks"] = selectedBlocksJson;

    return json;
}

nlohmann::json serializeMCPackOptionConfig(const AppConfiguration::MCPackOptionConfig& config)
{
    nlohmann::json json = nlohmann::json::object();

    json["pack_type"]                  = config.packType;
    json["pack_name"]                  = config.packName.toStdString();
    json["pack_description"]           = config.packDescription.toStdString();
    json["pack_namespace"]             = config.packNamespace.toStdString();
    json["pack_version"]               = config.packVersion.toString();
    json["auto_fill_pack_name"]        = config.autoFillPackName;
    json["auto_fill_pack_description"] = config.autoFillPackDescription;
    json["assist_function_enabled"]    = config.assistFunctionEnabled;

    return json;
}

bool dumpJsonToFile(const nlohmann::json& json, const QString& filePath)
{
    const auto path = toFsPath(filePath);
    std::ofstream ofs(path);
    if (!ofs.is_open())
    {
        debugOut(qWarning(), "dumpJsonToFile(): Failed save the json to '%1'", filePath);
        return false;
    }

    ofs << json.dump();
    return true;
}

nlohmann::json loadJsonFromFile(const QString& filePath)
{
    const auto path = toFsPath(filePath);
    std::ifstream ifs(path);
    if (!ifs.is_open())
        return nlohmann::json(nlohmann::json::value_t::discarded);

    return nlohmann::json::parse(ifs, nullptr, false, true);
}

} // namespace

AppConfiguration::AppConfiguration()
    : QObject(nullptr)
{
    timer_ = new QTimer(this);
    timer_->setSingleShot(true);
    connect(timer_, &QTimer::timeout, this, [this]()
    {
        save(saveLaterGroups_);
        saveLaterGroups_ = 0;
    });

    reload();
}

AppConfiguration::~AppConfiguration()
{
    save();
}

AppConfiguration& AppConfiguration::instance()
{
    static AppConfiguration instance;
    return instance;
}

void AppConfiguration::reload()
{
    QSettings qsettings;

    mainGroup.colorScheme         = qsettings
        .value(QStringLiteral("ColorScheme"), ColorSchemeManager::AutoScheme)
        .value<ColorSchemeManager::ColorScheme>();
    mainGroup.language            = qsettings
        .value(QStringLiteral("Language"),    LanguageManager::AutoLanguage)
        .value<LanguageManager::Language>();
    mainGroup.windowGeometry               = qsettings.value(QStringLiteral("WindowGeometry"),               QByteArray()).toByteArray();
    mainGroup.generatorLastOpenDirectory   = qsettings.value(QStringLiteral("GeneratorLastOpenDirectory"),   QString()   ).toString();
    mainGroup.nbtEditorLastOpenDirectory   = qsettings.value(QStringLiteral("NbtEditorLastOpenDirectory"),   QString()   ).toString();
    mainGroup.worldEditorLastOpenDirectory = qsettings.value(QStringLiteral("WorldEditorLastOpenDirectory"), QString()   ).toString();
    mainGroup.sidebarExpanded              = qsettings.value(QStringLiteral("SidebarExpanded"),              true        ).toBool();
    mainGroup.sidebarCurrentIndex          = qsettings.value(QStringLiteral("SidebarCurrentIndex"),          0           ).toInt();
    mainGroup.blockImagePageIndex          = qsettings.value(QStringLiteral("BlockImagePageIndex"),          0           ).toInt();
    mainGroup.pixelArtPageIndex            = qsettings.value(QStringLiteral("PixelArtPageIndex"),            0           ).toInt();

    {
        QDir().mkpath(APP_CONFIG_DIRPATH);
        DirectoryScope dirScope(APP_CONFIG_DIRPATH);
        {
            constexpr QSize kMaxFrameSize = QSize(1024, 1024);
            const nlohmann::json json = loadJsonFromFile(kBlockImageConfigFilePath);
            blockImageImageGroup = json.is_discarded() ? getDefaultCommonOptionConfig(kMaxFrameSize) : parseCommonOptionConfig(json, kMaxFrameSize);
        }
        {
            constexpr QSize kMaxFrameSize = QSize(256, 128);
            const nlohmann::json json = loadJsonFromFile(kBlockImageVideoConfigFilePath);
            blockImageVideoGroup = json.is_discarded() ? getDefaultCommonOptionConfig(kMaxFrameSize) : parseCommonOptionConfig(json, kMaxFrameSize);
        }
        {
            constexpr QSize kMaxFrameSize = QSize(540, 360);
            const nlohmann::json json = loadJsonFromFile(kPixelArtImageConfigFilePath);
            pixelArtImageGroup.commonConfig =
                json.contains("common_config")
                ? parseCommonOptionConfig(json["common_config"], kMaxFrameSize)
                : getDefaultCommonOptionConfig(kMaxFrameSize);
            pixelArtImageGroup.mcpackConfig =
                json.contains("mcpack_config")
                ? parseMCPackOptionConfig(json["mcpack_config"])
                : getDefaultMCPackOptionConfig();
        }
        {
            constexpr QSize kMaxFrameSize = QSize(160, 160);
            const nlohmann::json json = loadJsonFromFile(kPixelArtVideoConfigFilePath);
            pixelArtVideoGroup.commonConfig =
                json.contains("common_config")
                ? parseCommonOptionConfig(json["common_config"], kMaxFrameSize)
                : getDefaultCommonOptionConfig(kMaxFrameSize);
            pixelArtVideoGroup.mcpackConfig =
                json.contains("mcpack_config")
                ? parseMCPackOptionConfig(json["mcpack_config"])
                : getDefaultMCPackOptionConfig();
        }
    }

    dataCache.blockEntries = loadBlockEntries();
    dataCache.baseBlocks   = resolveBlockEntries(dataCache.blockEntries);
}

void AppConfiguration::save(int groups) const
{
    if (hasGroup(groups, MainGroup))
    {
        QSettings qsettings;
        qsettings.setValue(QStringLiteral("ColorScheme"),                  mainGroup.colorScheme);
        qsettings.setValue(QStringLiteral("Language"),                     mainGroup.language);
        qsettings.setValue(QStringLiteral("WindowGeometry"),               mainGroup.windowGeometry);
        qsettings.setValue(QStringLiteral("GeneratorLastOpenDirectory"),   mainGroup.generatorLastOpenDirectory);
        qsettings.setValue(QStringLiteral("NbtEditorLastOpenDirectory"),   mainGroup.nbtEditorLastOpenDirectory);
        qsettings.setValue(QStringLiteral("WorldEditorLastOpenDirectory"), mainGroup.worldEditorLastOpenDirectory);
        qsettings.setValue(QStringLiteral("SidebarExpanded"),              mainGroup.sidebarExpanded);
        qsettings.setValue(QStringLiteral("SidebarCurrentIndex"),          mainGroup.sidebarCurrentIndex);
        qsettings.setValue(QStringLiteral("BlockImagePageIndex"),          mainGroup.blockImagePageIndex);
        qsettings.setValue(QStringLiteral("PixelArtPageIndex"),            mainGroup.pixelArtPageIndex);
    }

    if (groups & (BlockImageImageGroup | BlockImageVideoGroup | PixelArtImageGroup | PixelArtVideoGroup))
        QDir().mkpath(APP_CONFIG_DIRPATH);

    if(hasGroup(groups, BlockImageImageGroup))
    {
        DirectoryScope dirScope(APP_CONFIG_DIRPATH);
        const auto json = serializeCommonOptionConfig(blockImageImageGroup);
        dumpJsonToFile(json, kBlockImageConfigFilePath);
    }

    if(hasGroup(groups, BlockImageVideoGroup))
    {
        DirectoryScope dirScope(APP_CONFIG_DIRPATH);
        const auto json = serializeCommonOptionConfig(blockImageVideoGroup);
        dumpJsonToFile(json, kBlockImageVideoConfigFilePath);
    }

    if (hasGroup(groups, PixelArtImageGroup))
    {
        DirectoryScope dirScope(APP_CONFIG_DIRPATH);
        nlohmann::json json = nlohmann::json::object();
        json["common_config"] = serializeCommonOptionConfig(pixelArtImageGroup.commonConfig);
        json["mcpack_config"] = serializeMCPackOptionConfig(pixelArtImageGroup.mcpackConfig);
        dumpJsonToFile(json, kPixelArtImageConfigFilePath);
    }

    if (hasGroup(groups, PixelArtVideoGroup))
    {
        DirectoryScope dirScope(APP_CONFIG_DIRPATH);
        nlohmann::json json = nlohmann::json::object();
        json["common_config"] = serializeCommonOptionConfig(pixelArtVideoGroup.commonConfig);
        json["mcpack_config"] = serializeMCPackOptionConfig(pixelArtVideoGroup.mcpackConfig);
        dumpJsonToFile(json, kPixelArtVideoConfigFilePath);
    }
}

void AppConfiguration::saveLater(int groups, int delayMs) const
{
    saveLaterGroups_ |= groups;
    timer_->start(delayMs);
}
