#include "channelsettingdialog.h"
#include "ui_channelsettingdialog.h"

ChannelSettingDialog::ChannelSettingDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ChannelSettingDialog)
{
    ui->setupUi(this);
}

ChannelSettingDialog::~ChannelSettingDialog()
{
    delete ui;
}

void ChannelSettingDialog::getChannelSettings(CHANNEL_PARAMETER &channelParameter)
{
    if (exec() != QDialog::Accepted)
        return;
    QMap<QString, uint32_t> baudrateMap = {
        {"50k", 50000}, {"100k", 100000}, {"125k", 125000}, {"160k", 160000},
        {"200k", 200000}, {"250k", 250000}, {"400k", 400000}, {"500k", 500000},
        {"800k", 800000}, {"1M", 1000000}
    };
    channelParameter.useCanFd = ui->checkBox_usecanFd->isChecked();
    QString aBaudrateString = ui->comboBox_abaudrate->currentText();
    QString bBaudrateString = ui->comboBox_bBaudrate->currentText();
    QString aSamplingPoint = ui->comboBox_aSamplingpoint->currentText();
    QString bSamplingPoint = ui->comboBox_bSamplingpoint->currentText();
    if (baudrateMap.contains(aBaudrateString))
    {
        channelParameter.aBaudrate = baudrateMap[aBaudrateString];
    }
    if (baudrateMap.contains(bBaudrateString))
    {
        channelParameter.bBaudrate = baudrateMap[bBaudrateString];
    }
    channelParameter.aSamplePoint = ui->comboBox_aSamplingpoint->currentText().toFloat();
    channelParameter.bSamplePoint = ui->comboBox_bSamplingpoint->currentText().toFloat();
}
