#ifndef GLOBALDEFINE_H
#define GLOBALDEFINE_H
#include <string>
#include <vector>
#include <list>
#include <memory>
#include <map>
#include <condition_variable>
#include "Debus_Types.h"
#include <string.h>

typedef std::shared_ptr<uByteArray> TxDataArray;

#define DEBUG(x)  std::cout<<x<<std::endl

#define MAX_RESPONSE_TIME 1000

typedef enum DeBusProtocol:unsigned char{
    NOT_CERTAIN=0,  //不关心
    Proto_CAN=0xA0,
    Proto_ISO15765 =0xA2, //CAN诊断
    Proto_LIN=0xA3,
    Proto_ETHERNET=0xA4,
    Proto_FLEXRAY=0xa5,
    Proto_DOLIN=0xa6,   //LIN诊断
    Proto_IOControl=0xa8,   //IO控制模块
    Proto_A2B=0xa9,   //A2B
    Proto_GLOBAL=0xAF,
    Proto_UNKNOWN=0xFF
}DeBusProtocol_T;

struct BusIdentifier{
    DeBusDevice::BUSPROTOCOL busProtocol;
    DeBusProtocol debusProtocol;
    const char* busFullName; //
};

constexpr BusIdentifier busIdentifier[]={
    {DeBusDevice::BUSPROTOCOL::BusCAN,Proto_CAN,"can"},
    {DeBusDevice::BUSPROTOCOL::BusLIN,Proto_LIN,"lin"},
    {DeBusDevice::BUSPROTOCOL::BusFLEXRAY,Proto_FLEXRAY,"flexray"},
    {DeBusDevice::BUSPROTOCOL::BusETHERNET,Proto_ETHERNET,"ethernet"},
    {DeBusDevice::BUSPROTOCOL::BusIOMODULE,Proto_IOControl,"iocontroller"},
    {DeBusDevice::BUSPROTOCOL::BusA2B,Proto_A2B,"a2b"}

};


//数据源或者目的地，从上位机下发的只有ToDevice和OnlyToIengine，从下位机上传的有ToDevice、ToPort、OnlyToIengine
enum Function{
    ToDevice = 0,
    ToPort =1,
    OnlyToIengine
};
//设备信息，用于设备发现
typedef struct tagDevInfo{
    std::string devKey; //设备的key，包括名称和通信类型
    char commType; //通信类型
    std::string fmversion/*固件版本*/;
    int funciton{0}/*function*/;
    DeBusDevice::TagDeviceType tp/*设备种类*/;
}DevInfo; //存储设备相关信息


//端口信息，用于端口发现和端口和iengine的通信
struct PortCommInfo{
    std::string devName;
    std::string devKey; //设备的key，包括名称和通信类型
};
typedef std::shared_ptr<PortCommInfo> PPortCommInfo;
/// @date: 2026.02.12 change by mahg
/// @brief:PortOption使用的地方较多，存在较多拷贝，改为用智能指针
// typedef std::tuple<DeBusProtocol/*协议*/,char/*通道号*/,DeviceInfo/*所属设备*/> PortOption;
//改为:
struct TagPortInfo{
    DeBusProtocol protocol;
    char index;
    PPortCommInfo portCommPara;
};
typedef std::shared_ptr<TagPortInfo> PortOption;
//-------------------------------
typedef std::map<std::string/*端口名*/,PortOption> PortInfoMap;
#endif // GLOBALDEFINE_H
