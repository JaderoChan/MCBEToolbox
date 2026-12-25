#include "language_manager.h"

#include <qapplication.h>
#include <qlocale.h>

#include <easy_translate.hpp>

#include <app_defines.h>
#include <utils/debug_output.h>
#include <utils/file_io.h>

namespace
{

easytr::TranslationMapping translationMappingLoader(const std::string& filePath)
{
    return easytr::TranslationMapping::fromJson(readFileContent(QString::fromStdString(filePath)).toStdString());
}

} // namespace

LanguageManager& LanguageManager::instance()
{
    static LanguageManager instance;
    return instance;
}

LanguageManager::Language LanguageManager::systemLanguage()
{
    switch (QLocale::system().language())
    {
        case QLocale::Language::English: return EnLanguage;
        case QLocale::Language::Chinese: return ZhLanguage;
        default:                         return FallbackLanguage;
    }
}

QString LanguageManager::languageId(Language language)
{
    switch (language)
    {
        case AutoLanguage: return QString();
        case EnLanguage:   return QStringLiteral("EN");
        case ZhLanguage:   return QStringLiteral("ZH");
    }
    return QString();
}

void LanguageManager::setLanguage(Language language)
{
    return instance().setLanguageImpl(language);
}

LanguageManager::Language LanguageManager::language()
{
    return instance().language_;
}

LanguageManager::Language LanguageManager::loadedLanguage()
{
    return instance().loadedLanguage_;
}

bool LanguageManager::eventFilter(QObject* obj, QEvent* e)
{
    if (obj == qApp)
    {
        if (e->type() == QEvent::LocaleChange && language_ == AutoLanguage)
        {
            const auto loadedLanguage = systemLanguage();
            if (loadedLanguage_ != loadedLanguage)
            {
                loadedLanguage_ = loadedLanguage;
                loadLanguage();
                emit loadedLanguageChanged(loadedLanguage_);
            }
            return true;
        }
    }
    return false;
}

LanguageManager::LanguageManager()
    : QObject()
{
    qApp->installEventFilter(this);
    language_       = AutoLanguage;
    loadedLanguage_ = systemLanguage();

    easytr::setTranslationMappingLoader(&translationMappingLoader);
    const auto json = readFileContent(APP_LANGMAP_FILEPATH).toStdString();
    easytr::setLanguageMapping(easytr::LanguageMapping::fromJson(json.c_str()));
    if (easytr::languageMapping().empty())
    {
        debugOut(qWarning(), "[LanguageManager] Failed to load language mapping or language mapping is empty.");
        return;
    }
    loadLanguage();
}

void LanguageManager::setLanguageImpl(Language language)
{
    if (language_ != language)
    {
        language_ = language;
        const auto loadedLanguage = language_ == AutoLanguage ? systemLanguage() : language_;
        if (loadedLanguage_ != loadedLanguage)
        {
            loadedLanguage_ = loadedLanguage;
            loadLanguage();
            emit loadedLanguageChanged(loadedLanguage_);
        }
        emit languageChanged(language_);
    }
}

void LanguageManager::loadLanguage()
{
    const auto id = languageId(loadedLanguage_).toStdString();
    if (!easytr::hasLanguage(id))
    {
        debugOut(qWarning(), "[LanguageManager] Language %1 is not available.", QString::fromStdString(id));
        return;
    }

    if (!easytr::setCurrentLanguage(id))
    {
        debugOut(qWarning(), "[LanguageManager] Failed to set the language to %1.", QString::fromStdString(id));
        return;
    }

    QEvent e(QEvent::LanguageChange);
    qApp->sendEvent(qApp, &e);
}
