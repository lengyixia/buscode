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

    ui->spinBoxUInt64InitialValue->setValue(m_variable.value().m_uint64);
    ui->spinBoxInt64InitialValue->setValue(m_variable.value().m_int64);
    ui->doubleSpinBoxDouble64InitialValue->setValue(m_variable.value().m_double64);
    ui->lineEditStringInitialValue->setText(m_variable.value().m_string);
    ui->checkBoxBoolInitialValue->setChecked(m_variable.value().m_bool);

    ui->spinBoxUInt64InitialValue->setValue(m_variable.value().m_uint64);
    ui->spinBoxInt64InitialValue->setValue(m_variable.value().m_int64);
    ui->doubleSpinBoxDouble64InitialValue->setValue(m_variable.value().m_double64);
    ui->lineEditStringInitialValue->setText(m_variable.value().m_string);
    ui->checkBoxBoolInitialValue->setChecked(m_variable.value().m_bool);

    ui->spinBoxUInt64Min->setValue(m_variable.min().m_uint64);
    ui->spinBoxInt64Min->setValue(m_variable.min().m_int64);
    ui->doubleSpinBoxDouble64Min->setValue(m_variable.min().m_double64);
    ui->lineEditStringMin->setText(m_variable.min().m_string);
    ui->checkBoxBoolMin->setChecked(m_variable.min().m_bool);

    ui->spinBoxUInt64Max->setValue(m_variable.max().m_uint64);
    ui->spinBoxInt64Max->setValue(m_variable.max().m_int64);
    ui->doubleSpinBoxDouble64Max->setValue(m_variable.max().m_double64);
    ui->lineEditStringMax->setText(m_variable.max().m_string);
    ui->checkBoxBoolMax->setChecked(m_variable.max().m_bool);
}

void SystemVariableEditor::onStackedWidgetCurrentIndex(const int &index)
{
    ui->stackedWidgetMax->setCurrentIndex(index);
    ui->stackedWidgetMin->setCurrentIndex(index);
    ui->stackedWidgetInitialValue->setCurrentIndex(index);
}

void SystemVariableEditor::on_stackedWidgetInitialValue_currentChanged(int arg1)
{
    switch (arg1)
    {

    }
}
