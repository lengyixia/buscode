#include "editsignaldialog.h"
#include "ui_editsignaldialog.h"
#include "configsignal.h"

EditSignalDialog::EditSignalDialog(ConfigSignal *signal, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::EditSignalDialog),
    p_signal(signal)
{
    ui->setupUi(this);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    setWindowTitle("Edit Signal");
    initUI();
}

EditSignalDialog::~EditSignalDialog()
{
    delete ui;
}

void EditSignalDialog::getSignalInfo()
{
    if (exec() != QDialog::Accepted)
        return;
    p_signal->setSignalName(ui->le_name->text());
    p_signal->setFactor(ui->le_offset->text().toUInt());
    p_signal->setOffset(ui->le_offset->text().toUInt());
    p_signal->setStartbit(ui->le_startbit->text().toUInt());
    p_signal->setInitValue(ui->le_initvalue->text().toUInt());
    p_signal->setValueType(ui->cb_valueType->currentIndex());
    p_signal->setIsBigEndian(ui->cb_byteOrder->currentIndex());
    p_signal->setSignalLength(ui->le_length->text().toUInt());
}

void EditSignalDialog::initUI()
{
    ui->le_name->setText(p_signal->getSignalName());
    ui->le_factor->setText(QString::number(p_signal->getFactor()));
    ui->le_offset->setText(QString::number(p_signal->getOffset()));
    ui->le_startbit->setText(QString::number(p_signal->getStartbit()));
    ui->le_length->setText(QString::number(p_signal->getSignalLength()));
    ui->le_initvalue->setText(QString::number(p_signal->getInitValue()));
    ui->cb_byteOrder->setCurrentIndex(p_signal->getIsBigEndian());
    ui->cb_valueType->setCurrentIndex(p_signal->getValueType());
}
