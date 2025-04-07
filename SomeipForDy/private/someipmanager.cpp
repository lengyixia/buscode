#include "someipmanager.h"
#include <string>
#include <sstream>
#include <ws2tcpip.h>
#include <chrono>
#include <iostream>
#include <iomanip>
#include "ErrorDefine.h"
#include <Iphlpapi.h>


namespace DySomeIp{

PSMng SomeIpMng=nullptr;
SomeIpManager::SomeIpManager(int clientId) {
    WSADATA ws;
    WSAStartup(MAKEWORD(2, 2), &ws);
    someIpSd.entryes.flags.flagbit.reserved=0;
    someIpSd.entryes.flags.flagbit.explicitInitDataCtrFlag=0;
    someIpSd.entryes.flags.flagbit.unicastFlag=1;
    someIpSd.entryes.flags.flagbit.rebootFlag=1;

    someIpSd.setSdClientId(clientId);
}

SomeIpManager::~SomeIpManager()
{
    cout<<"start exit SomeIpManager"<<endl;
    stopSomeIp();
    cout<<"stop tcp server"<<endl;
    stopTcpServer();
    cout<<"stop tcp server"<<endl;
    if(tcpServerThread.joinable())
        tcpServerThread.join();
    cout<<"stop tcp server ok"<<endl;
    WSACleanup();
    cout<<"over exit SomeIpManager"<<endl;
}

union IpV4{
    uint8_t ip[4];
    uint32_t ipInt;
};

uint32_t getIp4FromString(const char* str){
    uint32_t ipArr[4];
    IpV4 ipv4;
    sscanf(str,"%d.%d.%d.%d",&ipArr[3],&ipArr[2],&ipArr[1],&ipArr[0]);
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


int SomeIpManager::startSomeIpNeededEndPoint(const char *netWorkInterface, int udpPort, int tcpServerPort)
{
   interFaceIp=string(netWorkInterface);
   udpDataRravellerPort=udpPort;
   TcpServerPort=tcpServerPort;

   creatUdpForTransferData();
   startTcpServer();
   return 0;
}

void SomeIpManager::addSdOptionData(const POption &optionData)
{
    unique_lock<shared_mutex> lock(sdMutex);
    someIpSd.optionList.emplace_back(optionData);
}

void SomeIpManager::addSdOptionData(POption &&optionData)
{
    unique_lock<shared_mutex> lock(sdMutex);
    someIpSd.optionList.emplace_back(optionData);
}


void SomeIpManager::addOfferService(const OfferServiceInfo &serviceInfo,UseOptionType type,const EndPoint *optionIp)
{
    ProvideServiceEntryInfo* newEntry(new ProvideServiceEntryInfo);
    newEntry->type=OFFERSERVICE;
    newEntry->serviceId=serviceInfo.serviceId;
    newEntry->majorVersion=serviceInfo.majorVersion;
    newEntry->minVersion=serviceInfo.minorVersion;
    newEntry->ttlTime.ttlRaw.ttl=serviceInfo.ttl;
    newEntry->instanceId=serviceInfo.instanceId;

    //添加事件和值
    for(auto i=0;i<serviceInfo.fieldNumber;i++){
        PFieldParamitServer pa(new FieldParamitForServer);
        pa->fieldName=string(serviceInfo.field[i].fieldName);
        pa->fieldValue.first=serviceInfo.field[i].fieldValue;
        pa->notifierId=serviceInfo.field[i].fieldFunction.notify;
        encodeVlaueToRaw(pa->fieldValue);
        if(serviceInfo.field[i].fieldFunction.getter>0)
            newEntry->eventValueMap[serviceInfo.field[i].fieldFunction.getter]=pa;
        if(serviceInfo.field[i].fieldFunction.setter>0)
            newEntry->eventValueMap[serviceInfo.field[i].fieldFunction.setter]=pa;
        if(serviceInfo.field[i].fieldFunction.notify>0)
            newEntry->eventValueMap[serviceInfo.field[i].fieldFunction.notify]=pa;
    }

    //添加通知事件和事件组对应关系
    for(auto i=0;i<serviceInfo.eventGroupNumber;i++){
        auto & group=serviceInfo.eventGroup[i];
        for(auto g=0;g<group.idNumber;g++)
            newEntry->eventOfGroup.insert(make_pair(group.notifierId[g],group.eventGroupId));
    }

    someIpSd.sdDestAddrInfo.addr=string(serviceInfo.sdAddrParamit.destSdIp);
    someIpSd.sdDestAddrInfo.port=serviceInfo.sdAddrParamit.destPort;


    //处理选项列表
    if(type==UseUdpAndTcpOption)
    {
        auto option=deaultUdpTravllerEndPoint->copyComOption();
        if(optionIp)
        {
            if(option->type==Ipv4EndPointOption_Tp)
            {
                auto pop=static_pointer_cast<Ipv4EndPointOption>(option);
                pop->ipV4Addr=getIp4FromString(optionIp->IpString);
            }
            if(option->type==Ipv6EndPointOption_Tp)
            {
                auto pop=static_pointer_cast<Ipv6EndPointOption>(option);
                //ipv6待添加
            }
            newEntry->addOption(option);
        }


        Ipv4EndPointOption* op=new Ipv4EndPointOption();
        op->L4Protocol=0x06;
        if(!optionIp)
            op->ipV4Addr=getIp4FromString(interFaceIp.c_str());
        else
            op->ipV4Addr=getIp4FromString(optionIp->IpString);
        op->portNumber=TcpServerPort;
        newEntry->addOption(POption(op));
    }
    else

    if(type==UseUdpOptionOnly)
    {
        auto option=deaultUdpTravllerEndPoint->copyComOption();
        if(optionIp)
        {
            if(option->type==Ipv4EndPointOption_Tp)
            {
                auto pop=static_pointer_cast<Ipv4EndPointOption>(option);
                pop->ipV4Addr=getIp4FromString(optionIp->IpString);
            }
            if(option->type==Ipv6EndPointOption_Tp)
            {
                auto pop=static_pointer_cast<Ipv6EndPointOption>(option);
                //ipv6待添加
            }
            newEntry->addOption(option);
        }
    }
    else
    {
        Ipv4EndPointOption* op=new Ipv4EndPointOption();
        op->L4Protocol=0x06;
        if(!optionIp)
            op->ipV4Addr=getIp4FromString(interFaceIp.c_str());
        else
            op->ipV4Addr=getIp4FromString(optionIp->IpString);
        op->portNumber=TcpServerPort;
        newEntry->addOption(POption(op));
    }

    unique_lock<shared_mutex> lock(sdMutex);
    someIpSd.entryes.offerService[serviceInfo.serviceId]=ProviceServiceEntry(newEntry);
}

void SomeIpManager::removeOfferService(const ServiceId &serviceId)
{
    unique_lock<shared_mutex> lock(sdMutex);
    someIpSd.entryes.offerService.erase(serviceId);
}

void SomeIpManager::addRequestServiceInfo(const RequiredServiceInfo &required,const EndPoint* ipAddr)
{
    someIpSd.sdDestAddrInfo.addr=string(required.sdAddrParamit.destSdIp);
    someIpSd.sdDestAddrInfo.port=required.sdAddrParamit.destPort;

    RequiredServiceEventEntryInfo* info=new  RequiredServiceEventEntryInfo();
    info->type=FINDSERVICE;
    info->serviceId=required.serviceId;
    info->instanceId=required.instanceId;
    info->eventGroupId=required.groupToSubscript.eventGroupId;
    info->majorVersion=required.majorVersion;
    info->ttlTime.ttlRaw.ttl=required.ttl;
    info->flags.flag.initialDataRequestFlag=required.groupToSubscript.initialData;
    info->flags.flag.counter=0;
    info->flags.flag.reserved2=0;
    info->isReliable=required.groupToSubscript.isReliable;
    info->subscritptWhenFound=required.groupToSubscript.subscritptWhenFound;

    //添加事件和值
    for(auto i=0;i<required.fieldNumber;i++){
        PFieldParamitClient pa(new FieldParamitForClient);
        pa->fieldName=string(required.field[i].fieldName);
        pa->fieldValue.first=required.field[i].fieldValue;
        pa->setterId=required.field[i].fieldFunction.setter;
        pa->getterId=required.field[i].fieldFunction.getter;
        encodeVlaueToRaw(pa->fieldValue);

        if(required.field[i].fieldFunction.notify>0)
            info->eventValueMap[required.field[i].fieldFunction.notify]=pa;
    }

    if(ipAddr)
    {
        info->endPiontIpWillUse.reset(new IpEndPoint);
        info->endPiontIpWillUse->ipAddr=string(ipAddr->IpString);
        info->endPiontIpWillUse->family=ipAddr->family;
    }

    unique_lock<shared_mutex> lock(sdMutex);
    someIpSd.entryes.findService[required.serviceId]=RequiredServiceEntry(info);

}

void SomeIpManager::removeRequestService(const ServiceId &e)
{
    unique_lock<shared_mutex> lock(sdMutex);
    someIpSd.entryes.findService.erase(e);
}


int SomeIpManager::startSomeIp()
{
    if(sdUdpServerSocket!=INVALID_SOCKET)
        return 0;
    //创建用于Sd的udp
    sdUdpServerSocket = socket(AF_INET,SOCK_DGRAM,0);
    struct sockaddr_in local_addr;
    memset(&local_addr,0,sizeof(local_addr));
    local_addr.sin_family = AF_INET;

    if(interFaceIp.empty())
        local_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    else
        local_addr.sin_addr.s_addr = inet_addr(interFaceIp.c_str());

    local_addr.sin_port = htons(someIpSd.sdDestAddrInfo.port);

    int ret = bind(sdUdpServerSocket, (struct sockaddr*)&local_addr, sizeof(local_addr));
    if(ret == -1)
    {
        cerr<<"bind sd udp failed !"<<WSAGetLastError()<<endl;
        return -3;
    }
    int ttl = 10;//如果转发的次数等于10,则不再转发
    int loop=0;
    //设置多播的TTL值
    if(setsockopt(sdUdpServerSocket, IPPROTO_IP, IP_MULTICAST_TTL, (char*)&ttl, sizeof(ttl))<0){
        perror("IP_MULTICAST_TTL");
        return -4;
    }
    //设置数据是否发送到本地回环接口
    if(setsockopt(sdUdpServerSocket, IPPROTO_IP, IP_MULTICAST_LOOP, (char*)&loop, sizeof(loop))<0){
        perror("IP_MULTICAST_LOOP");
        return -5;
    }
    struct ip_mreq mreq;
    cout<<"sd addr:"<<someIpSd.sdDestAddrInfo.addr<<endl;
    mreq.imr_multiaddr.s_addr = inet_addr(someIpSd.sdDestAddrInfo.addr.c_str());
    mreq.imr_interface.s_addr = htonl(getIp4FromString(interFaceIp.c_str()));
    ret=setsockopt(sdUdpServerSocket,IPPROTO_IP,IP_ADD_MEMBERSHIP,(char*)&mreq,sizeof(mreq));
    if(ret<0)
    {
        cerr<<"sd join multi error!"<<WSAGetLastError()<<endl;
        return -6;
    }

    //测试加入多个组播组:经测试，可以加入多个组播组
    // struct ip_mreq mreq2;
    // mreq2.imr_multiaddr.s_addr = inet_addr("227.100.205.1");
    // mreq2.imr_interface.s_addr = htonl(getIp4FromString(interFactIp.c_str()));
    // ret=setsockopt(sdUdpServerSocket,IPPROTO_IP,IP_ADD_MEMBERSHIP,(char*)&mreq2,sizeof(mreq2));
    // if(ret<0)
    // {
    //     cerr<<"test join other multi error!"<<WSAGetLastError()<<endl;
    //     return -7;
    // }

    someIpRunning=true;
    sendSdThread=thread(&SomeIpManager::sendSdData,this,someIpSd.sdDestAddrInfo.addr.c_str(),someIpSd.sdDestAddrInfo.port,sdMinCycle,sdMaxCycle);
    readSdUdpThread=thread(&SomeIpManager::readAndDealSdData,this);

    //创建用于接受TCP连接的服务器
    startTcpServer();
    //创建用于发送SomeIp数据的Udp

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
        stopSomeipSd();
        if(readSdUdpThread.joinable())
            readSdUdpThread.join();
        cout<<"stop sd udp"<<endl;

    }
}

int SomeIpManager::readServiceFieldValue(ServiceId serviceId, const char *fieldName, ElementValue &value)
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

int SomeIpManager::setServiceFieldValue(ServiceId serviceId, const char *fieldName, const ElementValue &value)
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

void SomeIpManager::setServiceFieldValueCallBackObj(ValueCallBackObj obj)
{
    eventValueCallback=obj;
    return;
}

int SomeIpManager::getterServiceFieldValueByObj(ServiceId serviceId, const char *fieldName, ValueCallBackObj cb)
{
    return SUCCESS;
}

PComEndPiont SomeIpManager::makeCommunicationEndPoint(uint32_t eventInfo, POption serverOption)
{

    auto& vec=EventGroupMySubcriptMap[eventInfo];
    for(auto iter=vec.begin();iter!=vec.end();iter++){
        if(*iter->first==*serverOption)
        {
            if(iter->second->isValid()) //连接可用
                return iter->second;
            else  //连接失效了
            {
                vec.erase(iter);
                break;
            }
        }
    }

    for(auto &val:EventGroupMySubcriptMap)
    {
        for(auto& op:val.second)
        {
            if(*op.first==*serverOption&&op.second->isValid())//已经建立过端点
            {
                EventGroupMySubcriptMap[eventInfo].emplace_back(std::make_pair(op.first,op.second));
                return  EventGroupMySubcriptMap[eventInfo].back().second;
            }
        }
    }

    //没找到合适的
    auto pp=creatEndPointIfNeed(serverOption);
    if(pp)
        EventGroupMySubcriptMap[eventInfo].emplace_back(make_pair(serverOption,pp));
    return pp;
}

PComEndPiont SomeIpManager::checkCommunicationEndPoint(uint32_t eventInfo, POption clientOption)
{
    //理论上这时候应该建立TCP连接了
    for(auto iter=TcpPointJustCreatByClient.begin();iter!=TcpPointJustCreatByClient.end();iter++){
        if(*iter->first==*clientOption)
        {
            auto p=iter->second;
            EventGroupSubcriptedMap[eventInfo].emplace_back(make_pair(iter->first,iter->second));
            TcpPointJustCreatByClient.erase(iter);
            return p;
        }
    }
    //没找到，可能之前建立过连接
    for(auto &val:EventGroupSubcriptedMap)
    {
        for(auto& op:val.second)
        {
            if(*op.first==*clientOption&&op.second->isValid())//已经建立过端点
            {
                EventGroupMySubcriptMap[eventInfo].emplace_back(std::make_pair(op.first,op.second));
                return  op.second;
            }
        }
    }

    return nullptr;
}

void SomeIpManager::sendSdData(const char *ip, int destPort, int mincycle, int maxCycle)
{
    struct sockaddr_in remote_addr;
    memset(&remote_addr,0,sizeof(remote_addr));
    remote_addr.sin_family=AF_INET;
    remote_addr.sin_addr.s_addr=inet_addr(ip);
    remote_addr.sin_port=htons(destPort);
    int currentCycle=0;
    while(1){
        if(!someIpRunning)
            break;
        shared_lock<shared_mutex> lock(sdMutex);
        auto arr=someIpSd.makeSdMessage();
        if(arr.empty()){ //没有需要发现或者提供的服务           
            std::this_thread::sleep_for(chrono::seconds(1));
            continue;
        }
        size_t len=sendto(sdUdpServerSocket,arr.data(),arr.size(),0,(struct sockaddr *)&remote_addr,sizeof(remote_addr));
        if(len<arr.size())
        {
            perror("udo write short than need!");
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

void SomeIpManager::readAndDealSdData()
{
    ByteArray buffer(1500,'\0');
    while(someIpRunning){
         sockaddr_in recvaddr;
         int socklen = sizeof(struct sockaddr_in);
         int ret = recvfrom(sdUdpServerSocket, buffer.data(), buffer.size(), 0,(struct sockaddr *)&recvaddr, &socklen);
         if(ret<0)
         {
           cerr<<"sd udp read error!"<<WSAGetLastError()<<endl;
           break;
         }
        ByteArray data(buffer.begin(),buffer.begin()+ret);
        string addr(inet_ntoa(recvaddr.sin_addr));

        analysisSomeIpSdData(data,addr,recvaddr.sin_port);
    }
}

void SomeIpManager::analysisSomeIpSdData(ByteArray &data, const string& addr,int port)
{
    // coutVectorData(data,"recieve sd data:");
    SomeIpMessageHead msgHead;
    ByteArray e2e,msgData;

    vector<PSomeIpSd> SdList;

    while(makeSomeIpMessageFromRaw(data,msgHead,e2e,msgData))
    {
        if(msgHead.serviceId==0xffff&&msgHead.methodId==0x8100)//SD数据
        {
            PSomeIpSd SdData(new SomeIpSd(msgHead));
            SdData->deCodeSdDataFromRaw(msgData);
            SdList.emplace_back(std::move(SdData));
        }
    }
    dealSdEntried(SdList,addr,port);
}

ByteArray SomeIpManager::getServiceEventData(const SomeIpMessageHead &head)
{
    try{
        ByteArray arr;
        someIpSd.entryes.offerService.at(head.serviceId)->getEventValue(head.methodId,arr);
        return arr;
    }
    catch(std::out_of_range)
    {
        cerr<<"get event value error,no Service Serverd"<<endl;
        return ByteArray();
    }
}

bool SomeIpManager::clientSetServiceEventData(const SomeIpMessageHead &head, ByteArray &data)
{
    try{
        return someIpSd.entryes.offerService.at(head.serviceId)->setEventValue(head.methodId,data);
    }
    catch(std::out_of_range)
    {
        cerr<<"Set event value error!no Service Serverd"<<endl;
        return false;
    }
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
        return;
    }
}

ByteArray SomeIpManager::makeNotifierDataMsg(ServiceId sid, MethodId mid, const ByteArray &data)
{
    SomeIpMessageHead msg;
    msg.serviceId=sid;
    msg.methodId=mid|0x8000;
    msg.sessInfo.clientId=someIpSd.getHead().sessInfo.clientId;
    msg.sessInfo.sessionId=++(someIpSd.getHead().sessInfo.sessionId);
    msg.protocolVersion=someIpSd.getHead().protocolVersion;
    msg.interfaceVersion=someIpSd.getHead().interfaceVersion;
    msg.messageType=NOTIFYCATION;
    msg.returnCode=0;
    return msg.makeSomeIpMsgData(ByteArray(),data);
}

ByteArray SomeIpManager::makeSetterDataMsg(ServiceId sid, MethodId mid, const ByteArray &data, bool needResponse)
{
    SomeIpMessageHead msg;
    msg.serviceId=sid;
    msg.methodId=mid;
    msg.sessInfo.clientId=someIpSd.getHead().sessInfo.clientId;
    msg.sessInfo.sessionId=++(someIpSd.getHead().sessInfo.sessionId);
    msg.protocolVersion=someIpSd.getHead().protocolVersion;
    msg.interfaceVersion=someIpSd.getHead().interfaceVersion;
    if(needResponse)
        msg.messageType=REQUEST;
    else
        msg.messageType=REQUEST_NO_RETURN;
    msg.returnCode=0;
    return msg.makeSomeIpMsgData(ByteArray(),data);
}

ByteArray SomeIpManager::makeGetterDataMsg(ServiceId sid, MethodId mid)
{
    SomeIpMessageHead msg;
    msg.serviceId=sid;
    msg.methodId=mid;
    msg.sessInfo.clientId=someIpSd.getHead().sessInfo.clientId;
    msg.sessInfo.sessionId=++(someIpSd.getHead().sessInfo.sessionId);
    msg.protocolVersion=someIpSd.getHead().protocolVersion;
    msg.interfaceVersion=someIpSd.getHead().interfaceVersion;
    msg.messageType=REQUEST;
    msg.returnCode=0;
    return msg.makeSomeIpMsgData(ByteArray(),ByteArray());
}

void SomeIpManager::startTcpServer()
{
    if(TcpServerSocket!=INVALID_SOCKET)
        return;
    TcpServerSocket=socket(AF_INET,SOCK_STREAM,0);//确定用什么协议，用tcp ip 小于0代表失败
    if(TcpServerSocket==INVALID_SOCKET)
    {
        cout<<"Open Tcp Server fail!"<<endl;
        return;
    }

    sockaddr_in saddr; //存取ip地址，port
    saddr.sin_family=AF_INET; //tcp/ip协议
    saddr.sin_port=htons(TcpServerPort); // 统一转化为大端存储（网络默认）
    saddr.sin_addr.s_addr=htonl(0);//一个机器可能有多个ip,这里默认任意ip都可以接受

    // socket 和 端口ip等信息绑定
    if(bind(TcpServerSocket,(sockaddr*)&saddr,sizeof(saddr))!=0)
    {
        cout<<"Bind Tcp Server fail!"<<endl;
        return;
    }

    cout<<"Bind Tcp Server success!"<<endl;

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
            sockaddr_in caddr;
            socklen_t len=sizeof(sockaddr_in);
            cout<<"start accept!"<<endl;
            int client_sock=accept(TcpServerSocket,(sockaddr*)&caddr,&len);
            if(client_sock==-1)
            {
                cout<<"Accept error!"<<WSAGetLastError()<<endl;
                break;
            }
            cout<<"client sock:"<<client_sock<<endl;
            string ip=inet_ntoa(caddr.sin_addr);
            cout<<"client ip:"<<ip<<endl;
            unsigned short cport=ntohs(caddr.sin_port);//把网络上转换成本地的，linux其实不需要
            cout<<"client port:"<<cport<<endl;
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

void SomeIpManager::stopSomeipSd()
{
    closesocket(sdUdpServerSocket) ;
    sdUdpServerSocket=INVALID_SOCKET;
}

void SomeIpManager::onTcpClientConnect(int socket, sockaddr_in * addr)
{
    auto p=CommunicationEndPoint::makeTcpEndPointOfServer(socket);
    unsigned short cport=ntohs(addr->sin_port);
    Ipv4EndPointOption* op(new Ipv4EndPointOption);
    op->ipV4Addr=addr->sin_addr.S_un.S_addr;
    changeEndianSelf(op->ipV4Addr);
    op->L4Protocol=0x06;
    op->portNumber=cport;
    op->type=Ipv4EndPointOption_Tp;
    op->reserved=0;
    op->reserved2=0;

    POption mop(op);
    TcpPointJustCreatByClient[mop]=p;

}

void SomeIpManager::creatUdpForTransferData()
{
    deaultUdpTravllerEndPoint=CommunicationEndPoint::makeUdpSelfEndPoint(getIp4FromString(interFaceIp.c_str()),udpDataRravellerPort);
}

bool SomeIpManager::isMultiAddr(const char *addr)
{
    return false;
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
        auto endPoint=makeCommunicationEndPoint(eventKey,option);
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
        auto &vec=EventGroupMySubcriptMap.at(eventKey);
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

void SomeIpManager::sendNotifierDataMsg(uint32_t eventKey, uint16_t method, const ByteArray &data)
{
    try{
        auto &vec=EventGroupSubcriptedMap.at(eventKey);
        if(!vec.empty())
        {
            auto servece=(eventKey>>16)&0xffff;
            auto arr=makeNotifierDataMsg(servece,method,data);
            for(auto &v:vec){
                if(v.second->isTcp()){
                    v.second->writeTcpData(arr);
                }
                else
                {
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
                            v.second->writeUdpData(arr,&addr);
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

void SomeIpManager::sendSetterDataMsg(uint32_t eventKey, uint16_t method, const ByteArray &data)
{
    try{
        auto &vec=EventGroupMySubcriptMap.at(eventKey);
        if(!vec.empty())
        {
            auto servece=(eventKey>>16)&0xffff;
            auto arr=makeSetterDataMsg(servece,method,data,true);
            for(auto &v:vec){
                if(v.second->isTcp()){
                    v.second->writeTcpData(arr);
                }
                else
                {
                    //Ipv4
                    if(v.first->type==Ipv4EndPointOption_Tp)
                    {
                        auto p=static_pointer_cast<Ipv4EndPointOption>(v.first);
                        if(p)
                        {
                            sockaddr_in addr;
                            memset(&addr,0,sizeof(addr));
                            addr.sin_family=AF_INET;
                            addr.sin_port=htons(p->portNumber);
                            auto ap=p->ipV4Addr;
                            changeEndianSelf(ap);
                            addr.sin_addr.S_un.S_addr=ap;
                            v.second->writeUdpData(arr,&addr);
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

void SomeIpManager::sendGetterDataMsg(uint32_t eventKey, uint32_t method)
{
    try{
        auto &vec=EventGroupMySubcriptMap.at(eventKey);
        if(!vec.empty())
        {
            auto servece=(eventKey>>16)&0xffff;
            auto arr=makeGetterDataMsg(servece,method);
            for(auto &v:vec){
                if(v.second->isTcp()){
                    v.second->writeTcpData(arr);
                }
                else
                {
                    //Ipv4
                    if(v.first->type==Ipv4EndPointOption_Tp)
                    {
                        auto p=static_pointer_cast<Ipv4EndPointOption>(v.first);
                        if(p)
                        {
                            sockaddr_in addr;
                            memset(&addr,0,sizeof(addr));
                            addr.sin_family=AF_INET;
                            addr.sin_port=htons(p->portNumber);
                            auto ap=p->ipV4Addr;
                            changeEndianSelf(ap);
                            addr.sin_addr.S_un.S_addr=ap;
                            v.second->writeUdpData(arr,&addr);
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

void SomeIpManager::sendNotifierDataMsgToOneSubscirptor(uint32_t eventKey, const vector<EventValuePair>& values,POption option)
{
    try{
    auto &vec=EventGroupSubcriptedMap.at(eventKey);
        auto servece=(eventKey>>16)&0xffff;
        for(auto& v:vec){
        if(*v.first==*option)
            {
                ByteArray data;
                for(auto& ev:values)
                {
                    auto arr=makeNotifierDataMsg(servece,ev.first,ev.second);
                    data.insert(data.end(),arr.begin(),arr.end());
                }

                if(v.second->isTcp()){
                    v.second->writeTcpData(data);
                }
                else
                {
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
                            v.second->writeUdpData(data,&addr);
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

void SomeIpManager::notifierEventValueToUser(const uint16_t &serviceId, const uint16_t &eventId, const char *name, const ElementValue & v)
{
    if(eventValueCallback)
    {
        eventValueCallback(serviceId,eventId,name,&v) ;
    }
}


void SomeIpManager::dealSdEntried(const vector<PSomeIpSd> &list, const string& addr,int port)
{
    for(auto& sd:list)
    {
        vector<ProviceServiceEntry> servers;
        for(auto& entry:sd->entryes.findService) //对方发发现服务
        {
            auto& myService=someIpSd.entryes.offerService;
            if(myService.find(entry.first)!=myService.end())//提供此服务
            {
                auto & s=myService.at(entry.first);
                if(s->instanceId==entry.second->instanceId)
                    servers.push_back(myService.at(entry.first));
            }
        }
        if(!servers.empty())
        {
            SomeIpSd sd(someIpSd.getHead());
            for(auto& e:servers)
                sd.entryes.offerService[e->serviceId]=e;
            ByteArray arr=sd.makeSdMessage();
            writeSdData(arr,addr,port);
        }

        vector<RequiredServiceEntry> required;
        for(auto& entry:sd->entryes.offerService) //对方提供服务,我方需求服务
        {
            auto& nedService=someIpSd.entryes.findService;
            if(nedService.find(entry.first)!=nedService.end()&&(nedService.at(entry.first)->instanceId==entry.second->instanceId))//需要此服务
            {
                //把对方提供服务的端点信息更新到本地发现服务的列表中
                nedService.at(entry.first)->setRemoteServerOption(entry.second->getOptions());

                if(nedService.at(entry.first)->subscritptWhenFound)
                {
                    if(nedService.at(entry.first)->state!=SUBSCRIPT_SUCCESS) //已经订阅完成就不需要再订阅了
                        required.push_back(nedService.at(entry.first));
                }
                else
                {
                    nedService.at(entry.first)->state= SERVICE_FOUND;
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
              SubscriptServiceEntry sbs(new SubcriptServiceEventEntryInfo);
              sbs->type=SUBSCRIBE_EVENTGROUP;
              requ->state=SUBSCRIPT_REQUEST_SEND;
              sbs->serviceId=requ->serviceId;
              sbs->majorVersion=requ->majorVersion;
              sbs->ttlTime=requ->ttlTime;
              sbs->instanceId=requ->instanceId;
              sbs->eventGroupId=requ->eventGroupId;
              sbs->flags.flagsRaw=requ->flags.flagsRaw;             
              sbs->setOption(op);
              subcpts.emplace_back(sbs);
          }
            SomeIpSd sds(someIpSd.getHead());
            for(auto& e:subcpts)
                sds.entryes.subscriptEvent[e->serviceId]=e;
            ByteArray arr=sds.makeSdMessage();
            writeSdData(arr,addr,port);//发送订阅数据
        }

        for(auto& entry:sd->entryes.subscriptEvent) //对方发订阅/取消订阅/订阅回复数据
        {
            auto& etry=entry.second;
            //对方发的订阅请求
            if(etry->type==SUBSCRIBE_EVENTGROUP)
            {
                if(etry->ttlTime.ttlRaw.ttl>0) //订阅
                {
                    auto& myEntrys=someIpSd.entryes;
                    vector<EventValuePair> evalus;
                    ByteArray resp=myEntrys.makeSubcpriptRequestAck(etry,etry->flags.flag.initialDataRequestFlag,evalus);
                    resp= someIpSd.getHead().makeSomeIpMsgData(ByteArray(),resp);
                    writeSdData(resp,addr,port);
                    //当检测到initialflag 标志为1 时，需要立即发一个通知
                    if(!evalus.empty())
                        SomeIpMng->sendNotifierDataMsgToOneSubscirptor(makeEventKey(etry->serviceId,etry->eventGroupId),evalus,etry->getOption());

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
                    if(rquired.find(entry.first)!=rquired.end()&&rquired.at(entry.first)->instanceId==entry.second->instanceId)
                        rquired.at(entry.first)->state= SUBSCRIPT_SUCCESS;
                }
                else{ //否定应答：订阅失败
                    auto& rquired=someIpSd.entryes.findService;
                    if(rquired.find(entry.first)!=rquired.end()&&rquired.at(entry.first)->instanceId==entry.second->instanceId)
                        rquired.at(entry.first)->state= INIT;
                    }
                }
            }

        }

    }


int SomeIpManager::writeSdData(ByteArray &data, const string& addr,int port)
{
    struct sockaddr_in remote_addr;
    memset(&remote_addr,0,sizeof(remote_addr));
    remote_addr.sin_family=AF_INET;
    remote_addr.sin_addr.s_addr=inet_addr(addr.c_str());
    remote_addr.sin_port=port;

   int ret=  sendto(sdUdpServerSocket,data.data(),data.size(),0,
                     (struct sockaddr *)&remote_addr,sizeof(remote_addr));
    if(ret==-1)
       cerr<<"write SD data Error:"<<WSAGetLastError()<<endl;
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
            return CommunicationEndPoint::makeTcpClientEndPoint(addr,port);
        }
        else
        {
            //如果为组播地址，则创建新的
            if(isMultiAddr(addr.c_str()))
            {
                return CommunicationEndPoint::makeUdpMultEndPoint(addr,port);
            }
            else
            {
                return  deaultUdpTravllerEndPoint;
            }
        }
    }
    else //IPV6 待添加
    {
        return deaultUdpTravllerEndPoint;
    }

}

void coutVectorData(const ByteArray &data, const string &head)
{
    std::stringstream ss;
    for(size_t i=0;i<data.size();i++)
        ss<<' '<<std::hex<<std::setfill('0')<<std::setw(2)<<(unsigned int)(unsigned char)data.at(i);
    std::cout<<head<<ss.str()<<std::endl;
}

uint32_t makeEventKey(uint16_t serviceId, uint16_t eventGroupId)
{
    return ((uint32_t)serviceId<<16)+eventGroupId;
}


}//namespace
