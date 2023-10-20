#ifndef PYTHONCODETEXTEDIT_H
#define PYTHONCODETEXTEDIT_H

#include <QPlainTextEdit>
#include <QCompleter>
#include <QAbstractItemView>
#include <QPainter>
#include <QTextBlock>
#include <QApplication>
//#include <jedi.h>
/// @date: 2023.08.30 change by name
/// @brief:
class QPaintEvent;
class QResizeEvent;
class QSize;
class QWidget;

class pythonCodeTextEdit : public QPlainTextEdit
{
public:
    pythonCodeTextEdit(/*QCompleter *completer, */QWidget *parent = nullptr);
//    void setCompleter(QCompleter *completer);
//    void setJediCompleter(QCompleter *jediCompleter, const QString& getJediCode);
    int lineNumberAreaWidth();
    void lineNumberAreaPaintEvent(QPaintEvent *event);
    void setKeyWords(QMap<QString, QColor> keyWordsColor, QStringList keyWords);

private slots:
    void insertCompletion(const QString &completeText);
    void updateLineNumberAreaWidth(int newBlockCount);
    void highlightCurrentLine();
    void updateLineNumberArea(const QRect &rect, int dy);

protected:
    void keyPressEvent(QKeyEvent *e) override; // 响应按键盘事件
    void resizeEvent(QResizeEvent *event) override;

private:
    const QString wordUnderCursor();
    void SelectLineMarginBlock();


    QString GetLine();
    bool KeepIndent();
//    long long currentWordPos;



private:
    QCompleter *m_completer;
    QMap<QString, QColor> m_keyWordsColor;
    QStringList m_keyWords;
//    Jedi *m_jedi;
//    QString jedicode;
    QWidget *lineNumberArea;

};

class LineNumberArea : public QWidget
{
public:
    LineNumberArea(pythonCodeTextEdit *editor) : QWidget(editor), codeEditor(editor)
    {}

    QSize sizeHint() const override
    {
        return QSize(codeEditor->lineNumberAreaWidth(), 0);
    }

protected:
    void paintEvent(QPaintEvent *event) override
    {
        codeEditor->lineNumberAreaPaintEvent(event);
    }

private:
    pythonCodeTextEdit *codeEditor;
};

#endif // PYTHONCODETEXTEDIT_H
