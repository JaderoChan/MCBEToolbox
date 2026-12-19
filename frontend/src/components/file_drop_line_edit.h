#pragma once

#include <qlineedit.h>

/** 支持将本地文件拖拽进输入框的 QLineEdit，拖入后会将文本设置为文件的本地路径。 */
class FileDropLineEdit : public QLineEdit
{
    Q_OBJECT

public:
    using QLineEdit::QLineEdit;

protected:
    void dragEnterEvent(QDragEnterEvent* e) override;
    void dragMoveEvent(QDragMoveEvent* e)   override;
    void dropEvent(QDropEvent* e)           override;
};
