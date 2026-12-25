#include "color_scheme_manager.h"

#include <qapplication.h>
#include <qobject.h>
#include <qstylehints.h>

ColorSchemeManager& ColorSchemeManager::instance()
{
    static ColorSchemeManager instance;
    return instance;
}

ColorSchemeManager::ColorScheme ColorSchemeManager::systemColorScheme()
{
    auto*      hints      = qApp->styleHints();
    const auto overridden = hints->colorScheme();

    // 若当前 styleHints 已被显式覆盖（非跟随系统模式），需暂时恢复为未知以读取真实系统值。
    Qt::ColorScheme system = overridden;
    if (overridden != Qt::ColorScheme::Unknown)
    {
        const QSignalBlocker blocker(hints);
        hints->setColorScheme(Qt::ColorScheme::Unknown);
        system = hints->colorScheme();
        hints->setColorScheme(overridden);
    }

    switch (system)
    {
        case Qt::ColorScheme::Dark:  return DarkScheme;
        case Qt::ColorScheme::Light: return LightScheme;
        default:                     return FallbackScheme;
    }
}

void ColorSchemeManager::setColorScheme(ColorScheme colorScheme)
{
    return instance().setColorSchemeImpl(colorScheme);
}

ColorSchemeManager::ColorScheme ColorSchemeManager::colorScheme()
{
    return instance().colorScheme_;
}

ColorSchemeManager::ColorScheme ColorSchemeManager::loadedColorScheme()
{
    return instance().loadedColorScheme_;
}

ColorSchemeManager::ColorSchemeManager()
    : QObject()
{
    connect(qApp->styleHints(), &QStyleHints::colorSchemeChanged, this, [this](Qt::ColorScheme)
    {
        if (colorScheme_ != AutoScheme)
            return;

        const auto loadedColorScheme = systemColorScheme();
        if (loadedColorScheme_ != loadedColorScheme)
        {
            loadedColorScheme_ = loadedColorScheme;
            loadColorScheme();
            emit loadedColorSchemeChanged(loadedColorScheme_);
        }
    });

    colorScheme_       = AutoScheme;
    loadedColorScheme_ = systemColorScheme();
    loadColorScheme();
}

void ColorSchemeManager::setColorSchemeImpl(ColorScheme colorScheme)
{
    if (colorScheme_ != colorScheme)
    {
        colorScheme_ = colorScheme;
        const auto loadedColorScheme = colorScheme_ == AutoScheme ? systemColorScheme() : colorScheme_;
        if (loadedColorScheme_ != loadedColorScheme)
        {
            loadedColorScheme_ = loadedColorScheme;
            loadColorScheme();
            emit loadedColorSchemeChanged(loadedColorScheme_);
        }
        emit colorSchemeChanged(colorScheme_);
    }
}

void ColorSchemeManager::loadColorScheme()
{
    auto* hints = qApp->styleHints();

    // 跟随系统时必须清除显式覆盖，否则 Qt 会停止追踪系统主题变化。
    if (colorScheme_ == AutoScheme)
    {
        hints->setColorScheme(Qt::ColorScheme::Unknown);
    }
    else
    {
        switch (loadedColorScheme_)
        {
            case AutoScheme:  return;
            case DarkScheme:  hints->setColorScheme(Qt::ColorScheme::Dark);  break;
            case LightScheme: hints->setColorScheme(Qt::ColorScheme::Light); break;
        }
    }

    QEvent e(QEvent::StyleChange);
    qApp->sendEvent(qApp, &e);
}
