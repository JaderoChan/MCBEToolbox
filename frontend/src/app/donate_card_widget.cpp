#include "donate_card_widget.h"

#include <qapplication.h>
#include <qdesktopservices.h>
#include <qfont.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpalette.h>
#include <qpushbutton.h>
#include <qstackedwidget.h>

#include <app_defines.h>

DonateCardWidget::DonateCardWidget(QWidget* parent)
    : AdaptiveWidget(parent)
{
    setObjectName(QStringLiteral("DonateCardWidget"));
    setAttribute(Qt::WA_StyledBackground, true);

    titleLabel_    = new QLabel(this);
    contentLabel_  = new QLabel(this);
    auto titleFont = titleLabel_->font();
    titleFont.setBold(true);
    titleFont.setPointSizeF(titleFont.pointSizeF() * 1.5);
    titleLabel_->setFont(titleFont);
    contentLabel_->setWordWrap(true);

    auto* paypalButton = new QPushButton(this);
    paypalTipLabel_    = new QLabel(this);
    paypalButton->setIcon(QIcon(QStringLiteral(":/images/pp-logo-200px.png")));
    paypalButton->setIconSize(QSize(200, 51));
    auto paypalTipFont = paypalTipLabel_->font();
    paypalTipFont.setItalic(true);
    paypalTipFont.setPointSizeF(paypalTipFont.pointSizeF() * 0.825);
    paypalTipLabel_->setFont(paypalTipFont);

    paypalPayWidget_      = new QWidget(this);
    auto* paypalPayLayout = new QVBoxLayout(paypalPayWidget_);
    paypalPayLayout->setSpacing(2);
    paypalPayLayout->addWidget(paypalButton,    0, Qt::AlignCenter);
    paypalPayLayout->addWidget(paypalTipLabel_, 0, Qt::AlignCenter);

    auto* wechatpayLabel = new QLabel(this);
    auto* alipayLabel    = new QLabel(this);
    wechatpayLabel->setPixmap(QPixmap(QStringLiteral(":/images/wechatpay.png")));
    alipayLabel->setPixmap(QPixmap(QStringLiteral(":/images/alipay.jpg")));
    wechatpayLabel->setFixedSize(294, 400);
    alipayLabel->setFixedSize(267, 400);

    for (auto* label : {wechatpayLabel, alipayLabel})
        label->setScaledContents(true);

    chinaPayWidget_      = new QWidget(this);
    auto* chinaPayLayout = new QHBoxLayout(chinaPayWidget_);
    chinaPayLayout->setSpacing(36);
    chinaPayLayout->addStretch();
    chinaPayLayout->addWidget(wechatpayLabel);
    chinaPayLayout->addWidget(alipayLabel);
    chinaPayLayout->addStretch();

    payWidget_ = new QStackedWidget(this);
    payWidget_->setContentsMargins(0, 0, 0, 0);
    payWidget_->addWidget(paypalPayWidget_);
    payWidget_->addWidget(chinaPayWidget_);

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    mainLayout->setSpacing(16);
    mainLayout->addWidget(titleLabel_);
    mainLayout->addWidget(contentLabel_);
    mainLayout->addWidget(payWidget_, 0, Qt::AlignCenter);

    connect(paypalButton, &QPushButton::clicked, this, []()
    { QDesktopServices::openUrl(QUrl(QStringLiteral(APP_AUTHOR_PAYPAL_URL))); });

    refreshText();
    refreshColor();
}

void DonateCardWidget::refreshText()
{
    titleLabel_->setText(EASYTR("Support the Author"));
    contentLabel_->setText(EASYTR("DonateCardWidget.Content"));
    paypalTipLabel_->setText(EASYTR("You can donate me via PayPal"));

    QSize hint;
    if (LanguageManager::instance().loadedLanguage() == LanguageManager::LANGUAGE_ZH)
    {
        payWidget_->setCurrentWidget(chinaPayWidget_);
        hint = chinaPayWidget_->sizeHint();
    }
    else
    {
        payWidget_->setCurrentWidget(paypalPayWidget_);
        hint = paypalPayWidget_->sizeHint();
    }

    payWidget_->setFixedSize(hint);
    payWidget_->updateGeometry();
}

void DonateCardWidget::refreshColor()
{
    const auto base = qApp->palette().color(QPalette::Base);
    setStyleSheet(QStringLiteral(
        "#DonateCardWidget { background-color: rgb(%1, %2, %3); border: 1px solid rgba(127, 127, 127, 70); "
        "border-radius: 10px; }"
    ).arg(base.red()).arg(base.green()).arg(base.blue()));
}
