#pragma once

#include <components/adaptive_widget.h>

class QLabel;

class DonateCardWidget : public AdaptiveWidget
{
    Q_OBJECT

public:
    explicit DonateCardWidget(QWidget* parent = nullptr);

protected:
    void refreshText()  override;
    void refreshColor() override;

private:
    QLabel*  titleLabel_   = nullptr;
    QLabel*  contentLabel_ = nullptr;
    QWidget* payWidget_    = nullptr;
};
