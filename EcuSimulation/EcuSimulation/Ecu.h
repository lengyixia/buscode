#pragma once
#include "ReturnDefine.h"
#include "EcuSimulation.h"
#include "TcpClient.h"
#include <QObject>
#include <QTcpSocket>
#include <QUdpSocket>
#include <QSharedPointer>

class Ecu
{

public:
    explicit Ecu();
    ~Ecu();
    EcuError setEcuIpAndPort(const QString &ip,const quint16 &port);
    EcuError connectToHost(const std::string &ip,const quint16 &port);
    EcuError disconnectFromHost();
    EcuError setLogicSourceAddress(const quint16 &sa);
    quint16 logicSourceAddress();
    EcuError setLogicTargetAddress(const quint16 &ta);
    quint16 logicTargetAddress();
    EcuError setFurtherAction(const quint8 &fa);
    quint8 furtherAction();
    EcuError setEid(const QString &eid);
    QString eid();
    EcuError setGid(const QString &gid);
    QString gid();
    EcuError setVin(const QString &vin);
    QString vin();
    EcuError setRequestCallback(doipRequestCallBack requestCallBack);
    EcuError sendResponse(const char* responseData,const int64_t dataLen);
    EcuError sendVehicleAnnounce(const QString &ip,const quint16 &port);
    void processEvent();

private:
    std::shared_ptr<TcpClient> m_tcpSocket{new TcpClient};
    //QSharedPointer<QUdpSocket> m_udpSocket{new QUdpSocket{this}};
    std::string m_hostAddress;
    quint16 m_port{13400};
    quint16 m_logicSourceAddress{0x1301};
    quint16 m_logicTargetAddress{0x0e80};
    quint8 m_furtherAction{0x00};
    QString m_eid{"DDDDDDDDDDDD"};
    QString m_gid{"CCCCCCCCCCCC"};
    QString m_vin{"11112222333344445"};
    doipRequestCallBack m_requestCallBack{nullptr};



private slots:
    //void onTcpReadyRead();
    //void onTcpSocketStatusChanged(QAbstractSocket::SocketState socketState);

signals:

};

