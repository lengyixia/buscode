#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QStringListModel>

#include "zlgcan.h"
#include "wizbus_message.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void on_pb_getalldevice_clicked();
    void on_pb_openDevice_clicked();
    void on_pb_arbBaudRate_clicked();
    void on_pushButton_clicked();
    void on_pb_startCanDevice_clicked();
    void on_pb_resetCAN_clicked();
    void on_pb_clearCanBuffer_clicked();
    void on_pb_canTransmit_clicked();
    void on_pb_initChannelCan_clicked();
    void on_pb_GetReceiveNum_clicked();
    void on_pb_zcanReceive_clicked();
    void on_pb_zcanTransmitFd_clicked();
    void on_pb_ZCAN_ReceiveFD_clicked();
    void on_pb_ZCAN_TransmitData_clicked();
    void on_pb_ZCAN_ReceiveData_clicked();
    void on_pb_closeDevice_clicked();
    void on_pb_setValue_clicked();
    void convertPathItemToString(int index, QString &pathStr);

    void on_pb_getDeviceInfo_clicked();

    void on_pb_readChannelError_clicked();

    void on_pb_readChannelStatus_clicked();

    void on_pb_ZCAN_GetReceiveNum_clicked();

    void on_pb_ZCAN_GetValue_clicked();

    void on_pb_setValue_2_clicked();

    void on_pb_ZCAN_GetValue_2_clicked();

    void on_pb_initChannelLIN_clicked();

    void on_pb_startLin_clicked();

    void on_pb_resetLin_clicked();

    void on_pb_ZCAN_TransmitLIN_clicked();

    void on_pb_ZCAN_GetLINReceiveNum_clicked();

    void on_pb_ZCAN_ReceiveLIN_clicked();

    void on_pb_ZCAN_SetLINSlaveMsg_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::Widget *ui;
    QStringListModel *p_devNamesModel = nullptr;
    DEVICE_HANDLE p_handle = nullptr;
    CHANNEL_HANDLE p_channelHandle = nullptr;


    void cb_deviceNamesContentChanged(const QStringList &devList);
    CanBaudrate convertUintToEnumType(uint baudRate);
};
#endif // WIDGET_H
