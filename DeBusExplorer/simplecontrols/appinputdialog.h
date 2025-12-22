#ifndef APPINPUTDIALOG_H
#define APPINPUTDIALOG_H

#include <QDialog>

namespace Ui {
class AppInputDialog;
}

/// @date: 2024.04.26 change by whm
/// @brief:自定义的输入对话框
class AppInputDialog : public QDialog
{
    Q_OBJECT
public:
    AppInputDialog(const QString &title,const QString &text,const QString &defaultInput,QWidget *parent = nullptr);
    AppInputDialog(const QString &title,const QString &text,const QStringList &items,QWidget *parent = nullptr);
    ~AppInputDialog();

    static QString getText(QWidget *parent,const QString &title,const QString &text,const QString &defaultInput = "",bool *ok = nullptr);
    static QString getItem(QWidget *parent,const QString &title,const QString &text,const QStringList &items,bool *ok = nullptr);

    QString getInputText() { return m_inputText; }

private:
    void initControl(const QString &title,const QString &text,QWidget *w,int width);

private slots:
    void onGetTextOkBtnClicked();
    void onGetItemOkBtnClicked();
    void on_cancelBtn_clicked();

private:
    Ui::AppInputDialog *ui;
    QWidget *m_inputControl = nullptr;
    QString m_inputText;
};

#endif // APPINPUTDIALOG_H
