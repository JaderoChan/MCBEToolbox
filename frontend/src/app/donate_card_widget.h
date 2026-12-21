#pragma once

#include <components/adaptive_widget.h>

class QLabel;
class QStackedWidget;

class DonateCardWidget : public AdaptiveWidget
{
    Q_OBJECT

public:
    explicit DonateCardWidget(QWidget* parent = nullptr);

protected:
    void refreshText()  override;
    void refreshColor() override;

private:
    QLabel*         titleLabel_      = nullptr;
    QLabel*         contentLabel_    = nullptr;
    QStackedWidget* payWidget_       = nullptr;
    QWidget*        paypalPayWidget_ = nullptr;
    QWidget*        chinaPayWidget_  = nullptr;
    QLabel*         paypalTipLabel_  = nullptr;
};
