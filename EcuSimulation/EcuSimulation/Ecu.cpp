#include "Ecu.h"
#include <iostream>
#include <vector>
#include <cctype>
using namespace  std;
Ecu::Ecu()
{
    cout<<"-----------------------0"<<endl;
}

Ecu::~Ecu()
{
    cout<<"-----------------------1"<<endl;
}

EcuReturn Ecu::setTcpBind(const string &ip, const uint16_t &port)
{
    cout<<"-----------------------2"<<endl;
    if(ip.empty())
    {
        cerr<<"empty ip"<<endl;
        return EcuReturn::ECU_INVALID_ARGUMENT;
    }
    m_tcpSocket->bindToLocal(ip,port);
    return EcuReturn::ECU_SUCCECUS;
}

EcuReturn Ecu::setUdpBind(const string &ip, const uint16_t &port)
{
    cout<<"-----------------------3"<<endl;
    if(ip.empty())
    {
        cerr<<"empty ip"<<endl;
        return EcuReturn::ECU_INVALID_ARGUMENT;
    }
    m_udpSocket->bind(ip,port);
    return EcuReturn::ECU_SUCCECUS;
}

EcuReturn Ecu::connectToHost(const string &ip, const uint16_t &port)
{
    cout<<"-----------------------4"<<endl;
    if(ip.empty())
    {
        cout<<"empty ip"<<endl;
        return EcuReturn::ECU_INVALID_ARGUMENT;
    }
    m_hostAddress=ip;
    m_port=port;
    auto ret{m_tcpSocket->connectToServer(ip,port)};
    cout<<"connect to server:"<<ret<<endl;
    string data{"Hello, Server555555555555!"};
    ret=m_tcpSocket->sendData(data.c_str(),data.length());
    cout<<"send data:"<<ret<<endl;
    return EcuReturn::ECU_SUCCECUS;
}

EcuReturn Ecu::setUdpHost(const string &ip, const uint16_t &port)
{
    cout<<"-----------------------5"<<endl;
    auto ret{m_udpSocket->setHost(ip,port)};
    if(ret)
    {
        return EcuReturn::ECU_SUCCECUS;
    }
    else
    {
        return EcuReturn::ECU_FAILED;
    }
}

EcuReturn Ecu::disconnectFromHost()
{
    cout<<"-----------------------6"<<endl;
    m_tcpSocket->disconnect();
    return EcuReturn::ECU_SUCCECUS;
}

EcuReturn Ecu::setLogicSourceAddress(const uint16_t &sa)
{
    cout<<"-----------------------7"<<endl;
    m_logicSourceAddress=sa;
    return EcuReturn::ECU_SUCCECUS;
}

uint16_t Ecu::logicSourceAddress()
{
    cout<<"-----------------------8"<<endl;
    return m_logicSourceAddress;
}

EcuReturn Ecu::setLogicTargetAddress(const uint16_t &ta)
{
    cout<<"-----------------------9"<<endl;
    m_logicTargetAddress=ta;
    return EcuReturn::ECU_SUCCECUS;
}

uint16_t Ecu::logicTargetAddress()
{
    cout<<"-----------------------10"<<endl;
    return m_logicTargetAddress;
}

EcuReturn Ecu::setFurtherAction(const uint8_t &fa)
{
    cout<<"-----------------------11"<<endl;
    m_furtherAction=fa;
    return EcuReturn::ECU_SUCCECUS;
}

uint8_t Ecu::furtherAction()
{
    cout<<"-----------------------12"<<endl;
    return m_furtherAction;
}

EcuReturn Ecu::setEid(const std::string &eid)
{
    cout<<"-----------------------13"<<endl;
    m_eid=eid;
    return EcuReturn::ECU_SUCCECUS;
}

std::string Ecu::eid()
{
    cout<<"-----------------------14"<<endl;
    return m_eid;
}

EcuReturn Ecu::setGid(const std::string &gid)
{
    cout<<"-----------------------15"<<endl;
    m_gid=gid;
    return EcuReturn::ECU_SUCCECUS;
}

std::string Ecu::gid()
{
    cout<<"-----------------------16"<<endl;
    return m_gid;
}

EcuReturn Ecu::setVin(const std::string &vin)
{
    cout<<"-----------------------17"<<endl;
    m_vin=vin;
    return EcuReturn::ECU_SUCCECUS;
}

std::string Ecu::vin()
{
    cout<<"-----------------------18"<<endl;
    return m_vin;
}

EcuReturn Ecu::setTcpRequestCallback(doipRequestCallBack requestCallBack)
{
    cout<<"-----------------------19"<<endl;
    m_tcpSocket->setOnDataReceivedCallback(requestCallBack);
    return EcuReturn::ECU_SUCCECUS;
}

EcuReturn Ecu::setUdpRequestCallback(udpRequestCallBack requestCallBack)
{
    cout<<"-----------------------20"<<endl;
    m_udpSocket->setDataReceivedCallback(requestCallBack);
    return EcuReturn::ECU_SUCCECUS;
}

EcuReturn Ecu::sendUdpRawData(const char *responseData, const int32_t dataLen)
{
    cout<<"-----------------------21"<<endl;
    auto writeBytes{m_tcpSocket->sendData(responseData,dataLen)};
    if(writeBytes)
    {
        return EcuReturn::ECU_SUCCECUS;
    }
    else
    {
        cerr<<"Write tcp data failed"<<endl;
        return EcuReturn::ECU_FAILED;
    }
}

std::vector<uint8_t> Ecu::fromHex(const std::string &hexStr)
{
    std::vector<uint8_t> result;

    for (size_t i = 0; i < hexStr.size(); ++i)
    {
        // 跳过空格
        if (isspace(hexStr[i]))
            continue;

        // 确保还有下一个字符
        if (i + 1 >= hexStr.size())
            break;

        char high = hexStr[i];
        char low = hexStr[++i];

        // 转换为十六进制数值
        int h = isdigit(high) ? (high - '0') : (tolower(high) - 'a' + 10);
        int l = isdigit(low) ? (low - '0') : (tolower(low) - 'a' + 10);

        if (h < 0 || h > 15 || l < 0 || l > 15)
            continue; // 非法字符忽略

        uint8_t byte = static_cast<uint8_t>((h << 4) | l);
        result.push_back(byte);
    }

    return result;
}

EcuReturn Ecu::sendVehicleAnnounce()
{
    cout<<"-----------------------22"<<endl;
    auto response{Ecu::fromHex("02fd000400000020")};
    auto &&tmp{Ecu::fromHex(m_vin)};
    response.insert(response.end(),tmp.cbegin(),tmp.cend());
    tmp=Ecu::fromHex(m_vin);
    response.insert(response.end(),tmp.cbegin(),tmp.cend());
    tmp=Ecu::fromHex(m_vin);
    response.insert(response.end(),tmp.cbegin(),tmp.cend());
    response.push_back((m_logicSourceAddress >> 8) & 0xFF);
    response.push_back(m_logicSourceAddress & 0xFF);
    tmp=Ecu::fromHex(m_eid);
    response.insert(response.end(),tmp.cbegin(),tmp.cend());
    tmp=Ecu::fromHex(m_gid);
    response.insert(response.end(),tmp.cbegin(),tmp.cend());
    response.push_back(m_furtherAction);
    auto tmpData{response.data()};
    auto bytesWrite{m_udpSocket->sendTo((char*)tmpData,response.size())};
    if(bytesWrite<1)
    {
        return EcuReturn::ECU_SUCCECUS;
    }
    else
    {
        return EcuReturn::ECU_FAILED;
    }
}

EcuReturn Ecu::sendTcpRawData(const char *rawData, const int32_t dataLen)
{
    cout<<"-----------------------23"<<endl;
    if(m_tcpSocket->isConnected())
    {
        auto ret{m_tcpSocket->sendData(rawData,dataLen)};
        if(ret)
        {
            return EcuReturn::ECU_SUCCECUS;
        }
        else
        {
            return EcuReturn::ECU_FAILED;
        }
    }
    return EcuReturn::ECU_NETWORK_UNCONNECTED;
}

