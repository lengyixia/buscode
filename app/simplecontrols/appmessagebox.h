#ifndef APPMESSAGEBOX_H
#define APPMESSAGEBOX_H

#include <QDialog>

namespace Ui {
class AppMessageBox;
}

class AppMessageBox : public QDialog
{
    Q_OBJECT

public:
    explicit AppMessageBox(const QString &title,const QString &content,const QStringList &btnNames,const QString &iconPath,QWidget *parent = nullptr);
    ~AppMessageBox();

    static QString information(QWidget *parent,const QString &title,const QString &content,const QStringList &btnNames = QStringList()<<"OK");
    static QString question(QWidget *parent,const QString &title,const QString &content,const QStringList &btnNames = QStringList()<<"OK");
    static QString warning(QWidget *parent,const QString &title,const QString &content,const QStringList &btnNames = QStringList()<<"OK");
    static QString critical(QWidget *parent,const QString &title,const QString &content,const QStringList &btnNames = QStringList()<<"OK");

private slots:
    void onBtnClicked();

private:
    Ui::AppMessageBox *ui;
    QString m_selectText;   //用户点击的按钮文本
};

#endif // APPMESSAGEBOX_H
