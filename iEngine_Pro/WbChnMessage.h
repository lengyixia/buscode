#ifndef WBCHNMESSAGE_H
#define WBCHNMESSAGE_H
#include "GlobalDefine.h"

//用于下位机向上位机数据传输的结构体
struct DeviceMsg{
    QString name;
    QByteArray data;
    bool isChnData;
};
typedef std::shared_ptr<DeviceMsg> PDeviceMsg;
typedef QList<PDeviceMsg> LPDeviceMsg;

//用于上位机向下位机传输数据
typedef std::vector<QByteArray> UserSendDataArray;
typedef std::shared_ptr<UserSendDataArray> PSomeIpMsg;
typedef std::map<QString,UserSendDataArray> UserSendDataMap;
#endif // WBCHNMESSAGE_H
