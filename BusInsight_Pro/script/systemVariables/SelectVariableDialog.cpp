#include "SelectVariableDialog.h"
#include "ui_SelectVariableDialog.h"

SelectVariableDialog::SelectVariableDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SelectVariableDialog)
{
    ui->setupUi(this);
    initUi();
}

SelectVariableDialog::~SelectVariableDialog()
{
    delete ui;
}

SysVar &SelectVariableDialog::getSelectedSysVar()
{
    return m_sysVarsModel.getData(ui->tableViewVariables->currentIndex());
}

void SelectVariableDialog::initUi()
{
    ui->tableViewVariables->setModel(&m_sysVarsModel);
}

void SelectVariableDialog::on_pushButtonOk_clicked()
{
    accept();
}

void SelectVariableDialog::on_pushButtonCancel_clicked()
{
    reject();
}

void SelectVariableDialog::on_tableViewVariables_doubleClicked(const QModelIndex &index)
{
    if(!index.isValid())
        return;
    accept();
}
