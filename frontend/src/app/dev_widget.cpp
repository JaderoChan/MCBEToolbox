#include "dev_widget.h"

#include <qlayout.h>
#include <qscrollarea.h>

#include <world_editor/spike/world_data_dumper_widget.h>

DevWidget::DevWidget(QWidget* parent)
    : AdaptiveWidget(parent)
{
    auto* worldDataDumperWidget = new WorldDataDumperWidget(this);

    auto* contentWidget = new QWidget;
    auto* contentLayout = new QVBoxLayout(contentWidget);
    contentLayout->setContentsMargins(24, 24, 24, 24);
    contentLayout->setSpacing(16);
    contentLayout->addWidget(worldDataDumperWidget);
    contentLayout->addStretch();

    auto* scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setWidget(contentWidget);

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addWidget(scrollArea);
}
