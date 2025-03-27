#include "someipfordy.h"
#include "someipmanager.h"
#include "ErrorDefine.h"

using namespace DySomeIp;


SomeipForDy::SomeipForDy() {}

int libSomeIpInit()
{
    if(!SomeIpMng)
        SomeIpMng.reset(new SomeIpManager);
    return SUCCESS;
}

int libSomeIpExit()
{
    SomeIpMng.reset();
    return SUCCESS;
}

int setSomeIpClientId(int clientId)
{
    SomeIpMng->setClientId(clientId);
    return SUCCESS;
}

int setEndPointsSdWillUse(const EndPoint *first, const EndPoint *second)
{
    SomeIpMng->setEndPointsSdWillUse(first,second);
    return SUCCESS;

}

int setSomeIpSdParamit(const char *ip, int port, int minCycle, int maxCycle)
{
    SomeIpMng->setSomeIpSdOption(ip,port,minCycle,maxCycle);
    return SUCCESS;
}

int addOfferService(const OfferServiceInfo *serviceInfo, bool useFirstEndPoint, bool useSecEndPoint)
{
    SomeIpMng->addOfferService(*serviceInfo,useFirstEndPoint,useSecEndPoint);
    return SUCCESS;
}

int stopOfferService(ServiceId serviceId)
{
    SomeIpMng->removeOfferService(serviceId);
    return SUCCESS;
}

int addRequiredService(const RequiredServiceInfo *info)
{
    SomeIpMng->addRequestServiceInfo(*info);
    return SUCCESS;
}

int removeRequiredService(ServiceId serviceId)
{
    SomeIpMng->removeRequestService(serviceId);
    return SUCCESS;
}

int startSomeIp()
{
    return SomeIpMng->startSomeIp();
}

int stopSomeIp()
{
    SomeIpMng->stopSomeIp();
    return SUCCESS;
}

int readServiceFieldValue(ServiceId serviceId, const char *fieldName, ElementValue *value)
{
    return SomeIpMng->readServiceFieldValue(serviceId,fieldName,*value);
}

int setServiceFieldValue(ServiceId serviceId, const char *fieldName, const ElementValue *value)
{
    return SomeIpMng->setServiceFieldValue(serviceId,fieldName,*value);
}

int setServiceFieldValueCallBack(ValueCallBack cb)
{
    using namespace std::placeholders;
    auto obj=std::bind(cb,_1,_2,_3);
    return SomeIpMng->setServiceFieldValueCallBackObj(obj);
}

int getterServiceFieldValue(ServiceId serviceId, const char *fieldName, ValueCallBack cb)
{
   using namespace std::placeholders;
   auto obj=std::bind(cb,_1,_2,_3);
   return SomeIpMng->getterServiceFieldValueByObj(serviceId,fieldName,obj);
}

int setServiceFieldValueCallBackObj(ValueCallBackObj obj)
{
   return SomeIpMng->setServiceFieldValueCallBackObj(obj);
}

int getterServiceFieldValueByObj(ServiceId serviceId, const char *fieldName, ValueCallBackObj cb)
{
   return SomeIpMng->getterServiceFieldValueByObj(serviceId,fieldName,cb);
}

int setLibSomeIpLogLevel()
{
    return 0;
}

int startSomeIpNeededEndPoint(const char *ip, int udpPort, int tcpServerPort)
{
    return SomeIpMng->startSomeIpNeededEndPoint(ip,udpPort,tcpServerPort);
}
