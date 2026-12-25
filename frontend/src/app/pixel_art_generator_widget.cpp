#include "pixel_art_generator_widget.h"

#include <qlayout.h>

#include <components/tabbed_page_widget.h>
#include "app_configuration.h"
#include "pixel_art_generator_page_widget.h"

PixelArtGeneratorWidget::PixelArtGeneratorWidget(QWidget* parent)
    : AdaptiveWidget(parent)
{
    container_ = new TabbedPageWidget(this);
    imagePage_ = new PixelArtGeneratorPageWidget(PixelArtGeneratorPageWidget::ImageMode, this);
    videoPage_ = new PixelArtGeneratorPageWidget(PixelArtGeneratorPageWidget::VideoMode, this);

    container_->addTab(imagePage_, "", QIcon());
    container_->addTab(videoPage_, "", QIcon());
    container_->tabHeader(0)->setFixedSize(72, 36);
    container_->tabHeader(1)->setFixedSize(72, 36);

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addWidget(container_);

    container_->setCurrentIndex(appConfig.mainGroup.pixelArtPageIndex);
    connect(container_, &TabbedPageWidget::currentIndexChanged, this, [](int index)
    {
        appConfig.mainGroup.pixelArtPageIndex = index;
        appConfig.save(AppConfiguration::MainGroup);
    });

    refreshText();
    refreshColor();
}

void PixelArtGeneratorWidget::refreshText()
{
    container_->setTabToolTip(0, EASYTR("Image"));
    container_->setTabToolTip(1, EASYTR("Video/GIF"));
}

void PixelArtGeneratorWidget::refreshColor()
{
    if (ColorSchemeManager::loadedColorScheme() == ColorSchemeManager::COLOR_SCHEME_DARK)
    {
        container_->setTabIcon(0, QIcon(QStringLiteral(":/icons/app/image_light.svg")));
        container_->setTabIcon(1, QIcon(QStringLiteral(":/icons/app/video_light.svg")));
    }
    else
    {
        container_->setTabIcon(0, QIcon(QStringLiteral(":/icons/app/image_dark.svg")));
        container_->setTabIcon(1, QIcon(QStringLiteral(":/icons/app/video_dark.svg")));
    }
}
