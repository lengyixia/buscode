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
    m_variable.setName(ui->lineEditName->text());
    m_variable.setDataType(ui->lineEditName->text());
    m_variable.setName(ui->lineEditName->text());
    m_variable.setName(ui->lineEditName->text());
    m_variable.setName(ui->lineEditName->text());
    m_variable.setName(ui->lineEditName->text());
    accept();
}

void SystemVariableEditor::on_pushButtonCancel_clicked()
{
    reject();
}

void SystemVariableEditor::initUi()
{
    ui->lineEditName->setText(m_variable.name());
    ui->comboBoxDatatype->addItems(VariableDataTypes::getAllDataTypes());
    connect(ui->comboBoxDatatype,QOverload<int>::of(&QComboBox::currentIndexChanged),this,&SystemVariableEditor::onStackedWidgetCurrentIndex);
    ui->comboBoxDatatype->setCurrentText(m_variable.dataType());
//    if(m_variable.dataType()==VariableDataTypes::m_int64||m_variable.dataType()==VariableDataTypes::m_uint64)
//    {

//    }
    ui->doubleSpinBoxInitialValue->setValue(m_variable.getInitialValue());
    ui->doubleSpinBoxMin->setValue(m_variable.getMin());
    ui->doubleSpinBoxMax->setValue(m_variable.getMax());
    ui->comboBoxLocation->setCurrentText(m_variable.getLocation());

}

void SystemVariableEditor::onStackedWidgetCurrentIndex(const int &index)
{
    ui->stackedWidgetMax->setCurrentIndex(index);
    ui->stackedWidgetMin->setCurrentIndex(index);
    ui->stackedWidgetInitialValue->setCurrentIndex(index);
}
