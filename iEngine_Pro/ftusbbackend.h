#ifndef FTUSBBACKEND_H
#define FTUSBBACKEND_H

#include "canconnection.h"
#include "ftd2xx.h"

#include <QObject>
#include <QTimer>

#define ICITS_VENDOR_ID         0x0630UL
#define SAINT_VENDOR_ID         0x0E46UL
#define ICITS_PRODUCT_ID        0x8003UL

#define WIZBUS4_XILINX_ZYNQ_USB_VID         0x0D7DUL
#define WIZBUS4_XILINX_ZYNQ_USB_PID         0x1234UL
#define g_isVendorSupport(v)    (((v) == ICITS_VENDOR_ID) || ((v) == SAINT_VENDOR_ID))
#define g_isWizbus4_Usb(v,p) ((v)==WIZBUS4_XILINX_ZYNQ_USB_VID&&(p)==WIZBUS4_XILINX_ZYNQ_USB_PID)
#define g_isWizbus4_ftdi_Usb(v,p) ((v)==ICITS_VENDOR_ID&&(p)==ICITS_PRODUCT_ID)



class FTUSBBackendPrivate;

class FTUSBBackend : public CANConnection
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(FTUSBBackend)
public:
    explicit FTUSBBackend(const ConnectKey& key,QObject* parent);
    virtual ~FTUSBBackend();
    FT_HANDLE getFtHandle() const;
    static QStringList getDeviceList(bool isNumberPrepend = false);
signals:

public slots:
    int open()override;
    int close()override;
    int write(const QByteArray& arr)override;
    int readAll(QByteArray&)override;
    void startAutoRead();
    void stopAutoRead();
    void setDeviceTime()override;
    virtual void requestDeviceInfo()override;

    virtual void requestDeviceName()override; //请求下位机名字
    virtual void requestPowerList()override; //请求下位机能力列表
    virtual void requestDeviceFirmWare()override; //请求下位机软件版本

private:
    void procRXChar(const QByteArray& data, size_t start, size_t dtleng, QByteArray& left)override;
    FTUSBBackendPrivate * const d_ptr;
    void rmFFinByteArr(QByteArray& buffer);
    QTimer* requestDevInfoTime=nullptr;
    void sendUsersDataToDev();

private slots:
    void PackDataAndSendToDev();

};

#endif // FTUSBBACKEND_H
