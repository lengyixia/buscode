#pragma once
#include "ReturnDefine.h"
#include "EcuSimulation.h"
#include "TcpSocket.h"
#include "UdpSocket.h"
#include <map>

/**
 * @brief The Ecu class：模拟ECU的类
 */
class Ecu
{
public:
    explicit Ecu();
    ~Ecu();
    EcuReturn setTcpBind(const std::string &ip,const uint16_t &port);
    EcuReturn setUdpBind(const std::string &ip,const uint16_t &port);
    EcuReturn connectToHost(const std::string &ip,const uint16_t &port);
    EcuReturn setUdpHost(const std::string &ip,const uint16_t &port);
    EcuReturn disconnectFromHost();
    EcuReturn setLogicSourceAddress(const uint16_t &sa);
    uint16_t logicSourceAddress();
    EcuReturn setLogicTargetAddress(const uint16_t &ta);
    uint16_t logicTargetAddress();
    EcuReturn setFurtherAction(const uint8_t &fa);
    uint8_t furtherAction();
    EcuReturn setEid(const std::string &eid);
    std::string eid();
    EcuReturn setGid(const std::string &gid);
    std::string gid();
    EcuReturn setVin(const std::string &vin);
    std::string vin();
    EcuReturn setTcpRequestCallback(doipRequestCallBack requestCallBack);
    EcuReturn setUdpRequestCallback(udpRequestCallBack requestCallBack);
    EcuReturn sendVehicleAnnounce();
    EcuReturn sendTcpRawData(const char *rawData,const int32_t dataLen);
    EcuReturn sendUdpRawData(const char *rawData,const int32_t dataLen);
    bool hasAutoResponse(const char *diagnosticData,const int64_t &dataLen);
    EcuReturn  getAutoResponse(const char *diagnosticData,const int64_t &diagnosticLen, char *responseData,int64_t *responseLen);

private:
    static std::vector<uint8_t> fromHex(const std::string &hexStr);
    std::shared_ptr<TcpSocket> m_tcpSocket{new TcpSocket};
    std::shared_ptr<UdpSocket> m_udpSocket{new UdpSocket};
    std::string m_hostAddress;
    uint16_t m_port{13400};
    uint16_t m_logicSourceAddress{0x1301};
    uint16_t m_logicTargetAddress{0x0e80};
    uint8_t m_furtherAction{0x00};
    std::string m_eid{"DDDDDDDDDDDD"};
    std::string m_gid{"CCCCCCCCCCCC"};
    std::string m_vin{"11112222333344445"};
    static std::map<std::string,std::string> m_mapping;
    static const std::map<int,std::pair<std::string,std::string>> m_responseList;
    static const std::multimap<std::string,std::pair<std::string,std::string>> m_responseMapping;
};

