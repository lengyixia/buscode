#include "SettingDialog.h"
#include "ui_SettingDialog.h"
#include"wizbus_can.h"
#include"wizbus_lin.h"
#include "wizbus_flexray.h"
#include<QDebug>

SettingDialog::SettingDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SettingDialog)
{
    ui->setupUi(this);
    setWindowTitle(tr("Setting"));
    //getBusInfo();
}

SettingDialog::~SettingDialog()
{
    delete ui;
}
/**
 * @brief SettingDialog::onBusNameChanged 可用通道改变时会被调用更新通道名
 * @param busNameList 所有可用通道名，包括CAN LIN FR
 */
void SettingDialog::onBusNameChanged(const QStringList& busNameList)
{
    QStringList canNameList;
    QStringList linNameList;
    QStringList frNameList;
    for(const auto &item:busNameList)
    {
        if(item[0]=='c'||item[0]=='C')
        {
            canNameList.append(item);
            continue;
        }
        if(item[0]=='l'||item[0]=='L')
        {
            linNameList.append(item);
            continue;
        }
        if(item[0]=='f'||item[0]=='F')
        {
            frNameList.append(item);
        }
    }
    canNameList.sort();
    ui->comboBox_curCanChannel->clear();
    ui->comboBox_curCanChannel->addItems(canNameList);
    linNameList.sort();
    ui->comboBox_curLinChannel->clear();
    ui->comboBox_curLinChannel->addItems(linNameList);
    frNameList.sort();
    ui->comboBox_curFrChannel->clear();
    ui->comboBox_curFrChannel->addItems(frNameList);

    wb_uint64_t curBaudRate{0};
    int index{0};
    wbGetCanBaudrate(ui->comboBox_curCanChannel->currentText().toStdString().c_str(),&curBaudRate);
    switch (curBaudRate)
    {
    case 500*1000:
    {
        index=0;
    }
    break;
    case 100*1000:
    {
        index=1;
    }
    break;
    case 125*1000:
    {
        index=2;
    }
    break;
    case 160*1000:
    {
        index=3;
    }
    break;
    case 200*1000:
    {
        index=4;
    }
    break;
    case 250*1000:
    {
        index=5;
    }
    break;
    case 400*1000:
    {
        index=6;
    }
    break;
    case 800*1000:
    {
        index=7;
    }
    break;
    case 1000*1000:
    {
        index=8;
    }
    break;

    default:
        break;
    }
     ui->ComboBox_canBaudRate->setCurrentIndex(index);

    wb_uint16_t linBaudRate;
    wbGetLinBaudrate(ui->comboBox_curLinChannel->currentText().toStdString().c_str(),&linBaudRate);
    ui->spinBox_linBaudRate->setValue(linBaudRate);
}

void SettingDialog::on_ComboBox_canBaudRate_currentIndexChanged(int index)
{
    int baudRate{0};
    switch (index)
    {
    case 0:
    {
        baudRate=500*1000;
    }
    break;
    case 1:
    {
        baudRate=100*1000;
    }
    break;
    case 2:
    {
        baudRate=125*1000;
    }
    break;
    case 3:
    {
        baudRate=160*1000;
    }
    break;
    case 4:
    {
        baudRate=200*1000;
    }
    break;
    case 5:
    {
        baudRate=250*1000;
    }
    break;
    case 6:
    {
        baudRate=400*1000;
    }
    break;
    case 7:
    {
        baudRate=800*1000;
    }
    break;
    case 8:
    {
        baudRate=1000*1000;
    }
    break;

    default:
        break;
    }

    wbSetCanBaudrate(ui->comboBox_curCanChannel->currentText().toStdString().c_str(),baudRate);
    //emit sigBusParaChanged(QString(tr("CAN")),baudRate);
}


void SettingDialog::on_spinBox_linBaudRate_valueChanged(int arg1)
{
    wbSetLinBaudrate(ui->comboBox_curLinChannel->currentText().toStdString().c_str(),arg1);
    //emit sigBusParaChanged(QString(tr("LIN")),arg1);
}


void SettingDialog::on_comboBox_curCanChannel_currentTextChanged(const QString &arg1)
{
    wb_uint64_t curBaudRate{0};
    int index{0};
    wbGetCanBaudrate(arg1.toStdString().c_str(),&curBaudRate);
    switch (curBaudRate)
    {
    case 500*1000:
    {
        index=0;
    }
    break;
    case 100*1000:
    {
        index=1;
    }
    break;
    case 125*1000:
    {
        index=2;
    }
    break;
    case 160*1000:
    {
        index=3;
    }
    break;
    case 200*1000:
    {
        index=4;
    }
    break;
    case 250*1000:
    {
        index=5;
    }
    break;
    case 400*1000:
    {
        index=6;
    }
    break;
    case 800*1000:
    {
        index=7;
    }
    break;
    case 1000*1000:
    {
        index=8;
    }
    break;

    default:
        break;
    }
    ui->ComboBox_canBaudRate->setCurrentIndex(index);
}


void SettingDialog::on_comboBox_curLinChannel_currentTextChanged(const QString &arg1)
{
    wb_uint16_t linBaudRate;
    wbGetLinBaudrate(arg1.toStdString().c_str(),&linBaudRate);
    ui->spinBox_linBaudRate->setValue(linBaudRate);
}

