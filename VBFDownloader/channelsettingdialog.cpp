#include "channelsettingdialog.h"
#include "ui_channelsettingdialog.h"

ChannelSettingDialog::ChannelSettingDialog(CHANNEL_PARAMETER &channelParameter, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ChannelSettingDialog),
    m_channelParameter(channelParameter)
{
    ui->setupUi(this);
    initParameter();
}

ChannelSettingDialog::~ChannelSettingDialog()
{
    delete ui;
}

void ChannelSettingDialog::getChannelSettings()
{
    if (exec() != QDialog::Accepted)
        return;
    QMap<QString, uint32_t> baudrateMap = {
        {"50k", 50000}, {"100k", 100000}, {"125k", 125000}, {"160k", 160000},
        {"200k", 200000}, {"250k", 250000}, {"400k", 400000}, {"500k", 500000},
        {"800k", 800000}, {"1M", 1000000}
    };
    m_channelParameter.useCanFd = ui->checkBox_usecanFd->isChecked();
    QString aBaudrateString = ui->comboBox_abaudrate->currentText();
    QString bBaudrateString = ui->comboBox_bBaudrate->currentText();
    QString aSamplingPoint = ui->comboBox_aSamplingpoint->currentText();
    QString bSamplingPoint = ui->comboBox_bSamplingpoint->currentText();
    if (baudrateMap.contains(aBaudrateString))
    {
        m_channelParameter.aBaudrate = baudrateMap[aBaudrateString];
    }
    if (baudrateMap.contains(bBaudrateString))
    {
        m_channelParameter.bBaudrate = baudrateMap[bBaudrateString];
    }
    m_channelParameter.aSamplePoint = ui->comboBox_aSamplingpoint->currentText().toFloat();
    m_channelParameter.bSamplePoint = ui->comboBox_bSamplingpoint->currentText().toFloat();
}

void ChannelSettingDialog::initParameter()
{
    QMap<unsigned long long, QString> baudrateMap = {
        { 50000, "50k"}, { 100000, "100k"}, { 125000, "125k"}, { 160000, "160k"},
        { 200000, "200k"}, { 250000, "250k"}, { 400000, "400k"}, { 500000, "500k"},
        { 800000, "800k"}, { 1000000, "1000M"}, { 1250000, "125M"}, { 16000000, "160M"},
        { 2000000, "2000M"}, { 2500000, "2500M"}, { 4000000, "4000M"}, { 5000000, "5000M"}
    };
    if (baudrateMap.contains(m_channelParameter.aBaudrate))
    {
        ui->comboBox_abaudrate->setCurrentText(baudrateMap[m_channelParameter.aBaudrate]);
    }
    if (baudrateMap.contains(m_channelParameter.bBaudrate))
    {
        ui->comboBox_bBaudrate->setCurrentText(baudrateMap[m_channelParameter.bBaudrate]);
    }
    ui->comboBox_aSamplingpoint->setCurrentText(QString::number(m_channelParameter.aSamplePoint, 'f', 2));
    ui->comboBox_bSamplingpoint->setCurrentText(QString::number(m_channelParameter.bSamplePoint, 'f', 2));
}
