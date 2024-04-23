
#ifndef XILINXUSBBACKEND_H
#define XILINXUSBBACKEND_H

#include "canconnection.h"
#include "libusb.h"

#include <QObject>
#include <QTimer>
#include <thread>

class XilinxUsbBackend : public CANConnection
{
    Q_OBJECT
public:
    XilinxUsbBackend(QString name,libusb_device*,QObject* parent);
    ~XilinxUsbBackend();
    void setEnable(bool b) override;

public slots:
    int open()override;
    int close()override;
    int write(const QByteArray& arr)override;
    //返回值大于=0表示读取的字节数，小于0代表错误码
    int readAll(QByteArray&)override;
    void requestDeviceInfo()override;

    /// @date: 2024.04.10 change by mahg
    /// @brief:设定设备时间所有设备通用，不再为虚函数
    // void setDeviceTime()override;
signals:
    void newDataCome();
private slots:
    void PackDataAndSendToDev();
    void startAutoRead();
    void stopAutoRead();

private:
    libusb_device* const deviceptr;
    libusb_device_handle* handle=nullptr;
    int m_bus;
    uchar endpoint_in=0;
    uchar endpoint_out=0;

    std::atomic_int8_t commEnable;
    void runRecv();
    void recvAndDealData();
    libusb_device_descriptor usbdiscriptor;
    std::thread recthread;
    QTimer* requestDevInfoTime=nullptr; //获取设备端口列表和版本信息，获取到就停止
    QTimer* requestDevNameTime=nullptr; //获取设备名称，一直获取
    const QByteArray rxBufferArray;
    QByteArray lastLeft;

    bool  detectRxError();//用于当disable时检测下位机是否被扒出

#ifdef TEST_USB_PERFERMENCE
    int allSize=0;
#endif

};

#endif // XILINXUSBBACKEND_H
