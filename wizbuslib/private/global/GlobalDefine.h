#ifndef GLOBALDEFINE_H
#define GLOBALDEFINE_H
#include <string>
#include <vector>
#include <list>
#include <memory>
#include <map>
#include <condition_variable>
#include "wizbus_types.h"

typedef std::shared_ptr<wbByteArray> TxDataArray;

#define DEBUG(x)  std::cout<<x<<std::endl

#define MAX_RESPONSE_TIME 1000

typedef enum WizbusProtocol:unsigned char{
    NOT_CERTAIN=0,  //不关心
    WizbusCAN=0xA0,
    WizbusISO15765 =0xA2, //CAN诊断
    WizbusLIN=0xA3,
    WizbusETHERNET=0xA4,
    WizbusFLEXRAY=0xa5,
    WizbusDOLIN=0xa6,   //LIN诊断
    WizbusGLOBAL=0xAF,
    WizbusUNKNOWN=0xFF
}WizbusProtocol_T;


//数据源或者目的地，从上位机下发的只有ToDevice和OnlyToIengine，从下位机上传的有ToDevice、ToPort、OnlyToIengine
enum Function{
    ToDevice = 0,
    ToPort =1,
    OnlyToIengine
};
//端口的详细信息
typedef std::pair<std::string/*连接名称*/,char /*通信类型*/> DeviceKey;
typedef struct{
    DeviceKey devKey;
    std::string fmversion/*固件版本*/;
    int funciton/*function*/;
    TagDeviceType tp/*设备种类*/;
}DevInfo; //存储设备相关信息

typedef std::pair<std::string/*设备名称*/,DevInfo> DeviceInfo;
typedef std::tuple<WizbusProtocol/*协议*/,char/*通道号*/,DeviceInfo/*所属设备*/> PortOption;
typedef std::map<std::string/*端口名*/,PortOption> PortInfoMap;
#endif // GLOBALDEFINE_H
