#include "SDeviceSomeip.h".h"
#include <iostream>
#include <sstream>
#include <string>
#include <thread>
#include <atomic>
#include <list>

/*
 * Demo功能：
1.展示发送数据库中带e2e的CAN消息
2.初始化库并启动驱动程序
3.打开CAN1 CAN2两个通道,并设置通信参数
4.加载数据库到两个通道
5.通过CAN1发送数据库中的帧，每帧发送2次，第二次发送前修改其中的信号值
6.卸载通道上加载的数据库
7.关闭CAN1 CAN2,退出库

运行条件：
1.连接上鼎煜汽车仿真设备并打开SDeviceManager
2.有名称为CAN1和CAN2的两个通道，且可互相通信
3.编译条件：C++11及以上
*/

using namespace std;
const int g_clientId{1};
vector<string> g_providedServiceInstanceNames;
vector<string> g_requiredServiceInstanceNames;
vector<string> g_serviceInterfaceNames;

/**
 * @brief splitStr：input按separateChar拆成多个子字符串放到splistResult里
 * @param input：被拆字符串
 * @param splistResult：拆分得到的子字符串
 * @param separateChar：分界标记字符
 */
void splitStr(const string& input,vector<string> &splistResult,const char separateChar=';')
{
    list<string> result;
    stringstream ss(input);
    string token;
    while (getline(ss, token, separateChar))
    {
        result.push_back(token);
    }
    vector<string> tmp(result.cbegin(),result.cend());
    splistResult.swap(tmp);
}


//1.展示发送数据库中带e2e的CAN消息
int main(int argc, char *argv[])
{
    auto ret{libSomeIpInit(g_clientId)};
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"libSomeIpInit:"<<ret<<endl;
        return ret;
    }

    string netWorkInterface{"192.168.99.100"};
    int udpPort{31400};
    int tcpServerPort{31400};
    int sdPort{30490};
    ret=libStartSomeIp(netWorkInterface.c_str(),udpPort,tcpServerPort,sdPort);
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"libStartSomeIp:"<<ret<<endl;
        return ret;
    }

    HANDLE client1Handle{nullptr};
    string arxmlFilePath{"C:/Users/lai/Desktop/BusInsight_Pro/businsight4/SDevicelibDemo/demodatabase/demoSOMEIPARXML.arxml"};
    ret=creatArxmlParser(&client1Handle,arxmlFilePath.c_str());
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"creatArxmlParser:"<<ret<<endl;
        return ret;
    }

    vector<char> serviceInstanceNamesBuffer(1024*1024,0);
    ret=getAllProvidedServiceInstanceNames(&client1Handle,serviceInstanceNamesBuffer.data(),serviceInstanceNamesBuffer.size());
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"getAllProvidedServiceInstanceNames:"<<ret<<endl;
        return ret;
    }
    splitStr(serviceInstanceNamesBuffer.data(),g_providedServiceInstanceNames,',');
    for(const auto &providedServiceInstanceName:g_providedServiceInstanceNames)
    {
        cout<<"instanceName:"<<providedServiceInstanceName<<endl;
    }

    ret=getAllRequiredServiceInstanceNames(&client1Handle,serviceInstanceNamesBuffer.data(),serviceInstanceNamesBuffer.size());
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"getAllRequiredServiceInstanceNames:"<<ret<<endl;
        return ret;
    }
    splitStr(serviceInstanceNamesBuffer.data(),g_requiredServiceInstanceNames,',');
    for(const auto &requiredInstanceName:g_requiredServiceInstanceNames)
    {
        cout<<"requiredInstanceName:"<<requiredInstanceName<<endl;
    }

    ret=getAllServiceInterfaceNames(&client1Handle,serviceInstanceNamesBuffer.data(),serviceInstanceNamesBuffer.size());
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"getAllServiceInterfaceNames:"<<ret<<endl;
        return ret;
    }
    splitStr(serviceInstanceNamesBuffer.data(),g_serviceInterfaceNames,',');
    for(const auto &serviceInterfaceName:g_serviceInterfaceNames)
    {
        cout<<"serviceInterfaceName:"<<serviceInterfaceName<<endl;
    }

    serviceInstanceNamesBuffer.reserve(0);

    InterfaceInfo interfaceInfo;
    EventGroupInfoForSuscript eventGroupInfo;
    FieldValue fieldValue;
    int interfaceCount{0};
    for(const auto &interfaceName:g_serviceInterfaceNames)
    {
        ret=getServiceInterfaceInformation(&client1Handle,interfaceName.data(),&interfaceInfo);
        if(ret!=SOMEIP_SUCCESS)
        {
            cout<<"getServiceInterfaceInformation:"<<ret<<endl;
            return ret;
        }
        eventGroupInfo.ttl=interfaceInfo.requiredServiceInstaceInfo->sd.endpoint.ttl;
        eventGroupInfo.eventGroupNum=interfaceInfo.eventGroupNumber;
        vector<c_uint16_t> idVec(interfaceInfo.eventGroupNumber,0);
        for(c_uint16_t i{0};i!=interfaceInfo.eventGroupNumber;++i)
        {
            idVec[i]=(interfaceInfo.eventGroup+i)->eventGroupId;
        }
        eventGroupInfo.eventGroupId=idVec.data();

        for(c_uint16_t i{0};i!=interfaceInfo.requiredServiceInstaceInfoNumber;++i)
        {
            ret=addRequiredServiceFromDatabase(&client1Handle,
                                                 (interfaceInfo.requiredServiceInstaceInfo+i)->shortName,
                                                 interfaceName.c_str(),
                                                 eventGroupInfo);
            if(ret!=SOMEIP_SUCCESS)
            {
                cout<<"addRequiredServiceFromDatabase:"<<ret<<endl;
                return ret;
            }
        }
        for(c_uint16_t i{0};i!=interfaceInfo.fieldNumber;++i)
        {
            ret=readServiceFieldValue(interfaceInfo.serviceInterfaceId,
                                                 (interfaceInfo.field+i)->shortName,
                                                 &fieldValue);
            if(ret!=SOMEIP_SUCCESS)
            {
                cout<<"readServiceFieldValue:"<<ret<<endl;
                return ret;
            }
            cout<<"fielName:"<<(interfaceInfo.field+i)->shortName<<endl<<"value:";
            for(uint32_t j{0};j!=fieldValue.len;++j)
            {
                auto &oneByte{*(fieldValue.value+j)};
                cout<<hex<<(int)oneByte;
                oneByte=0x01;//使用setElementValueToRaw，如何获取名称
            }
            cout<<endl;

            ret=setServiceFieldValue(interfaceInfo.serviceInterfaceId,
                                        (interfaceInfo.field+i)->shortName,
                                        &fieldValue);
            if(ret!=SOMEIP_SUCCESS)
            {
                cout<<"setServiceFieldValue:"<<ret<<endl;
                return ret;
            }
        }
        ++interfaceCount;
        if(interfaceCount>2)
            break;
    }

    ret=libStopSomeIp();
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"libStopSomeIp:"<<ret<<endl;
        return ret;
    }

    ret=libSomeIpExit();
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"libSomeIpExit:"<<ret<<endl;
        return ret;
    }
}

