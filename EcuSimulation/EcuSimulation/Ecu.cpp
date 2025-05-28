#include "Ecu.h"
#include "lasaLog.h"
#include <QHostAddress>
#include <QObject>
#include <QCoreApplication>
#include <iostream>

using namespace  std;
Ecu::Ecu()
{
}

Ecu::~Ecu()
{
    sabug<<"~Ecu()";
}

EcuError Ecu::setEcuIpAndPort(const QString &ip, const quint16 &port)
{
    sabug<<"ip:"<<ip;
    sabug<<"port:"<<port;
    if(ip.isEmpty())
    {
        sawarn<<"ip:"<<ip;
        return EcuError::ECU_INVALID_ARGUMENT;
    }
    m_tcpSocket->bindToLocal(ip.toStdString(),port);
    return EcuError::ECU_SUCCECUS;
}

EcuError Ecu::connectToHost(const string &ip, const quint16 &port)
{
    if(ip.empty())
    {
        cout<<"ip:"<<ip;
        return EcuError::ECU_INVALID_ARGUMENT;
    }
    m_hostAddress=ip;
    m_port=port;
    auto ret{m_tcpSocket->connectToServer(ip,port)};
    sabug<<"connect to server:"<<ret;
    ret=m_tcpSocket->sendData("Hello, Server555555555555!");
    sabug<<"send data:"<<ret;
    return EcuError::ECU_SUCCECUS;
}

EcuError Ecu::disconnectFromHost()
{
    m_tcpSocket->disconnect();
    return EcuError::ECU_SUCCECUS;
}

EcuError Ecu::setLogicSourceAddress(const quint16 &sa)
{
    sabug<<"sa:"<<sa;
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

EcuError Ecu::setRequestCallback(doipRequestCallBack requestCallBack)
{
    m_requestCallBack=requestCallBack;
    //    m_tcpSocket->setOnDataReceivedCallback([=](const std::string& data)
    //    {
    //        sabug<<"data:"<<QString{data.c_str()};
    //        if(nullptr!=m_requestCallBack)
    //        {
    //            m_requestCallBack(data.c_str(),data.length());
    //        }
    //    });
    m_tcpSocket->setOnDataReceivedCallback([](const std::string& data)
    {
        sabug << "Received: " << QString{data.c_str()};
    });
    return EcuError::ECU_SUCCECUS;
}

EcuError Ecu::sendResponse(const char *responseData, const int64_t dataLen)
{
    std::string data{responseData};
    auto writeBytes{m_tcpSocket->sendData(data)};

    if(writeBytes)
    {
        return EcuError::ECU_SUCCECUS;
    }
    else
    {
        sawarn<<"Write response failed";
        return EcuError::ECU_FAILED;
    }
}

EcuError Ecu::sendVehicleAnnounce(const QString &ip,const quint16 &port)
{
    sabug<<"ip:"<<ip;
    sabug<<"port:"<<port;

    auto response{QByteArray::fromHex("02fd000400000020")};
    response.append(QByteArray::fromHex(m_vin.toUtf8()));
    response.append(m_logicSourceAddress);
    response.append(QByteArray::fromHex(m_eid.toUtf8()));
    response.append(QByteArray::fromHex(m_gid.toUtf8()));
    response.append(m_furtherAction);

//    auto bytesWrite{m_udpSocket->writeDatagram(response,QHostAddress{ip},port)};
//    if(bytesWrite<1)
//    {
//        return EcuError::ECU_SUCCECUS;
//    }
//    else
//    {
//        sawarn<<"Write announce failed:"<<m_udpSocket->errorString();
//        return EcuError::ECU_FAILED;
//    }
}

void Ecu::processEvent()
{
    QCoreApplication::processEvents();
    sabug;
}

//void Ecu::onTcpReadyRead()
//{
//    auto data{m_tcpSocket->readAll()};
//    sabug<<"data:"<<data;
//    if(data.length()<1)
//    {
//        sawarn<<"Empty Tcp data.";
//        return;
//    }
//    m_requestCallBack(data.data(),data.length());
//}

//void Ecu::onTcpSocketStatusChanged(QAbstractSocket::SocketState socketState)
//{
//    sainfo<<"Tcp Socket State:"<<socketState;
//}
