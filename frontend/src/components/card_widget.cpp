#include "card_widget.h"

#include <qpalette.h>

CardWidget::CardWidget(QWidget* parent)
    : AdaptiveWidget(parent)
{
    setObjectName(QStringLiteral("CardWidget"));
    setAttribute(Qt::WA_StyledBackground, true);
    refreshColor();
}

void CardWidget::refreshColor()
{
    const auto base = qApp->palette().color(QPalette::Base);
    setStyleSheet(QStringLiteral(
        "#CardWidget { background-color: rgb(%1, %2, %3); border: 1px solid rgba(128, 128, 128, 72); "
        "border-radius: 12px; }"
    ).arg(base.red()).arg(base.green()).arg(base.blue()));
}
