#ifndef GLOBALDEFINE_H
#define GLOBALDEFINE_H
#include <string>
#include <vector>
#include <list>
#include <memory>
#include <map>
#include <condition_variable>
#include "SDev_Types.h"
#include <string.h>

typedef std::shared_ptr<uByteArray> TxDataArray;

#define DEBUG(x)  std::cout<<x<<std::endl

#define MAX_RESPONSE_TIME 1000

typedef enum SDeviceProtocol:unsigned char{
    NOT_CERTAIN=0,  //不关心
    Proto_CAN=0xA0,
    Proto_ISO15765 =0xA2, //CAN诊断
    Proto_LIN=0xA3,
    Proto_ETHERNET=0xA4,
    Proto_FLEXRAY=0xa5,
    Proto_DOLIN=0xa6,   //LIN诊断
    Proto_GLOBAL=0xAF,
    Proto_UNKNOWN=0xFF
}SDeviceProtocol_T;


//数据源或者目的地，从上位机下发的只有ToDevice和OnlyToIengine，从下位机上传的有ToDevice、ToPort、OnlyToIengine
enum Function{
    ToDevice = 0,
    ToPort =1,
    OnlyToIengine
};
//端口的详细信息
typedef struct tagDevInfo{
    std::string devKey; //设备的key，包括名称和通信类型
    char commType; //通信类型
    std::string fmversion/*固件版本*/;
    int funciton{0}/*function*/;
    SDevice::TagDeviceType tp/*设备种类*/;
}DevInfo; //存储设备相关信息

typedef std::pair<std::string/*设备名称*/,DevInfo> DeviceInfo;
typedef std::tuple<SDeviceProtocol/*协议*/,char/*通道号*/,DeviceInfo/*所属设备*/> PortOption;
typedef std::map<std::string/*端口名*/,PortOption> PortInfoMap;
#endif // GLOBALDEFINE_H
