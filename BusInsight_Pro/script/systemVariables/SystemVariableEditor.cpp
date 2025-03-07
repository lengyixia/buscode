#include "SystemVariableEditor.h"
#include "ui_SystemVariableEditor.h"

SystemVariableEditor::SystemVariableEditor(SystemVariable &variable,QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SystemVariableEditor),
    m_variable{variable}
{
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(windowFlags()& ~Qt::WindowContextHelpButtonHint);
    initUi();
}

SystemVariableEditor::~SystemVariableEditor()
{
    delete ui;
}


void SystemVariableEditor::on_pushButtonOK_clicked()
{
    m_variable.setVariableName(ui->lineEditName->text());
    m_variable.setDataType(ui->lineEditName->text());
    m_variable.setVariableName(ui->lineEditName->text());
    m_variable.setVariableName(ui->lineEditName->text());
    m_variable.setVariableName(ui->lineEditName->text());
    m_variable.setVariableName(ui->lineEditName->text());
    accept();
}

void SystemVariableEditor::on_pushButtonCancel_clicked()
{
    reject();
}

void SystemVariableEditor::initUi()
{
    ui->lineEditName->setText(m_variable.getVariableName());
    ui->comboBoxDatatype->setText(m_variable.getDataType());
    ui->doubleSpinBoxInitialValue->setValue(m_variable.getInitialValue());
    ui->doubleSpinBoxMin->setValue(m_variable.getMin());
    ui->doubleSpinBoxMax->setValue(m_variable.getMax());
    ui->comboBoxLocation->setCurrentText(m_variable.getLocation());

}
