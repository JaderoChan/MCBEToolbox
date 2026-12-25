#include "block_usage_widget.h"

#include <qheaderview.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qstringlist.h>
#include <qtablewidget.h>

#include <app_defines.h>
#include "app_configuration.h"

namespace
{

enum ColumnIndex
{
    kIdColumn    = 0,
    kNameColumn  = 1,
    kColorColumn = 2,
    kUsageColumn = 3,
    kCountColumn = 4
};

constexpr int kProgramBlockIdRole = Qt::UserRole + 1;
constexpr int kBlockUsageRole     = Qt::UserRole + 2;

class BlockUsageItem : public QTableWidgetItem
{
public:
    using QTableWidgetItem::QTableWidgetItem;

    bool operator<(const QTableWidgetItem &other) const override
    {
        return data(kBlockUsageRole).toULongLong() < other.data(kBlockUsageRole).toULongLong();
    }
};

QString escapeMarkdownCell(QString text)
{
    return text
        .replace(QLatin1Char('|'), QStringLiteral("\\|"))
        .replace(QLatin1Char('\n'), QLatin1Char(' '));
}

} // namespace

BlockUsageWidget::BlockUsageWidget(QWidget* parent)
    : AdaptiveWidget(parent)
{
    tableWidget_ = new QTableWidget(this);
    tableWidget_->setColumnCount(kCountColumn);
    tableWidget_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableWidget_->setSelectionMode(QAbstractItemView::NoSelection);
    tableWidget_->verticalHeader()->setVisible(false);
    tableWidget_->horizontalHeader()->setSectionResizeMode(kIdColumn,    QHeaderView::Stretch);
    tableWidget_->horizontalHeader()->setSectionResizeMode(kNameColumn,  QHeaderView::ResizeToContents);
    tableWidget_->horizontalHeader()->setSectionResizeMode(kColorColumn, QHeaderView::ResizeToContents);
    tableWidget_->horizontalHeader()->setSectionResizeMode(kUsageColumn, QHeaderView::ResizeToContents);

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addWidget(tableWidget_);

    updateHeaderLabels();
}

void BlockUsageWidget::setBlocks(BlockDataMap blocks)
{
    blocks_ = std::move(blocks);
    rebuildTableWidget();
}

const BlockDataMap& BlockUsageWidget::blocks() const
{
    return blocks_;
}

void BlockUsageWidget::setTargetSurface(BlockSurface targetSurface)
{
    if (targetSurface_ != targetSurface)
    {
        targetSurface_ = targetSurface;
        rebuildTableWidget();
    }
}

BlockSurface BlockUsageWidget::targetSurface() const
{
    return targetSurface_;
}

void BlockUsageWidget::setBlockUsage(BlockUsageType usage)
{
    blockUsage_ = std::move(usage);
    rebuildTableWidget();
}

const BlockUsageWidget::BlockUsageType& BlockUsageWidget::blockUsage() const
{
    return blockUsage_;
}

void BlockUsageWidget::setSortMode(SortMode mode)
{
    if (sortMode_ != mode)
    {
        sortMode_ = mode;
        sort();
        emit sortModeChanged(sortMode_);
    }
}

BlockUsageWidget::SortMode BlockUsageWidget::sortMode() const
{
    return sortMode_;
}

void BlockUsageWidget::sort()
{
    switch (sortMode_)
    {
        case IdAscendingSortMode:
            tableWidget_->sortItems(kIdColumn, Qt::AscendingOrder);
            break;
        case IdDescendingSortMode:
            tableWidget_->sortItems(kIdColumn, Qt::DescendingOrder);
            break;
        case UsageAscendingSortMode:
            tableWidget_->sortItems(kUsageColumn, Qt::AscendingOrder);
            break;
        case UsageDescendingSortMode:
            tableWidget_->sortItems(kUsageColumn, Qt::DescendingOrder);
            break;
    }
}

QString BlockUsageWidget::toMarkdown() const
{
    auto markdown = QStringLiteral("| %1 | %2 | %3 | %4 |\n| --- | --- | --- | --- |\n")
        .arg(EASYTR("Block ID"))
        .arg(EASYTR("Block Name"))
        .arg(EASYTR("Block Color"))
        .arg(EASYTR("Block Usage"));

    for (int row = 0; row < tableWidget_->rowCount(); ++row)
    {
        markdown += QStringLiteral("| %1 | %2 | %3 | %4 |\n")
            .arg(escapeMarkdownCell(tableWidget_->item(row, kIdColumn)->text()))
            .arg(escapeMarkdownCell(tableWidget_->item(row, kNameColumn)->text()))
            .arg(escapeMarkdownCell(tableWidget_->item(row, kColorColumn)->text()))
            .arg(escapeMarkdownCell(tableWidget_->item(row, kUsageColumn)->text()));
    }

    return markdown.trimmed();
}

void BlockUsageWidget::refreshText()
{
    updateHeaderLabels();

    const auto& config  = appConfig.dataCache;
    const auto& entries = config.blockEntries;
    for (int row = 0; row < tableWidget_->rowCount(); ++row)
    {
        const auto programId = tableWidget_->item(row, kIdColumn)->data(kProgramBlockIdRole).toString().toStdString();
        const auto entryIt   = entries.find(programId);
        const auto blockIt   = blocks_.find(std::string_view(programId));
        const auto entry     = (entryIt == entries.end() ? nullptr : &entryIt->second);
        const auto block     = (blockIt == blocks_.end() ? nullptr : blockIt->second);

        const auto id = block ? QString::fromStdString(block->id) : QString();
        QString name;
        if (entry)
        {
            const auto& localizationNames = entry->localizationNames;
            const auto  nameIt            = localizationNames.find(easytr::currentLanguage());
            if (nameIt != localizationNames.end())
                name = QString::fromStdString(nameIt->second);
            else
                name = QString::fromStdString(entry->name);
        }
        else
        {
            name = id;
        }
        tableWidget_->item(row, kNameColumn)->setText(name);
    }
}

void BlockUsageWidget::rebuildTableWidget()
{
    tableWidget_->clearContents();
    tableWidget_->setRowCount(blockUsage_.size());

    int row = 0;
    const auto& config  = appConfig.dataCache;
    const auto& entries = config.blockEntries;
    for (const auto& [programId, usage] : blockUsage_)
    {
        const auto entryIt = entries.find(programId);
        const auto blockIt = blocks_.find(std::string_view(programId));
        const auto entry   = (entryIt == entries.end() ? nullptr : &entryIt->second);
        const auto block   = (blockIt == blocks_.end() ? nullptr : blockIt->second);

        const auto id     = block ? QString::fromStdString(block->id) : QString();
        auto*      idItem = new QTableWidgetItem(id);
        idItem->setData(kProgramBlockIdRole, QString::fromStdString(programId));

        QIcon blockIcon;
        if (block)
        {
            const auto textureName = block->surfaceData.get(targetSurface_).first;
            if (!textureName.empty())
            {
                const auto texturePath = QStringLiteral("%1/%2")
                    .arg(APP_BLOCK_TEXTURES_DIRPATH)
                    .arg(QString::fromStdString(textureName));
                blockIcon = QIcon(texturePath);
            }
        }
        idItem->setIcon(blockIcon);

        QString name;
        if (entry)
        {
            const auto& localizationNames = entry->localizationNames;
            const auto  nameIt            = localizationNames.find(easytr::currentLanguage());
            if (nameIt != localizationNames.end())
                name = QString::fromStdString(nameIt->second);
            else
                name = QString::fromStdString(entry->name);
        }
        else
        {
            name = id;
        }
        auto* nameItem = new QTableWidgetItem(name);

        QString colorText;
        QIcon   colorIcon;
        if (block)
        {
            const auto color = block->surfaceData.get(targetSurface_).second;
            colorText = QString::fromStdString(color.toHex());
            colorIcon = colorPreviewIcon(color);
        }
        auto* colorItem = new QTableWidgetItem(colorText);
        colorItem->setIcon(colorIcon);

        auto* usageItem = new BlockUsageItem(QString::number(usage));
        usageItem->setData(kBlockUsageRole, static_cast<qulonglong>(usage));

        tableWidget_->setItem(row, kIdColumn,    idItem);
        tableWidget_->setItem(row, kNameColumn,  nameItem);
        tableWidget_->setItem(row, kColorColumn, colorItem);
        tableWidget_->setItem(row, kUsageColumn, usageItem);
        ++row;
    }

    sort();
}

void BlockUsageWidget::updateHeaderLabels()
{
    tableWidget_->setHorizontalHeaderLabels(QStringList{
        EASYTR("Block ID"),
        EASYTR("Block Name"),
        EASYTR("Block Color"),
        EASYTR("Block Usage")
    });
}

QIcon BlockUsageWidget::colorPreviewIcon(Rgb color)
{
    QPixmap pixmap(16, 16);
    pixmap.fill(QColor(color.r, color.g, color.b));
    return QIcon(pixmap);
}
