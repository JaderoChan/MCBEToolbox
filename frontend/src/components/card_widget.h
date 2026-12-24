#pragma once

#include "adaptive_widget.h"

/** 一个圆角矩形边框的卡片样式控件。 */
class CardWidget : public AdaptiveWidget
{
    Q_OBJECT

public:
    explicit CardWidget(QWidget* parent = nullptr);

protected:
    void refreshColor();
};
