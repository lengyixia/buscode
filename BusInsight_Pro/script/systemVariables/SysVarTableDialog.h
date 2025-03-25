#pragma once
#include"SysVarsModel.h"
#include<QDialog>

namespace Ui {
class SysVarTableDialog;
}

class SysVarTableDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SysVarTableDialog(QWidget *parent = nullptr);
    ~SysVarTableDialog();

private slots:
    void on_toolButtonNewVar_clicked();
    void on_toolButtonEdit_clicked();
    void on_toolButtonDelelte_clicked();

private:
    void initUi();
    Ui::SysVarTableDialog *ui;
    SysVarsModel m_userDefinedModel{0};
};

