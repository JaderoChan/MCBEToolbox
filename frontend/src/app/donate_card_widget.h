#pragma once

#include <components/card_widget.h>

class QLabel;
class QStackedWidget;

/** 展示捐赠信息（支持作者）的卡片控件。 */
class DonateCardWidget : public CardWidget
{
    Q_OBJECT

public:
    explicit DonateCardWidget(QWidget* parent = nullptr);

protected:
    void refreshText() override;

private:
    QLabel*         titleLabel_      = nullptr;
    QLabel*         contentLabel_    = nullptr;
    QStackedWidget* payWidget_       = nullptr;
    QWidget*        paypalPayWidget_ = nullptr;
    QWidget*        chinaPayWidget_  = nullptr;
    QLabel*         paypalTipLabel_  = nullptr;
};
