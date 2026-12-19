#include "file_drop_line_edit.h"

#include <qevent.h>
#include <qfileinfo.h>
#include <qmimedata.h>
#include <qurl.h>

namespace
{

QString getFirstLocalFilePath(const QMimeData* mimeData)
{
    if (!mimeData || !mimeData->hasUrls())
        return QString();

    for (const auto& url : mimeData->urls())
    {
        if (!url.isLocalFile())
            continue;

        const auto path = url.toLocalFile();
        if (QFileInfo(path).isFile())
            return path;
    }

    return QString();
}

} // namespace

void FileDropLineEdit::dragEnterEvent(QDragEnterEvent* e)
{
    if (getFirstLocalFilePath(e->mimeData()).isEmpty())
    {
        QLineEdit::dragEnterEvent(e);
        return;
    }
    e->acceptProposedAction();
}

void FileDropLineEdit::dragMoveEvent(QDragMoveEvent* e)
{
    if (getFirstLocalFilePath(e->mimeData()).isEmpty())
    {
        QLineEdit::dragMoveEvent(e);
        return;
    }
    e->acceptProposedAction();
}

void FileDropLineEdit::dropEvent(QDropEvent* e)
{
    const auto filePath = getFirstLocalFilePath(e->mimeData());
    if (filePath.isEmpty())
    {
        QLineEdit::dropEvent(e);
        return;
    }

    setText(filePath);
    setFocus(Qt::OtherFocusReason);
    e->acceptProposedAction();
}
