#include "Ecu.h"
#include "lasaLog.h"
#include <QHostAddress>

Ecu::Ecu(QObject *parent) :
    QObject(parent)
{

}

EcuError Ecu::setEcuIpAndPort(const QString &ip, const quint16 &port)
{
    if(ip.isEmpty())
    {
        sawarn<<"ip:"<<ip;
        return EcuError::ECU_INVALID_ARGUMENT;
    }
    QHostAddress addr{ip};
    m_tcpSocket->bind(addr,port);
    return EcuError::ECU_SUCCECUS;
}

EcuError Ecu::connectToHost(const QString &ip, const quint16 &port)
{
    if(ip.isEmpty())
    {
        sawarn<<"ip:"<<ip;
        return EcuError::ECU_INVALID_ARGUMENT;
    }
    QHostAddress addr{ip};
    m_tcpSocket->connectToHost(addr,port);
    return EcuError::ECU_SUCCECUS;
}

EcuError Ecu::setLogicSourceAddress(const quint16 &sa)
{
    m_logicSourceAddress=sa;
    return EcuError::ECU_SUCCECUS;
}

quint16 Ecu::logicSourceAddress()
{
    return m_logicSourceAddress;
}

EcuError Ecu::setLogicTargetAddress(const quint16 &ta)
{
    m_logicTargetAddress=ta;
    return EcuError::ECU_SUCCECUS;
}

quint16 Ecu::logicTargetAddress()
{
    return m_logicTargetAddress;
}

EcuError Ecu::setFurtherAction(const quint8 &fa)
{
    m_furtherAction=fa;
    return EcuError::ECU_SUCCECUS;
}

quint8 Ecu::furtherAction()
{
    return m_furtherAction;
}

EcuError Ecu::setEid(const QString &eid)
{
    m_eid=eid;
    return EcuError::ECU_SUCCECUS;
}

QString Ecu::eid()
{
    return m_eid;
}

EcuError Ecu::setGid(const QString &gid)
{
    m_gid=gid;
    return EcuError::ECU_SUCCECUS;
}

QString Ecu::gid()
{
    return m_gid;
}

EcuError Ecu::setVin(const QString &vin)
{
    m_vin=vin;
    return EcuError::ECU_SUCCECUS;
}

QString Ecu::vin()
{
    return m_vin;
}
