#ifndef PROGRAMESETTINGDIALOG_H
#define PROGRAMESETTINGDIALOG_H

#include <QDialog>
#include "globaldefine.h"

namespace Ui {
class ProgrameSettingDialog;
}

class ProgrameSettingDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ProgrameSettingDialog(ProgrammeSettings& set, QWidget *parent = nullptr);
    ~ProgrameSettingDialog();

private slots:
    void on_pushButton_clicked();

    void on_toolButton_configLoggingPath_clicked();

private:
    Ui::ProgrameSettingDialog *ui;
    ProgrammeSettings& prosettings;
};

#endif // PROGRAMESETTINGDIALOG_H
