#include "addecudialog.h"
#include "ui_addecudialog.h"
#include "projectobject.h"
#include "appsingleton.h"

AddECUDialog::AddECUDialog(ChannelType chnType, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AddECUDialog)
{
    ui->setupUi(this);
    int channelNum = AppSingleton<ProjectObject>::instance().getChannelNum(chnType);

    switch (chnType) {
    case ChannelType::CAN:
    {
        for (int i = 0;  i < channelNum; i++)
        {
            ui->comboBox->addItem(QString("CAN-%1").arg(i + 1));
        }
        break;
    }
    case ChannelType::LIN:
    {
        for (int i = 0;  i < channelNum; i++)
        {
            ui->comboBox->addItem(QString("LIN-%1").arg(i + 1));
        }
        break;
    }
    case ChannelType::FLEXRAY:
    {
        for (int i = 0;  i < channelNum; i++)
        {
            ui->comboBox->addItem(QString("FlexRay-%1").arg(i + 1));
        }
        break;
    }
    case ChannelType::ETHERNET:
    {
        for (int i = 0;  i < channelNum; i++)
        {
            ui->comboBox->addItem(QString("ETHERNET-%1").arg(i + 1));
        }
        break;
    }
    case ChannelType::A2B:
    {
        for (int i = 0;  i < channelNum; i++)
        {
            ui->comboBox->addItem(QString("A2B-%1").arg(i + 1));
        }
        break;
    }
    case ChannelType::IO_CONTROL:
    {
        for (int i = 0;  i < channelNum; i++)
        {
            ui->comboBox->addItem(QString("IO_CONTROL-%1").arg(i + 1));
        }
        break;
    }

    }
}

QString AddECUDialog::getChannelName()
{
    if (exec() != QDialog::Accepted)
        return "";
    return ui->comboBox->currentText();
}

AddECUDialog::~AddECUDialog()
{
    delete ui;
}
