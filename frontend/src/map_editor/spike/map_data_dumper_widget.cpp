#include "map_data_dumper_widget.h"

#include <qfiledialog.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qtoolbutton.h>

#include <app/app_configuration.h>
#include "map_data_dumper.h"

MapDataDumperWidget::MapDataDumperWidget(QWidget* parent)
    : CardWidget(parent)
{
    titleLabel_    = new QLabel(this);
    auto titleFont = titleLabel_->font();
    titleFont.setBold(true);
    titleLabel_->setFont(titleFont);

    mapDirLabel_    = new QLabel(this);
    mapDirInputer_  = new QLineEdit(this);
    mapDirSelector_ = new QToolButton(this);

    outDirLabel_    = new QLabel(this);
    outDirInputer_  = new QLineEdit(this);
    outDirSelector_ = new QToolButton(this);

    dumpButton_ = new QPushButton(this);

    auto* mapDirLayout = new QHBoxLayout();
    mapDirLayout->setContentsMargins(0, 0, 0, 0);
    mapDirLayout->addWidget(mapDirInputer_);
    mapDirLayout->addWidget(mapDirSelector_);

    auto* outDirLayout = new QHBoxLayout();
    outDirLayout->setContentsMargins(0, 0, 0, 0);
    outDirLayout->addWidget(outDirInputer_);
    outDirLayout->addWidget(outDirSelector_);

    auto* gridLayout = new QGridLayout();
    gridLayout->setHorizontalSpacing(8);
    gridLayout->setVerticalSpacing(12);
    gridLayout->addWidget(mapDirLabel_, 0, 0);
    gridLayout->addLayout(mapDirLayout, 0, 1);
    gridLayout->addWidget(outDirLabel_, 1, 0);
    gridLayout->addLayout(outDirLayout, 1, 1);
    gridLayout->setColumnStretch(0, 0);
    gridLayout->setColumnStretch(1, 1);

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    mainLayout->setSpacing(12);
    mainLayout->addWidget(titleLabel_);
    mainLayout->addLayout(gridLayout);
    mainLayout->addWidget(dumpButton_, 0, Qt::AlignRight);

    connect(mapDirSelector_, &QToolButton::clicked, this, [this]()
    {
        const auto dirPath = QFileDialog::getExistingDirectory(
            this,
            EASYTR("Select Map Directory"),
            appConfig.mainGroup.mapEditorLastOpenDirectory
        );
        if (!dirPath.isEmpty())
        {
            mapDirInputer_->setText(dirPath);
            appConfig.mainGroup.mapEditorLastOpenDirectory = QFileInfo(dirPath).dir().path();
            appConfig.save(AppConfiguration::MainGroup);
        }
    });
    connect(outDirSelector_, &QToolButton::clicked, this, [this]()
    {
        const auto path = QFileDialog::getExistingDirectory(
            this,
            EASYTR("Select Output Directory"),
            outDirInputer_->text()
        );
        if (!path.isEmpty())
            outDirInputer_->setText(path);
    });
    connect(dumpButton_, &QPushButton::clicked, this, &MapDataDumperWidget::onDumpButtonClicked);

    refreshText();
}

void MapDataDumperWidget::refreshText()
{
    titleLabel_->setText(EASYTR("Map Data Dumper"));
    mapDirLabel_->setText(EASYTR("Map Directory:"));
    outDirLabel_->setText(EASYTR("Output Directory:"));
    mapDirInputer_->setPlaceholderText(EASYTR("Please input the directory path"));
    outDirInputer_->setPlaceholderText(EASYTR("Please input the directory path"));
    mapDirSelector_->setText(QStringLiteral("..."));
    outDirSelector_->setText(QStringLiteral("..."));
    dumpButton_->setText(EASYTR("Dump Map Data"));
}

void MapDataDumperWidget::onDumpButtonClicked()
{
    MapDataDumper dumper;
    dumper.setMapDirectory(mapDirInputer_->text().trimmed());
    dumper.setOutputDirectory(outDirInputer_->text().trimmed());
    if (!dumper.dump())
    {
        QMessageBox(
            QMessageBox::Warning, EASYTR("Dump Failed"),
            EASYTR("Failed to dump the map data, please check the map directory and output directory."),
            QMessageBox::Close, this
        ).exec();
    }
}
