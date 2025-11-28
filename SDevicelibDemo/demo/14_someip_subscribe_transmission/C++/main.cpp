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


int changeElementValue(HANDLE &client1Handle,const string &elementPath,FieldValue &fieldValue)
{
    ElementValue elementValue;
    auto ret{getElementValueFromRaw(client1Handle,elementPath.c_str(),&fieldValue,&elementValue)};
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"getElementValueFromRaw:"<<ret<<endl;
        return ret;
    }
    cout<<"field element-->name:"<<elementPath<<" value:"<<elementValue.value()<<endl;

    elementValue.setValue(1);
    ret=setElementValueToRaw(client1Handle,elementPath.c_str(),fieldValue.value,fieldValue.len,elementValue);
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"setElementValueToRaw:"<<ret<<endl;
        return ret;
    }
    return SOMEIP_SUCCESS;
}


int changeFieldValue(HANDLE &client1Handle,const string &fieldPath,FieldValue &fieldValue)
{
    vector<CppValueTemplateInfo> cppValueInfoBuffer{100};
    c_uint32_t cppValueInfoCount{0};
    auto ret{getElementInfoInFieldPath(client1Handle,
                                  fieldPath.c_str(),
                                  cppValueInfoBuffer.data(),
                                  cppValueInfoBuffer.size(),
                                  &cppValueInfoCount)
    };
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"getElementInfoInFieldPath:"<<ret<<endl;
        return ret;
    }
    for(auto begin{cppValueInfoBuffer.begin()};begin!=cppValueInfoBuffer.begin()+cppValueInfoCount;++begin)
    {
        switch (begin->categorgy)
        {
        case VALUE:
        case STRING:
        case TYPE_REFERENCE://等同value
        {
            auto elementPath{fieldPath+'.'+string{begin->name}};
            changeElementValue(client1Handle,elementPath,fieldValue);
            break;
        }
        case ARRAY:
        case VECTOR:
        {
            int index{0};
            auto elementPath{fieldPath+'.'+string{begin->name}};
            do
            {
                elementPath.append('['+std::to_string(index)+']');
                ret=changeElementValue(client1Handle,elementPath,fieldValue);
                ++index;
            }while(ret==SOMEIP_SUCCESS);
            break;
        }
        case STRUCTURE:
        {
            auto elementPath{fieldPath+'.'+string{begin->name}};
            changeFieldValue(client1Handle,elementPath,fieldValue);
            break;
        }
        case NONE:
        {
            cout<<"NONE cppvalue type"<<endl;
            break;
        }
        default:
        {
            cout<<"Unknow cppvalue type"<<endl;
            break;
        }
        }
    }
    return SOMEIP_SUCCESS;
}

int initSomeIp()
{
    const int clientId{5};
    auto ret{libSomeIpInit(clientId)};
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"libSomeIpInit:"<<ret<<endl;
        return ret;
    }

    string netWorkInterface{"192.168.99.100"};
    int udpPort{31400};
    int tcpServerPort{32400};
    int sdPort{30490};
    ret=libStartSomeIp(netWorkInterface.c_str(),udpPort,tcpServerPort,sdPort);
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"libStartSomeIp:"<<ret<<endl;
        return ret;
    }
    return SOMEIP_SUCCESS;

}

int loadArxmlAndGetNames(HANDLE &client1Handle)
{
    string arxmlFilePath{"C:/Users/lai/Desktop/BusInsight_Pro/businsight4/SDevicelibDemo/demodatabase/demoSOMEIPARXML.arxml"};
    auto ret{creatArxmlParser(&client1Handle,arxmlFilePath.c_str())};
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"creatArxmlParser:"<<ret<<endl;
        return ret;
    }

    vector<char> serviceInstanceNamesBuffer(5*1024*1024,0);
    cout<<"serviceInstanceNamesBuffer.size():"<<serviceInstanceNamesBuffer.size()<<endl;
    ret=getAllProvidedServiceInstanceNames(&client1Handle,serviceInstanceNamesBuffer.data(),serviceInstanceNamesBuffer.size());
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"getAllProvidedServiceInstanceNames:"<<dec<<ret<<endl;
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
    return SOMEIP_SUCCESS;
}

int addRequiredService(HANDLE &client1Handle)
{
    InterfaceInfo interfaceInfo;
    EventGroupInfoForSuscript eventGroupInfo;
    FieldValue fieldValue;
    int interfaceCount{0};
    for(const auto &interfaceName:g_serviceInterfaceNames)
    {
        auto ret{getServiceInterfaceInformation(&client1Handle,interfaceName.data(),&interfaceInfo)};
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
            const auto &fieldName{(interfaceInfo.field+i)->shortName};
            ret=readServiceFieldValue(interfaceInfo.serviceInterfaceId,
                                        fieldName,
                                        &fieldValue);
            if(ret!=SOMEIP_SUCCESS)
            {
                cout<<"readServiceFieldValue:"<<ret<<endl;
                return ret;
            }

            string namePath{string{interfaceInfo.shortName}+'.'+string{(interfaceInfo.field+i)->shortName}};

            changeFieldValue(client1Handle,namePath,fieldValue);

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
    return SOMEIP_SUCCESS;

}
//1.展示发送数据库中带e2e的CAN消息
int main(int argc, char *argv[])
{
    auto ret{initSomeIp()};
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"initSomeIp:"<<ret<<endl;
        return ret;
    }

    HANDLE client1Handle;
    ret=loadArxmlAndGetNames(client1Handle);
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"loadArxmlAndGetNames:"<<ret<<endl;
        return ret;
    }

    ret=loadArxmlAndGetNames(client1Handle);
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"loadArxmlAndGetNames:"<<ret<<endl;
        return ret;
    }

    ret=addRequiredService(client1Handle);
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"addRequiredService:"<<ret<<endl;
        return ret;
    }

    ret=libSomeIpExit();
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"libSomeIpExit:"<<ret<<endl;
        return ret;
    }
}

