#include"SysVarTableDialog.h"
#include"ui_SysVarTableDialog.h"
#include"SysVarEditor.h"
#include"lasaLog.h"
#include"appsingleton.h"
#include"bscore.h"
#include<QMessageBox>

SysVarTableDialog::SysVarTableDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SysVarTableDialog)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(windowFlags()& ~Qt::WindowContextHelpButtonHint);
    initUi();
}

SysVarTableDialog::~SysVarTableDialog()
{
    delete ui;
}

void SysVarTableDialog::initUi()
{
    ui->tableViewUserDefined->setModel(&m_userDefinedModel);
}

void SysVarTableDialog::on_toolButtonNewVar_clicked()
{
    SysVar sysVar{QString{"Variable%1"}.arg(m_userDefinedModel.rowCount())};
    SysVarEditor editor{sysVar,this};
    if(QDialog::Accepted==editor.exec())
    {
        m_userDefinedModel.appendRow(sysVar);
        emit AppSingleton<BsCore>::instance().sigSysVarUpdated();
        sabug<<"sysVar.m_discreteMapping.length():"<<sysVar.m_discreteMapping.length();
    }
}

void SysVarTableDialog::on_toolButtonEdit_clicked()
{
    auto curIndex{ui->tableViewUserDefined->currentIndex()};
    if(!curIndex.isValid())
    {
        return;
    }
    auto &curSysVar{m_userDefinedModel.getData(curIndex)};
    SysVarEditor editor{curSysVar,this};
    editor.setWindowTitle(tr("Edit System Variable"));
    editor.setWindowIcon(QIcon{":/resource/panelIcon/designerMode.svg"});
    if(QDialog::Accepted==editor.exec())
    {
        emit AppSingleton<BsCore>::instance().sigSysVarUpdated();
        ui->tableViewUserDefined->update();
    }
}

void SysVarTableDialog::on_toolButtonDelelte_clicked()
{
    auto curIndex{ui->tableViewUserDefined->currentIndex()};
    if(!curIndex.isValid())
    {
        return;
    }
    auto curSysVar{m_userDefinedModel.getData(curIndex)};
    if(QMessageBox::Yes==QMessageBox::question(this,tr("Confirm?"),tr("System Variable %1 will be deleted.").arg(curSysVar.m_name)))
    {

        m_userDefinedModel.removeRows(curIndex.row(),1);
        emit AppSingleton<BsCore>::instance().sigSysVarUpdated();
    }
}
