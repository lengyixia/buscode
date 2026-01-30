#ifndef PROGRAMESETTINGDIALOG_H
#define PROGRAMESETTINGDIALOG_H

#include <QDialog>

namespace Ui {
class ProgrameSettingDialog;
}

class ProgrameSettingDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ProgrameSettingDialog(QWidget *parent = nullptr);
    ~ProgrameSettingDialog();

private:
    Ui::ProgrameSettingDialog *ui;
};

#endif // PROGRAMESETTINGDIALOG_H
