#include "SystemVariablesDialog.h"
#include "ui_SystemVariablesDialog.h"
#include "SystemVariable.h"

SystemVariablesDialog::SystemVariablesDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SystemVariablesDialog)
{
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(windowFlags()& ~Qt::WindowContextHelpButtonHint);
    m_systemVariablesModel=new SystemVariablesModel{this};

    ui->tableView_userDefineVariable->setModel(m_systemVariablesModel);
}

SystemVariablesDialog::~SystemVariablesDialog()
{
    delete m_systemVariablesModel;
    delete ui;
}

void SystemVariablesDialog::on_toolButtonNew_clicked()
{
    SystemVariable variable{QString{"Variable%1"}.arg(m_systemVariablesModel->rowCount()),VariableDataType::Double,100,0,200,"Configuration",0};
    if(nullptr==m_editor)
    {
        m_editor=new SystemVariableEditor{variable,this};
        m_editor->setWindowIcon(QIcon{":/resource/panelIcon/newWorkSpace.svg"});
    }
    if(QDialog::Accepted==m_editor->exec())
    {
        m_systemVariablesModel->appendRow(variable);
    }
}

void SystemVariablesDialog::on_toolButtonDelete_clicked()
{
    m_systemVariablesModel->removeRow(ui->tableView_userDefineVariable->currentIndex().row());
}

void SystemVariablesDialog::on_toolButtonEdit_clicked()
{
    SystemVariable variable{QString{"Variable%1"}.arg(m_systemVariablesModel->rowCount()),VariableDataType::Double,100,0,200,"Configuration",0};
    if(nullptr==m_editor)
    {
        auto index{ui->tableView_userDefineVariable->currentIndex()};
        if(index.isValid())
        {
            m_editor=new SystemVariableEditor{m_systemVariablesModel->getData(index),this};
            m_editor->setWindowTitle(tr("Edit System Variable"));
            m_editor->setWindowIcon(QIcon{":/resource/panelIcon/designerMode.svg"});
        }
        else
        {
            return;
        }
    }
    m_editor->exec();
}
