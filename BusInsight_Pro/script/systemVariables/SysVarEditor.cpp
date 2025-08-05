#include"SysVarEditor.h"
#include"ui_SysVarEditor.h"
#include"lasaLog.h"
#include"DiscreteMappingModel.h"
#include<limits>
#include<QMessageBox>

SysVarEditor::SysVarEditor(SysVar &sysVar,QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SysVarEditor),
    m_sysVar{sysVar},
    m_mappingModel{new DiscreteMappingModel{sysVar.m_discreteMapping}}
{
    ui->setupUi(this);
    initUi();
    //setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(windowFlags()& ~Qt::WindowContextHelpButtonHint);
}

SysVarEditor::~SysVarEditor()
{
    delete m_mappingModel;
    delete ui;
}

void SysVarEditor::on_pushButtonOk_clicked()
{
    m_sysVar.m_name=ui->lineEditName->text();
    switch (ui->comboBoxType->currentIndex())
    {
    case 0://bool
    {
        m_sysVar.setInitialValue(ui->radioButtonTrue->isChecked());
        m_sysVar.m_max=true;
        m_sysVar.m_min=false;
        break;
    }
    case 1://int
    {
        m_sysVar.setInitialValue(ui->spinBoxInitial->value());
        m_sysVar.m_max=ui->spinBoxMax->value();
        m_sysVar.m_min=ui->spinBoxMin->value();
        if(!checkLimits(m_sysVar.m_min,m_sysVar.value(),m_sysVar.m_max))
        {
            return;
        }
        break;
    }
    case 2://uint32
    {
        m_sysVar.setInitialValue((quint32)ui->spinBoxUint32Initial->value());
        m_sysVar.m_max=(quint32)ui->spinBoxUint32Max->value();
        m_sysVar.m_min=(quint32)ui->spinBoxUint32Min->value();
        if(!checkLimits(m_sysVar.m_min,m_sysVar.value(),m_sysVar.m_max))
        {
            return;
        }
        break;
    }
    case 3://int64
    {
        m_sysVar.setInitialValue((qint64)ui->spinBoxInt64Initial->value());
        m_sysVar.m_max=(qint64)ui->spinBoxInt64Max->value();
        m_sysVar.m_min=(qint64)ui->spinBoxInt64Min->value();
        if(!checkLimits(m_sysVar.m_min,m_sysVar.value(),m_sysVar.m_max))
        {
            return;
        }
        break;
    }
    case 4://uint64
    {
        m_sysVar.setInitialValue((quint64)ui->spinBoxUint64Initial->value());
        m_sysVar.m_max=(quint64)ui->spinBoxUint64Max->value();
        m_sysVar.m_min=(quint64)ui->spinBoxUint64Min->value();
        if(!checkLimits(m_sysVar.m_min,m_sysVar.value(),m_sysVar.m_max))
        {
            return;
        }
        break;
    }
    case 5://double
    {
        m_sysVar.setInitialValue(ui->doubleSpinBoxInitial->value());
        m_sysVar.m_max=ui->doubleSpinBoxMax->value();
        m_sysVar.m_min=ui->doubleSpinBoxMin->value();
        if(!checkLimits(m_sysVar.m_min,m_sysVar.value(),m_sysVar.m_max))
        {
            return;
        }
        break;
    }
    case 6://string
    {
        m_sysVar.setInitialValue(ui->lineEditInitial->text());
        m_sysVar.m_max="";
        m_sysVar.m_min="";
        break;
    }
    }
    accept();
}

void SysVarEditor::initUi()
{
    //initing min/max initial value
    //ui->spinBoxInitial->setRange(-100,100);
    ui->spinBoxInitial->setValue(0);
    //ui->spinBoxUint32Initial->setRange(0,100);
    ui->spinBoxUint32Initial->setValue(0);
    //ui->spinBoxInt64Initial->setRange(-100,100);
    ui->spinBoxInt64Initial->setValue(0);
    //ui->spinBoxUint64Initial->setRange(0,100);
    ui->spinBoxUint64Initial->setValue(0);
    //ui->doubleSpinBoxInitial->setRange(-100,100);
    ui->doubleSpinBoxInitial->setValue(0);

    //ui->spinBoxMax->setRange(-100,100);
    ui->spinBoxMax->setValue(100);
    //ui->spinBoxUint32Max->setRange(0,100);
    ui->spinBoxUint32Max->setValue(100);
    //ui->spinBoxInt64Max->setRange(-100,100);
    ui->spinBoxInt64Max->setValue(100);
    //ui->spinBoxUint64Max->setRange(0,100);
    ui->spinBoxUint64Max->setValue(100);
    //ui->doubleSpinBoxMax->setRange(-100,100);
    ui->doubleSpinBoxMax->setValue(100);

   // ui->spinBoxMin->setRange(-100,100);
    ui->spinBoxMin->setValue(-100);
    //ui->spinBoxUint32Min->setRange(0,100);
    ui->spinBoxUint32Min->setValue(0);
    //ui->spinBoxInt64Min->setRange(-100,100);
    ui->spinBoxInt64Min->setValue(-100);
    //ui->spinBoxUint64Min->setRange(0,100);
    ui->spinBoxUint64Min->setValue(0);
    //ui->doubleSpinBoxMin->setRange(-100,100);
    ui->doubleSpinBoxMin->setValue(-100);

    ui->lineEditName->setText(m_sysVar.m_name);
    ui->comboBoxLocation->addItem(m_sysVar.m_location);
    ui->comboBoxLocation->setCurrentText(m_sysVar.m_location);
    ui->comboBoxType->setCurrentIndex(m_sysVar.type());
    auto &&index{ui->comboBoxType->currentIndex()};
    ui->stackedWidgetInitial->setCurrentIndex(index);
    ui->stackedWidgetMin->setCurrentIndex(index);
    ui->stackedWidgetMax->setCurrentIndex(index);
    switch (index)
    {
    case 0://bool
    {
        if(m_sysVar.value().toBool())
        {
           ui->radioButtonTrue->setChecked(true);
        }
        else
        {
            ui->radioButtonFalse->setChecked(true);
        }

        ui->labelMin->setEnabled(false);
        ui->labelMax->setEnabled(false);
        break;
    }
    case 1://int32
    {
        ui->spinBoxInitial->setValue(m_sysVar.value().toInt());
        ui->spinBoxMax->setValue(m_sysVar.m_max.toInt());
        ui->spinBoxMin->setValue(m_sysVar.m_min.toInt());
        ui->labelMin->setEnabled(true);
        ui->labelMax->setEnabled(true);
        break;
    }
    case 2://uint32
    {
        ui->spinBoxUint32Initial->setValue(m_sysVar.value().toUInt());
        ui->spinBoxUint32Max->setValue(m_sysVar.m_max.toUInt());
        ui->spinBoxUint32Min->setValue(m_sysVar.m_min.toUInt());
        ui->labelMin->setEnabled(true);
        ui->labelMax->setEnabled(true);
        break;
    }
    case 3://int64
    {
        ui->spinBoxInt64Initial->setValue(m_sysVar.value().toLongLong());
        ui->spinBoxInt64Max->setValue(m_sysVar.m_max.toLongLong());
        ui->spinBoxInt64Min->setValue(m_sysVar.m_min.toLongLong());
        ui->labelMin->setEnabled(true);
        ui->labelMax->setEnabled(true);
        break;
    }
    case 4://uint64
    {
        ui->spinBoxUint64Initial->setValue(m_sysVar.value().toULongLong());
        ui->spinBoxUint64Max->setValue(m_sysVar.m_max.toULongLong());
        ui->spinBoxUint64Min->setValue(m_sysVar.m_min.toULongLong());
        ui->labelMin->setEnabled(true);
        ui->labelMax->setEnabled(true);
        break;
    }
    case 5://double
    {
        ui->doubleSpinBoxInitial->setValue(m_sysVar.value().toDouble());
        ui->doubleSpinBoxMax->setValue(m_sysVar.m_max.toDouble());
        ui->doubleSpinBoxMin->setValue(m_sysVar.m_min.toDouble());
        ui->labelMin->setEnabled(true);
        ui->labelMax->setEnabled(true);
        break;
    }
    case 6://string
    {
        ui->lineEditInitial->setText(m_sysVar.value().toString());
        ui->labelMin->setEnabled(false);
        ui->labelMax->setEnabled(false);
        break;
    }
    }
    ui->tableViewDiscreteMapping->setModel(m_mappingModel);
    ui->tableViewDiscreteMapping->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableViewDiscreteMapping->horizontalHeader()->setStretchLastSection(true);
}

bool SysVarEditor::checkLimits(const QVariant &min, const QVariant &value, const QVariant &max) const
{
    if(min>value)
    {
        QMessageBox::warning(nullptr,tr("Invalid value!"),tr("Min>Initial Value."));
        return false;
    }
    if(value>max)
    {
        QMessageBox::warning(nullptr,tr("Invalid value!"),tr("Initial Value>Max."));
        return false;
    }
    return true;
}

void SysVarEditor::on_pushButtonCancel_clicked()
{
    reject();
}

void SysVarEditor::on_comboBoxType_currentIndexChanged(int index)
{
    ui->stackedWidgetInitial->setCurrentIndex(index);
    ui->stackedWidgetMin->setCurrentIndex(index);
    ui->stackedWidgetMax->setCurrentIndex(index);
    switch (index)
    {
    case 0://bool
    {
        ui->radioButtonTrue->setChecked(m_sysVar.value().toBool());
        ui->labelMin->setEnabled(false);
        ui->labelMax->setEnabled(false);
        break;
    }
    case 1://int32
    case 2://uint32
    case 3://int64
    case 4://uint64
    case 5://double
    {
        ui->labelMin->setEnabled(true);
        ui->labelMax->setEnabled(true);
        break;
    }
    case 6://string
    {
        ui->labelMin->setEnabled(false);
        ui->labelMax->setEnabled(false);
        break;
    }
    }
}

void SysVarEditor::on_toolButtonAddMapping_clicked()
{
    m_mappingModel->appendRow("New",0);
}

void SysVarEditor::on_toolButtonDeleteMapping_clicked()
{
    auto curIndex{ui->tableViewDiscreteMapping->currentIndex()};
    if(!curIndex.isValid())
    {
        return;
    }
    m_mappingModel->removeRows(curIndex.row(),1);
}
