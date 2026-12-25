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
        AutoLanguage,
        EnLanguage,
        ZhLanguage
    };
    static constexpr Language FirstLanguage    = AutoLanguage;
    static constexpr Language LastLanguage     = ZhLanguage;
    static constexpr Language FallbackLanguage = EnLanguage;

    static LanguageManager& instance();
    /** 获取系统语言；如果是不支持的语言返回 #FallbackLanguage。 */
    static Language         systemLanguage();
    /** 获取语言对应的字符串 ID（#AutoLanguage 返回空字符串）。 */
    static QString          languageId(Language language);

    /** 设置程序语言。 */
    static void     setLanguage(Language language);
    /** 获取程序语言。 */
    static Language language();
    /** 获取实际加载中的语言（不包含 #AutoLanguage）。 */
    static Language loadedLanguage();

signals:
    /** 程序语言发生变化时发出。 */
    void languageChanged(Language);
    /** 仅当实际加载的语言发生变化时才发出（不包含 #AutoLanguage）。 */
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
