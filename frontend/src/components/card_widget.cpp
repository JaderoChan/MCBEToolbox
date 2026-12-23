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
        ? QColor(168, 168, 168) : QColor(72, 72, 72);
    setStyleSheet(
        QStringLiteral(
            "CardWidget { background-color: rgb(%1, %2, %3); border: 1px solid rgba(%4, %5, %6, 92); "
            "border-radius: 12px; }")
        .arg(base.red()).arg(base.green()).arg(base.blue())
        .arg(border.red()).arg(border.green()).arg(border.blue())
    );
}
