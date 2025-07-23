#ifndef SOMEIPHELP_H
#define SOMEIPHELP_H

#include <cstdint>
#include <vector>
#include "wizbus_eth_data.h"
#include "SomeIpDefine.h"
#include <QtCore>

class QString;
class BusDataFrameImpl;

QString ipToString(const uint8_t* ip, uint8_t ipLen);
QString hexToString(const uint8_t* data, size_t length);
QString vectorToHexString(const std::vector<char>& data);
std::vector<char> hexStringToVector(const QString &hexString);
QString someIpMsgTypeConvertToStr(SomeIpMsgType type);
QString uint32ToIpString(uint32_t ip);
QString someIpReturnCodeConvertToStr(SomeIpReturnCode code);

extern BusDataFrameImpl impl;
struct SomeIpRawData
{
    SomeIpRawData(const PEthRawData& ethRawData);
    SomeIpRawData(){};
    PEthRawData m_pethRawData;
    qint64 absoluteTime;
    qint64 relativeTime;
    bool isTcp() { return m_pethRawData->isTcp; }
    bool isTx() { return m_pethRawData->isTx; }
    bool isSomeIpSd() { return m_pethRawData->isSomeIpSd; }
    uint8_t getIpLen() { return m_pethRawData->ipLen; }
    QString getRemoteIpStr();
    uint16_t getRemotePort() { return m_pethRawData->remotePort; }
    uint64_t getTimeStamp() { return m_pethRawData->timeStamp; }
    uint64_t getDataLen() { return m_pethRawData->dataLeng; }
    QString getHexDataStr();
};


void swapEndian(std::vector<char>& data);

#endif // SOMEIPHELP_H
