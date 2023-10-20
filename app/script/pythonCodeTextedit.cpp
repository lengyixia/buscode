#include "pythonCodeTextedit.h"
#include <QKeyEvent>
#include <QDebug>
#include <QStringListModel>
//#include <QFontMetrics>
/// @date: 2023.08.30 change by name
/// @brief:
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
}

const QString pythonCodeTextEdit::wordUnderCursor()
{
    QTextCursor cursor = this->textCursor();
        while (cursor.movePosition(QTextCursor::Left, QTextCursor::KeepAnchor)) {
            if (cursor.selectedText().startsWith(" ")) {
                break;
            }
        }
        return cursor.selectedText().remove(" ");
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

void pythonCodeTextEdit::insertCompletion(const QString &completeText) {
    qInfo()<<"进入";
    QTextCursor cursor = this->textCursor();
    cursor.movePosition(QTextCursor::StartOfWord, QTextCursor::KeepAnchor);
    cursor.removeSelectedText();
    this->setTextCursor(cursor);
    this->textCursor().insertText(completeText);
}

void pythonCodeTextEdit::SelectLineMarginBlock() {
    int start, end;

    // get current positions
    start = this->textCursor().selectionStart();
    end = this->textCursor().selectionEnd();

    QTextCursor cursor(this->document());

    // move cursor to begin of the line, of the line
    // start position is located.
    cursor.clearSelection();
    cursor.setPosition(start);
    cursor.movePosition(QTextCursor::StartOfLine);
    this->setTextCursor(cursor);
    start = this->textCursor().selectionStart();

    // move cursor to end of the line, of the line
    // end position is located.
    cursor.setPosition(end);
    cursor.movePosition(QTextCursor::EndOfLine);
    this->setTextCursor(cursor);
    end = this->textCursor().selectionEnd();

    // select line margin block
    cursor.setPosition(start, QTextCursor::KeepAnchor);
    this->setTextCursor(cursor);
}

QString pythonCodeTextEdit::GetLine()
{
    int start = this->textCursor().position();
    QTextCursor cursor(this->document());
    cursor.setPosition(start);
    cursor.movePosition(QTextCursor::StartOfLine);
    this->setTextCursor(cursor);
    cursor.movePosition(QTextCursor::EndOfLine, QTextCursor::KeepAnchor);
    this->setTextCursor(cursor);
    QString text = this->textCursor().selectedText();
    cursor.movePosition(QTextCursor::EndOfLine);
    this->setTextCursor(cursor);
    return text;
}

bool pythonCodeTextEdit::KeepIndent() {
    if (this->textCursor().hasSelection() || !this->textCursor().atBlockEnd()) {
        return false;
    }
    QRegExp spaces("(\\s*).*");

    spaces.indexIn(GetLine());
    this->insertPlainText(tr("\n"));
    this->insertPlainText(spaces.cap(1));

    return true;
}

void pythonCodeTextEdit::keyPressEvent(QKeyEvent *e)
{
    qInfo()<<"1";
    if (!m_completer)
        return;
    if (!m_completer->popup()->isVisible()) {
    switch(e->key()) {
        case Qt::Key_Escape:
        case Qt::Key_Enter:
        case Qt::Key_Return:   // real key enter
            QPlainTextEdit::keyPressEvent(e);
//            e->ignore();
            return;
        case Qt::Key_Tab:{
//            e->ignore();
            QTextCursor cursor =  this->textCursor();
            cursor.insertText("    ");
            //cursor.movePosition(QTextCursor::EndOfLine, QTextCursor::MoveAnchor);
            this->setTextCursor(cursor);
            return;
        }
        default:
        break;
        }
    }
     qInfo()<<"2";
    switch(e->key())
    {
        case Qt::Key_Return:   // real key enter
        e->ignore();
        return;
    }
     qInfo()<<"3";
    QPlainTextEdit::keyPressEvent(e);
    QString completerPrefix = this->wordUnderCursor();
    m_completer->setCompletionPrefix(completerPrefix); // 通过设置QCompleter的前缀，来让Completer寻找关键词
    if (!completerPrefix.isEmpty()) {
        m_completer->popup()->setVisible(true);
        m_completer->complete(QRect(cursorRect().left(), cursorRect().top() - 10, 150, 30));
        QModelIndex index = m_completer->popup()->model()->index(0,0);
        if (index.isValid())
            m_completer->popup()->setCurrentIndex(index);
    }
    else m_completer->popup()->setVisible(false);


/******************jedi************
        //        int row = this->textCursor().blockNumber();
        //        int col = this->textCursor().positionInBlock();
        //        //wj
        //        QStringList words = m_jedi->AutoComplete(this->toPlainText(), row, col);
        //        qInfo()<<words;
***********************************/
}

int pythonCodeTextEdit::lineNumberAreaWidth()
{
    int digits = 1;
    int max = qMax(1, blockCount());
    while (max >= 10) {
        max /= 10;
        ++digits;
    }

    int space = 3 + fontMetrics().width(QLatin1Char('9')) * digits;

    return space;
}

void pythonCodeTextEdit::updateLineNumberAreaWidth(int /* newBlockCount */)
{
    setViewportMargins(lineNumberAreaWidth(), 0, 0, 0);
}

void pythonCodeTextEdit::updateLineNumberArea(const QRect &rect, int dy)
{
    if (dy)
        lineNumberArea->scroll(0, dy);
    else
        lineNumberArea->update(0, rect.y(), lineNumberArea->width(), rect.height());

    if (rect.contains(viewport()->rect()))
        updateLineNumberAreaWidth(0);
}

void pythonCodeTextEdit::resizeEvent(QResizeEvent *e)
{
    QPlainTextEdit::resizeEvent(e);

    QRect cr = contentsRect();
    lineNumberArea->setGeometry(QRect(cr.left(), cr.top(), lineNumberAreaWidth(), cr.height()));
}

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

