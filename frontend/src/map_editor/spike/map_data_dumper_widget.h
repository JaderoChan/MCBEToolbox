#pragma once

#include <components/card_widget.h>

class QLabel;
class QLineEdit;
class QPushButton;
class QToolButton;

class MapDataDumperWidget : public CardWidget
{
    Q_OBJECT

public:
    explicit MapDataDumperWidget(QWidget* parent = nullptr);

protected:
    void refreshText() override;

private:
    void onDumpButtonClicked();

    QLabel*      titleLabel_     = nullptr;
    QLabel*      mapDirLabel_    = nullptr;
    QLineEdit*   mapDirInputer_  = nullptr;
    QToolButton* mapDirSelector_ = nullptr;

    QLabel*      outDirLabel_    = nullptr;
    QLineEdit*   outDirInputer_  = nullptr;
    QToolButton* outDirSelector_ = nullptr;

    QPushButton* dumpButton_     = nullptr;
};
