#pragma once
#include "ReturnDefine.h"
#include <QObject>
#include <QTcpSocket>
#include <QSharedPointer>

class Ecu : public QObject
{
    Q_OBJECT
public:
    explicit Ecu(QObject *parent = nullptr);
    EcuError setEcuIpAndPort(const QString &ip,const quint16 &port);
    EcuError connectToHost(const QString &ip,const quint16 &port);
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

private:
    QSharedPointer<QTcpSocket> m_tcpSocket{new QTcpSocket{this}};
    quint16 m_logicSourceAddress{0x1301};
    quint16 m_logicTargetAddress{0x0e80};
    quint8 m_furtherAction{0x00};
    QString m_eid{"DDDDDDDDDDDD"};
    QString m_gid{"CCCCCCCCCCCC"};
    QString m_vin{"11112222333344445"};

signals:

};

