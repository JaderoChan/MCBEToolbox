#pragma once

#include <qevent.h>
#include <qmetatype.h>
#include <qobject.h>
#include <qstring.h>

/** 管理程序语言的全局单例类，负责加载翻译文件并在语言变化时发出信号。 */
class LanguageManager : public QObject
{
    Q_OBJECT

public:
    enum Language : int
    {
        LANGUAGE_AUTO,
        LANGUAGE_EN,
        LANGUAGE_ZH
    };
    static constexpr Language LANGUAGE_FIRST    = LANGUAGE_AUTO;
    static constexpr Language LANGUAGE_LAST     = LANGUAGE_ZH;
    static constexpr Language FALLBACK_LANGUAGE = LANGUAGE_EN;

    static LanguageManager& instance();
    /** 获取系统语言；如果是不支持的语言返回 #FALLBACK_LANGUAGE。 */
    static Language         systemLanguage();
    /** 获取语言对应的字符串 ID（#LANGUAGE_AUTO 返回空字符串）。 */
    static QString          languageId(Language language);

    /** 设置程序语言。 */
    static void     setLanguage(Language language);
    /** 获取程序语言。 */
    static Language language();
    /** 获取实际加载中的语言（不包含 #LANGUAGE_AUTO）。 */
    static Language loadedLanguage();

signals:
    /** 程序语言发生变化时发出。 */
    void languageChanged(Language);
    /** 仅当实际加载的语言发生变化时才发出（不包含 #LANGUAGE_AUTO）。 */
    void loadedLanguageChanged(Language);

protected:
    bool eventFilter(QObject* obj, QEvent* e) override;

private:
    LanguageManager();

    LanguageManager(const LanguageManager&)           = delete;
    LanguageManager operator=(const LanguageManager&) = delete;

    void setLanguageImpl(Language language);
    void loadLanguage();

    Language language_;
    Language loadedLanguage_;
};

Q_DECLARE_METATYPE(LanguageManager::Language)
