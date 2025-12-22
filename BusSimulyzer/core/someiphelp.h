#ifndef SOMEIPHELP_H
#define SOMEIPHELP_H

#include <cstdint>
#include <vector>
#include "Debus_ETHERNET.h"
#include "Debus_SomeIpDefine.h"
#include <QtCore>
#include <string>

using ValueVariant = std::variant<bool,uint8_t,int8_t,uint16_t,int16_t,uint32_t,int32_t,uint64_t,int64_t,float,double,std::string>;

class QString;
class BusDataFrameImpl;
class Cpp;


enum PARENT_ITEM_TYPE
{
    PARENT_ISNULL,
    PARENT_ISSTRUCT,
    PARENT_ISVECTOR,
    PARENT_ISARRAY
};

QString ipToString(const uint8_t* ip, uint8_t ipLen);
QString hexToString(const uint8_t* data, size_t length);
QString vectorToHexString(const std::vector<char>& data);
std::vector<char> hexStringToVector(const QString &hexString);

QString byteArrayToHexString(const QByteArray &data);
QByteArray hexStringToByteArray(const QString &hexString);

QString someIpMsgTypeConvertToStr(SomeIpMsgType type);
QString uint32ToIpString(uint32_t ip);
QString someIpReturnCodeConvertToStr(SomeIpReturnCode code);
bool getSomeipPropertyDescription(const std::shared_ptr<Cpp> cppStruct, std::tuple<bool, long long, unsigned long long, QMap<int, QString> > &description);
double getVariantValue(ValueVariant variant);
QString getVector2StName(std::shared_ptr<Cpp> cpp);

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
QString getTypeString(std::shared_ptr<Cpp> cppstruct);

void swapEndian(std::vector<char>& data);

#endif // SOMEIPHELP_H
