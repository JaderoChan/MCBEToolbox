#include "nbt_editor_widget.h"

#include <exception>

#include <qaction.h>
#include <qevent.h>
#include <qfiledialog.h>
#include <qfileinfo.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qmimedata.h>
#include <qpushbutton.h>
#include <qtabwidget.h>
#include <qtoolbutton.h>
#include <qurl.h>

#include <mcnbt/mcnbt.hpp>

#include <app/app_configuration.h>
#include <components/code_text_edit.h>
#include <components/stylesheet_table.h>
#include "nbt_editor_tab_page.h"
#include "nbt_tree_view.h"
#include "snbt_syntax_highlighter.h"

namespace
{

// 用于输入 SNBT 文本进行解析的对话框。
class SnbtInputDialog : public AdaptiveDialog
{
public:
    explicit SnbtInputDialog(QWidget* parent = nullptr)
        : AdaptiveDialog(parent)
    {
        textEdit_ = new CodeTextEdit(this);
        textEdit_->setContextMenuPolicy(Qt::NoContextMenu);
        auto* snbtHighlighter = new SnbtSyntaxHighlighter(textEdit_->document());

        confirmButton_ = new QPushButton(this);
        cancelButton_  = new QPushButton(this);
        confirmButton_->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        cancelButton_->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        connect(confirmButton_, &QPushButton::clicked, this, &QDialog::accept);
        connect(cancelButton_,  &QPushButton::clicked, this, &QDialog::reject);

        auto* buttonWidget = new QWidget(this);
        auto* buttonLayout = new QHBoxLayout(buttonWidget);
        buttonLayout->setContentsMargins(3, 0, 3, 0);
        buttonLayout->setSpacing(6);
        buttonLayout->addWidget(confirmButton_);
        buttonLayout->addWidget(cancelButton_);

        auto* mainLayout = new QVBoxLayout(this);
        mainLayout->addWidget(textEdit_);
        mainLayout->addWidget(buttonWidget);
        resize(600, 480);

        refreshText();
    }

    QString text() const
    {
        return textEdit_->toPlainText();
    }

protected:
    void refreshText() override
    {
        setWindowTitle(EASYTR("Parse SNBT"));
        confirmButton_->setText(EASYTR("Confirm"));
        cancelButton_->setText(EASYTR("Cancel"));
    }

private:
    CodeTextEdit* textEdit_      = nullptr;
    QPushButton*  confirmButton_ = nullptr;
    QPushButton*  cancelButton_  = nullptr;
};

} // namespace

NbtEditorWidget::NbtEditorWidget(QWidget* parent)
    : AdaptiveWidget(parent)
{
    // 构建顶部工具栏 UI。
    auto* toolbarWidget = new QWidget(this);
    auto* toolbarLayout = new QHBoxLayout(toolbarWidget);
    toolbarLayout->setContentsMargins(0, 0, 0, 0);
    toolbarLayout->setSpacing(4);

    newButton_       = new QToolButton(this);
    openButton_      = new QToolButton(this);
    saveButton_      = new QToolButton(this);
    saveAsButton_    = new QToolButton(this);
    parseSnbtButton_ = new QToolButton(this);
    for (auto& button : {newButton_, openButton_, saveButton_, saveAsButton_, parseSnbtButton_})
    {
        button->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        button->setFocusPolicy(Qt::ClickFocus);
        button->setToolButtonStyle(Qt::ToolButtonTextOnly);

        toolbarLayout->addWidget(button);
    }
    toolbarLayout->addStretch();

    connect(newButton_,       &QToolButton::clicked, this, &NbtEditorWidget::newNbt);
    connect(openButton_,      &QToolButton::clicked, this, &NbtEditorWidget::openNbt);
    connect(saveButton_,      &QToolButton::clicked, this, &NbtEditorWidget::saveCurrentPage);
    connect(saveAsButton_,    &QToolButton::clicked, this, &NbtEditorWidget::saveCurrentPageAs);
    connect(parseSnbtButton_, &QToolButton::clicked, this, &NbtEditorWidget::parseSnbt);

    // 标签页容器。
    tabWidget_ = new QTabWidget(this);
    tabWidget_->setTabsClosable(true);
    tabWidget_->setMovable(true);
    tabWidget_->setAcceptDrops(true);
    tabWidget_->installEventFilter(this);
    connect(tabWidget_, &QTabWidget::tabCloseRequested, this, &NbtEditorWidget::removePage);
    connect(tabWidget_, &QTabWidget::currentChanged,    this, &NbtEditorWidget::refreshButtonState);

    // 主布局。
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(2);
    mainLayout->addWidget(toolbarWidget);
    mainLayout->addWidget(tabWidget_);

    // 快捷 Actions。
    auto* newAction    = new QAction(this);
    auto* openAction   = new QAction(this);
    auto* saveAction   = new QAction(this);
    auto* saveAsAction = new QAction(this);
    auto* closeAction  = new QAction(this);

    newAction->setShortcut({QKeyCombination(Qt::CTRL, Qt::Key_N)});
    openAction->setShortcut({QKeyCombination(Qt::CTRL, Qt::Key_O)});
    saveAction->setShortcut({QKeyCombination(Qt::CTRL, Qt::Key_S)});
    saveAsAction->setShortcut({QKeyCombination{Qt::CTRL | Qt::SHIFT, Qt::Key_S}});
    closeAction->setShortcut({QKeyCombination(Qt::CTRL, Qt::Key_W)});

    connect(newAction,    &QAction::triggered, this, &NbtEditorWidget::newNbt);
    connect(openAction,   &QAction::triggered, this, &NbtEditorWidget::openNbt);
    connect(saveAction,   &QAction::triggered, this, &NbtEditorWidget::saveCurrentPage);
    connect(saveAsAction, &QAction::triggered, this, &NbtEditorWidget::saveCurrentPageAs);
    connect(closeAction,  &QAction::triggered, this, [this]() { removePage(tabWidget_->currentIndex()); });

    addActions({newAction, openAction, saveAction, saveAsAction, closeAction});

    refreshText();
    refreshColor();
    refreshButtonState();
}

void NbtEditorWidget::refreshText()
{
    newButton_->setText(EASYTR("New"));
    openButton_->setText(EASYTR("Open"));
    saveButton_->setText(EASYTR("Save"));
    saveAsButton_->setText(EASYTR("Save As"));
    parseSnbtButton_->setText(EASYTR("Parse SNBT"));
}

void NbtEditorWidget::refreshColor()
{
    for (auto& button : {newButton_, openButton_, saveButton_, saveAsButton_, parseSnbtButton_})
        button->setStyleSheet(getNoFrameToolButtonStyleSheet());
}

bool NbtEditorWidget::eventFilter(QObject* obj, QEvent* e)
{
    if (obj != tabWidget_)
        return AdaptiveWidget::eventFilter(obj, e);

    if (e->type() == QEvent::DragEnter)
    {
        auto* ee = static_cast<QDragEnterEvent*>(e);
        if (ee->mimeData()->hasUrls())
        {
            ee->acceptProposedAction();
            return true;
        }
    }
    else if (e->type() == QEvent::DragMove)
    {
        auto* ee = static_cast<QDragMoveEvent*>(e);
        if (ee->mimeData()->hasUrls())
        {
            ee->acceptProposedAction();
            return true;
        }
    }
    else if (e->type() == QEvent::Drop)
    {
        auto* ee = static_cast<QDropEvent*>(e);
        if (ee->mimeData()->hasUrls())
        {
            QStringList filePaths;
            for (const auto& url : ee->mimeData()->urls())
            {
                if (url.isLocalFile())
                    filePaths.append(url.toLocalFile());
            }

            if (filePaths.empty())
            {
                ee->ignore();
                return true;
            }

            ee->acceptProposedAction();
            onFilesDropped(filePaths);
        }
    }

    return AdaptiveWidget::eventFilter(obj, e);
}

void NbtEditorWidget::newNbt()
{
    auto* page = new NbtEditorTabPage(this);
    page->nbtView()->setRootTag(nbt::Tag::compound());
    addPage(page);
}

void NbtEditorWidget::openNbt()
{
    const auto filePath = QFileDialog::getOpenFileName(
        this,
        EASYTR("Select File"),
        appConfig.mainGroup.nbtEditorLastOpenDirectory,
        QStringLiteral("%1 (*.dat *.mcstructure *.nbt *.schem *.schematic);;%2 (*)")
            .arg(EASYTR("NBT File"))
            .arg(EASYTR("All Files"))
    );
    if (filePath.isEmpty())
        return;

    appConfig.mainGroup.nbtEditorLastOpenDirectory = QFileInfo(filePath).dir().path();
    appConfig.save(AppConfiguration::MainGroup);

    auto* page = NbtEditorTabPage::createFromFile(filePath, this);
    if (!page)
        return;

    addPage(page);
}

void NbtEditorWidget::saveCurrentPage()
{
    if (auto* page = currentPage())
        page->saveNbt();
}

void NbtEditorWidget::saveCurrentPageAs()
{
    if (auto* page = currentPage())
        page->saveNbtAs();
}

void NbtEditorWidget::parseSnbt()
{
    SnbtInputDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted)
        return;

    nbt::Tag tag;
    try
    {
        tag = nbt::Tag::fromSnbt(dialog.text().toStdString());
        if (!tag.isCompound())
            throw std::runtime_error("nbt::Tag::fromSnbt(): root tag is not a compound");
    }
    catch (std::exception& e)
    {
        QMessageBox(
            QMessageBox::Critical,
            EASYTR("Error"),
            QStringLiteral("%1: %2").arg(EASYTR("Can't parse the SNBT")).arg(e.what()),
            QMessageBox::Close,
            this
        ).exec();
        return;
    }

    auto* page = new NbtEditorTabPage(this);
    page->nbtView()->setRootTag(std::move(tag));
    addPage(page);
}

void NbtEditorWidget::addPage(NbtEditorTabPage* page)
{
    const int index = tabWidget_->addTab(page, QString());
    refreshPageTitle(page);
    connect(page->nbtView(), &NbtTreeView::tagChanged,   this, &NbtEditorWidget::refreshButtonState);
    connect(page->nbtView(), &NbtTreeView::filesDropped, this, &NbtEditorWidget::onFilesDropped);
    connect(page, &NbtEditorTabPage::filePathChanged, this, [this, page]() { refreshPageTitle(page); });
    connect(page, &NbtEditorTabPage::modifiedChanged, this, [this, page]() { refreshPageTitle(page); });
    tabWidget_->setCurrentIndex(index);
}

void NbtEditorWidget::refreshPageTitle(NbtEditorTabPage* page)
{
    const int index = tabWidget_->indexOf(page);
    if (index < 0)
        return;

    const auto filePath = page->filePath();
    const auto name     = filePath.isEmpty() ? QString(EASYTR("Untitled")) : QFileInfo(filePath).fileName();
    tabWidget_->setTabText(index, page->isModified() ? name + QStringLiteral("*") : name);
    tabWidget_->setTabToolTip(index, name);
}

void NbtEditorWidget::removePage(int index)
{
    if (index >= 0 && index < tabWidget_->count())
    {
        auto* page = tabWidget_->widget(index);
        tabWidget_->removeTab(index);
        page->deleteLater();
    }
}

void NbtEditorWidget::refreshButtonState()
{
    auto*      page    = currentPage();
    const bool enabled = page && page->hasValidRootTag();
    saveButton_->setEnabled(enabled);
    saveAsButton_->setEnabled(enabled);
}

void NbtEditorWidget::onFilesDropped(const QStringList& filePaths)
{
    for (const auto& filePath : filePaths)
    {
        auto* page = NbtEditorTabPage::createFromFile(filePath, this);
        if (page)
            addPage(page);
    }
}

NbtEditorTabPage* NbtEditorWidget::currentPage() const
{
    return static_cast<NbtEditorTabPage*>(tabWidget_->currentWidget());
}
