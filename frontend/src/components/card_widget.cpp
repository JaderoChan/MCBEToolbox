#include "card_widget.h"

#include <qpalette.h>

CardWidget::CardWidget(QWidget* parent)
    : AdaptiveWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground, true);
    refreshColor();
}

void CardWidget::refreshColor()
{
    const auto base   = qApp->palette().color(QPalette::Base);
    const auto border = ColorSchemeManager::loadedColorScheme() == ColorSchemeManager::COLOR_SCHEME_DARK
        ? base.lighter(150) : base.darker(150);
    setStyleSheet(
        QStringLiteral(
            "CardWidget { background-color: rgb(%1, %2, %3); border: 2px solid rgb(%4, %5, %6); "
            "border-radius: 12px; }")
        .arg(base.red()).arg(base.green()).arg(base.blue())
        .arg(border.red()).arg(border.green()).arg(border.blue())
    );
}
