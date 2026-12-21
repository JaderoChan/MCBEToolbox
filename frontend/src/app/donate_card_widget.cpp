#include "donate_card_widget.h"

#include <qapplication.h>
#include <qfont.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpalette.h>

DonateCardWidget::DonateCardWidget(QWidget* parent)
    : AdaptiveWidget(parent)
{
    setObjectName(QStringLiteral("DonateCardWidget"));
    setAttribute(Qt::WA_StyledBackground, true);

    titleLabel_   = new QLabel(this);
    contentLabel_ = new QLabel(this);
    auto titleFont = titleLabel_->font();
    titleFont.setBold(true);
    titleFont.setPointSizeF(titleFont.pointSizeF() * 1.5);
    titleLabel_->setFont(titleFont);
    contentLabel_->setWordWrap(true);

    auto* wechatpayLabel = new QLabel(this);
    auto* alipayLabel    = new QLabel(this);
    wechatpayLabel->setPixmap(QPixmap(QStringLiteral(":/images/wechatpay.png")));
    alipayLabel->setPixmap(QPixmap(QStringLiteral(":/images/alipay.jpg")));
    wechatpayLabel->setFixedSize(294, 400);
    alipayLabel->setFixedSize(267, 400);
    for (auto* label : {wechatpayLabel, alipayLabel})
        label->setScaledContents(true);

    payWidget_ = new QWidget(this);
    auto* payCodeLayout = new QHBoxLayout(payWidget_);
    payCodeLayout->setSpacing(36);
    payCodeLayout->addStretch();
    payCodeLayout->addWidget(wechatpayLabel);
    payCodeLayout->addWidget(alipayLabel);
    payCodeLayout->addStretch();

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    mainLayout->setSpacing(16);
    mainLayout->addWidget(titleLabel_);
    mainLayout->addWidget(contentLabel_);
    mainLayout->addWidget(payWidget_);

    refreshText();
    refreshColor();
}

void DonateCardWidget::refreshText()
{
    titleLabel_->setText(EASYTR("Support the Author"));
    contentLabel_->setText(EASYTR("DonateCardWidget.Content"));
}

void DonateCardWidget::refreshColor()
{
    const auto base = qApp->palette().color(QPalette::Base);
    setStyleSheet(QStringLiteral(
        "#DonateCardWidget { background-color: rgb(%1, %2, %3); border: 1px solid rgba(127, 127, 127, 70); "
        "border-radius: 10px; }"
    ).arg(base.red()).arg(base.green()).arg(base.blue()));
}
