#include "world_data_dumper_widget.h"

#include <qfiledialog.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qtoolbutton.h>

#include <app/app_configuration.h>
#include "world_data_dumper.h"

WorldDataDumperWidget::WorldDataDumperWidget(QWidget* parent)
    : CardWidget(parent)
{
    titleLabel_    = new QLabel(this);
    auto titleFont = titleLabel_->font();
    titleFont.setBold(true);
    titleLabel_->setFont(titleFont);

    worldDirLabel_    = new QLabel(this);
    worldDirInputer_  = new QLineEdit(this);
    worldDirSelector_ = new QToolButton(this);

    outDirLabel_    = new QLabel(this);
    outDirInputer_  = new QLineEdit(this);
    outDirSelector_ = new QToolButton(this);

    dumpButton_ = new QPushButton(this);

    auto* worldDirLayout = new QHBoxLayout();
    worldDirLayout->setContentsMargins(0, 0, 0, 0);
    worldDirLayout->addWidget(worldDirInputer_);
    worldDirLayout->addWidget(worldDirSelector_);

    auto* outDirLayout = new QHBoxLayout();
    outDirLayout->setContentsMargins(0, 0, 0, 0);
    outDirLayout->addWidget(outDirInputer_);
    outDirLayout->addWidget(outDirSelector_);

    auto* gridLayout = new QGridLayout();
    gridLayout->setHorizontalSpacing(8);
    gridLayout->setVerticalSpacing(12);
    gridLayout->addWidget(worldDirLabel_, 0, 0);
    gridLayout->addLayout(worldDirLayout, 0, 1);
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

    connect(worldDirSelector_, &QToolButton::clicked, this, [this]()
    {
        const auto dirPath = QFileDialog::getExistingDirectory(
            this,
            EASYTR("Select World Directory"),
            appConfig.mainGroup.worldEditorLastOpenDirectory
        );
        if (!dirPath.isEmpty())
        {
            worldDirInputer_->setText(dirPath);
            appConfig.mainGroup.worldEditorLastOpenDirectory = QFileInfo(dirPath).dir().path();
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
    connect(dumpButton_, &QPushButton::clicked, this, &WorldDataDumperWidget::onDumpButtonClicked);

    refreshText();
}

void WorldDataDumperWidget::refreshText()
{
    titleLabel_->setText(EASYTR("World Data Dumper"));
    worldDirLabel_->setText(EASYTR("World Directory:"));
    outDirLabel_->setText(EASYTR("Output Directory:"));
    worldDirInputer_->setPlaceholderText(EASYTR("Please input the directory path"));
    outDirInputer_->setPlaceholderText(EASYTR("Please input the directory path"));
    worldDirSelector_->setText(QStringLiteral("..."));
    outDirSelector_->setText(QStringLiteral("..."));
    dumpButton_->setText(EASYTR("Dump World Data"));
}

void WorldDataDumperWidget::onDumpButtonClicked()
{
    WorldDataDumper dumper;
    dumper.setWorldDirectory(worldDirInputer_->text().trimmed());
    dumper.setOutputDirectory(outDirInputer_->text().trimmed());
    if (!dumper.dump())
    {
        QMessageBox(
            QMessageBox::Warning, EASYTR("Dump Failed"),
            EASYTR("Failed to dump the world data, please check the world directory and output directory."),
            QMessageBox::Close, this
        ).exec();
    }
}
