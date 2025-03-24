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
    switch (ui->comboBoxType->currentIndex())
    {
    case 0://bool
    {
        m_sysVar.m_initialValue=ui->radioButtonTrue->isChecked();
        break;
    }
    case 1://int
    case 2:
    case 3:
    case 4:
    {
        m_sysVar.m_initialValue=ui->spinBoxInitial->value();
        break;
    }
    case 5://double
    {
        m_sysVar.m_initialValue=ui->doubleSpinBoxInitial->value();
        break;
    }
    case 6://string
    {
        m_sysVar.m_initialValue=ui->lineEditInitial->text();
        break;
    }
    }
    accept();
}

void SysVarEditor::initUi()
{
    ui->lineEditName->setText(m_sysVar.m_name);
    auto tmp{m_sysVar};
    ui->comboBoxType->setCurrentIndex(m_sysVar.type());
    //ui->doubleSpinBoxInitialValue->setValue(m_sysVar.m_initialValue);
    //ui->doubleSpinBoxMin->setValue(m_sysVar.m_min);
    ui->doubleSpinBoxMax->setValue(m_sysVar.m_max.toDouble());
    ui->comboBoxLocation->addItem(m_sysVar.m_location);
    ui->comboBoxLocation->setCurrentText(m_sysVar.m_location);
}

void SysVarEditor::on_pushButtonCancel_clicked()
{
    reject();
}

void SysVarEditor::on_comboBoxType_currentIndexChanged(int index)
{
    switch (index)
    {
    case 0://bool
    {
        ui->stackedWidgetInitial->setCurrentIndex(index);
        ui->stackedWidgetMin->setCurrentIndex(index);
        ui->stackedWidgetMax->setCurrentIndex(index);
        ui->labelMin->setEnabled(false);
        ui->labelMax->setEnabled(false);
        break;
    }
    case 1://int
    case 2:
    case 3:
    case 4:
    {
        ui->stackedWidgetInitial->setCurrentIndex(1);
        ui->stackedWidgetMin->setCurrentIndex(1);
        ui->stackedWidgetMax->setCurrentIndex(1);
        ui->labelMin->setEnabled(true);
        ui->labelMax->setEnabled(true);
        break;
    }
    case 5://double
    {
        ui->stackedWidgetInitial->setCurrentIndex(2);
        ui->stackedWidgetMin->setCurrentIndex(2);
        ui->stackedWidgetMax->setCurrentIndex(2);
        ui->labelMin->setEnabled(true);
        ui->labelMax->setEnabled(true);
        break;
    }
    case 6://string
    {
        ui->stackedWidgetInitial->setCurrentIndex(3);
        ui->stackedWidgetMin->setCurrentIndex(3);
        ui->stackedWidgetMax->setCurrentIndex(3);
        ui->labelMin->setEnabled(false);
        ui->labelMax->setEnabled(false);
        break;
    }
    }
}
