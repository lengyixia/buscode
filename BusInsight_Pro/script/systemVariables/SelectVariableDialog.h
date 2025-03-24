#pragma once
#include"SysVarsModel.h"
#include <QDialog>

namespace Ui {
class SelectVariableDialog;
}

class SelectVariableDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SelectVariableDialog(QWidget *parent = nullptr);
    ~SelectVariableDialog();
    SysVar &getSelectedSysVar();

private slots:
    void on_pushButtonOk_clicked();

    void on_pushButtonCancel_clicked();

    void on_tableViewVariables_doubleClicked(const QModelIndex &index);

private:
    void initUi();
    Ui::SelectVariableDialog *ui;
    SysVarsModel m_sysVarsModel;
};

