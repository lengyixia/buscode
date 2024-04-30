#ifndef TRACESETTINGDIALOG_H
#define TRACESETTINGDIALOG_H

#include <QDialog>

namespace Ui {
class TraceSettingDialog;
}

//trace的设置对话框
//主要功能：用于设置关于日志的一些参数
class TraceSettingDialog : public QDialog
{
    Q_OBJECT
public:
    explicit TraceSettingDialog(int &fileNumbers,int &fileSize,int &lineNumber,QWidget *parent = nullptr);
    ~TraceSettingDialog();

private slots:
    void on_buttonBox_accepted();

    void on_buttonBox_rejected();

private:
    Ui::TraceSettingDialog *ui;

    int &m_fileNumbers;
    int &m_fileSize;
    int &m_lineNumber;
};

#endif // TRACESETTINGDIALOG_H
