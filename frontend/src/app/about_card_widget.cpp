#include "about_card_widget.h"

#include <qapplication.h>
#include <qdesktopservices.h>
#include <qdir.h>
#include <qfont.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpalette.h>
#include <qstandardpaths.h>
#include <qtoolbutton.h>
#include <qurl.h>

#include <QSimpleUpdater.h>

#include <app_defines.h>
#include <components/stylesheet_table.h>
#include "app_logo_icon.h"
#include "update_installer.h"

AboutCardWidget::AboutCardWidget(QWidget* parent)
    : AdaptiveWidget(parent)
{
    setObjectName(QStringLiteral("AboutCardWidget"));
    setAttribute(Qt::WA_StyledBackground, true);

    iconLabel_ = new QLabel(this);
    iconLabel_->setFixedSize(128, 128);
    iconLabel_->setScaledContents(true);
    iconLabel_->setPixmap(getAppLogoPixmap(256));

    nameLabel_ = new QLabel(this);
    auto nameFont = nameLabel_->font();
    nameFont.setBold(true);
    nameFont.setPointSize(nameFont.pointSizeF() * 1.5);
    nameLabel_->setFont(nameFont);

    versionLabel_ = new QLabel(this);
    authorLabel_  = new QLabel(this);

    githubButton_ = new QToolButton(this);
    githubButton_->setIconSize(QSize(24, 24));
    githubButton_->setCursor(Qt::PointingHandCursor);
    emailButton_  = new QToolButton(this);
    emailButton_->setIconSize(QSize(24, 24));
    emailButton_->setCursor(Qt::PointingHandCursor);
    updateButton_ = new QToolButton(this);
    updateButton_->setIconSize(QSize(24, 24));
    updateButton_->setCursor(Qt::PointingHandCursor);

    auto* linkLayout = new QHBoxLayout();
    linkLayout->setContentsMargins(0, 0, 0, 0);
    linkLayout->addWidget(githubButton_);
    linkLayout->addWidget(emailButton_);
    linkLayout->addWidget(updateButton_);
    linkLayout->addStretch();

    auto* textLayout = new QVBoxLayout();
    textLayout->setContentsMargins(0, 0, 0, 0);
    textLayout->setSpacing(2);
    textLayout->addWidget(nameLabel_);
    textLayout->addSpacing(16);
    textLayout->addWidget(versionLabel_);
    textLayout->addWidget(authorLabel_);
    textLayout->addLayout(linkLayout);

    auto* mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    mainLayout->setSpacing(16);
    mainLayout->addWidget(iconLabel_, 0, Qt::AlignVCenter);
    mainLayout->addLayout(textLayout, 1);

#if defined(Q_OS_WIN)
    const QString updateDownloadDir = QDir(QDir::tempPath()).filePath(QStringLiteral("MCBEToolbox-updates"));
    QDir(updateDownloadDir).removeRecursively();
#else
    QString updateDownloadDir = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);
    if (updateDownloadDir.isEmpty())
        updateDownloadDir = QDir::homePath() + QStringLiteral("/Downloads");
#endif

    auto* updater = QSimpleUpdater::getInstance();
    updater->setModuleName(QStringLiteral(APP_UPDATE_JSON_URL), QStringLiteral(APP_TITLE));
    updater->setModuleVersion(QStringLiteral(APP_UPDATE_JSON_URL), QStringLiteral(APP_VERSION));
    updater->setNotifyOnUpdate(QStringLiteral(APP_UPDATE_JSON_URL), true);
    updater->setNotifyOnFinish(QStringLiteral(APP_UPDATE_JSON_URL), true);
    updater->setUseCustomInstallProcedures(QStringLiteral(APP_UPDATE_JSON_URL), true);
    updater->setDownloadDir(QStringLiteral(APP_UPDATE_JSON_URL), updateDownloadDir);
    connect(updater, &QSimpleUpdater::downloadFinished, this, [](const QString& url, const QString& filePath)
    {
        if (url != QStringLiteral(APP_UPDATE_JSON_URL))
            return;

        UpdateInstaller installer;
        installer.setFilePath(filePath);
        installer.setDeleteAfterFinish(true);
        installer.setQuitAfterRun(true);
        installer.run();
    });

    connect(githubButton_, &QToolButton::clicked, this, []()
    { QDesktopServices::openUrl(QUrl(QStringLiteral(APP_GITHUB_REPO_URL)));                });
    connect(emailButton_,  &QToolButton::clicked, this, []()
    { QDesktopServices::openUrl(QUrl(QStringLiteral("mailto:" APP_CONTACT_EMAIL)));        });
    connect(updateButton_, &QToolButton::clicked, this, []()
    { QSimpleUpdater::getInstance()->checkForUpdates(QStringLiteral(APP_UPDATE_JSON_URL)); });

    refreshText();
    refreshColor();
}

void AboutCardWidget::refreshText()
{
    nameLabel_->setText(EASYTR(APP_TITLE));
    versionLabel_->setText(QStringLiteral("%1 %2").arg(EASYTR("Version:"), QStringLiteral(APP_VERSION)));
    authorLabel_->setText(QStringLiteral("%1 %2").arg(EASYTR("Author:"), QStringLiteral(APP_AUTHOR)));
    githubButton_->setToolTip(EASYTR("Open GitHub Repository"));
    emailButton_->setToolTip(EASYTR("Contact Author by Email"));
    updateButton_->setToolTip(EASYTR("Check for Updates"));
}

void AboutCardWidget::refreshColor()
{
    const auto base = qApp->palette().color(QPalette::Base);
    setStyleSheet(QStringLiteral(
        "#AboutCardWidget { background-color: rgb(%1, %2, %3); border: 1px solid rgba(127, 127, 127, 70); "
        "border-radius: 10px; }"
    ).arg(base.red()).arg(base.green()).arg(base.blue()));

    const bool dark = ColorSchemeManager::instance().loadedColorScheme() == ColorSchemeManager::COLOR_SCHEME_DARK;

    githubButton_->setStyleSheet(getNoFrameToolButtonStyleSheet());
    emailButton_->setStyleSheet(getNoFrameToolButtonStyleSheet());
    updateButton_->setStyleSheet(getNoFrameToolButtonStyleSheet());
    githubButton_->setIcon(QIcon(dark
        ? QStringLiteral(":/icons/app/github_light.svg")
        : QStringLiteral(":/icons/app/github_dark.svg")));
    emailButton_->setIcon(QIcon(dark
        ? QStringLiteral(":/icons/app/email_light.svg")
        : QStringLiteral(":/icons/app/email_dark.svg")));
    updateButton_->setIcon(QIcon(dark
        ? QStringLiteral(":/icons/app/update_light.svg")
        : QStringLiteral(":/icons/app/update_dark.svg")));
}
