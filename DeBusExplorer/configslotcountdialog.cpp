#include "configslotcountdialog.h"
#include "ui_configslotcountdialog.h"

ConfigSlotCountDialog::ConfigSlotCountDialog(FxrPeriodicMessage *periodicMessage, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ConfigSlotCountDialog),
    m_periodicMessage(periodicMessage)
{
    ui->setupUi(this);
    initConfig();
}

ConfigSlotCountDialog::~ConfigSlotCountDialog()
{
    delete ui;
}

bool ConfigSlotCountDialog::getSlotConfig()
{
    if (exec() != QDialog::Accepted)
    {
        return false;
    }
    bool isOK;
    quint8 mode = ui->le_mode->text().toUInt(&isOK);
    if (!isOK)
        return false;
    m_periodicMessage->setMode(mode);
    quint8 bitSize = ui->le_bitSize->text().toUInt(&isOK);
    if (!isOK)
        return false;
    m_periodicMessage->setBitSize(bitSize);
    quint16 startBit = ui->le_startBit->text().toUInt(&isOK);
    m_periodicMessage->setStartBit(startBit);
    quint16 minValue = ui->le_minValue->text().toUInt(&isOK);
    if (!isOK)
        return false;
    m_periodicMessage->setMinValue(minValue);
    quint16 maxValue = ui->le_maxValue->text().toUInt(&isOK);
    if (!isOK)
        return false;
    m_periodicMessage->setMaxValue(maxValue);
    return m_periodicMessage->setUsrRollingCounter();
}

void ConfigSlotCountDialog::initConfig()
{
    ui->le_mode->setText(QString::number(m_periodicMessage->getMode()));
    ui->le_bitSize->setText(QString::number(m_periodicMessage->getBitSize()));
    ui->le_startBit->setText(QString::number(m_periodicMessage->getStartBit()));
    ui->le_minValue->setText(QString::number(m_periodicMessage->getMinValue()));
    ui->le_maxValue->setText(QString::number(m_periodicMessage->getMaxValue()));
}
