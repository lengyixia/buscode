#include "widget.h"
#include "ui_widget.h"

#include "wizbus_basic.h"
#include "wizbus_message.h"
#include "wizbus_types.h"
#include "zlgcan.h"

#include <QDebug>


Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    p_devNamesModel = new QStringListModel(ui->cb_deviceNames);
    ui->cb_deviceNames->setModel(p_devNamesModel);
    wbLibInit();
}

Widget::~Widget()
{
    delete ui;
}


void Widget::on_pb_getalldevice_clicked()
{
    BYTE devName[4096] = {0};
    UINT result = WB_GetAllDevice(devName, 4096);
    if(result != 0)
    {
        QStringList deviceNames{QString::fromUtf8(reinterpret_cast<const char*>(devName)).split(',')};
        cb_deviceNamesContentChanged(deviceNames);
    }
}

void Widget::cb_deviceNamesContentChanged(const QStringList &devList)
{
    ui->cb_deviceNames->clear();
    p_devNamesModel->setStringList(devList);
    ui->cb_deviceNames->setCurrentIndex(0);
}

CanBaudrate Widget::convertUintToEnumType(uint baudRate)
{
    switch (baudRate)
    {
    case 50000:
        return BAUDRATE_50000;
    case 100000:
        return BAUDRATE_100000;
    case 125000:
        return BAUDRATE_125000;
    case 160000:
        return BAUDRATE_160000;
    case 200000:
        return BAUDRATE_200000;
    case 250000:
        return BAUDRATE_250000;
    case 400000:
        return BAUDRATE_400000;
    case 500000:
        return BAUDRATE_500000;
    case 800000:
        return BAUDRATE_800000;
    case 1000000:
        return BAUDRATE_1000000;
    case 1250000:
        return BAUDRATE_1250000;
    case 1600000:
        return BAUDRATE_1600000;
    case 2000000:
        return BAUDRATE_2000000;
    case 2500000:
        return BAUDRATE_2500000;
    case 4000000:
        return BAUDRATE_4000000;
    case 5000000:
        return BAUDRATE_5000000;
    default:
        return BAUDRATE_5000000;
    }
    return BAUDRATE_5000000;
}

void Widget::on_pb_openDevice_clicked()
{
    auto channelType = ui->cb_deviceType->currentIndex();
    auto channelIndex = ui->cb_channelIdx->currentIndex();
    switch (channelType)
    {
    case 0:
    {
        p_handle = ZCAN_OpenDevice(PROTOCOL::BusCAN, channelIndex, 0);
        return;
    }
    case 1:
    {
        p_handle = ZCAN_OpenDevice(PROTOCOL::BusLIN, channelIndex, 0);
        return;
    }
    case 2:
    {
        p_handle = ZCAN_OpenDevice(PROTOCOL::BusFLEXRAY, channelIndex, 0);
        return;
    }
    default:
        return;
    }
}

void Widget::on_pb_arbBaudRate_clicked()
{
    uint chnIdx = ui->cb_channelIdx->currentIndex();
    uint arbBaudRate = ui->cb_arbBaudRate->currentText().toUInt();
    if(p_handle != nullptr)
    {
        UINT result = WB_SetCanBaudrate(p_handle, chnIdx, convertUintToEnumType(arbBaudRate));
        qDebug() << "WB_SetCanBaudrate(p_handle, chnIdx, arbBaudRate)" << result;
    }
}

void Widget::on_pushButton_clicked()
{
    if(p_handle == nullptr)
    {
        qDebug() << "ZCAN_IsDeviceOnLine:" << "False";
        return;
    }
    uint connectState = ZCAN_IsDeviceOnLine(p_handle);
    qDebug() << "ZCAN_IsDeviceOnLine" << connectState;
}

void Widget::on_pb_startCanDevice_clicked()
{
    UINT result = ZCAN_StartCAN(p_channelHandle);
    qDebug() << "ZCAN_StartCAN(p_channelHandle)" << result;
}

void Widget::on_pb_resetCAN_clicked()
{
    uint result = ZCAN_ResetCAN(p_channelHandle);
    qDebug() << "ZCAN_ResetCAN(p_handle)" << result;
}

void Widget::on_pb_clearCanBuffer_clicked()
{
    uint result = ZCAN_ClearBuffer(p_channelHandle);
    qDebug() << "ZCAN_ClearBuffer(p_handle)" << result;
}


void Widget::on_pb_canTransmit_clicked()
{
    ZCAN_Transmit_Data transMit;
    memset(&transMit, 0, sizeof(transMit));
    transMit.transmit_type = ui->cb_transmitType->currentIndex();
    transMit.frame.can_id = ui->sp_canId->value();
    transMit.frame.can_dlc = ui->sp_dlc->value();
    const char* str = ui->le_canData->text().toStdString().data();
    memcpy(transMit.frame.data, str, strlen(str));
    ZCAN_Transmit(p_channelHandle, &transMit, 1);
    // 自发自收模式不是特别理解
}

void Widget::on_pb_initChannelCan_clicked()
{
    uint chnIdx = ui->cb_channelIdx->currentIndex();
    ZCAN_CHANNEL_INIT_CONFIG initConfig;
    memset(&initConfig, 0, sizeof(initConfig));
    initConfig.can_type = ui->cb_canType->currentIndex();
    if(initConfig.can_type == 1)
    {
        initConfig.canfd.acc_code = ui->sp_acc_code->value();
        initConfig.canfd.acc_mask = ui->sp_acc_mask->value();
        initConfig.canfd.filter = ui->cb_filterMode->currentIndex();
        initConfig.canfd.mode = ui->cb_mode->currentIndex();
        initConfig.canfd.pad = ui->sp_pad->value();
        initConfig.canfd.brp = ui->sp_brp->value();
    }
    else
    {
        initConfig.can.acc_code = ui->sp_acc_code->value();
        initConfig.can.acc_mask = ui->sp_acc_mask->value();
        initConfig.can.filter = ui->cb_filterMode->currentIndex();
        initConfig.can.mode = ui->cb_mode->currentIndex();
    }
    p_channelHandle = ZCAN_InitCAN(p_handle, chnIdx, &initConfig);
}

void Widget::on_pb_GetReceiveNum_clicked()
{
    uint num = ZCAN_GetReceiveNum(p_channelHandle, ui->cb_type->currentIndex());
    qDebug() << "ZCAN_GetReceiveNum(p_channelHandle, ui->cb_type->currentIndex())" << num;
}

void Widget::on_pb_zcanReceive_clicked()
{
    ZCAN_Receive_Data receviceData;
    memset(&receviceData, 0, sizeof(receviceData));
    uint result = ZCAN_Receive(p_channelHandle, &receviceData, 1, 1000);
    qDebug() << "Result" << result;
    for (int i = 0; i < receviceData.frame.can_dlc; ++i)
    {
        qDebug().noquote() << QString("%1 ").arg(receviceData.frame.data[i], 2, 16, QChar('0')).toUpper();
    }
}

void Widget::on_pb_zcanTransmitFd_clicked()
{
    QString transmitData = ui->le_transmitFd->text();
    uint canFdId = ui->sp_canFdId->value();
    ZCAN_TransmitFD_Data zcanTransmitFDData;
    memset(&zcanTransmitFDData, 0, sizeof (zcanTransmitFDData));
    zcanTransmitFDData.frame.len = ui->sp_len->value();
    zcanTransmitFDData.frame.can_id = canFdId;
    memcpy(zcanTransmitFDData.frame.data, transmitData.toStdString().data(), transmitData.size());
    ZCAN_TransmitFD(p_channelHandle, &zcanTransmitFDData, 1);
}

void Widget::on_pb_ZCAN_ReceiveFD_clicked()
{
    ZCAN_ReceiveFD_Data receiveData;
    uint result = ZCAN_ReceiveFD(p_channelHandle, &receiveData, 1);
    qDebug() << "Result" << result;
    for (int i = 0; i < receiveData.frame.len; ++i)
    {
        qDebug().noquote() << QString("%1 ").arg(receiveData.frame.data[i], 2, 16, QChar('0')).toUpper();
    }
}

void Widget::on_pb_ZCAN_TransmitData_clicked()
{
    QString transmitData = ui->le_ZCAN_TransmitData->text();
    ZCANDataObj zCANDataObj;
    zCANDataObj.dataType = ZCAN_DT_ZCAN_CAN_CANFD_DATA;
    zCANDataObj.data.zcanCANFDData.frame.len = transmitData.size();
    zCANDataObj.data.zcanCANFDData.frame.can_id = ui->sp_ZCAN_TransmitCanid->value();
    memcpy(zCANDataObj.data.zcanCANFDData.frame.data, transmitData.toStdString().data(), transmitData.size());
    zCANDataObj.data.zcanCANFDData.flag.unionVal.txDelay = ui->sp_txDelay->value();
    zCANDataObj.chnl = 0;
    ZCAN_TransmitData(p_handle, &zCANDataObj, 1);
}


void Widget::on_pb_ZCAN_ReceiveData_clicked()
{
    ZCANDataObj zCANDataObj;
    uint result = ZCAN_ReceiveData(p_handle, &zCANDataObj, 1, 0);
    qDebug() << "ZCAN_ReceiveData(p_handle, &zCANDataObj, 1, 1000)" << result;
    for (int i = 0; i < zCANDataObj.data.zcanCANFDData.frame.len; ++i)
    {
        qDebug().noquote() << QString("%1 ").arg(zCANDataObj.data.zcanCANFDData.frame.data[i], 2, 16, QChar('0')).toUpper();
    }
    // 接收不出来数据，不知道什么原因

}

void Widget::on_pb_closeDevice_clicked()
{
    ZCAN_CloseDevice(p_handle);
    p_handle = nullptr;
}

void Widget::on_pb_setValue_clicked()
{
    ZCAN_AUTO_TRANSMIT_OBJ zcanAutoTransmitObj;
    memset(&zcanAutoTransmitObj, 0, sizeof(zcanAutoTransmitObj));
    memcpy(zcanAutoTransmitObj.obj.frame.data, ui->le_value->text().toStdString().data(), ui->le_value->text().size());
    zcanAutoTransmitObj.obj.frame.can_id = 0x11;
    zcanAutoTransmitObj.obj.frame.can_dlc = 8;
    zcanAutoTransmitObj.obj.transmit_type = 0;
    zcanAutoTransmitObj.index = 0;
    zcanAutoTransmitObj.enable = true;
    zcanAutoTransmitObj.interval = 1;
    ZCANFD_AUTO_TRANSMIT_OBJ zcanAutoTransmitObjFd;
    memset(&zcanAutoTransmitObjFd, 0, sizeof(zcanAutoTransmitObjFd));
    memcpy(zcanAutoTransmitObjFd.obj.frame.data, ui->le_value->text().toStdString().data(), ui->le_value->text().size());
    zcanAutoTransmitObjFd.obj.frame.can_id = 0x11;
    zcanAutoTransmitObjFd.obj.frame.len = 64;
    zcanAutoTransmitObjFd.obj.transmit_type = 0;
    zcanAutoTransmitObjFd.index = 0;
    zcanAutoTransmitObjFd.enable = true;
    zcanAutoTransmitObjFd.interval = 100;
    QString combContents;
    convertPathItemToString(ui->comboBox->currentIndex(), combContents);
    QString path = QString("%1/%2").arg(ui->sp_pathIndex->value()).arg(combContents);
    if(ui->comboBox->currentIndex() == 8)
    {
        ZCAN_SetValue(p_handle, path.toStdString().data(), &zcanAutoTransmitObj);
        return;
    }
    if(ui->comboBox->currentIndex() == 9)
    {
        ZCAN_SetValue(p_handle, path.toStdString().data(), &zcanAutoTransmitObjFd);
        return;
    }
    ZCAN_SetValue(p_handle, path.toStdString().data(), ui->le_value->text().toStdString().data());
    // 周期性发送报文没有停止功能，clear时并没有将周期性报文disable掉
    // get_device_available_tx_count尚不支持此功能
    // 延迟发送队列不知道如何进行测试
    // 设置序列号时，序列号没有在BusInsightPro上边生效
    // zlg_port与zlg_ip写的有问题
    // zlg_sendtype还未实现
    // SetBaudRateCustom还未写完
    // tx_timeout暂不支持

}

void Widget::convertPathItemToString(int index, QString &pathStr)
{
    switch (index)
    {
    case 0:
    {
        pathStr = "canfd_abit_baud_rate";
        break;
    }
    case 1:
    {
        pathStr = "canfd_dbit_baud_rate";
        break;
    }
    case 2:
    {
        pathStr = "filter_mode";
        break;
    }
    case 3:
    {
        pathStr = "filter_start";
        break;
    }
    case 4:
    {
        pathStr = "filter_end";
        break;
    }
    case 5:
    {
        pathStr = "filter_ack";
        break;
    }
    case 6:
    {
        pathStr = "filter_clear";
        break;
    }
    case 7:
    {
        pathStr = "initenal_resistance";
        break;
    }
    case 8:
    {
        pathStr = "auto_send";
        break;
    }
    case 9:
    {
        pathStr = "auto_send_canfd";
        break;
    }
    case 10:
    {
        pathStr = "apply_auto_send";
        break;
    }
    case 11:
    {
        pathStr = "clear_auto_send";
        break;
    }
    case 12:
    {
        pathStr = "get_device_available_tx_count";
        break;
    }
    case 13:
    {
        pathStr = "clear_delay_send_queue";
        break;
    }
    case 14:
    {
        pathStr = "baud_rate";
        break;
    }
    case 15:
    {
        pathStr = "set_cn";
        break;
    }
    case 16:
    {
        pathStr = "get_cn";
        break;
    }
    case 17:
    {
        pathStr = "get_bus_usage";
        break;
    }
    case 18:
    {
        pathStr = "work_port";
        break;
    }
    case 19:
    {
        pathStr = "set_device_recv_merge";
        break;
    }
    case 20:
    {
        pathStr = "get_device_recv_merge";
        break;
    }

    case 21:
    {
        pathStr = "get_auto_send_can_count";
        break;
    }
    case 22:
    {
        pathStr = "get_auto_send_can_data";
        break;
    }
    case 23:
    {
        pathStr = "get_auto_send_canfd_count";
        break;
    }
    case 24:
    {
        pathStr = "get_auto_send_canfd_data";
        break;
    }
    case 25:
    {
        pathStr = "send_type";
        break;
    }
    case 26:
    {
        pathStr = "baud_rate_custom";
        break;
    }
    case 27:
    {
        pathStr = "canfd_standard";
        break;
    }
    case 28:
    {
        pathStr = "tx_timeout";
        break;
    }
    case 29:
    {
        pathStr = "ip";
        break;
    }
    }
}

void Widget::on_pb_getDeviceInfo_clicked()
{
    ZCAN_DEVICE_INFO deviceInfo;
    uint result = ZCAN_GetDeviceInf(p_handle, &deviceInfo);
    qDebug() << "ZCAN_GetDeviceInf(p_handle, &deviceInfo)" << result;

}

void Widget::on_pb_readChannelError_clicked()
{
    ZCAN_CHANNEL_ERR_INFO errInfo;
    uint result = ZCAN_ReadChannelErrInfo(p_channelHandle, &errInfo);
    qDebug() << "ZCAN_ReadChannelErrInfo(p_channelHandle, &errInfo)" << result;
}

void Widget::on_pb_readChannelStatus_clicked()
{
    ZCAN_CHANNEL_STATUS status;
    uint result = ZCAN_ReadChannelStatus(p_channelHandle, &status);
    qDebug() << "ZCAN_ReadChannelStatus(p_channelHandle, &status)" << result;
    qDebug() << "status.regMode" << status.regEWLimit;
    // 应该返回189，结果返回的是96
}

void Widget::on_pb_ZCAN_GetReceiveNum_clicked()
{
    unsigned char num = 0;
    uint result = ZCAN_GetReceiveNum(p_channelHandle, num);
    qDebug() << "ZCAN_GetReceiveNum(p_channelHandle, num)" << result;
    // 没有问题
}

void Widget::on_pb_ZCAN_GetValue_clicked()
{
    QString combContents;
    convertPathItemToString(ui->comboBox->currentIndex(), combContents);
    QString path = QString("%1/%2").arg(ui->sp_pathIndex->value()).arg(combContents);
    const void * handle = ZCAN_GetValue(p_handle, path.toStdString().data());
    if(ui->comboBox->currentIndex() == 16)
    {
        qDebug() << QString(reinterpret_cast<const char*>(handle));
    }
    if(ui->comboBox->currentIndex() == 12)
    {
        qDebug() << *reinterpret_cast<const int*>(handle);
    }
    if(ui->comboBox->currentIndex() == 21 || ui->comboBox->currentIndex() == 23)
    {
        qDebug() << *reinterpret_cast<const int*>(handle);
    }
    if(ui->comboBox->currentIndex() == 24)
    {
        ZCANFD_AUTO_TRANSMIT_OBJ *zcanfdAutoTransmitObj = (ZCANFD_AUTO_TRANSMIT_OBJ*)(handle);
        for(int i = 0; i < zcanfdAutoTransmitObj->obj.frame.len; i++)
        {
            qDebug() << zcanfdAutoTransmitObj->obj.frame.data[i];
        }
    }
    if(ui->comboBox->currentIndex() == 17)
    {
        BusUsage *usage = (BusUsage*)(handle);
        qDebug() << usage->nBusUsage;
    }
    if(ui->comboBox->currentIndex() == 20)
    {
        qDebug() << *reinterpret_cast<const int*>(handle);
    }
    if(ui->comboBox->currentIndex() == 22)
    {
        ZCAN_AUTO_TRANSMIT_OBJ *canAutoTransmitObj = (ZCAN_AUTO_TRANSMIT_OBJ*)(handle);
        qDebug() << "canAutoTransmitObj->obj.frame.can_dlc" << canAutoTransmitObj->obj.frame.can_dlc;
        for(int i = 0; i < canAutoTransmitObj->obj.frame.can_dlc; i++)
        {
            qDebug() << canAutoTransmitObj->obj.frame.data[i];
        }
    }
    // BusLoad负载一直是0


}

void Widget::on_pb_setValue_2_clicked()
{
    IProperty* property_ = GetIProperty(p_handle);
    ZCAN_AUTO_TRANSMIT_OBJ zcanAutoTransmitObj;
    memset(&zcanAutoTransmitObj, 0, sizeof(zcanAutoTransmitObj));
    memcpy(zcanAutoTransmitObj.obj.frame.data, ui->le_value->text().toStdString().data(), ui->le_value->text().size());
    zcanAutoTransmitObj.obj.frame.can_id = 0x11;
    zcanAutoTransmitObj.obj.frame.can_dlc = 8;
    zcanAutoTransmitObj.obj.transmit_type = 0;
    zcanAutoTransmitObj.index = 0;
    zcanAutoTransmitObj.enable = true;
    zcanAutoTransmitObj.interval = 1;
    ZCANFD_AUTO_TRANSMIT_OBJ zcanAutoTransmitObjFd;
    memset(&zcanAutoTransmitObjFd, 0, sizeof(zcanAutoTransmitObjFd));
    memcpy(zcanAutoTransmitObjFd.obj.frame.data, ui->le_value->text().toStdString().data(), ui->le_value->text().size());
    zcanAutoTransmitObjFd.obj.frame.can_id = 0x11;
    zcanAutoTransmitObjFd.obj.frame.len = 64;
    zcanAutoTransmitObjFd.obj.transmit_type = 0;
    zcanAutoTransmitObjFd.index = 0;
    zcanAutoTransmitObjFd.enable = true;
    zcanAutoTransmitObjFd.interval = 100;
    QString combContents;
    convertPathItemToString(ui->comboBox->currentIndex(), combContents);
    QString path = QString("%1/%2").arg(ui->sp_pathIndex->value()).arg(combContents);
    if(ui->comboBox->currentIndex() == 8)
    {
        ZCAN_SetValue(p_handle, path.toStdString().data(), &zcanAutoTransmitObj);
        return;
    }
    if(ui->comboBox->currentIndex() == 9)
    {
        ZCAN_SetValue(p_handle, path.toStdString().data(), &zcanAutoTransmitObjFd);
        return;
    }
    property_->SetValue(path.toStdString().data(), ui->le_value->text().toStdString().data());
}

void Widget::on_pb_ZCAN_GetValue_2_clicked()
{
    IProperty* property_ = GetIProperty(p_handle);
    QString combContents;
    convertPathItemToString(ui->comboBox->currentIndex(), combContents);
    QString path = QString("%1/%2").arg(ui->sp_pathIndex->value()).arg(combContents);
    const void * handle = property_->GetValue(path.toStdString().data());
    if(ui->comboBox->currentIndex() == 16)
    {
        qDebug() << QString(reinterpret_cast<const char*>(handle));
    }
    if(ui->comboBox->currentIndex() == 12)
    {
        qDebug() << *reinterpret_cast<const int*>(handle);
    }
    if(ui->comboBox->currentIndex() == 21 || ui->comboBox->currentIndex() == 23)
    {
        qDebug() << *reinterpret_cast<const int*>(handle);
    }
    if(ui->comboBox->currentIndex() == 24)
    {
        ZCANFD_AUTO_TRANSMIT_OBJ *zcanfdAutoTransmitObj = (ZCANFD_AUTO_TRANSMIT_OBJ*)(handle);
        for(int i = 0; i < zcanfdAutoTransmitObj->obj.frame.len; i++)
        {
            qDebug() << zcanfdAutoTransmitObj->obj.frame.data[i];
        }
    }
    if(ui->comboBox->currentIndex() == 17)
    {
        BusUsage *usage = (BusUsage*)(handle);
        qDebug() << usage->nBusUsage;
    }
    if(ui->comboBox->currentIndex() == 20)
    {
        qDebug() << *reinterpret_cast<const int*>(handle);
    }
    if(ui->comboBox->currentIndex() == 22)
    {
        ZCAN_AUTO_TRANSMIT_OBJ *canAutoTransmitObj = (ZCAN_AUTO_TRANSMIT_OBJ*)(handle);
        qDebug() << "canAutoTransmitObj->obj.frame.can_dlc" << canAutoTransmitObj->obj.frame.can_dlc;
        for(int i = 0; i < canAutoTransmitObj->obj.frame.can_dlc; i++)
        {
            qDebug() << canAutoTransmitObj->obj.frame.data[i];
        }
    }
}

void Widget::on_pb_initChannelLIN_clicked()
{
    ZCAN_LIN_INIT_CONFIG zcanLinInitConfig;
    memset(&zcanLinInitConfig, 0, sizeof (zcanLinInitConfig));
    zcanLinInitConfig.linBaud = ui->sp_LinBaudRate->value();
    zcanLinInitConfig.linMode = ui->cb_LinWorkMode->currentIndex();
    zcanLinInitConfig.chkSumMode = ui->cb_CheckMode->currentIndex();
    uint linIndex = ui->sp_LinIndex->value();
    p_channelHandle = ZCAN_InitLIN(p_handle, linIndex, &zcanLinInitConfig);
    if(p_channelHandle == INVALID_CHANNEL_HANDLE)
    {
        qDebug() << "Init Channel Lin Error";
    }
}

void Widget::on_pb_startLin_clicked()
{
    uint result = ZCAN_StartLIN(p_channelHandle);
    qDebug() << "ZCAN_StartLIN(p_channelHandle)" << result;
}

void Widget::on_pb_resetLin_clicked()
{
    uint result = ZCAN_ResetLIN(p_channelHandle);
    qDebug() << "ZCAN_ResetLIN(p_channelHandle)" << result;
}

void Widget::on_pb_ZCAN_TransmitLIN_clicked()
{
    ZCAN_LIN_MSG linMsg;
    linMsg.chnl = 0;
    linMsg.data.zcanLINData.PID.unionVal.ID = 0x12;
    linMsg.data.zcanLINData.RxData.dir = 1;
    linMsg.data.zcanLINData.RxData.dataLen = 8;
    QString txMessage = "1234567";
    memcpy(linMsg.data.zcanLINData.RxData.data, txMessage.toStdString().data(), txMessage.size());
    uint result = ZCAN_TransmitLIN(p_channelHandle, &linMsg, 1);
    qDebug() << "ZCAN_TransmitLIN(p_channelHandle, &linMsg, 1)" << result;
}

void Widget::on_pb_ZCAN_GetLINReceiveNum_clicked()
{
    uint linMessageNum = ZCAN_GetLINReceiveNum(p_channelHandle);
    qDebug() << "ZCAN_GetLINReceiveNum(p_channelHandle)" << linMessageNum;
}

void Widget::on_pb_ZCAN_ReceiveLIN_clicked()
{
    ZCAN_LIN_MSG linMsg;
    uint result = ZCAN_ReceiveLIN(p_channelHandle, &linMsg, 1, 1000);
    qDebug() << "ZCAN_ReceiveLIN(p_channelHandle, &linMsg, 1, 1000)" << result;
    for(int i = 0; i < linMsg.data.zcanLINData.RxData.dataLen; i++)
    {
        qDebug() << linMsg.data.zcanLINData.RxData.data[i];
    }
}

void Widget::on_pb_ZCAN_SetLINSlaveMsg_clicked()
{
    ZCAN_LIN_MSG linMsg;
    linMsg.chnl = 0;
    linMsg.data.zcanLINData.PID.unionVal.ID = 0x12;
    linMsg.data.zcanLINData.RxData.dir = 1;
    linMsg.data.zcanLINData.RxData.dataLen = 8;
    QString txMessage = "1234567";
    memcpy(linMsg.data.zcanLINData.RxData.data, txMessage.toStdString().data(), txMessage.size());
    uint result = ZCAN_SetLINSlaveMsg(p_channelHandle, &linMsg, 1);
    qDebug() << "ZCAN_SetLINSlaveMsg(p_channelHandle, &linMsg, 1)" << result;
}

void Widget::on_pushButton_2_clicked()
{
    BYTE id = 0x12;
    uint result = ZCAN_ClearLINSlaveMsg(p_channelHandle, &id, 1);
    qDebug() << "ZCAN_ClearLINSlaveMsg(p_channelHandle, &id, 1)" << result;
}
