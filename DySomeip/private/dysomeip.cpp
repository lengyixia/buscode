#include "dysomeip.h"
#include "someipmanager.h"
#include "ErrorDefine.h"
#include <Iphlpapi.h>
#include <iostream>
#include <set>
using namespace DySomeIp;
typedef set<string> AdapterIps;

AdapterIps getAllComputerAdapterInterface()
{
    AdapterIps adapters;
    //PIP_ADAPTER_INFO结构体指针存储本机网卡信息
    bool reApply=false;
    PIP_ADAPTER_INFO pIpAdapterInfo = new IP_ADAPTER_INFO();
    //得到结构体大小,用于GetAdaptersInfo参数
    unsigned long stSize = sizeof(IP_ADAPTER_INFO);
    //调用GetAdaptersInfo函数,填充pIpAdapterInfo指针变量;其中stSize参数既是一个输入量也是一个输出量
    int nRel = GetAdaptersInfo(pIpAdapterInfo,&stSize);
    //记录网卡数量
    int netCardNum = 0;
    //记录每张网卡上的IP地址数量
    int IPnumPerNetCard = 0;
    BYTE* bytes;
    if (ERROR_BUFFER_OVERFLOW == nRel)
    {
        //如果函数返回的是ERROR_BUFFER_OVERFLOW
        //则说明GetAdaptersInfo参数传递的内存空间不够,同时其传出stSize,表示需要的空间大小
        //这也是说明为什么stSize既是一个输入量也是一个输出量
        //释放原来的内存空间
        delete pIpAdapterInfo;
        //重新申请内存空间用来存储所有网卡信息
        bytes=new BYTE[stSize];
        pIpAdapterInfo = (PIP_ADAPTER_INFO)bytes;
        reApply=true;
        //再次调用GetAdaptersInfo函数,填充pIpAdapterInfo指针变量
        nRel=GetAdaptersInfo(pIpAdapterInfo,&stSize);
    }
    if (ERROR_SUCCESS == nRel)
    {
        //输出网卡信息
        //可能有多网卡,因此通过循环去判断
        while (pIpAdapterInfo)
        {
            cout<<"Adapter Number:"<<++netCardNum<<endl;
            cout<<"Adapter Name:"<<pIpAdapterInfo->AdapterName<<endl;
            cout<<"Adapter Description:"<<pIpAdapterInfo->Description<<endl;
            switch(pIpAdapterInfo->Type)
            {
            case MIB_IF_TYPE_OTHER:
                cout<<"Adapter Type:"<<"OTHER"<<endl;
                break;
            case MIB_IF_TYPE_ETHERNET:
                cout<<"Adapter Type:"<<"ETHERNET"<<endl;
                break;
            case MIB_IF_TYPE_TOKENRING:
                cout<<"Adapter Type:"<<"TOKENRING"<<endl;
                break;
            case MIB_IF_TYPE_FDDI:
                cout<<"Adapter Type:"<<"FDDI"<<endl;
                break;
            case MIB_IF_TYPE_PPP:
                printf("PP\n");
                cout<<"Adapter Type:"<<"PPP"<<endl;
                break;
            case MIB_IF_TYPE_LOOPBACK:
                cout<<"Adapter Type:"<<"LOOPBACK"<<endl;
                break;
            case MIB_IF_TYPE_SLIP:
                cout<<"Adapter Type:"<<"SLIP"<<endl;
                break;
            default:
                cout<<"Adapter Type unknown:"<<pIpAdapterInfo->Type<<endl;
                break;
            }
            cout<<"Adapter Mac Addr:";
            for (DWORD i = 0; i < pIpAdapterInfo->AddressLength; i++)
                if (i < pIpAdapterInfo->AddressLength-1)
                {
                    printf("%02X-", pIpAdapterInfo->Address[i]);
                }
                else
                {
                    printf("%02X\n", pIpAdapterInfo->Address[i]);
                }
            cout<<"Adapter Ip Address:"<<endl;
            //可能网卡有多IP,因此通过循环去判断
            IP_ADDR_STRING *pIpAddrString =&(pIpAdapterInfo->IpAddressList);
            do
            {
                cout<<"Ip Address Number:"<<++IPnumPerNetCard<<endl;
                cout<<"IP Address:"<<pIpAddrString->IpAddress.String<<endl;
                adapters.insert(string(pIpAddrString->IpAddress.String));
                cout<<"Mask Addr:"<<pIpAddrString->IpMask.String<<endl;
                cout<<"GateWay:"<<pIpAdapterInfo->GatewayList.IpAddress.String<<endl;
                pIpAddrString=pIpAddrString->Next;
            } while (pIpAddrString);
            IPnumPerNetCard=0;
            pIpAdapterInfo = pIpAdapterInfo->Next;
            cout<<"--------------------------------------------------------------------"<<endl;
        }
    }
    //释放内存空间
    if (reApply)
        delete[] bytes;
    else
        delete pIpAdapterInfo;
    return adapters;
}

SomeipForDy::SomeipForDy() {}

int libSomeIpInit(int clientId, const char *netWorkInterface, int udpPort, int tcpServerPort, int SdPort)
{
    if(SomeIpMng)
        return SUCCESS;
    auto interfaceIps=getAllComputerAdapterInterface();
    if(std::find(interfaceIps.begin(),interfaceIps.end(),string(netWorkInterface))==interfaceIps.end())
        return NETWORK_INTERFACE_INVALID;

    SomeIpMng.reset(new SomeIpManager(clientId,SdPort));
    SomeIpMng->setSomeIpNetworkInterface(string(netWorkInterface));
    SomeIpMng->startSomeIpNeededEndPoint(udpPort,tcpServerPort);
    SomeIpMng->startSomeIp();
    return SUCCESS;
}

int libSomeIpExit()
{
    if(SomeIpMng)
        SomeIpMng->stopSomeIp();
    SomeIpMng.reset();
    return SUCCESS;
}



int addOfferService(const OfferServiceInfo *serviceInfo, DataTransmitProtocol protocol, const char *SdIpAddr,const EndPoint *GateWayMappedipAddr)
{
    if(!SomeIpMng)
        return LIB_NOT_INIT;
    SomeIpMng->addOfferService(*serviceInfo,SdIpAddr,protocol,GateWayMappedipAddr);
    return SUCCESS;
}

int stopOfferService(ServiceId serviceId)
{
    if(!SomeIpMng)
        return LIB_NOT_INIT;
    SomeIpMng->removeOfferService(serviceId);
    return SUCCESS;
}

int addRequiredService(const RequiredServiceInfo *info, const char *SdIpAddr, const EndPoint *ipAddr)
{
    if(!SomeIpMng)
        return LIB_NOT_INIT;
    SomeIpMng->addRequestServiceInfo(*info,SdIpAddr,ipAddr);
    return SUCCESS;
}

int removeRequiredService(ServiceId serviceId)
{
    if(!SomeIpMng)
        return LIB_NOT_INIT;
    SomeIpMng->removeRequestService(serviceId);
    return SUCCESS;
}

int readServiceFieldValue(ServiceId serviceId, const char *fieldName, ElementValue *value)
{
    if(!SomeIpMng)
        return LIB_NOT_INIT;
    return SomeIpMng->readServiceFieldValue(serviceId,fieldName,*value);
}

int setServiceFieldValue(ServiceId serviceId, const char *fieldName, const ElementValue *value)
{
    if(!SomeIpMng)
        return LIB_NOT_INIT;
    return SomeIpMng->setServiceFieldValue(serviceId,fieldName,*value);
}



int setServiceFieldValueCallBackObj(FiedValueCallBackObj obj)
{
    if(!SomeIpMng)
        return LIB_NOT_INIT;
    SomeIpMng->setServiceMethodCallCallBackObj(obj);
    return SUCCESS;
}



int setLibSomeIpLogLevel()
{
    return 0;
}

int getServiceRole(ServiceId serviceId, ServiceRole *role)
{
    if(!SomeIpMng)
        return LIB_NOT_INIT;
    return SomeIpMng->getServiceRole(serviceId,role);
}

int setServiceFiledValueCallBack(ValueCallBack cb)
{
    if(!SomeIpMng)
        return LIB_NOT_INIT;
    using namespace std::placeholders;
    auto obj=std::bind(cb,_1,_2,_3,_4);
    SomeIpMng->setServiceMethodCallCallBackObj(obj);
    return SUCCESS;
}

int callServiceMethod(ServiceId serviceId, MethodId methodId, const ElementValue *paramit)
{
    if(!SomeIpMng)
        return LIB_NOT_INIT;
    return SomeIpMng->callServiceMethod(serviceId,methodId,paramit);
}


int setServiceMethodCallRunObj(ServiceId serviceId, MethodId methodId, MethodCallRunObj obj)
{
    if(!SomeIpMng)
        return LIB_NOT_INIT;
    return SomeIpMng->setServiceMethodCallRunObj(serviceId,methodId,obj);
}


int setServiceMethodCallRun(ServiceId serviceId, MethodId methodId, MethodRun function)
{
    using namespace std::placeholders;
    auto f=std::bind(function,_1,_2,_3,_4,_5);
    return setServiceMethodCallRunObj(serviceId,methodId,f);
}
