#ifndef TRACESETTINGDIALOG_H
#define TRACESETTINGDIALOG_H

#include <QDialog>

namespace Ui {
class TraceSettingDialog;
}

class TraceSettingDialog : public QDialog
{
    Q_OBJECT

public:
    explicit TraceSettingDialog(QWidget *parent = nullptr);
    ~TraceSettingDialog();

private:
    Ui::TraceSettingDialog *ui;
};

#endif // TRACESETTINGDIALOG_H
