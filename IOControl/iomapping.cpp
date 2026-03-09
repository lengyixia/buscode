#include "iomapping.h"
#include "ui_iomapping.h"
#include "configsignal.h"

IOMapping::IOMapping(ConfigSignal *signal, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::IOMapping),
    p_signal(signal)
{
    ui->setupUi(this);
    initUI();
}

IOMapping::~IOMapping()
{
    delete ui;
}

void IOMapping::getIOMappingInfo()
{
    if (exec() != QDialog::Accepted)
        return;
    p_signal->setIOType(ui->cb_portType->currentIndex());
    p_signal->setStartPosition(ui->le_startPosition->text().toUInt());
    p_signal->setEndPosition(ui->le_endPostion->text().toUInt());
}

void IOMapping::initUI()
{
    ui->cb_portType->setCurrentIndex(p_signal->getIOType());
    ui->le_startPosition->setText(QString::number(p_signal->getStartPosition()));
    ui->le_endPostion->setText(QString::number(p_signal->getEndPosition()));
}

