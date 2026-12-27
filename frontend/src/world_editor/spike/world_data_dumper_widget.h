#pragma once

#include <components/card_widget.h>

class QLabel;
class QLineEdit;
class QPushButton;
class QToolButton;

class WorldDataDumperWidget : public CardWidget
{
    Q_OBJECT

public:
    explicit WorldDataDumperWidget(QWidget* parent = nullptr);

protected:
    void refreshText() override;

private:
    void onDumpButtonClicked();

    QLabel*      titleLabel_       = nullptr;
    QLabel*      worldDirLabel_    = nullptr;
    QLineEdit*   worldDirInputer_  = nullptr;
    QToolButton* worldDirSelector_ = nullptr;

    QLabel*      outDirLabel_      = nullptr;
    QLineEdit*   outDirInputer_    = nullptr;
    QToolButton* outDirSelector_   = nullptr;

    QPushButton* dumpButton_       = nullptr;
};
