#ifndef PROT_ISO13400_H
#define PROT_ISO13400_H
/// @date: 2023.08.30 change by name
/// @brief:
#include <prot_tplayer.h>
#include <QHostAddress>
#include "udsclient.h"
#include <qtimer.h>

class QTcpSocket;
class QUdpSocket;

#define GIDIndex 25
#define GIDLength 6
#define EIDIndex 19
#define EIDLength 6

#define VINIndex 0
#define VINLength 17

#define LOGICAddressIndex 17
#define LOGICAddressLength 2
#define FutureActionIndex 31
#define FutureActionLength 1


class DoIPClient : public UDSTPLayerBase
{
    Q_OBJECT
public:
    explicit DoIPClient(IProject *p, int bus, QObject *parent = nullptr);
    ~DoIPClient();
    void setSourceAddress(uint16_t sa);
    quint16 gotTargetAddress();
    void setInterfaceIndex(int index);
    void scanNetWorkInterfaces();

    void send(quint32 id, const QByteArray &data);

    bool isDeviceActived() const;
    QByteArray getVIN() const;
    QByteArray getLogicAddress() const;
    QByteArray getEID() const;
    QByteArray getGID() const;
    QList<QHostAddress> getAllIPv4Addresses() const;
    int getInterfaceIndex() const;
    quint16 getSourceAddress() const;
    void setTargetAddress(const quint16 &targetAddress);
    quint16 getTargetAddress() const;

    void startBroadCastRequestVehicleId();
    void closeConnection();

    void setUseManuset(bool toValue){m_UseManuset=toValue;}
    void setRemoteIp(const QString& ip){m_remoteIp=ip;}
    void setRemotePort(quint16 port){m_remotePort=port;}
    void tcpParseData();
    void passdata(m_reqandresID &mreqres);
    bool multcastsig;

signals:
    void sigGotUdpAnnounceMents();
    void sigEntityIsReady(bool);
    void sigDeviceIsReady();

public slots:
    void sendRawData(const QByteArray &ba);
    void sendRoutingActivationRequest();
    void sendVehicleIdentificationRequest();

private slots:
    void tcpConnected();
    void tcpDisConnected();
    void readPendingUDPDatagrams();
    void readPendingTCPDatagrams();

private:
    void destructUDPSocket();
    void destructTCPSocket();
    void constructUDPSocket();
    void constructTCPSocket();

    void checkConnection();
    bool connectTcp();
    void bindTCPSocket();
    void bindUDPSocket();
    void buildRoutingActivationRequest(QByteArray &data);
    void buildDoipAliveCheck(QByteArray &data);
    QByteArray buildDoIPHeader(quint8 version, quint8 inverseVersion, quint16 msgType, quint32 payLoadLen);
    void parseReceivedData(const QByteArray &data);

    void startTcpConnection();

    QTcpSocket *m_tcpSocket = nullptr;
    QUdpSocket *m_udpSocket = nullptr;

    bool m_isDeviceActived = false;
    bool m_isTcpConnected = false;
    bool m_isAnnounceMentAlready = false;
    int m_interfaceIndex = -1;

    QList<QHostAddress> m_allIPv4Addresses;

    QHostAddress m_bindAddress;
    quint16 m_sourceAddress = 0x0e80;
    quint16 m_targetAddress = 0;
    quint16 m_payLoadType = 0;
    quint32 m_payLoadLen = 0;
    QHostAddress m_entityAddress = QHostAddress();
    bool m_rebuilConnection = true;

    QByteArray m_VIN;
    QByteArray m_logicAddress;
    QByteArray m_EID;
    QByteArray m_GID;

    QTimer m_loopTimer;

    int m_internals = 1000;
    bool m_entityIsAlive = false;

    /// @date: 2022.11.30 change by mahg
    /// @brief:add manuset Remote Ip addr
    bool m_UseManuset;
    QString m_remoteIp;
    quint16 m_remotePort;


};

#endif // PROT_ISO13400_H
