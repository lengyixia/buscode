#include "pythonCodeTextedit.h"
#include <QKeyEvent>
#include <QDebug>
#include <QStringListModel>
//#include <QFontMetrics>

pythonCodeTextEdit::pythonCodeTextEdit(/*QCompleter *completer, */QWidget *parent)
    :QPlainTextEdit(parent)
//    m_completer(completer)
{
    lineNumberArea = new LineNumberArea(this);
    connect(this, &pythonCodeTextEdit::blockCountChanged, this, &pythonCodeTextEdit::updateLineNumberAreaWidth);
    connect(this, &pythonCodeTextEdit::updateRequest, this, &pythonCodeTextEdit::updateLineNumberArea);
//    connect(this, &pythonCodeTextEdit::cursorPositionChanged, this, &pythonCodeTextEdit::highlightCurrentLine);
    updateLineNumberAreaWidth(0);
    m_completer = new QCompleter(m_keyWords);
    m_completer->setWidget(this);
    m_completer->popup()->setMaximumHeight(300);
//    m_completer->popup()->setMinimumHeight(100);
    m_completer->popup()->setStyleSheet("background-color: #9090FF; color: black");
    QObject::connect<void(QCompleter::*)(const QString&)>(m_completer, &QCompleter::activated, this, &pythonCodeTextEdit::insertCompletion);
    connect(this, &QPlainTextEdit::blockCountChanged, this, &pythonCodeTextEdit::updateLineNumberAreaWidth);
}

//获取当前光标位置的单词
const QString pythonCodeTextEdit::wordUnderCursor()
{
    QTextCursor cursor = this->textCursor();

    // 移动光标到单词的左边界
    while (cursor.movePosition(QTextCursor::Left, QTextCursor::KeepAnchor)) {
        QChar c = cursor.selectedText().left(1).at(0);
        if (c.isSpace() || c.isPunct()) {
            cursor.movePosition(QTextCursor::Right, QTextCursor::KeepAnchor);
            break;
        }
    }

    // 设置光标为右扩展模式
    cursor.clearSelection();

    // 向右移动光标到单词的右边界
    while (cursor.movePosition(QTextCursor::Right, QTextCursor::KeepAnchor)) {
        QChar c = cursor.selectedText().right(1).at(0);
        if (c.isSpace() || c.isPunct()) {
            cursor.movePosition(QTextCursor::Left, QTextCursor::KeepAnchor);
            break;
        }
    }

    // 返回选中的单词并去除空格
    return cursor.selectedText().trimmed();
}


//void pythonCodeTextEdit::setJediCompleter(QCompleter *jediCompleter, const QString& getJediCode) {
//    if (m_completer) {
//        QObject::disconnect(m_completer, 0, this, 0);
//    } else {
//        m_jedi = new Jedi(this);

//        m_jedi->SetJediGetCode(QString(getJediCode.toStdString().c_str()));

//    }
//    jedicode = getJediCode;
//    m_completer = jediCompleter;

//    if (!m_completer)
//        return;
//    m_completer->setWidget(this);
////    QObject::connect(m_completer, SIGNAL(activated(QString)), this,
////                     SLOT(insertCompletion(QString)));

//}

//插入自动完成文本
void pythonCodeTextEdit::insertCompletion(const QString &completeText) {
    qInfo() << "进入";
    QTextCursor cursor = this->textCursor();
    cursor.movePosition(QTextCursor::StartOfWord, QTextCursor::KeepAnchor);
    cursor.removeSelectedText();
    cursor.insertText(completeText);
    this->setTextCursor(cursor);
}

//选择当前行
void pythonCodeTextEdit::SelectLineMarginBlock() {
    QTextCursor cursor = this->textCursor();

    // 获取当前选择的开始和结束位置
    int start = cursor.selectionStart();
    int end = cursor.selectionEnd();

    // 将光标移动到开始位置的行首
    cursor.setPosition(start);
    cursor.movePosition(QTextCursor::StartOfLine);

    // 记录行首的位置
    int lineStart = cursor.position();

    // 将光标移动到结束位置的行尾
    cursor.setPosition(end);
    cursor.movePosition(QTextCursor::EndOfLine);

    // 记录行尾的位置
    int lineEnd = cursor.position();

    // 选择从行首到行尾的区域
    cursor.setPosition(lineStart);
    cursor.setPosition(lineEnd, QTextCursor::KeepAnchor);

    // 设置光标并选择文本
    this->setTextCursor(cursor);
}

//获取当前行文本
QString pythonCodeTextEdit::GetLine()
{
    // 获取当前光标位置
    int start = this->textCursor().position();
    QTextCursor cursor = this->textCursor();

    // 移动光标到行首
    cursor.setPosition(start);
    cursor.movePosition(QTextCursor::StartOfLine);

    // 从行首移动到行尾并选中文本
    cursor.movePosition(QTextCursor::EndOfLine, QTextCursor::KeepAnchor);

    // 获取选中的文本
    QString text = cursor.selectedText();

    return text;
}

//按下回车键时保持当前行的缩进
bool pythonCodeTextEdit::KeepIndent() {
    // 如果当前有选区或者光标不在行尾，则返回false
    if (this->textCursor().hasSelection() || !this->textCursor().atBlockEnd()) {
        return false;
    }

    // 获取当前行的文本
    QString currentLine = GetLine();

    // 使用正则表达式匹配行首的空白字符
    QRegExp spaces("^(\\s*)");

    // 查找匹配的空白字符
    spaces.indexIn(currentLine);
    QString indentation = spaces.cap(1);

    // 插入换行符和缩进
    this->insertPlainText("\n" + indentation);

    return true;
}


//处理自动完成和按键事件
void pythonCodeTextEdit::keyPressEvent(QKeyEvent *e)
{
    if (!m_completer)
        return;

    if (!m_completer->popup()->isVisible()) {
        switch(e->key()) {
            case Qt::Key_Escape:
            case Qt::Key_Enter:
            case Qt::Key_Return:
                QPlainTextEdit::keyPressEvent(e);
                return;
            case Qt::Key_Tab: {
                QTextCursor cursor = this->textCursor();
                cursor.insertText("    ");
                this->setTextCursor(cursor);
                return;
            }
            default:
                break;
        }
    }

    switch(e->key()) {
        case Qt::Key_Return:
            e->ignore();
            return;
    }

    QPlainTextEdit::keyPressEvent(e);

    QString completerPrefix = this->wordUnderCursor();
    m_completer->setCompletionPrefix(completerPrefix); // 设置QCompleter的前缀

    if (!completerPrefix.isEmpty()) {
        m_completer->popup()->setVisible(true);
        m_completer->complete(QRect(cursorRect().left(), cursorRect().top() - 10, 150, 30));

        QModelIndex index = m_completer->popup()->model()->index(0, 0);
        if (index.isValid())
            m_completer->popup()->setCurrentIndex(index);
    } else {
        m_completer->popup()->setVisible(false);
    }


/******************jedi************
        //        int row = this->textCursor().blockNumber();
        //        int col = this->textCursor().positionInBlock();
        //        //wj
        //        QStringList words = m_jedi->AutoComplete(this->toPlainText(), row, col);
        //        qInfo()<<words;
***********************************/
}

//计算显示行号区域的宽度
int pythonCodeTextEdit::lineNumberAreaWidth()
{
    int digits = 1;
    int max = qMax(1, blockCount());
    while (max >= 10) {
        max /= 10;
        ++digits;
    }

    int space = 3 + fontMetrics().horizontalAdvance(QLatin1Char('9')) * digits;

    return space;
}

//更新视口边距，以确保行号区域宽度的正确显示
void pythonCodeTextEdit::updateLineNumberAreaWidth(int /* newBlockCount */)
{
    // 获取行号区域的宽度
    int currentWidth = lineNumberAreaWidth();

    // 设置视口边距
    setViewportMargins(currentWidth, 0, 0, 0);
}

//在文本编辑器内容发生滚动或更新时同步更新行号区域
void pythonCodeTextEdit::updateLineNumberArea(const QRect &rect, int dy)
{
    if (dy)
        lineNumberArea->scroll(0, dy);
    else
        lineNumberArea->update(0, rect.y(), lineNumberArea->width(), rect.height());

    if (rect.contains(viewport()->rect()))
        updateLineNumberAreaWidth(0);
}

//编辑器大小调整时重新设置行号区域形状
void pythonCodeTextEdit::resizeEvent(QResizeEvent *e)
{
    QPlainTextEdit::resizeEvent(e);

    QRect cr = contentsRect();
    lineNumberArea->setGeometry(QRect(cr.left(), cr.top(), lineNumberAreaWidth(), cr.height()));
}

//高亮显示当前行
void pythonCodeTextEdit::highlightCurrentLine()
{
    QList<QTextEdit::ExtraSelection> extraSelections;

    if (!isReadOnly()) {
        QTextEdit::ExtraSelection selection;

        QColor lineColor = QColor(Qt::yellow).lighter(160);

        selection.format.setBackground(lineColor);
        selection.format.setProperty(QTextFormat::FullWidthSelection, true);
        selection.cursor = textCursor();
        selection.cursor.clearSelection();
        extraSelections.append(selection);
    }

    setExtraSelections(extraSelections);
}

//编辑器的左侧显示每一行的行号
void pythonCodeTextEdit::lineNumberAreaPaintEvent(QPaintEvent *event)
{
    QPainter painter(lineNumberArea);
    painter.fillRect(event->rect(), Qt::lightGray);
    QTextBlock block = firstVisibleBlock();
    int blockNumber = block.blockNumber();
    int top = qRound(blockBoundingGeometry(block).translated(contentOffset()).top());
    int bottom = top + qRound(blockBoundingRect(block).height());
    while (block.isValid() && top <= event->rect().bottom()) {
        if (block.isVisible() && bottom >= event->rect().top()) {
            QString number = QString::number(blockNumber + 1);
            painter.setPen(Qt::black);
            painter.drawText(0, top, lineNumberArea->width(), fontMetrics().height(),
                             Qt::AlignRight, number);
        }

        block = block.next();
        top = bottom;
        bottom = top + qRound(blockBoundingRect(block).height());
        ++blockNumber;
    }
}

//设置关键字极其对应的颜色
void pythonCodeTextEdit::setKeyWords(QMap<QString, QColor> keyWordsColor, QStringList keyWords)
{
    m_keyWordsColor = keyWordsColor;
    m_keyWords = keyWords;
    QStringListModel *model = (QStringListModel*)(m_completer->model());
    model->setStringList(m_keyWords);
}

//void pythonCodeTextEdit::setCompleter(QCompleter *completer) {
//    m_completer = completer;
//    if (m_completer) {
//        m_completer->setWidget(this);
////        connect(m_completer, SIGNAL(activated(QString)),
////                this, SLOT(onCompleterActivated(QString)));
//    }
//}

