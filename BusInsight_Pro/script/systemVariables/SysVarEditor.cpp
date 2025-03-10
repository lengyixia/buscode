#include "SysVarEditor.h"
#include "ui_SysVarEditor.h"

SysVarEditor::SysVarEditor(SysVar &sysVar,QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SysVarEditor),
    m_sysVar{sysVar}
{
    ui->setupUi(this);
    initUi();
    //setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(windowFlags()& ~Qt::WindowContextHelpButtonHint);
}

SysVarEditor::~SysVarEditor()
{
    delete ui;
}

void SysVarEditor::on_pushButtonOk_clicked()
{
    m_sysVar.m_name=ui->lineEditName->text();
    m_sysVar.m_type=ui->comboBoxType->currentText();
    m_sysVar.m_initialValue=ui->doubleSpinBoxInitialValue->value();
    m_sysVar.setValue(ui->doubleSpinBoxInitialValue->value());
    m_sysVar.m_min=ui->doubleSpinBoxMin->value();
    m_sysVar.m_max=ui->doubleSpinBoxMax->value();
    accept();
}

void SysVarEditor::initUi()
{
    ui->lineEditName->setText(m_sysVar.m_name);
    ui->comboBoxType->addItem(m_sysVar.m_type);
    ui->comboBoxType->setCurrentText(m_sysVar.m_type);
    ui->doubleSpinBoxInitialValue->setValue(m_sysVar.m_initialValue);
    ui->doubleSpinBoxMin->setValue(m_sysVar.m_min);
    ui->doubleSpinBoxMax->setValue(m_sysVar.m_max);
    ui->comboBoxLocation->addItem(m_sysVar.m_location);
    ui->comboBoxLocation->setCurrentText(m_sysVar.m_location);
}

void SysVarEditor::on_pushButtonCancel_clicked()
{
    reject();
}
