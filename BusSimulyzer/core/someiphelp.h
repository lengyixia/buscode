#ifndef SOMEIPHELP_H
#define SOMEIPHELP_H

#include <cstdint>
#include <vector>
#include "SDev_ETHERNET.h"
#include "SDevSomeIpDefine.h"
#include <QtCore>
#include <string>

using ValueVariant = std::variant<bool,uint8_t,int8_t,uint16_t,int16_t,uint32_t,int32_t,uint64_t,int64_t,float,double,std::string>;

class QString;
class BusDataFrameImpl;
class Cpp;

// 区分panel以及图标分析窗口加载信号所用对话框中item的角色
#define SIGNALDIALOG_ITEMROLE Qt::UserRole+6
#define RESTORE_FILE_NAME Qt::UserRole+3
#define RESTORE_INTERFACE_NAME Qt::UserRole+4
#define SIGNALDIALOG_PROPERTY_PATH Qt::UserRole+5
#define ITEM_TYPE Qt::UserRole + 2
#define STORAGE_CPPSTRUCT Qt::UserRole + 22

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

QString someIpMsgTypeConvertToStr(SomeIpMsgType type);
QString uint32ToIpString(uint32_t ip);
QString someIpReturnCodeConvertToStr(SomeIpReturnCode code);
bool getSomeipPropertyDescription(const std::shared_ptr<Cpp> cppStruct, std::tuple<bool, long long, unsigned long long, QMap<int, QString> > &description);
double getVariantValue(ValueVariant variant);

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
