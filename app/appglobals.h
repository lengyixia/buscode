#ifndef APPGLOBALS_H
#define APPGLOBALS_H

#include <QObject>
#include "appsingleton.h"
#include <QSet>
/// @date: 2023.08.30 change by name
/// @brief:
//class AppGlobals : public AppSingleton<AppGlobals>
//{
//public:
//    // higher half means device type, lower half means device version
//    enum DeviceType {
//        eDeviceNone         = 0x00,
//        eDeviceTypeStart    = eDeviceNone,
//        eDeviceSaintStart   = 0x10,
//        eDeviceSaint_1      = eDeviceSaintStart,
//        eDeviceSaintEnd,
//        eDeviceIcitsStart   = 0x20,
//        eDeviceIcits_1      = eDeviceIcitsStart,
//        eDeviceIcitsEnd,
//        eDeviceWizbusStart  = 0x30,
//        eDeviceWizbus_1     = eDeviceWizbusStart,
//        eDeviceWizbus_2,
//        eDeviceWizbusEnd,
//        eDeviceTypeEnd
//    };

//    void setDeviceType(quint8 deviceType);
//    quint8 deviceType() const;
//    bool isDeviceType(DeviceType type);
//    void setFDSupport(bool isSupport);
//    bool isFDSupport() const;
//    void setBTCmdSupport(bool isSupport);
//    bool isBTCmdSupport() const;
//    bool isSapaDevice() const;
//    bool isInfineonDevice() const;
//    void setEthernetCmdSupport(bool isSupport);
//    bool isEthernetCmdSupport() const;
//    QString deviceName() const;

//    static quint8 parseDeviceInfoString(const QString &devInfo, QString &devName, QString &version);

//    QSet<quint8> ssBusProtocol() const;
//    void setSSBusProtocol(const QByteArray &ssBusProtocol);

//private:
//    quint8 m_deviceType     = eDeviceNone;
//    quint8 m_deviceVersion  = 0;
//    quint8 m_isFDSupport    = false;
//    quint8 m_isBitTimimgCmdSupport = false;
//    quint8 m_isEthernetCmdSupport = false;
//    QSet<quint8> m_ssBusProtocol;
//};

#endif // APPGLOBALS_H
