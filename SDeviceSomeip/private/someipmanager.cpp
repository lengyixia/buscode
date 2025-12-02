#include "someipmanager.h"
#include <string>
#include <sstream>
#include <ws2tcpip.h>
#include <chrono>
#include <iostream>
#include <iomanip>
#include <Iphlpapi.h>
#include "datastream.h"
#include "comwithiengine/ienginecomm.h"
#include "comwithiengine/ienginecommprotocol.h"

void Stringsplit(const std::string& str, const std::string& split,vector<string>& res)
{
    size_t curpos=0;
    size_t pos=str.find(split,curpos);
    int step = split.size();
    while(pos!=str.npos)
    {
        auto mid=str.substr(curpos,pos-curpos);
        curpos=(pos+step);
        pos=str.find(split,curpos);
        if(mid.empty())
            continue;
        res.emplace_back(mid);
    }
    if(curpos==str.size()) //以分隔符结尾
        return;

    std::string last=str.substr(curpos,str.size()-curpos);
    if(!last.empty())
        res.emplace_back(last);
}

namespace DySomeIp{

PSMng SomeIpMng=nullptr;

SomeIpManager::SomeIpManager(int clientId):someIpSd(clientId){
    WSADATA ws;
    WSAStartup(MAKEWORD(2, 2), &ws);
    someIpSd.entryes.flags.flagbit.reserved=0;
    someIpSd.entryes.flags.flagbit.explicitInitDataCtrFlag=0;
    someIpSd.entryes.flags.flagbit.unicastFlag=1;
    someIpSd.entryes.flags.flagbit.rebootFlag=1;


}

SomeIpManager::~SomeIpManager()
{
    stopSomeIp();
    if(m_EngConnect)
    {
        delete m_EngConnect;
        m_EngConnect=nullptr;
    }

    WSACleanup();
//    cout<<"Exit SomeIpManager success"<<endl;
}

union IpV4{
    uint8_t ip[4];
    uint32_t ipInt;
};

uint32_t getIp4FromString(const string &str){
    if(str.empty())
        return 0;
    uint32_t ipArr[4];
    IpV4 ipv4;
    ipv4.ipInt=0;
    sscanf(str.c_str(),"%d.%d.%d.%d",&ipArr[3],&ipArr[2],&ipArr[1],&ipArr[0]);
    for(int i=0;i<4;i++)
        ipv4.ip[i]= ipArr[i];
    return ipv4.ipInt;
}

static ByteArray unCompressIpv6(const char *ipstr)
{
    ByteArray ipv6Addr;
    ipv6Addr.resize(16);

    // 使用std::stringstream来解析IPv6地址
    std::stringstream ss(reinterpret_cast<const char*>(ipstr)); // 将ipstr转换为stringstream

    // 判断是否包含双冒号压缩表示
    bool compressed = false;
    size_t doubleColonPos = std::string(reinterpret_cast<const char*>(ipstr)).find("::");
    if (doubleColonPos != std::string::npos) {
        compressed = true;
    }

    std::string segment;
    int i = 0;

    if (compressed) {
        // 处理压缩表示的IPv6地址
        std::string leftSegment = ss.str().substr(0, doubleColonPos);
        std::string rightSegment = ss.str().substr(doubleColonPos + 2);

        // 处理左侧段
        std::stringstream leftSS(leftSegment);
        while (std::getline(leftSS, segment, ':')) {
            std::stringstream hexStr;
            hexStr << std::hex << segment;
            unsigned int value;
            hexStr >> value;

            ipv6Addr[i++] = (value >> 8) & 0xff;
            ipv6Addr[i++] = value & 0xff;
        }

        // 计算压缩段需要的空位数
        int leftSegments = i / 2;
        int rightSegments = 0;

        std::stringstream rightSS(rightSegment);
        while (std::getline(rightSS, segment, ':')) {
            rightSegments++;
        }

        int compressCount = 8 - (leftSegments + rightSegments);

        // 将0填充到压缩段中
        while (compressCount > 0) {
            ipv6Addr[i++] = 0;
            ipv6Addr[i++] = 0;
            compressCount--;
        }

        // 处理右侧段
        rightSS.clear();
        rightSS.str(rightSegment);
        while (std::getline(rightSS, segment, ':')) {
            std::stringstream hexStr;
            hexStr << std::hex << segment;
            unsigned int value;
            hexStr >> value;

            ipv6Addr[i++] = (value >> 8) & 0xff;
            ipv6Addr[i++] = value & 0xff;
        }
    } else {
        // 处理标准表示的IPv6地址
        while (std::getline(ss, segment, ':')) {
            std::stringstream hexStr;
            hexStr << std::hex << segment;
            unsigned int value;
            hexStr >> value;

            ipv6Addr[i++] = (value >> 8) & 0xff;
            ipv6Addr[i++] = value & 0xff;
        }
    }

    return ipv6Addr;
}


int SomeIpManager::startSomeIpNeededEndPoint(int udpPort, int tcpServerPort, int SDPort)
{
   udpDataRravellerPort=udpPort;
   TcpServerPort=tcpServerPort;
   someIpSdPort=SDPort;
   udpForSd.reset(new UdpEndPiontForSd(someIpSdPort,someIpRunning));
   for(auto& addr:IpAddrToJion)
       if(!udpForSd->jionMulticast(addr))
           return UDP_JOIN_MULTICAST_FAIL;
   creatUdpForTransferData();
   startTcpServer();
   return 0;
}

void SomeIpManager::setSomeIpNetworkInterface(const string &ipAddr)
{
    interFaceIp=ipAddr;
}

void SomeIpManager::setSdExternOptionData(const POption &optionData)
{
    sdExternOption=optionData;
}

void SomeIpManager::setSdExternOptionData(POption &&optionData)
{
    sdExternOption=optionData;
}

void SomeIpManager::clearSdExternOptionData()
{
    sdExternOption.reset();
}


int SomeIpManager::addOfferService(const OfferServiceInfo &serviceInfo,const char* addr,
                                   uint16_t targetPort,DataTransmitProtocol type,const EndPoint *optionIp)
{
    //添加SD的Addr,如果 不一样，则需要
    string address(addr);
    IpAddrToJion.emplace(address);
    if(udpForSd)
    {
        if(!udpForSd->jionMulticast(address))
            return UDP_JOIN_MULTICAST_FAIL;
    }
    ProvideServiceEntryInfo* newEntry(new ProvideServiceEntryInfo);
    newEntry->type=OFFERSERVICE;
    newEntry->serviceId=serviceInfo.serviceId;
    newEntry->majorVersion=serviceInfo.majorVersion;
    newEntry->minVersion=serviceInfo.minorVersion;
    newEntry->ttlTime.ttlRaw.ttl=serviceInfo.ttl;
    newEntry->instanceId=serviceInfo.instanceId;
    newEntry->OfferSdAddress=address;
    newEntry->OfferSdTargetPort=targetPort;
    newEntry->transProtocol=type;
    if(optionIp)
    {
        newEntry->userOptionIp.reset(new UsedOptionIp{optionIp->family,string(optionIp->IpString)});
    }
    //添加事件和值
    for(auto i=0;i<serviceInfo.fieldNumber;i++){
        PFieldParamitServer pa(new FieldParamitForServer);
        pa->fieldName=string(serviceInfo.field[i].fieldName);
        pa->fieldValue=makeByteArrFromFieldValue(serviceInfo.field[i].fieldValue);
        pa->notifierId=serviceInfo.field[i].fieldFunction.notify;
        if(serviceInfo.field[i].fieldFunction.getter!=65535)
            newEntry->getterValueMap[serviceInfo.field[i].fieldFunction.getter]=pa;
        if(serviceInfo.field[i].fieldFunction.setter!=65535)
            newEntry->setterValueMap[serviceInfo.field[i].fieldFunction.setter]=pa;
        if(serviceInfo.field[i].fieldFunction.notify!=65535)
            newEntry->notifierValueMap[pa->fieldName]=pa;
    }

    //添加通知事件和事件组对应关系
    for(auto i=0;i<serviceInfo.eventGroupNumber;i++){
        auto & group=serviceInfo.eventGroup[i];
        for(auto g=0;g<group.idNumber;g++)
        {
            newEntry->eventGroups[group.eventGroupId].emplace(group.notifierId[g]);
            newEntry->eventOfGroup[group.notifierId[g]].emplace(group.eventGroupId);
        }
    }

    //添加method列表
    for(uint32_t i=0;i<serviceInfo.methodIdNumber;i++){
        newEntry->MethodCallRunParamitMap.insert(std::make_pair(serviceInfo.methodId[i],ServerMethodCallForClient()));
    }

    unique_lock<shared_mutex> lock(sdMutex);
    someIpSd.entryes.offerService[serviceInfo.serviceId]=ProviceServiceEntry(newEntry);
    return SOMEIP_SUCCESS;
}

void SomeIpManager::removeOfferService(const ServiceId &serviceId)
{
    unique_lock<shared_mutex> lock(sdMutex);
    someIpSd.entryes.offerService.erase(serviceId);
}

int SomeIpManager::addRequestServiceInfo(const RequiredServiceInfo &required, const char *addr,uint16_t targetSdPort,const EndPoint* ipAddr)
{
    string address(addr);
    IpAddrToJion.emplace(address);
    if(udpForSd)
    {
        if(!udpForSd->jionMulticast(address))
            return UDP_JOIN_MULTICAST_FAIL;
    }

    RequiredServiceEventEntryInfo* info=new  RequiredServiceEventEntryInfo();
    info->type=FINDSERVICE;
    info->serviceId=required.serviceId;
    info->instanceId=required.instanceId;
    info->eventGroupIdsToSubscript=vector<EventGroupId>(required.groupToSubscript.eventGroupId,required.groupToSubscript.eventGroupId+required.groupToSubscript.eventGroupNum);
    info->majorVersion=required.majorVersion;
    info->ttlTime.ttlRaw.ttl=required.ttl;
    info->flags.flag.initialDataRequestFlag=required.groupToSubscript.initialData;
    info->flags.flag.counter=0;
    info->flags.flag.reserved2=0;
    info->isReliable=required.groupToSubscript.isReliable;
    info->subscritptWhenFound=required.groupToSubscript.subscritptWhenFound;
    info->RequiredSdAddress=address;
    info->RequiredSdTargetPort=targetSdPort;
    //添加事件和值
    for(auto i=0;i<required.fieldNumber;i++){
        PFieldParamitClient pa(new FieldParamitForClient);
        pa->fieldName=string(required.field[i].fieldName);
        pa->fieldValue=makeByteArrFromFieldValue(required.field[i].fieldValue);
        pa->setterId=required.field[i].fieldFunction.setter;
        pa->getterId=required.field[i].fieldFunction.getter;

        if(required.field[i].fieldFunction.notify!=65535)
            info->notifierValueMap[required.field[i].fieldFunction.notify]=pa;
        if(required.field[i].fieldFunction.getter!=65535)
            info->getterValueMap[required.field[i].fieldFunction.getter]=pa;
        if(required.field[i].fieldFunction.setter!=65535)
            info->setterValueMap[required.field[i].fieldFunction.setter]=pa;
    }

    if(ipAddr)
    {
        info->userOptionIp.reset(new UsedOptionIp);
        info->userOptionIp->ipAddr=string(ipAddr->IpString);
        info->userOptionIp->family=ipAddr->family;
    }

    unique_lock<shared_mutex> lock(sdMutex);
    someIpSd.entryes.findService[required.serviceId]=RequiredServiceEntry(info);
    return SOMEIP_SUCCESS;

}

void SomeIpManager::removeRequestService(const ServiceId &e)
{
    unique_lock<shared_mutex> lock(sdMutex);
    someIpSd.entryes.findService.erase(e);
}

int SomeIpManager::getEventGroupsHasBeenSubscripted(const ServiceId &e, vector<EventGroupId> &ids)
{
    try{
        auto service=someIpSd.entryes.findService.at(e);
        ids=service->eventGroupIdsToSubscript;
        return SOMEIP_SUCCESS;
    }
    catch(std::out_of_range){
        return SERVICE_NOT_FOUND;
    }
}

int SomeIpManager::startSomeIp()
{
    if(someIpRunning)
        return 0;
    someIpRunning=true;
    sendSdThread=thread(&SomeIpManager::sendSdData,this,sdMinCycle,sdMaxCycle);
    return 0;
}

void SomeIpManager::stopSomeIp()
{
    if(someIpRunning)
    {
        someIpRunning=false;
        condition.notify_all();
        if(sendSdThread.joinable())
            sendSdThread.join();
//        cout<<"stop sd udp"<<endl;
    }
    //关闭socket
    stopTcpServer();
    udpForSd.reset();
    if(tcpServerThread.joinable())
        tcpServerThread.join();

    UdpForSendServiceDataEndPoint.reset();
    EventGroupSubcriptedMap.clear();
    TcpPointJustCreatByClient.clear();
}

int SomeIpManager::callServiceMethod(ServiceId serviceId, MethodId methodId, const FieldValue *paramit,bool needResp)
{
    try{
//        std::cout << "service=someIpSd.entryes.findService.at(serviceId)" << serviceId << endl;
        auto& service=someIpSd.entryes.findService.at(serviceId);
        return service->sendRemoteCallMethod(methodId,paramit,needResp);
    }
    catch(std::out_of_range){
        return SERVICE_NOT_FOUND;
    }
}

int SomeIpManager::setServiceMethodCallRunObj(ServiceId serviceId, MethodId methodId, MethodCallRunObj obj)
{
    try{
        auto service= someIpSd.entryes.offerService.at(serviceId);
        service->setServiceMethodCallRunObj(methodId,obj);
        return SOMEIP_SUCCESS;
    }
    catch(std::out_of_range)
    {
        return SERVICE_NOT_FOUND;
    }
}

int SomeIpManager::getServiceRole(ServiceId serviceId, ServiceRole *role)
{
    if(someIpSd.entryes.offerService.find(serviceId)!=someIpSd.entryes.offerService.end())
    {
        *role=OFFER;
        return SOMEIP_SUCCESS;
    }
    if(someIpSd.entryes.findService.find(serviceId)!=someIpSd.entryes.findService.end())
    {
        *role=CUSTOMER;
        return SOMEIP_SUCCESS;
    }

    return SERVICE_NOT_FOUND;
}

int SomeIpManager::readLastCallInfomation(ServiceId serviceId, MethodId methodId, FieldValue *in, FieldValue *out, char *returnCode)
{
    try{
        auto& service=someIpSd.entryes.findService.at(serviceId);
        return service->readLastMethodCallInfo(methodId,*in,*out,*returnCode);

    }
    catch(std::out_of_range){
        try{
            auto& offer=someIpSd.entryes.offerService.at(serviceId);
            return offer->readLastMethodCallInfo(methodId,*in,*out,*returnCode);
        }
        catch(std::out_of_range)
        {
            return SERVICE_NOT_FOUND;
        }
    }
}

int SomeIpManager::readServiceFieldValue(ServiceId serviceId, const char *fieldName, FieldValue &value)
{
    try{
        auto& offer=someIpSd.entryes.offerService.at(serviceId);
        return offer->getEventValuePhy(fieldName,value);
    }
    catch(std::out_of_range){
        try{
            auto& required=someIpSd.entryes.findService.at(serviceId);
            return required->getEventValuePhy(fieldName,value);
        }
        catch(std::out_of_range){
            return SERVICE_NOT_FOUND;
        }
    }

}

int SomeIpManager::setServiceFieldValue(ServiceId serviceId, const char *fieldName, const FieldValue &value)
{
    try{
        auto& offer=someIpSd.entryes.offerService.at(serviceId);
        return offer->setEventValuePhy(fieldName,value);
    }
    catch(std::out_of_range){
        try{
            auto& required=someIpSd.entryes.findService.at(serviceId);
            return required->setEventValuePhy(fieldName,value);
        }
        catch(std::out_of_range){
            return SERVICE_NOT_FOUND;
        }
    }
}

void SomeIpManager::setServiceMethodCallCallBackObj(FiedValueCallBackObj obj)
{
    methodCallCallback=obj;
    return;
}

void SomeIpManager::setServiceMethodCallRespCallBackObj(MethodCallRespCallbackObj obj)
{
    methodCallRespCallback=obj;
    return;
}

void SomeIpManager::notifierMethodCallRespToUser(const uint16_t &serviceId, const MethodId &eventId, const FieldValue & v, char returnCode)
{
    if(methodCallRespCallback)
        methodCallRespCallback(serviceId,eventId,&v,returnCode);
}


PComEndPiont SomeIpManager::makeCommunicationEndPoint(POption serverOption)
{
     return creatEndPointIfNeed(serverOption);
}

PComEndPiont SomeIpManager::checkCommunicationEndPoint(uint32_t eventInfo, POption clientOption)
{
    {
        std::unique_lock<shared_mutex> lock(EventGroupSubcriptedMapMutex);
        auto& vec=EventGroupSubcriptedMap[eventInfo];
        for(auto& ep:vec)
        {
            if(*ep.first==*clientOption) //之前已经定阅过
                return ep.second;
        }
        //没找到，可能之前用其他服务建立过连接
        for(auto &val:EventGroupSubcriptedMap)
        {
            for(auto& op:val.second)
            {
                if(*op.first==*clientOption&&op.second->isValid())//已经建立过端点
                {
                    EventGroupSubcriptedMap[eventInfo].emplace_back(std::make_pair(op.first,op.second));
                    return  op.second;
                }
            }
        }
    }

    {
        std::unique_lock<shared_mutex> lock(TcpPointCreatMutex);
        //理论上这时候应该建立TCP连接了
        for(auto iter=TcpPointJustCreatByClient.begin();iter!=TcpPointJustCreatByClient.end();iter++){
            if(*iter->first==*clientOption)
            {
                auto p=iter->second;
                std::unique_lock<shared_mutex> lock(EventGroupSubcriptedMapMutex);
                EventGroupSubcriptedMap[eventInfo].emplace_back(make_pair(iter->first,iter->second));
                TcpPointJustCreatByClient.erase(iter);
                return p;
            }
        }
    }

    return nullptr;
}

void SomeIpManager::sendSdData(int mincycle, int maxCycle)
{
    int currentCycle=0;
    while(1){
        if(!someIpRunning)
            break;
        //通知应用层刷新服务状态
        if(subscriptCallback)
        {
            vector<SubscriptState> offers;
            vector<SubscriptState> reqs;
            flushSubscriptState(offers,reqs);
            subscriptCallback(offers.data(),offers.size(),reqs.data(),reqs.size());
        }
        AllSdMsg arr;
        {
         shared_lock<shared_mutex> lock(sdMutex);
         arr=someIpSd.makeSdMessage();
        }

        if(arr.empty()){ //没有需要发现或者提供的服务
            mutex mtx;
            unique_lock<mutex> lock(mtx);
            condition.wait_for(lock,chrono::milliseconds(500));
            continue;
        }

        for(auto& msg:arr)
        {
            struct sockaddr_in remote_addr;
            memset(&remote_addr,0,sizeof(remote_addr));
            remote_addr.sin_family=AF_INET;
            remote_addr.sin_addr.s_addr=inet_addr(msg.first.c_str());
            remote_addr.sin_port=htons(msg.second.first);
            size_t len= udpForSd->writeUdpData(msg.second.second,&remote_addr);
            if(len<arr.size())
            {
                perror("udo write short than need!");
            }
        }

        if(currentCycle==0)
        {
            mutex mtx;
            unique_lock<mutex> lock(mtx);
            condition.wait_for(lock,chrono::milliseconds(mincycle));
            if(!someIpRunning)
                break;
            currentCycle+=mincycle;
        }
        else
        {
            mutex mtx;
            unique_lock<mutex> lock(mtx);
            condition.wait_for(lock,chrono::milliseconds(currentCycle));
            if(!someIpRunning)
                break;
            currentCycle*=2;
            if(currentCycle>maxCycle)
                currentCycle=maxCycle;
        }
    }
}

void SomeIpManager::analysisSomeIpSdData(ByteArray &data, const string& addr,int port)
{

    SomeIpMessageHead msgHead;
    ByteArray e2e,msgData;

    vector<PSomeIpSd> SdList;
    while(decodeSomeIpMessageFromRaw(data,msgHead,e2e,msgData))
    {
        if(msgHead.serviceId==0xffff&&msgHead.methodId==0x8100)//SD数据
        {
            if(msgData.size()<8) //SD数据至少要有8字节
                continue;
            PSomeIpSd SdData(new SomeIpSd(msgHead));
            SdData->deCodeSdDataFromRaw(msgData);
            SdList.emplace_back(std::move(SdData));
        }

    }

    dealSdEntried(SdList,addr,port);
}

ByteArray SomeIpManager::clientCallMethodNoParamit(const SomeIpMessageHead &head,SomeIpReturnCode& returnCode)
{
    try{
        ByteArray arr;
        someIpSd.entryes.offerService.at(head.serviceId)->clientCallMethodWithNoParamit(head.methodId,arr,returnCode);
        return arr;
    }
    catch(std::out_of_range)
    {
        cerr<<"get event value error,no Service Serverd"<<endl;
        returnCode=E_UNKNOWN_SERVICE;
        return ByteArray();
    }

}

ByteArray SomeIpManager::clientCallMethodWithParamit(const SomeIpMessageHead &head, ByteArray &in, SomeIpReturnCode& rcode)
{
    try{
        auto& service=someIpSd.entryes.offerService.at(head.serviceId);
        ByteArray ret;
        service->clientCallMethodWithParamit(head.methodId,in,ret,rcode);
        return ret;
    }
    catch(std::out_of_range)
    {
        cerr<<"Set event value error!no Service Serverd"<<endl;
        rcode=E_UNKNOWN_SERVICE;
        return ByteArray();
    }
}

void SomeIpManager::ServerRespForMethodCall(const SomeIpMessageHead &head, ByteArray &result)
{
    try{
        someIpSd.entryes.findService.at(head.serviceId)->dealMethodCallResp(head.methodId,result,head.returnCode);
        return;
    }
    catch(std::out_of_range)
    {
        cerr<<"no Service Serverd"<<endl;
    }
    return;
}

void SomeIpManager::ServerNotifierEventData(const SomeIpMessageHead &head, ByteArray &data)
{
        try{
            someIpSd.entryes.findService.at(head.serviceId)->setEventValueByNotifier(head.methodId&0x7fff,data);
            return;
        }
        catch(std::out_of_range)
        {
            cerr<<"no Service Serverd"<<endl;
        }
    return;
}

vector<ByteArray> SomeIpManager::makeNotifierDataMsg(ServiceId sid, MethodId mid, uint8_t serviceversion, ByteArray &data, bool isTcp)
{
    vector<ByteArray> ret;
    SomeIpMessageHead msg;
    msg.serviceId=sid;
    msg.methodId=mid|0x8000;
    msg.clientId=someIpSd.getHead().clientId;
    msg.sessionId=0;
    msg.protocolVersion=SOMEIP_VERSION;
    msg.interfaceVersion=serviceversion;
    msg.messageType=NOTIFYCATION;
    msg.returnCode=0;
    return msg.encodeSomeIpMsgData(data,isTcp);
}

vector<ByteArray> SomeIpManager::makeSetterDataMsg(ServiceId sid, MethodId mid, uint8_t serviceversion, ByteArray& data, bool needResponse, bool isTcp)
{
    SomeIpMessageHead msg;
    msg.serviceId=sid;
    msg.methodId=mid;
    msg.clientId=someIpSd.getHead().clientId;
    msg.sessionId=0;
    msg.protocolVersion=SOMEIP_VERSION;
    msg.interfaceVersion=serviceversion;
    if(needResponse)
        msg.messageType=REQUEST;
    else
        msg.messageType=REQUEST_NO_RETURN;
    msg.returnCode=0;
    return msg.encodeSomeIpMsgData(data,isTcp);
}

vector<ByteArray> SomeIpManager::makeGetterDataMsg(ServiceId sid, MethodId mid,uint8_t serviceVersion)
{
    SomeIpMessageHead msg;
    msg.serviceId=sid;
    msg.methodId=mid;
    msg.clientId=someIpSd.getHead().clientId;
    msg.sessionId=0;
    msg.protocolVersion=SOMEIP_VERSION;
    msg.interfaceVersion=serviceVersion;
    msg.messageType=REQUEST;
    msg.returnCode=0;
    ByteArray arr;
    return msg.encodeSomeIpMsgData(arr,false);
}

void SomeIpManager::setSomeipRawDataRecvCb(EthRawDataCallbackObj cb)
{
    RawDataCallBack=cb;
}

PSdEntryBase makeEntryFromRaw(ByteArray& raw){
    DataStream stream(raw);
    uint8_t type;
    stream>>type;
    if(type==FINDSERVICE)
    {
        RequiredServiceEventEntryInfo* entry(new RequiredServiceEventEntryInfo);
        entry->type=(ServiceEntryType)type;
        stream>>entry->optionRefer.option1index;
        stream>>entry->optionRefer.option2index;
        stream>>entry->optionRefer.numberOfOpts.numberOfOptByte;
        stream>>entry->serviceId;
        stream>>entry->instanceId;
        stream>>entry->majorVersion;
        ByteArray ttl(3,'\0');
        stream>>ttl;
        std::reverse(ttl.begin(),ttl.end());
        entry->ttlTime.ttlInt=0;
        memcpy(entry->ttlTime.ttlBytes,ttl.data(),3);
        stream>>entry->minVersion;
        return PSdEntryBase(entry);
    }
    else if(type==OFFERSERVICE)
    {
        ProvideServiceEntryInfo* entry(new ProvideServiceEntryInfo);
        entry->type=(ServiceEntryType)type;
        stream>>entry->optionRefer.option1index;
        stream>>entry->optionRefer.option2index;
        stream>>entry->optionRefer.numberOfOpts.numberOfOptByte;
        stream>>entry->serviceId;
        stream>>entry->instanceId;
        stream>>entry->majorVersion;
        ByteArray ttl(3,'\0');
        stream>>ttl;
        std::reverse(ttl.begin(),ttl.end());
        entry->ttlTime.ttlInt=0;
        memcpy(entry->ttlTime.ttlBytes,ttl.data(),3);
        stream>>entry->minVersion;
        return   PSdEntryBase(entry);
    }
    else if(type==SUBSCRIBE_EVENTGROUP||type==SUBSCRIBE_ACK)
    {
        SubcriptServiceEventEntryInfo* entry(new SubcriptServiceEventEntryInfo);
        entry->type=(ServiceEntryType)type;
        stream>>entry->optionRefer.option1index;
        stream>>entry->optionRefer.option2index;
        stream>>entry->optionRefer.numberOfOpts.numberOfOptByte;
        stream>>entry->serviceId;
        stream>>entry->instanceId;
        stream>>entry->majorVersion;
        ByteArray ttl(3,'\0');
        stream>>ttl;
        std::reverse(ttl.begin(),ttl.end());
        entry->ttlTime.ttlInt=0;
        memcpy(entry->ttlTime.ttlBytes,ttl.data(),3);
        stream>>entry->reserved;
        stream>>entry->flags.flagsRaw;
        stream>>entry->eventGroupIdToSubscript;
        return PSdEntryBase(entry);
    }
    return nullptr;
}

void parseEntryData(ByteArray& data,std::vector<PSdEntryBase>& vec){
    DataStream stream(data);
    while(stream.leftSize()>=SDEntrySize){
        ByteArray arr(SDEntrySize,'\0');
        stream>>arr;
        PSdEntryBase entry= makeEntryFromRaw(arr);
        if(entry)
            vec.emplace_back(entry);
    }
}
void parseOptionData(ByteArray& data,std::vector<POption>& vec)
{
    while(data.size()>=3)
    {
    DataStream stream(data);
    uint16_t len;
    stream>>len;
    uint8_t type;
    stream>>type;
    if(stream.leftSize()<len)
        return;
    auto p=creatOptionFromRaw(OptionType(type),data);
    if(p)
    {
        p->len=len;
        vec.emplace_back(p);
    }
    }
}

void parseSdEntiesData(ByteArray& data ,SomeIpSdData& sd){
    DataStream stream(data);
    stream>>sd.flags.flagByte;
    char reserved;
    stream>> reserved;
    stream>> reserved;
    stream>> reserved;

    stream>>sd.entriesLenth;
    ByteArray entryData(sd.entriesLenth,'\0');
    stream>>entryData;
    //解析entry数据
    parseEntryData(entryData,sd.SdEntries);

    stream>>sd.optionLenth;
    ByteArray OptionData(sd.optionLenth,'\0');
    stream>>OptionData;
    parseOptionData(OptionData,sd.SdOptions);

}

void SomeIpManager::parseSomeIpRawData(ByteArray &data, SomeIpRawDataParsedVec &result)
{
    SomeIpMessageHead head;
    ByteArray msgData,e2e;
    while(decodeSomeIpMessageFromRaw(data,head,e2e,msgData)){
        result.emplace_back(std::make_unique<SomeIpRawDataParsed>());
        result.back()->head=head;
        result.back()->msgData=msgData;
        if(head.serviceId==0xffff&&head.methodId==0x8100)//SD数据
        {
            if(msgData.size()<8) //SD数据至少要有8字节
                continue;
            parseSdEntiesData(msgData,result.back()->sdData);
        }
    }
}

void SomeIpManager::doSomethingWhendFirstConn()
{
    std::unique_lock<std::mutex> lock(initMutex);
    if(!SendEnable) //在非堵塞线程中已经执行了软件关闭动作了
        return;
    ByteArray dataToTx;
    ByteArray dt(1,1);
    m_EngConnect->makeIengineFuncData(IEngineConnect::SetWorkMode,dataToTx,dt);
    dt.clear();
    IengineCommProtocol::packDataToEngine(dataToTx,dt);
    m_EngConnect->writeData(dt);
    m_EngConnect->startRead();
}

void SomeIpManager::doSomethingWhendReConn()
{
    ByteArray dataToTx;
    ByteArray dt(1,1);
    m_EngConnect->makeIengineFuncData(IEngineConnect::SetWorkMode,dataToTx,dt);
    dt.clear();
    IengineCommProtocol::packDataToEngine(dataToTx,dt);
    m_EngConnect->writeData(dt);
}

void SomeIpManager::closeIengineComm()
{
    if(m_EngConnect)
    {
        {
            std::unique_lock<std::mutex> lock(initMutex);
            SendEnable=false;
        }
        m_EngConnect->stopRead();
    }
}

int SomeIpManager::sendSomeIpDataToIengine(const EthRawData *data)
{
    if(!m_EngConnect)
    {
        m_EngConnect=new IEngineConnect(this);
        while(m_EngConnect->getConnectState()==IEngineConnect::ConnectNotStart)
            std::this_thread::yield();
    }

    if(m_EngConnect->getConnectState()!=IEngineConnect::ConnectSuccess)
        return CONNECT_TO_IENGINE_FAIL;
    ByteArray raw((char*)data,(char*)data+sizeof(EthRawData)+data->dataLeng);
    ByteArray dataToTx;
    m_EngConnect->makeIengineFuncData(IEngineConnect::SomeIpData,dataToTx,raw);
    raw.clear();
    IengineCommProtocol::packDataToEngine(dataToTx,raw);
    m_EngConnect->writeData(raw);
    return SOMEIP_SUCCESS;
}

void SomeIpManager::setSubscriptCb(SubscripteStateCallbackObj cb)
{
    subscriptCallback=cb;
}

int SomeIpManager::getSubcriptState(SubscriptState *OffersState, int* OffersStateNumber, SubscriptState *requiresState, int* requiresNumber)
{
    if(*OffersStateNumber>=someIpSd.entryes.offerService.size()&&*requiresNumber>=someIpSd.entryes.findService.size())
    {
        vector<SubscriptState> offers;
        vector<SubscriptState> reqs;
        flushSubscriptState(offers,reqs);
        *OffersStateNumber=offers.size();
        *requiresNumber=reqs.size();
        memcpy((void*)OffersState,offers.data(),sizeof(SubscriptState)*offers.size());
        memcpy((void*)requiresState,reqs.data(),sizeof(SubscriptState)*reqs.size());
        return SOMEIP_SUCCESS;
    }
    return NEED_MORE_SPACE;
}

string SomeIpManager::getSdMultcastAddr() const
{
    if(!udpForSd)
        return "";
    auto& addrs=udpForSd->getSdAddrs();
    string ret;
    for(auto& str:addrs){
        if(!ret.empty())
            ret.append(",");
        ret.append(str);
    }
    return ret;
}

bool SomeIpManager::AddNewSdMultiAddr(const string &addr)
{
    return udpForSd->jionMulticast(addr);
}

int SomeIpManager::getNotifyService(ServiceNotify *offerServices, uint32_t *offerNumber, ServiceNotify *findServices, uint32_t *findNumber)
{
    if(*offerNumber<OfferServiceNotify.size()||*findNumber<requiredServiceNotify.size())
        return NEED_MORE_SPACE;
    int i=0;
    for(auto & offer:OfferServiceNotify)
    {
        vector<string> list;
        Stringsplit(offer,"_",list);
        offerServices[i].serviceId= atoi(list.at(0).c_str());
        offerServices[i].instanceId=atoi(list.at(1).c_str());
        offerServices[i].majorVersion=atoi(list.at(2).c_str());
        offerServices[i].minorVersion=atoi(list.at(3).c_str());
        i++;
    }
    i=0;
    for(auto & find:requiredServiceNotify)
    {
        vector<string> list;
        Stringsplit(find,"_",list);
        findServices[i].serviceId= atoi(list.at(0).c_str());
        findServices[i].instanceId=atoi(list.at(1).c_str());
        findServices[i].majorVersion=atoi(list.at(2).c_str());
        findServices[i].minorVersion=atoi(list.at(3).c_str());
        i++;
    }
    *offerNumber=OfferServiceNotify.size();
    *findNumber=requiredServiceNotify.size();
    return SOMEIP_SUCCESS;
}

vector<POption> SomeIpManager::getOptionForSd(DataTransmitProtocol type, const PUsedOptionIp &userIp)
{
    vector<POption> vecOption;
    //处理选项列表
    if(type==UseUdpOrTcp)
    {
        auto option=UdpForSendServiceDataEndPoint->copyComOption();
        if(option)
        {
            if(option->type==Ipv4EndPointOption_Tp)
            {
                auto pop=static_pointer_cast<Ipv4EndPointOption>(option);
                if(userIp)
                    pop->ipV4Addr=getIp4FromString(userIp->ipAddr);
            }
            if(option->type==Ipv6EndPointOption_Tp)
            {
                auto pop=static_pointer_cast<Ipv6EndPointOption>(option);
                //ipv6待添加
            }
            vecOption.emplace_back(option);
        }

    //生成TCP option
        Ipv4EndPointOption* op=new Ipv4EndPointOption();
        op->L4Protocol=0x06;
        if(!userIp)
            op->ipV4Addr=getIp4FromString(interFaceIp.c_str());
        else
            op->ipV4Addr=getIp4FromString(userIp->ipAddr);
        op->portNumber=TcpServerPort;
        vecOption.emplace_back(op);
    }
    else if(type==UseUdpOnly)
    {
        auto option=UdpForSendServiceDataEndPoint->copyComOption();
        if(option)
        {
            if(option->type==Ipv4EndPointOption_Tp)
            {
                auto pop=static_pointer_cast<Ipv4EndPointOption>(option);
                if(userIp)
                    pop->ipV4Addr=getIp4FromString(userIp->ipAddr);
            }
            if(option->type==Ipv6EndPointOption_Tp)
            {
                auto pop=static_pointer_cast<Ipv6EndPointOption>(option);
                //ipv6待添加
            }
            vecOption.emplace_back(option);
        }
    }
    else
    {
        Ipv4EndPointOption* op=new Ipv4EndPointOption();
        op->L4Protocol=0x06;
        if(!userIp)
            op->ipV4Addr=getIp4FromString(interFaceIp.c_str());
        else
            op->ipV4Addr=getIp4FromString(userIp->ipAddr);
        op->portNumber=TcpServerPort;
        vecOption.emplace_back(POption(op));
    }
    return vecOption;
}

void SomeIpManager::startTcpServer()
{
    if(TcpServerSocket!=INVALID_SOCKET)
        return;
    TcpServerSocket=socket(AF_INET,SOCK_STREAM,0);//确定用什么协议，用tcp ip 小于0代表失败
    if(TcpServerSocket==INVALID_SOCKET)
    {
//        cout<<"Open Tcp Server fail!"<<endl;
        return;
    }

    sockaddr_in saddr; //存取ip地址，port
    saddr.sin_family=AF_INET; //tcp/ip协议
    saddr.sin_port=htons(TcpServerPort); // 统一转化为大端存储（网络默认）
    saddr.sin_addr.s_addr=htonl(0);//一个机器可能有多个ip,这里默认任意ip都可以接受

    // socket 和 端口ip等信息绑定
    if(bind(TcpServerSocket,(sockaddr*)&saddr,sizeof(saddr))!=0)
    {
//        cout<<"Bind Tcp Server fail!"<<endl;
        return;
    }

//    cout<<"Bind Tcp Server success!"<<endl;

    //开始监听
    int ret =listen(TcpServerSocket,10);
    if(ret<0)
     cout<<" Tcp Server listen fail!"<<endl;

    // int client_sock=accept(sock,0,0); //0代表不想知道对方的连接信息
    // // 会返回一个新的socket，与这个用户单独进行通信的，每一个连接都会生成一个socket
    // cout<<"client sock"<<client_sock<<endl;

    // 获取 连接客户端的ip和端口号
    auto func=[this](){
        while(true)
        {
            sockaddr_storage  caddr;//使用sockaddr_storage 可以存储Ipv4
            socklen_t len=sizeof(caddr);
//            cout<<"start accept!"<<endl;
            int client_sock=accept(TcpServerSocket,(sockaddr*)&caddr,&len);
            std::unique_lock<shared_mutex> lock(TcpPointCreatMutex);
            if(client_sock==-1)
            {
//                cout<<"Accept error!"<<WSAGetLastError()<<endl;
                break;
            }
            onTcpClientConnect(client_sock,&caddr);
        }
    };
    tcpServerThread=thread(func);
}

void SomeIpManager::stopTcpServer()
{
    closesocket(TcpServerSocket);
    TcpServerSocket=INVALID_SOCKET;
}

void SomeIpManager::onTcpClientConnect(int socket, sockaddr_storage * addr)
{
    auto p=makeTcpEndPointOfServer(socket,addr);
    if(addr->ss_family==AF_INET)
    {
        sockaddr_in* ipv4addr=reinterpret_cast<sockaddr_in*>(addr);
        unsigned short cport=ntohs(ipv4addr->sin_port);
        Ipv4EndPointOption* op(new Ipv4EndPointOption);
        op->ipV4Addr=ipv4addr->sin_addr.S_un.S_addr;
        changeEndianSelf(op->ipV4Addr);
        op->L4Protocol=0x06;
        op->portNumber=cport;
        op->type=Ipv4EndPointOption_Tp;
        op->reserved=0;
        op->reserved2=0;

        POption mop(op);

        TcpPointJustCreatByClient[mop]=p;
    }
    else
    {
        //ipv6
        sockaddr_in6* ipv6addr=reinterpret_cast<sockaddr_in6*>(addr);
        unsigned short cport=ntohs(ipv6addr->sin6_port);
        Ipv6EndPointOption* op(new Ipv6EndPointOption);
        op->ipv6Addr=ByteArray(ipv6addr->sin6_addr.u.Byte,ipv6addr->sin6_addr.u.Byte+16);
        op->L6Protocol=0x06;
        op->portNumber=cport;
        op->type=Ipv4EndPointOption_Tp;
        op->reserved=0;
        op->reserved2=0;

        POption mop(op);

        TcpPointJustCreatByClient[mop]=p;
    }

}

void SomeIpManager::creatUdpForTransferData()
{
    UdpForSendServiceDataEndPoint=makeUdpSelfEndPoint(udpDataRravellerPort);
}

bool SomeIpManager::isMultiAddr(const string &addr)
{
    string startMulti("224.0.0.0");
    string endMulti("239.255.255.255");
    return addr>=startMulti&&addr<=endMulti;
}

uint16_t SomeIpManager::getSubscriptRespSessionId(const string &addr)
{
    std::unique_lock<std::shared_mutex> lock(SbuscriptSessionIdMutex);
    try{
       return ++SbuscriptSessionId.at(addr);
    }
    catch(std::out_of_range)
    {
        SbuscriptSessionId[addr]=1;
        return 1;
    }

}

void SomeIpManager::flushSubscriptState(vector<SubscriptState> &offers, vector<SubscriptState> &requires)
{
    std::shared_lock<std::shared_mutex> lock(sdMutex);
    for(auto& offer:someIpSd.entryes.offerService){
        offers.emplace_back(SubscriptState{});
        auto& back=offers.back();
        back.serviceId=offer.first;
        vector<EventGroupId> ids;
        for(auto& states:offer.second->subscriptedTimePiontMap)
        {
            auto nowtime = std::chrono::steady_clock::now().time_since_epoch();
            auto now=std::chrono::duration_cast<std::chrono::milliseconds>(nowtime).count();

//            std::cout<<"states.second"<<states.second<<std::endl;
//            std::cout<<"offerName"<<back.serviceId;
            if(now-states.second<=6000)//3S以内
            {
                ids.emplace_back(states.first);
            }
        }
        back.state=ids.empty()?0:1;
        back.groupIdNumber=ids.size();
        memcpy(back.groupId,ids.data(),ids.size()*2);
    }

    for(auto& required:someIpSd.entryes.findService){
        requires.emplace_back(SubscriptState{});
        auto& back=requires.back();
        back.serviceId=required.first;
        vector<EventGroupId> ids;
        for(auto& states:required.second->subscriptedTimePiontMap)
        {
            auto nowtime = std::chrono::steady_clock::now().time_since_epoch();
            auto now=std::chrono::duration_cast<std::chrono::milliseconds>(nowtime).count();

            if(now-states.second<=3000)//3S以内
            {
                ids.emplace_back(states.first);
            }
        }
        back.state=ids.empty()?0:1;
        back.groupIdNumber=ids.size();
        memcpy(back.groupId,ids.data(),ids.size()*2);
    }
}

bool SomeIpManager::addNewSubcripted(uint32_t eventKey, POption option)
{
    if(option->isRelyable()) //TCP,此时必须已经建立过连接
    {
        PComEndPiont myOp=checkCommunicationEndPoint(eventKey,option);
        return myOp!=nullptr;
    }
    else
    {
        std::unique_lock<shared_mutex> lock(EventGroupSubcriptedMapMutex);
        auto& list=EventGroupSubcriptedMap[eventKey];
        for(auto &li:list)
            if(*li.first==*option) //已经订阅过了
                return true;
        //查找有无相同的option
        for(auto& vec:EventGroupSubcriptedMap)
        {
            for(auto& op:vec.second)
            {
                if(*op.first==*option) //有相同的连接
                {
                    EventGroupSubcriptedMap[eventKey].emplace_back(std::make_pair(op.first,op.second));
                    return true;
                }
            }
        }


        auto endPoint=creatEndPointIfNeed(option);
        if(endPoint)
        {
            list.emplace_back(std::make_pair(option,endPoint));
            return true;
        }
        else
            return false;
    }
}

void SomeIpManager::clientStopSubcript(uint32_t eventKey, POption option)
{
    try{
        std::unique_lock<shared_mutex> lock(EventGroupSubcriptedMapMutex);
        auto &vec=EventGroupSubcriptedMap.at(eventKey);
        for(auto iter=vec.begin();iter!=vec.end();iter++)
        {
            if(*(iter->first)==*option)
            {
                vec.erase(iter);
                return;
            }
        }
    }
    catch(std::out_of_range)
    {
        cout<<"no such option subscript!"<<endl;
    }
}

void SomeIpManager::sendNotifierDataMsg(uint32_t eventKey, uint16_t method, uint8_t serviceVersion, ByteArray data)
{
    try{
        std::shared_lock<shared_mutex> lock(EventGroupSubcriptedMapMutex);
        auto &vec=EventGroupSubcriptedMap.at(eventKey);
        if(!vec.empty())
        {
            auto servece=(eventKey>>16)&0xffff;            
            for(auto &v:vec){
                if(v.second->isTcp()){
                    auto&& arr=makeNotifierDataMsg(servece,method,serviceVersion,data,true);
                    PTcpEndPoint ep=static_pointer_cast<TcpEndPoint>(v.second);
                    for(auto& v:arr)
                        ep->writeTcpData(v);
                }
                else
                {
                    auto&& arr=makeNotifierDataMsg(servece,method,serviceVersion,data,false);
                    //Ipv4
                    if(v.first->type==Ipv4EndPointOption_Tp)
                    {
                        auto p=static_pointer_cast<Ipv4EndPointOption>(v.first);
                        if(p)
                        {
                            struct sockaddr_in addr;
                            memset(&addr,0,sizeof(addr));
                            addr.sin_family=AF_INET;
                            addr.sin_port=htons(p->portNumber);
                            auto ap=p->ipV4Addr;
                            changeEndianSelf(ap);
                            addr.sin_addr.s_addr = ap;
                            PUdpEndPoint uep=static_pointer_cast<UdpEndPoint>(v.second);
                            for(auto& v:arr)
                                uep->writeUdpData(v,&addr);
                        }
                    }
                    //Ipv6
                    if(v.first->type==Ipv6EndPointOption_Tp)
                    {

                    }
                }
            }
        }
    }
    catch(std::out_of_range){
        cerr<<"event group not subscript:"<<(eventKey&0xffff)<<endl;
    }
}


void SomeIpManager::sendNotifierDataMsgToOneSubscirptor(uint32_t eventKey,uint8_t serviceVersion, const vector<EventValuePair>& values,POption option)
{
    try{
     std::shared_lock<shared_mutex> lock(EventGroupSubcriptedMapMutex);
     auto &vec=EventGroupSubcriptedMap.at(eventKey);
        auto servece=(eventKey>>16)&0xffff;
        for(auto& v:vec){
        if(*v.first==*option)
            {
                if(v.second->isTcp()){
                ByteArray data;
                for(auto& ev:values)
                {
                    auto bytearr=ev.second;
                    auto&& arr=makeNotifierDataMsg(servece,ev.first,serviceVersion,bytearr,true);
                    for(auto& v:arr)
                        data.insert(data.end(),v.begin(),v.end());
                }
                    PTcpEndPoint ep=static_pointer_cast<TcpEndPoint>(v.second);
                    ep->writeTcpData(data);
                }
                else
                {
                    //Ipv4
                    if(v.first->type==Ipv4EndPointOption_Tp)
                    {
                        ByteArray data;
                        for(auto& ev:values)
                        {
                            auto bytearr=ev.second;
                            auto&& arr=makeNotifierDataMsg(servece,ev.first,serviceVersion,bytearr,true);
                            for(auto& v:arr)
                                data.insert(data.end(),v.begin(),v.end());
                        }
                        auto p=static_pointer_cast<Ipv4EndPointOption>(v.first);
                        if(p)
                        {
                            struct sockaddr_in addr;
                            memset(&addr,0,sizeof(addr));
                            addr.sin_family=AF_INET;
                            addr.sin_port=htons(p->portNumber);
                            auto ap=p->ipV4Addr;
                            changeEndianSelf(ap);
                            addr.sin_addr.s_addr = ap;
                            PUdpEndPoint uep=static_pointer_cast<UdpEndPoint>(v.second);
                            uep->writeUdpData(data,&addr);
                        }
                    }
                    //Ipv6
                    if(v.first->type==Ipv6EndPointOption_Tp)
                    {

                    }
                }
            }
        }
    }
    catch(std::out_of_range){
        cerr<<"no such eventKey:"<<eventKey<<endl;
    }
}

void SomeIpManager::notifierEventValueToUser(const uint16_t &serviceId, const EventId &eventId, const char *name, const FieldValue & v)
{
    if(methodCallCallback)
    {
        methodCallCallback(serviceId,eventId,&v,name) ;
    }
}


void SomeIpManager::dealSdEntried(const vector<PSomeIpSd> &list, const string& addr,int port)
{
    std::shared_lock<std::shared_mutex> lock(sdMutex);
    for(auto& sd:list)
    {
        vector<ProviceServiceEntry> servers;
        for(auto& entry:sd->entryes.findService) //对方发发现服务
        {
            /// @date: 2025.07.25 change by mahg
            /// @brief:添加可以查询当前有哪些服务功能
            auto s=std::to_string(entry.second->serviceId)+"_"+
                     std::to_string(entry.second->instanceId)+"_"+
                     std::to_string(entry.second->majorVersion)+"_"+
                     std::to_string(entry.second->minVersion);
            requiredServiceNotify.insert(s);
            //-------------------------
            auto& myService=someIpSd.entryes.offerService;
            if(myService.find(entry.first)!=myService.end())//提供此服务
            {
                auto & s=myService.at(entry.first);
                if(s->instanceId==entry.second->instanceId)
                {
                    servers.push_back(myService.at(entry.first));
                    break;
                }
            }
        }
        if(!servers.empty())
        {
            SomeIpSd sd(someIpSd.getHead());
            for(auto& e:servers)
                sd.entryes.offerService[e->serviceId]=e;
            ByteArray arr=sd.makeSdMessageForRespFind();
            writeSdData(arr,addr,port);
        }

        vector<RequiredServiceEntry> required;
        for(auto& entry:sd->entryes.offerService) //对方提供服务,我方需求服务
        {
            /// @date: 2025.07.25 change by mahg
            /// @brief:添加可以查询当前有哪些服务功能
            auto s=std::to_string(entry.second->serviceId)+"_"+
                     std::to_string(entry.second->instanceId)+"_"+
                     std::to_string(entry.second->majorVersion)+"_"+
                     std::to_string(entry.second->minVersion);
            OfferServiceNotify.insert(s);
            //---------------------

            auto& nedService=someIpSd.entryes.findService;
            if(nedService.find(entry.first)!=nedService.end()&&(nedService.at(entry.first)->instanceId==entry.second->instanceId))//需要此服务
            {
                //把对方提供服务的端点信息更新到本地发现服务的列表中
                nedService.at(entry.first)->setRemoteServerOption(entry.second->getOptions());
                nedService.at(entry.first)->findState= SERVICE_FOUND;
                if(nedService.at(entry.first)->subscritptWhenFound)
                {
                    /// @date: 2025.04.03 change by mahg
                    /// @brief:从wireshark看，设备在每次收到offer都会订阅
                    // if(nedService.at(entry.first)->subcriptState!=SUBSCRIPT_SUCCESS) //已经订阅完成就不需要再订阅了
                        required.push_back(nedService.at(entry.first));
                }
            }
        }
        if(!required.empty())
        {
          vector<SubscriptServiceEntry> subcpts;
            for(auto& requ:required)
          {
              auto op=requ->creatSubsCriptOption();
              if(!op)
                  continue;
              for(auto grouptosubs:requ->eventGroupIdsToSubscript)
              {
                  SubscriptServiceEntry sbs(new SubcriptServiceEventEntryInfo);
                  sbs->type=SUBSCRIBE_EVENTGROUP;
                  if(requ->groupSubscritState[grouptosubs]==SUBSCRIPT_SUCCESS)
                      requ->groupSubscritState[grouptosubs]=SUBSCRIPT_REPEAT;
                  else
                      requ->groupSubscritState[grouptosubs]=SUBSCRIPT_REQUEST_SEND;
                  sbs->serviceId=requ->serviceId;
                  sbs->majorVersion=requ->majorVersion;
                  sbs->ttlTime=requ->ttlTime;
                  sbs->instanceId=requ->instanceId;
                  sbs->eventGroupIdToSubscript=grouptosubs;
                  sbs->flags.flagsRaw=requ->flags.flagsRaw;
                  sbs->setOption(op);
                  subcpts.emplace_back(sbs);
              }
          }
            if(!subcpts.empty())
          {
              SomeIpSd sds(someIpSd.getHead());
              for(auto& e:subcpts)
                  sds.entryes.subscriptEvent.emplace_back(e);
              ByteArray arr=sds.makeSubscriptData();
              writeSdData(arr,addr,port);//发送订阅数据
          }
        }

        ByteArray sdResp;
        vector<EventValuePair> evalus;
        for(auto& etry:sd->entryes.subscriptEvent) //对方发订阅/取消订阅/订阅回复数据
        {
            //对方发的订阅请求          
            if(etry->type==SUBSCRIBE_EVENTGROUP)
            {
                if(etry->ttlTime.ttlRaw.ttl>0) //订阅
                {
                    auto& myEntrys=someIpSd.entryes;
                    uint8_t version=0;
                    ByteArray resp=myEntrys.makeSubcpriptRequestAck(etry,etry->flags.flag.initialDataRequestFlag,version,evalus);
                    sdResp.insert(sdResp.end(),resp.begin(),resp.end());
                    //当检测到initialflag 标志为1 时，需要立即发一个通知
                    if(!evalus.empty())
                        SomeIpMng->sendNotifierDataMsgToOneSubscirptor(makeEventKey(etry->serviceId,etry->eventGroupIdToSubscript),version,evalus,etry->getOption());
                }
                else //停止订阅
                {
                    auto& offer=someIpSd.entryes;
                    offer.stopSubcriptRequest(etry);
                }
            }

            //我方订阅，对方的回复
            if(etry->type==SUBSCRIBE_ACK)
            {
                if(etry->ttlTime.ttlRaw.ttl>0) //肯定应答
                {
                   auto& rquired=someIpSd.entryes.findService;
                    if(rquired.find(etry->serviceId)!=rquired.end()&&rquired.at(etry->serviceId)->instanceId==etry->instanceId)
                    {
                        rquired.at(etry->serviceId)->groupSubscritState[etry->eventGroupIdToSubscript]= SUBSCRIPT_SUCCESS;
                        auto tm=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();

                        rquired.at(etry->serviceId)->subscriptedTimePiontMap[etry->eventGroupIdToSubscript]=tm;
                    }
                }
                else
                { //否定应答：订阅失败
                    auto& rquired=someIpSd.entryes.findService;
                    if(rquired.find(etry->serviceId)!=rquired.end()&&rquired.at(etry->serviceId)->instanceId==etry->instanceId)
                    {
                        rquired.at(etry->serviceId)->groupSubscritState[etry->eventGroupIdToSubscript]= SUBSCRIPT_FAIL;
                        cerr<<"Subscript fail! Eventgroup Id:"<<etry->eventGroupIdToSubscript<<endl;
                    }
                }
            }
        }
        if(!sdResp.empty())
            {
            /// @date: 2025.04.17 change by mahg
            /// @brief:可能一个service 会被订阅几个事件组
            ByteArray response;
            response.emplace_back(someIpSd.entryes.flags.flagByte);
            response.emplace_back('\0'); //reserved
            response.emplace_back('\0'); //reserved
            response.emplace_back('\0'); //reserved
            uint32_t len=sdResp.size();
            auto arr=changeEndian(len);
            response.insert(response.end(),arr.begin(),arr.end());
            sdResp.insert(sdResp.begin(),response.begin(),response.end());
            // //option 0字节
            sdResp.emplace_back(0);
            sdResp.emplace_back(0);
            sdResp.emplace_back(0);
            sdResp.emplace_back(0);

            //--------------------------
                auto head=someIpSd.getHead();
                head.sessionId=getSubscriptRespSessionId(addr);
                auto resp= head.makeSomeIpSdData(sdResp);
                writeSdData(resp,addr,port);
            }
    }
}


int SomeIpManager::writeSdData(ByteArray &data, const string& addr,int port)
{
    int ret=udpForSd->writeUdpData(data,addr,port);
    if(ret==-1)
       cout<<"write SD data Error:"<<WSAGetLastError()<<endl;
    return ret;
}

PComEndPiont SomeIpManager::creatEndPointIfNeed(POption serveroption)
{
    if(serveroption->type==Ipv4EndPointOption_Tp)
    {
        auto end=static_pointer_cast<Ipv4EndPointOption>(serveroption);
        in_addr in;
        in.S_un.S_addr=end->ipV4Addr;
        changeEndianSelf(in.S_un.S_addr);
        string addr(inet_ntoa(in));
        int port=end->portNumber;
        if(end->L4Protocol==0x06)//TCP
        {
            return makeTcpClientEndPoint(addr,port);
        }
        else
        {
            //如果为组播地址，则创建新的
            if(isMultiAddr(addr.c_str()))
            {
                return makeUdpMultEndPoint(addr,port);
            }
            else
            {
                return  UdpForSendServiceDataEndPoint;
            }
        }
    }
    else //IPV6 待添加
    {
        return UdpForSendServiceDataEndPoint;
    }
}

void coutVectorData(const ByteArray &data, const string &head)
{
    std::stringstream ss;
    for(size_t i=0;i<data.size();i++)
        ss<<' '<<std::hex<<std::setfill('0')<<std::setw(2)<<(unsigned int)(unsigned char)data.at(i);
}

uint32_t makeEventKey(uint16_t serviceId, uint16_t eventGroupId)
{
    return ((uint32_t)serviceId<<16)+eventGroupId;
}


}//namespace
