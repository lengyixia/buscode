#include "someipsd.h"
#include "Debus_SomeIpDefine.h"
#include "datastream.h"
#include <iostream>
#include "someipmanager.h"
namespace DySomeIp{

int find(const POption& op, const vector<POption> &opList)
{
    int pos=-1;
    for(int i=0;i<opList.size();i++)
    {
        if(*op==*(opList.at(i)))
        {
            pos=i;
            break;
        }
    }
    return pos;
}

Ipv4EndPointOption::Ipv4EndPointOption(const Ipv4EndPointOption &other):OptionDataBase(other.type),
    ipV4Addr(other.ipV4Addr),L4Protocol(other.L4Protocol),portNumber(other.portNumber)
{

}

void Ipv4EndPointOption::setOptionIpAddr(const char *addr)
{
    ipV4Addr=getIp4FromString(addr);
}

ByteArray Ipv4EndPointOption::makeOptionData() const{
    ByteArray ret;
    ret.reserve(1024);
    ret.emplace_back(type);
    ret.emplace_back(reserved);
    auto arr=changeEndian(ipV4Addr);
    ret.insert(ret.end(),arr.begin(),arr.end());
    ret.emplace_back(reserved2);
    ret.emplace_back(L4Protocol);
    arr=changeEndian(portNumber);
    ret.insert(ret.end(),arr.begin(),arr.end());
    uint16_t len=ret.size()-1; //不算type字段
    arr=changeEndian(len);
    ret.insert(ret.begin(),arr.begin(),arr.end());
    return ret;
}

ByteArray Ipv6EndPointOption::makeOptionData() const{
    ByteArray ret;
    ret.reserve(1024);
    ret.emplace_back(type);
    ret.emplace_back(reserved);
    ret.insert(ret.end(),ipv6Addr.begin(),ipv6Addr.end());
    ret.emplace_back(reserved2);
    ret.emplace_back(L6Protocol);
    auto arr=changeEndian(portNumber);
    ret.insert(ret.end(),arr.begin(),arr.end());
    uint16_t len=ret.size()-1; //不算type字段
    arr=changeEndian(len);
    ret.insert(ret.begin(),arr.begin(),arr.end());
    return ret;
}

ByteArray MulticastIpv4Option::makeOptionData() const{
    ByteArray ret;
    ret.reserve(1024);
    ret.emplace_back(type);
    ret.emplace_back(reserved);
    auto arr=changeEndian(multiAddr);
    ret.insert(ret.end(),arr.begin(),arr.end());
    ret.emplace_back(reserved2);
    ret.emplace_back(L4Protocol);
    arr=changeEndian(portNumber);
    ret.insert(ret.end(),arr.begin(),arr.end());
    uint16_t len=ret.size()-1; //不算type字段
    arr=changeEndian(len);
    ret.insert(ret.begin(),arr.begin(),arr.end());
    return ret;
}

ByteArray MulticastIpv6Option::makeOptionData() const{
    ByteArray ret;
    ret.reserve(1024);
    ret.emplace_back(type);
    ret.emplace_back(reserved);
    ret.insert(ret.end(),ipv6MultiAddr.begin(),ipv6MultiAddr.end());
    ret.emplace_back(reserved2);
    ret.emplace_back(L6Protocol);
    auto arr=changeEndian(portNumber);
    ret.insert(ret.end(),arr.begin(),arr.end());
    uint16_t len=ret.size()-1; //不算type字段
    arr=changeEndian(len);
    ret.insert(ret.begin(),arr.begin(),arr.end());
    return ret;
}

ByteArray LoadBalencingOption::makeOptionData() const{
    ByteArray ret;
    ret.reserve(1024);
    ret.emplace_back(type);
    ret.emplace_back(reserved);
    auto arr=changeEndian(priority);
    ret.insert(ret.end(),arr.begin(),arr.end());
    arr=changeEndian(weight);
    ret.insert(ret.end(),arr.begin(),arr.end());
    uint16_t len=ret.size()-1; //不算type字段
    arr=changeEndian(len);
    ret.insert(ret.begin(),arr.begin(),arr.end());
    return ret;
}

ByteArray ConfigrationOption::makeOptionData() const{
    ByteArray ret;
    DataStream stream(ret);
    stream.reserve(1024);
    stream<<(char)type<<reserved;
    for(auto& str:configData)
        stream<<str;
    stream<<char('\0');

    uint16_t len=ret.size()-1; //不算type字段
    auto arr=changeEndian(len);
    ret.insert(ret.begin(),arr.begin(),arr.end());
    return ret;
}

AllSdMsg ServieEntryData::makeSDEntryData()
{
    AllSdMsg msgMap;
    for(auto& s:offerService)
    {
        if(OfferServiceOptionMap.find(s.second->OfferSdAddress)==OfferServiceOptionMap.end())
            OfferServiceOptionMap.insert(std::make_pair(s.second->OfferSdAddress,vector<POption>()));
        s.second->makeOfferEntryDataFromThis(msgMap,OfferServiceOptionMap.at(s.second->OfferSdAddress));
    }
    for(auto&s:findService)
        if(s.second->findState<=SERVICE_SERVER_STOP)
            s.second->makeFindEntryDataFromThis(msgMap);
    if(msgMap.empty())
        return msgMap;
    for(auto& msg:msgMap)
    {
        ByteArray data;
        data.reserve(8);
        data.emplace_back(flags.flagByte);
        data.emplace_back('\0'); //reserved
        data.emplace_back('\0'); //reserved
        data.emplace_back('\0'); //reserved
        auto& msgdata=msg.second.data;
        uint32_t len=msgdata.size();
        auto arr=changeEndian(len);
        data.insert(data.end(),arr.begin(),arr.end());
        msgdata.insert(msgdata.begin(),data.begin(),data.end());
    }
    return msgMap;
}

ByteArray ServieEntryData::makeSDEntryDataForRespFind(vector<POption> &optionList)
{
    ByteArray msg;
    for(auto& s:offerService)
        s.second->makeOfferEntryDataFromThis(msg,optionList);
    if(msg.empty())
        return msg;
    ByteArray data;
    data.reserve(8);
    data.emplace_back(flags.flagByte);
    data.emplace_back('\0'); //reserved
    data.emplace_back('\0'); //reserved
    data.emplace_back('\0'); //reserved
    uint32_t len=msg.size();
    auto arr=changeEndian(len);
    data.insert(data.end(),arr.begin(),arr.end());
    msg.insert(msg.begin(),data.begin(),data.end());
    return msg;
}

ByteArray ServieEntryData::makeSDDataForOneService(const ServiceId & id, vector<POption> &optionList)
{
    ByteArray data;
    data.reserve(2048);
    data.emplace_back(flags.flagByte);
    data.emplace_back('\0'); //reserved
    data.emplace_back('\0'); //reserved
    data.emplace_back('\0'); //reserved

    ByteArray serArray;
    offerService.at(id)->makeOfferEntryDataFromThis(serArray,optionList);
    uint32_t len=serArray.size();
    auto arr=changeEndian(len);
    data.insert(data.end(),arr.begin(),arr.end());
    data.insert(data.end(),serArray.begin(),serArray.end());
    return data;
}

ByteArray ServieEntryData::makeSubscriptData(vector<POption> &optionList)
{
    ByteArray serArray;
    for(auto&s:subscriptEvent)
        s->makeSubscriptEntryDataFromThis(serArray,optionList);
    if(serArray.empty())
        return ByteArray();
    ByteArray data;
    data.reserve(2048);
    data.emplace_back(flags.flagByte);
    data.emplace_back('\0'); //reserved
    data.emplace_back('\0'); //reserved
    data.emplace_back('\0'); //reserved
    uint32_t len=serArray.size();
    auto arr=changeEndian(len);
    data.insert(data.end(),arr.begin(),arr.end());
    data.insert(data.end(),serArray.begin(),serArray.end());


    return data;
}

ByteArray ServieEntryData::makeSubcpriptRequestAck(SubscriptServiceEntry& entry,bool needSendInit,uint8_t& serviceVersion,vector<EventValuePair>& evalues)
{
    //处理订阅事件
    ByteArray response;
    response.reserve(2048);
    SubcriptServiceEventEntryInfo info;
    info.type=SUBSCRIBE_ACK;
    info.serviceId=entry->serviceId;
    info.majorVersion=entry->majorVersion;
    info.instanceId=entry->instanceId;
    try{
        auto offer=offerService.at(entry->serviceId);
        serviceVersion=offer->majorVersion;
        if(offer->instanceId==entry->instanceId)
        {
            info.ttlTime.ttlRaw.ttl=0;
            auto& groups=offer->eventGroups;
            if(groups.find(entry->eventGroupIdToSubscript)!=groups.end())
                {


                    //找到group了，才把端点信息添加到列表
                    auto key=offer->makeEventKey(entry->eventGroupIdToSubscript);
                    bool state=SomeIpMng->addNewSubcripted(key,entry->getOption());
                    if(state)
                    {
                      info.ttlTime.ttlRaw.ttl=3;
                    //更新订阅时间状态
                      auto tm=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
                      offer->subscriptedTimePiontMap[entry->eventGroupIdToSubscript]=tm;
                    }
                    else  //没找到option对应的 tcp socket
                    {
                        cerr<<"opps: no tcp socket found!"<<endl;
                      info.ttlTime.ttlRaw.ttl=0;
                    }
                    if(needSendInit)//如果需要发送初始值
                    {
                        auto& es=groups.at(entry->eventGroupIdToSubscript);
                        for(auto e:es)//遍历所有事件
                        {
                            ByteArray arr;
                            SomeIpReturnCode rcode;
                            offer->getFieldNotifierValue(e,arr,rcode);
                            evalues.emplace_back(e,arr);
                        }
                    }
                }
        }
        else //没找到服务实例或者事件组
           info.ttlTime.ttlRaw.ttl=0;
    }
    catch(std::out_of_range)
    {
      info.ttlTime.ttlRaw.ttl=0;
      serviceVersion=0;
    }

    info.flags.flagsRaw=0;
    info.eventGroupIdToSubscript=entry->eventGroupIdToSubscript;
    vector<POption> unUsed;
    ByteArray serArray;
    info.makeSubscriptEntryDataFromThis(serArray,unUsed);
    response.insert(response.end(),serArray.begin(),serArray.end());
    return response;
}

void ServieEntryData::stopSubcriptRequest(SubscriptServiceEntry& entry)
{
    try{
        auto& s=offerService.at(entry->serviceId);
        s->subscriptedTimePiontMap.erase(entry->serviceId);
      auto key=s->makeEventKey(entry->eventGroupIdToSubscript);
      SomeIpMng->clientStopSubcript(key,entry->getOption());
    }
    catch(std::out_of_range){
        cerr<<"no service find to stop"<<endl;
    }
}

ByteArray ServieEntryData::getOptionData(const string &sdAdddr)
{
    ByteArray ret;
    try{
        auto& vec=OfferServiceOptionMap.at(sdAdddr);
        for(auto& op:vec){
            auto arr=op->makeOptionData();
            ret.insert(ret.end(),arr.begin(),arr.end());
        }
        return ret;
    }
    catch(std::out_of_range)
    {
        return ret;
    }

}

SomeIpSd::SomeIpSd(UINT16 clinetId):someIpMsgHead()
{
    someIpMsgHead.serviceId=0xffff;
    someIpMsgHead.methodId=0x8100;
    someIpMsgHead.clientId=clinetId;
    someIpMsgHead.sessionId=1;
    someIpMsgHead.interfaceVersion=1;
    someIpMsgHead.messageType=NOTIFYCATION;
}

SomeIpSd::SomeIpSd(const SomeIpMessageHead &head):someIpMsgHead(head)
{

}

AllSdMsg SomeIpSd::makeSdMessage(){
    auto arr=entryes.makeSDEntryData();
    if(arr.empty())
        return arr;
    for(auto& msg:arr){
        auto bytes=entryes.getOptionData(msg.first);
        auto& msgData=msg.second.data;
        if(msg.second.type) //offer 服务或者offer+find
        {
            uint32_t len=bytes.size();
            auto arr3=changeEndian(len);
            msgData.insert(msgData.end(),arr3.begin(),arr3.end());
            msgData.insert(msgData.end(),bytes.begin(),bytes.end());
        }
        else
        {
            uint32_t len=0;
            auto arr3=changeEndian(len);
            msgData.insert(msgData.end(),arr3.begin(),arr3.end());
        }
        msgData=someIpMsgHead.makeSomeIpSdData(msgData);
    }
    someIpMsgHead.sessionId++;
    return arr;
}

ByteArray SomeIpSd::makeSdMessage(const ServiceId &id)
{
    vector<POption> opList;
    auto arr=entryes.makeSDDataForOneService(id,opList);
    ByteArray arr2,arr3;
    for(auto& op:opList)
    {
        arr3=op->makeOptionData();
        arr2.insert(arr2.end(),arr3.begin(),arr3.end());
    }
    uint32_t len=arr2.size();
    arr3=changeEndian(len);

    arr.insert(arr.end(),arr3.begin(),arr3.end());
    arr.insert(arr.end(),arr2.begin(),arr2.end());
    someIpMsgHead.sessionId++;
    return someIpMsgHead.makeSomeIpSdData(arr);
}

ByteArray SomeIpSd::makeSdMessageForRespFind()
{
    auto arr=entryes.makeSDEntryDataForRespFind(optionListOfRecvSd);
    if(arr.empty())
        return arr;
    ByteArray arr2,arr3;
    for(auto& op:optionListOfRecvSd)
    {
        arr3=op->makeOptionData();
        arr2.insert(arr2.end(),arr3.begin(),arr3.end());
    }
    uint32_t len=arr2.size();
    arr3=changeEndian(len);
    arr.insert(arr.end(),arr3.begin(),arr3.end());
    arr.insert(arr.end(),arr2.begin(),arr2.end());
    arr=someIpMsgHead.makeSomeIpSdData(arr);
    return arr;
}

ByteArray SomeIpSd::makeSubscriptData()
{
    vector<POption> opList;
    auto byteArray= entryes.makeSubscriptData(opList);
    ByteArray arr2,arr3;
    for(auto& op:opList)
    {
        arr3=op->makeOptionData();
        arr2.insert(arr2.end(),arr3.begin(),arr3.end());
    }
    uint32_t len=arr2.size();
    if(len)
        arr3=changeEndian(len);
    else
        arr3.clear();

    byteArray.insert(byteArray.end(),arr3.begin(),arr3.end());
    byteArray.insert(byteArray.end(),arr2.begin(),arr2.end());
    return someIpMsgHead.makeSomeIpSdData(byteArray);
}


void SomeIpSd::setSdInterfaceVersion(int version)
{
    someIpMsgHead.interfaceVersion=version;
}


void SomeIpSd::deCodeSdDataFromRaw(ByteArray &data)
{
    DataStream stream(data);
    stream>>entryes.flags.flagByte;
    char reserved;
    stream>> reserved;
    stream>> reserved;
    stream>> reserved;

    uint32_t lenth;
    stream>>lenth;
    ByteArray entryData(lenth,'\0');
    stream>>entryData;
    stream>>lenth;
    ByteArray OptionData(lenth,'\0');
    stream>>OptionData;
    //解析Option数据
    while(decodeOptionsFromRaw(OptionData));
    coutVectorData(entryData,"Data1");
    //解析entry数据
    decodeEntrysFromRaw(entryData);

}

POption creatOptionFromRaw(OptionType tp,ByteArray &data)
{
    DataStream stream(data);
    switch (tp) {
    case ConfigOption_Tp:
    {
        ConfigrationOption* op(new ConfigrationOption);
        stream>>op->reserved;
        uint8_t len;
        stream.test(len);
        while(len)
        {
            string str;
            stream>>str;
            op->configData.emplace_back(str);
        }

        return POption(op);

    }

        break;
    case LoadBalenceOption_Tp:
    {
        LoadBalencingOption* op(new LoadBalencingOption);
        stream>>op->reserved;
        stream>>op->priority;
        stream>>op->weight;
        return POption(op);
    }
        break;
    case Ipv4EndPointOption_Tp:
    {
        Ipv4EndPointOption* op(new Ipv4EndPointOption);
        stream>>op->reserved;
        stream>>op->ipV4Addr;
        stream>>op->reserved2;
        stream>>op->L4Protocol;
        stream>>op->portNumber;
        return POption(op);
    }

        break;
    case Ipv6EndPointOption_Tp:
    {
        Ipv6EndPointOption* op(new Ipv6EndPointOption);
        stream>>op->reserved;
        op->ipv6Addr.resize(16);
        stream>>op->ipv6Addr;
        stream>>op->reserved2;
        stream>>op->L6Protocol;
        stream>>op->portNumber;
        return POption(op);
    }
        break;
    case Ipv4MultiEndPointOption_Tp:
    {
        MulticastIpv4Option* op(new MulticastIpv4Option);
        stream>>op->reserved;
        stream>>op->multiAddr;
        stream>>op->reserved2;
        stream>>op->L4Protocol;
        stream>>op->portNumber;
        return POption(op);
    }

        break;
    case Ipv6MultiEndPointOption_Tp:
    {
        MulticastIpv6Option* op(new MulticastIpv6Option);
        stream>>op->reserved;
        op->ipv6MultiAddr.resize(16);
        stream>>op->ipv6MultiAddr;
        stream>>op->reserved2;
        stream>>op->L6Protocol;
        stream>>op->portNumber;
        return POption(op);
    }

        break;
    case Ipv4SdEndPointOption_Tp:
    {
        Ipv4EndpointSdOption* op(new Ipv4EndpointSdOption);
        stream>>op->reserved;
        stream>>op->ipV4Addr;
        stream>>op->reserved2;
        stream>>op->L4Protocol;
        stream>>op->portNumber;
        return POption(op);
    }
        break;
    case Ipv6SdEndPointOption_Tp:
    {
        Ipv6EndpointSdOption* op(new Ipv6EndpointSdOption);
        stream>>op->reserved;
        op->ipv6Addr.resize(16);
        stream>>op->ipv6Addr;
        stream>>op->reserved2;
        stream>>op->L6Protocol;
        stream>>op->portNumber;
        return POption(op);
    }
        break;
    default:
        break;
    }
    return nullptr;
}


bool SomeIpSd::decodeOptionsFromRaw(ByteArray &data)
{
    if(data.size()<3)
        return false;
    DataStream stream(data);
    uint16_t len;
    stream>>len;
    uint8_t type;
    stream>>type;
    if(stream.leftSize()<len)
        return false;
    auto p=creatOptionFromRaw(OptionType(type),data);
    if(p)
    {
        p->len=len;
        optionListOfRecvSd.emplace_back(p);
    }
    return true;
}

PSdEntryBase creatEntryFromRaw(ByteArray &data,const vector<POption>& optionList){
   DataStream stream(data);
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
        cout<<"ssssss"<<optionList.size()<<" "<<(int)entry->optionRefer.option1index<<" "<<(int)entry->optionRefer.option2index<<endl;
        if(entry->optionRefer.numberOfOpts.numberOfOptByte&0xf0){           
            entry->addOption(optionList.at(entry->optionRefer.option1index));
        }
        if(entry->optionRefer.numberOfOpts.numberOfOptByte&0x0f){
            entry->addOption(optionList.at(entry->optionRefer.option2index));
        }
        cout<<"bbbbbbbbb"<<endl;
        stream>>entry->serviceId;
        stream>>entry->instanceId;
        stream>>entry->majorVersion;
        ByteArray ttl(3,'\0');       
        stream>>ttl;
        std::reverse(ttl.begin(),ttl.end());
        entry->ttlTime.ttlInt=0;
        memcpy(entry->ttlTime.ttlBytes,ttl.data(),3);
        stream>>entry->minVersion;
        cout<<"cccccccccc"<<endl;
        return   PSdEntryBase(entry);
    }
   else if(type==SUBSCRIBE_EVENTGROUP||type==SUBSCRIBE_ACK)
   {
       SubcriptServiceEventEntryInfo* entry(new SubcriptServiceEventEntryInfo);
       entry->type=(ServiceEntryType)type;
       stream>>entry->optionRefer.option1index;
       stream>>entry->optionRefer.option2index;
       stream>>entry->optionRefer.numberOfOpts.numberOfOptByte;
       if(entry->optionRefer.numberOfOpts.numberOfOptByte&0xf0){
           entry->setOption(optionList.at(entry->optionRefer.option1index));
       }
       if(entry->optionRefer.numberOfOpts.numberOfOptByte&0x0f){
           entry->setOption(optionList.at(entry->optionRefer.option2index));
       }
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

void SomeIpSd::decodeEntrysFromRaw(ByteArray &data)
{
    DataStream stream(data);
    while(stream.leftSize()>=SDEntrySize){
        ByteArray arr(SDEntrySize,'\0');
        stream>>arr;
        PSdEntryBase entry= creatEntryFromRaw(arr,optionListOfRecvSd);
        if(entry){
            if(entry->type==FINDSERVICE)
            {
                entryes.findService[entry->serviceId]=static_pointer_cast<RequiredServiceEventEntryInfo>(entry);
            }
            else
                if(entry->type==OFFERSERVICE)
            {
                entryes.offerService[entry->serviceId]= static_pointer_cast<ProvideServiceEntryInfo>(entry);
            }
            else
            {
                auto p=static_pointer_cast<SubcriptServiceEventEntryInfo>(entry);
                entryes.subscriptEvent.emplace_back(p);
            }
        }

    }

}

void ProvideServiceEntryInfo::makeOfferEntryDataFromThis(AllSdMsg &msgMap, vector<POption> &optionList)
{
    ByteArray ret;
    dealOptionData(optionList);
    ret.emplace_back(type);
    ret.emplace_back(optionRefer.option1index);
    ret.emplace_back(optionRefer.option2index);/*index1，index2*/
    ret.emplace_back(optionRefer.numberOfOpts.numberOfOptByte);//options
    auto arr=changeEndian(serviceId);
    ret.insert(ret.end(),arr.begin(),arr.end());
    arr=changeEndian(instanceId);
    ret.insert(ret.end(),arr.begin(),arr.end());
    ret.emplace_back((char)majorVersion);
    ByteArray ttl((char*)ttlTime.ttlBytes,(char*)ttlTime.ttlBytes+3);
    std::reverse(ttl.begin(),ttl.end());
    ret.insert(ret.end(),ttl.begin(),ttl.end());
    arr=changeEndian(minVersion);
    ret.insert(ret.end(),arr.begin(),arr.end());

    auto& vec=msgMap[OfferSdAddress].data;
    vec.insert(vec.end(),ret.begin(),ret.end());
    msgMap[OfferSdAddress].port=OfferSdTargetPort;
    msgMap[OfferSdAddress].type=true;
}

void ProvideServiceEntryInfo::makeOfferEntryDataFromThis(ByteArray &ret, vector<POption> &optionList)
{
    dealOptionData(optionList);
    ret.emplace_back(type);
    ret.emplace_back(optionRefer.option1index);
    ret.emplace_back(optionRefer.option2index);/*index1，index2*/
    ret.emplace_back(optionRefer.numberOfOpts.numberOfOptByte);//options
    auto arr=changeEndian(serviceId);
    ret.insert(ret.end(),arr.begin(),arr.end());
    arr=changeEndian(instanceId);
    ret.insert(ret.end(),arr.begin(),arr.end());
    ret.emplace_back((char)majorVersion);
    ByteArray ttl((char*)ttlTime.ttlBytes,(char*)ttlTime.ttlBytes+3);
    std::reverse(ttl.begin(),ttl.end());
    ret.insert(ret.end(),ttl.begin(),ttl.end());
    arr=changeEndian(minVersion);
    ret.insert(ret.end(),arr.begin(),arr.end());
}


bool ProvideServiceEntryInfo::addOption(const POption &opt)
{
    if(find(opt,m_optionList)>=0)
        return false;
    m_optionList.emplace_back(opt);
    return true;
}

void ProvideServiceEntryInfo::getFieldNotifierValue(MethodId e, ByteArray &ret, SomeIpReturnCode &rcode)
{
    for(auto &v:notifierValueMap)
    {
        if(v.second->notifierId==e)
        {
            ret=v.second->fieldValue;
            rcode=E_OK;
            return;
        }
    }
    rcode=E_UNKNOWN_METHOD;
    return;
}

void ProvideServiceEntryInfo::clientCallMethodWithNoParamit(MethodId e, ByteArray &ret, SomeIpReturnCode& rcode)
{
    try{
        auto & val=getterValueMap.at(e);
        ret=val->fieldValue;
        rcode=E_OK;
    }
    catch(std::out_of_range)
    {
        try{
            WriteLock lock(MethodCallRunMapMutex);
            auto& para=MethodCallRunParamitMap.at(e);
            auto f=para.methodCallback;
            FieldValue value;
            if(f)
                f(serviceId,e,nullptr,&value);
            ret=makeByteArrFromFieldValue(value);
            para.lastCallInfo.outParamit=ret;
            para.lastCallInfo.returnCode=E_OK;

        }
            catch(std::out_of_range)
        {
          rcode=E_UNKNOWN_METHOD;
          cerr<<"no such method find!"<<endl;
        }
    }
}

void ProvideServiceEntryInfo::clientCallMethodWithParamit(MethodId e, ByteArray &inParamit, ByteArray &ret, SomeIpReturnCode &rcode)
{
    try {
        auto& filed=setterValueMap.at(e);
        filed->fieldValue=inParamit;
        FieldValue value=makeFieldValueFromByteArr(filed->fieldValue);
        notifierEventValueToUser(serviceId,e,filed->fieldName.c_str(),value); //通知应用层

        //通知其他订阅了该事件的客户端
        auto& groups=eventOfGroup[e];
        //通知订阅了该事件的客户端
        for(auto &g:groups)
        {
            SomeIpMng->sendNotifierDataMsg(makeEventKey(g),e,majorVersion,filed->fieldValue);
        }

        rcode=E_OK;
        ret=ByteArray();
        return;
    }
    catch(std::out_of_range)
    {
        try{
            WriteLock lock(MethodCallRunMapMutex);
            auto& para=MethodCallRunParamitMap.at(e);
            auto f=para.methodCallback;
            para.lastCallInfo.inParamit=inParamit;
            FieldValue in=makeFieldValueFromByteArr(inParamit);
            FieldValue value;
            if(f)
                f(serviceId,e,&in,&value);
            ret=makeByteArrFromFieldValue(value);
            para.lastCallInfo.outParamit=ret;
            para.lastCallInfo.returnCode=E_OK;
            return;

        }
        catch(std::out_of_range){
            cerr<<"method call fail,no method found!"<<endl;
            rcode=E_UNKNOWN_METHOD;
            return;
        }
    }
}

void ProvideServiceEntryInfo::setServiceMethodCallRunObj(MethodId id, MethodCallRunObj obj)
{
    WriteLock lock(MethodCallRunMapMutex);
    ServerMethodCallForClient ssx;
    ssx.methodCallback=obj;
    MethodCallRunParamitMap[id]=ssx;
}

int ProvideServiceEntryInfo::getEventValuePhy(const char *name, FieldValue &value)
{
    string nm(name);
    if(nm.empty())
        return FUNCTION_PARAMIT_ERROR;
    try{
        auto v=notifierValueMap.at(nm);
        value=makeFieldValueFromByteArr(v->fieldValue);
        return  SOMEIP_SUCCESS;
    }
    catch(std::out_of_range)
    {
      return METHOD_NOT_FOUND;
    }
}

void ProvideServiceEntryInfo::dealOptionData(vector<POption> &optionUsedList)
{
    auto myOption=SomeIpMng->getOptionForSd(transProtocol,userOptionIp);
    if(myOption.empty())
    {
        optionRefer.option1index=0;
        optionRefer.numberOfOpts.numberOfOpt.numberOfOpt1=0;
        optionRefer.option2index=0;
        optionRefer.numberOfOpts.numberOfOpt.numberOfOpt2=0;
        return;
    }
    if(myOption.size()<2)
    {
        optionRefer.option2index=0;
        optionRefer.numberOfOpts.numberOfOpt.numberOfOpt2=0;
    }
    for(size_t i=0;i<myOption.size();i++)
    {
        switch (i) {
        case 0:
            optionRefer.numberOfOpts.numberOfOpt.numberOfOpt1=1;
            if(optionUsedList.empty())
            {
                optionUsedList.emplace_back(myOption.at(i));
                optionRefer.option1index=0;
            }
            else
            {
                int pos=find(myOption.at(i),optionUsedList);
                if(pos>=0){
                    optionRefer.option1index=pos;
                }
                else
                {
                    optionRefer.option1index=optionUsedList.size();
                    optionUsedList.emplace_back(myOption.at(i));
                }
            }
            break;
        case 1:
            optionRefer.numberOfOpts.numberOfOpt.numberOfOpt2=1;
            if(optionUsedList.empty())
            {
                optionUsedList.emplace_back(myOption.at(i));
                optionRefer.option2index=0;
            }
            else
            {
                int pos=find(myOption.at(i),optionUsedList);
                if(pos>=0){
                    optionRefer.option2index=pos;
                }
                else
                {
                    optionRefer.option2index=optionUsedList.size();
                    optionUsedList.emplace_back(myOption.at(i));
                }
            }
            break;
        default:
            break;
        }
    }
}

/*
bool decodeValueFromRawNoLock(FieldValue &field)
{
    DataStream stream(field.second);
    auto& value=field.first;
    value.clear();
    switch(value.elementType)
    {
    case E_UNKOWN_TYPE:
        return false;
    case E_BOOL:
    case E_CHAR:
    case E_UCHAR:
        stream.test(value.Data.uchData);
        break;
    case E_WORD:
    case E_UWORD:
        stream.test(value.Data.ushData);
        break;
    case E_INT:
    case E_UINT:
        stream.test(value.Data.inData);
        break;
    case E_FLOAT:
        stream.test(value.Data.flData);
        break;
    case E_LONGLONG:
    case E_ULONGLONG:
        stream.test(value.Data.ullData);
        break;
    case E_DOUBLE:
        stream.test(value.Data.dbData);
        break;
    case E_STRING:
        value.Data.stringData=(int8_t*)field.second.data();
        break;
        //在极氪看，light为结构体，数据为 长度（4字节）+结构体数据,不清楚是否为通用格式
    case E_COMPLEX_TYPE:
    case E_STRUCTURE:
    case E_VECTOR:
    case E_ARRAY:
        stream.test(value.complexDataLen);
        value.Data.complexData=(int8_t*)field.second.data()+sizeof(value.complexDataLen);
        break;
    default:
        ;

    }
    return true;
}
*/

// bool encodeVlaueToRawNoLock(FieldValue &field)
// {
//     field.second.clear();
//     DataStream stream(field.second);
//     auto& value=field.first;
//     switch (value.elementType) {
//     case E_UNKOWN_TYPE:
//         return false;
//     case E_BOOL:
//     case E_CHAR:
//     case E_UCHAR:
//         stream<<value.Data.uchData;
//         break;
//     case E_WORD:
//     case E_UWORD:
//         stream<<value.Data.ushData;
//         break;
//     case E_INT:
//     case E_UINT:
//         stream<<value.Data.inData;
//         break;
//     case E_FLOAT:
//         stream<<value.Data.flData;
//         break;
//     case E_LONGLONG:
//     case E_ULONGLONG:
//         stream<<value.Data.llData;
//         break;
//     case E_DOUBLE:
//         stream<<value.Data.dbData;
//         break;
//     case E_STRING:
//         stream<<value.Data.stringData;
//         break;
// //在极氪看，light为结构体，数据为 长度（4字节）+结构体数据,不清楚是否为通用格式
//     case E_COMPLEX_TYPE:
//     case E_STRUCTURE:
//     case E_VECTOR:
//     case E_ARRAY:
//     {
//         stream<<value.complexDataLen;
//         ByteArray dt((char*)value.Data.complexData,(char*)value.Data.complexData+value.complexDataLen);
//         stream<<dt;
//     }
//     break;
//     default:
//         break;
//     }
//     return true;
// }

void RequiredServiceEventEntryInfo::makeFindEntryDataFromThis(AllSdMsg &msgMap)
{
    ByteArray ret;
    ret.emplace_back(type);
    ret.emplace_back(optionRefer.option1index);
    ret.emplace_back(optionRefer.option2index);/*index1，index2*/
    ret.emplace_back(optionRefer.numberOfOpts.numberOfOptByte);//options
    auto arr=changeEndian(serviceId);
    ret.insert(ret.end(),arr.begin(),arr.end());
    arr=changeEndian(instanceId);
    ret.insert(ret.end(),arr.begin(),arr.end());
    ret.emplace_back((char)majorVersion);
    ByteArray ttl((char*)ttlTime.ttlBytes,(char*)ttlTime.ttlBytes+3);
    std::reverse(ttl.begin(),ttl.end());
    ret.insert(ret.end(),ttl.begin(),ttl.end());
    arr=changeEndian(minVersion);
    ret.insert(ret.end(),arr.begin(),arr.end());

    auto& vec=msgMap[RequiredSdAddress].data;
    vec.insert(vec.end(),ret.begin(),ret.end());
    msgMap[RequiredSdAddress].port=RequiredSdTargetPort;
}

void RequiredServiceEventEntryInfo::setRemoteServerOption(const vector<POption> &list){
    unique_lock<mutex> lock(remoteOptionListMutex);
    remoteServerOptionList=list;
}

POption RequiredServiceEventEntryInfo::creatSubsCriptOption()
{
    auto remoteop=getSuiltableRemoteOption(false);
    if(!remoteop)//远端提供的服务Option为空
    {
        cerr<<"The server supplyed option is empty,we wIll use UDP!"<<endl;
        return nullptr;
    }
    else
    {
        if(endPointForSubscript) //已经创建过订阅
        {
            if(endPointForSubscript->isValid())
            {
                POption option;
               option=endPointForSubscript->copyComOption();
              if(userOptionIp)
                    option->setOptionIpAddr(userOptionIp->ipAddr.c_str());
                return option;
            }
            else
                endPointForSubscript.reset();
        }

        endPointForSubscript=SomeIpMng->makeCommunicationEndPoint(remoteop);
        if(!endPointForSubscript)
        {
            return nullptr;
        }
        auto op=endPointForSubscript->copyComOption();
        if(userOptionIp)
            op->setOptionIpAddr(userOptionIp->ipAddr.c_str());
        return op;
    }
}

void RequiredServiceEventEntryInfo::setEventValueByNotifier(EventId e, ByteArray value)
{
    try{
        auto& fieldV=notifierValueMap.at(e);
        fieldV->fieldValue=value;
        FieldValue val=makeFieldValueFromByteArr(fieldV->fieldValue);
        notifierEventValueToUser((int)serviceId,e,fieldV->fieldName.c_str(),val);
    }
    catch(std::out_of_range)
    {
        cerr<<"Event Not find!"<<e<<endl;
    }
}

void RequiredServiceEventEntryInfo::dealMethodCallResp(MethodId id, const ByteArray &value, char returnCode)
{
    if(!value.empty())
    {
        WriteLock lock(MethodCallHistoryMapMutex);
        MethodCallHistory[id].outParamit=value;
        MethodCallHistory[id].returnCode=returnCode;
        auto filedvalue=makeFieldValueFromByteArr(value);
        auto iter=getterValueMap.find(id);
        if(iter!=getterValueMap.end())
        {
            if(returnCode==E_OK)
                iter->second->fieldValue=value;
            SomeIpMng->notifierMethodCallRespToUser(serviceId,id,filedvalue,returnCode,iter->second->fieldName.c_str());
        }
        else
            SomeIpMng->notifierMethodCallRespToUser(serviceId,id,filedvalue,returnCode,"");

    }
    else
    {
        WriteLock lock(MethodCallHistoryMapMutex);
        MethodCallHistory[id].outParamit=value;
        MethodCallHistory[id].returnCode=returnCode;
        auto filedvalue=makeFieldValueFromByteArr(value);
        SomeIpMng->notifierMethodCallRespToUser(serviceId,id,filedvalue,returnCode,"");
    }

}

int RequiredServiceEventEntryInfo::sendRemoteCallMethod(MethodId id, const FieldValue *value,bool needResp)
{
    ByteArray data;
    if(value)
        data=makeByteArrFromFieldValue(*value);
    WriteLock lock(MethodCallHistoryMapMutex);
    MethodCallHistory[id].inParamit=data;
    return sendMethodCallMsg(id,data,needResp);
}


int RequiredServiceEventEntryInfo::getEventValuePhy(const char *e, FieldValue &value)
{
    string name(e);
    if(name.empty())
        return FUNCTION_PARAMIT_ERROR;
    for(auto& v:notifierValueMap )
    {
        if(v.second->fieldName==name)
        {
            value=makeFieldValueFromByteArr(v.second->fieldValue);
            return SOMEIP_SUCCESS;
        }
    }
    return METHOD_NOT_FOUND;
}

int RequiredServiceEventEntryInfo::setEventValuePhy(const char *e, const FieldValue &value)
{
    string name(e);
    if(name.empty())
        return FUNCTION_PARAMIT_ERROR;
    for(auto& v:setterValueMap)
    {
        if(v.second->fieldName==name){
            v.second->fieldValue=makeByteArrFromFieldValue(value);
            if(v.second->setterId>0)
                sendFieldData(v.second->setterId,v.second->fieldValue,true);
            return SOMEIP_SUCCESS;
        }
    }

    return METHOD_NOT_FOUND;
}

int RequiredServiceEventEntryInfo::readLastMethodCallInfo(MethodId id, FieldValue &in, FieldValue &out, char &returnCode)
{
    try{
        ReadLock lock(MethodCallHistoryMapMutex);
        auto& para=MethodCallHistory.at(id);
        in=makeFieldValueFromByteArr(para.inParamit);
        out=makeFieldValueFromByteArr(para.outParamit);
        returnCode=para.returnCode;
        return SOMEIP_SUCCESS;
    }
    catch(std::out_of_range)
    {
        return METHOD_NOT_FOUND;
    }
}

void RequiredServiceEventEntryInfo::dealOptionData(vector<POption> &)
{
    //nothing to do  :服务发现时不需要附带 option
}

int RequiredServiceEventEntryInfo::sendMethodCallMsg(MethodId id, ByteArray& data, bool needResp)
{
    auto option=getSuiltableRemoteOption(true);
    if(!option)
        return NO_OFFER_SERVICE_ENDPOINT_FOUND;

    PComEndPiont pEnd=nullptr;
    if(endPointForSubscript)//已经订阅
    {
        pEnd=endPointForSubscript;
    }
    else
    {
        pEnd=SomeIpMng->makeCommunicationEndPoint(option);
    }
    if(!pEnd)
        return CREAT_ENDPOINT_TO_SENDDATA_FAIL;
    auto&& arr=SomeIpMng->makeSetterDataMsg(serviceId,id,majorVersion,data,needResp,pEnd->isTcp());
    if(pEnd->isTcp())
    {
        PTcpEndPoint ep=static_pointer_cast<TcpEndPoint>(pEnd);
        for(auto& v:arr)
            ep->writeTcpData(v);
    }
    else{
        //Ipv4
        if(option->type==Ipv4EndPointOption_Tp)
        {
            auto p=static_pointer_cast<Ipv4EndPointOption>(option);
            if(p)
            {
                sockaddr_in addr;
                memset(&addr,0,sizeof(addr));
                addr.sin_family=AF_INET;
                addr.sin_port=htons(p->portNumber);
                auto ap=p->ipV4Addr;
                changeEndianSelf(ap);
                addr.sin_addr.S_un.S_addr=ap;
                PUdpEndPoint uep=static_pointer_cast<UdpEndPoint>(pEnd);
                for(auto& v:arr)
                    uep->writeUdpData(v,&addr);
            }
        }
        //Ipv6
        if(option->type==Ipv6EndPointOption_Tp)
        {

        }
    }
    return SOMEIP_SUCCESS;
}

int RequiredServiceEventEntryInfo::sendFieldData(MethodId id, ByteArray data, bool needResp)
{
    return sendMethodCallMsg(id,data,needResp);
}

void RequiredServiceEventEntryInfo::sendGetterDataMsg(MethodId method)
{
    auto option=getSuiltableRemoteOption(true);
    if(!option)
        return;

    PComEndPiont pEnd=nullptr;
    if(endPointForSubscript)//已经订阅
    {
        pEnd=endPointForSubscript;
    }
    else
    {
        pEnd=SomeIpMng->makeCommunicationEndPoint(option);
    }
    if(!pEnd)
        return;
    auto &&arr=SomeIpMng->makeGetterDataMsg(serviceId,method,majorVersion);
    if(pEnd->isTcp())
    {
        PTcpEndPoint ep=static_pointer_cast<TcpEndPoint>(pEnd);
        for(auto& v:arr)
            ep->writeTcpData(v);
    }
    else{
        //Ipv4
        if(option->type==Ipv4EndPointOption_Tp)
        {
            auto p=static_pointer_cast<Ipv4EndPointOption>(option);
            if(p)
            {
                sockaddr_in addr;
                memset(&addr,0,sizeof(addr));
                addr.sin_family=AF_INET;
                addr.sin_port=htons(p->portNumber);
                auto ap=p->ipV4Addr;
                changeEndianSelf(ap);
                addr.sin_addr.S_un.S_addr=ap;
                PUdpEndPoint uep=static_pointer_cast<UdpEndPoint>(pEnd);
                for(auto& v:arr)
                    uep->writeUdpData(v,&addr);
            }
        }
        //Ipv6
        if(option->type==Ipv6EndPointOption_Tp)
        {

        }
    }
}



POption RequiredServiceEventEntryInfo::getSuiltableRemoteOption(bool towrite) const
{
    if(remoteServerOptionList.empty())//远端提供的服务Option为空
    {
        cerr<<"!!The server supplyed option is empty!"<<endl;
        return nullptr;
    }
    else
    {
        if(isReliable)//寻找可信的
        {
            for(auto& op:remoteServerOptionList)
            {
                if(op->isRelyable())//TCP
                {
                    return op;
                }
            }
            //没找到TCP,如果是想写，就找第一个非组播的udp
            if(towrite)
            {
                for(auto& op:remoteServerOptionList)
                {
                    if(op->type!=Ipv4EndPointOption_Tp&&op->type!=Ipv6EndPointOption_Tp)
                    {
                        continue;
                    }
                    return op;
                }
                return nullptr;
            }
            else{ //如果是想用来订阅数据，优先找组播地址
                for(auto& op:remoteServerOptionList)
                {
                    if(op->type==Ipv4MultiEndPointOption_Tp||op->type==Ipv6MultiEndPointOption_Tp)
                    {
                        return op;
                    }
                }
                //没找到组播地址就返回第一个
                return remoteServerOptionList.at(0);
            }
        }
        else
        {
            if(towrite)
            {
                for(auto& op:remoteServerOptionList)
                {
                    if(op->type!=Ipv4EndPointOption_Tp&&op->type!=Ipv6EndPointOption_Tp)
                    {
                        if(op->isRelyable())
                            continue;
                    }
                    return op;
                }
                return remoteServerOptionList.at(0);
            }
            else{ //如果是想用来订阅数据，优先找组播地址
                POption firstUdpNotMulti=nullptr;
                for(auto& op:remoteServerOptionList)
                {
                    if(op->type==Ipv4MultiEndPointOption_Tp||op->type==Ipv6MultiEndPointOption_Tp)
                    {
                        return op;
                    }
                    if(!op->isRelyable()&&!firstUdpNotMulti)
                        firstUdpNotMulti=op;
                }
                if(firstUdpNotMulti)
                    return firstUdpNotMulti;
                return remoteServerOptionList.at(0);
            }

        }
    }
}

void SubcriptServiceEventEntryInfo::makeSubscriptEntryDataFromThis(ByteArray &ret, vector<POption> &optionList)
{
    dealOptionData(optionList);
    ret.emplace_back(type);
    ret.emplace_back(optionRefer.option1index);
    ret.emplace_back(optionRefer.option2index);/*index1，index2*/
    ret.emplace_back(optionRefer.numberOfOpts.numberOfOptByte);//options
    auto arr=changeEndian(serviceId);
    ret.insert(ret.end(),arr.begin(),arr.end());
    arr=changeEndian(instanceId);
    ret.insert(ret.end(),arr.begin(),arr.end());
    ret.emplace_back((char)majorVersion);
    ByteArray ttl((char*)ttlTime.ttlBytes,(char*)ttlTime.ttlBytes+3);
    std::reverse(ttl.begin(),ttl.end());
    ret.insert(ret.end(),ttl.begin(),ttl.end());
    ret.emplace_back(reserved);
    ret.emplace_back(flags.flagsRaw);
    arr=changeEndian(eventGroupIdToSubscript);
    ret.insert(ret.end(),arr.begin(),arr.end());

}

void SubcriptServiceEventEntryInfo::dealOptionData(vector<POption> &optionUsedList)
{
    if(!optionForSubscript)
    {
        optionRefer.option1index=0;
        optionRefer.numberOfOpts.numberOfOpt.numberOfOpt1=0;
        optionRefer.option2index=0;
        optionRefer.numberOfOpts.numberOfOpt.numberOfOpt2=0;
        return;
    }
    optionRefer.numberOfOpts.numberOfOpt.numberOfOpt1=1;
    if(optionUsedList.empty())
    {
        optionUsedList.emplace_back(optionForSubscript);
        optionRefer.option1index=0;
    }
    else
    {
        int pos=find(optionForSubscript,optionUsedList);
        if(pos>=0){
            optionRefer.option1index=pos;
        }
        else
        {
            optionRefer.option1index=optionUsedList.size();
            optionUsedList.emplace_back(optionForSubscript);
        }
    }

    optionRefer.option2index=0;
    optionRefer.numberOfOpts.numberOfOpt.numberOfOpt2=0;
}


void SdEntryBase::notifierEventValueToUser(const uint16_t &serviceId, const EventId &eventId, const char *name, const FieldValue& value)
{
    SomeIpMng->notifierMethodCallRespToUser(serviceId,eventId,value,0,name);
}


int DySomeIp::ProvideServiceEntryInfo::setEventValuePhy(const char *name, const FieldValue &value)
{
    string nm(name);
    if(nm.empty())
        return FUNCTION_PARAMIT_ERROR;
    try{
        auto v=notifierValueMap.at(nm);
        v->fieldValue=makeByteArrFromFieldValue(value);
        //通知其他订阅了该事件的客户端
        auto& groups=eventOfGroup[v->notifierId];

        //通知订阅了该事件的客户端
        for(auto &g:groups)
            SomeIpMng->sendNotifierDataMsg(makeEventKey(g),v->notifierId,majorVersion,v->fieldValue);
        return SOMEIP_SUCCESS;
    }
    catch(std::out_of_range){
          return METHOD_NOT_FOUND;
    }
}

int ProvideServiceEntryInfo::readLastMethodCallInfo(MethodId id, FieldValue &in, FieldValue &out, char &returnCode)
{
    try{
        ReadLock lock(MethodCallRunMapMutex);
        auto& para=MethodCallRunParamitMap.at(id);
        in=makeFieldValueFromByteArr(para.lastCallInfo.inParamit);
        out=makeFieldValueFromByteArr(para.lastCallInfo.outParamit);
        returnCode=para.lastCallInfo.returnCode;
        return SOMEIP_SUCCESS;
    }
    catch(std::out_of_range)
    {
        return METHOD_NOT_FOUND;
    }
}

ByteArray makeByteArrFromFieldValue(const FieldValue &v)
{
    return ByteArray(v.value,v.value+v.len);
}

FieldValue makeFieldValueFromByteArr(const ByteArray &v)
{
    return FieldValue{(char*)v.data(),(uint32_t)v.size()};
}

}//namespace
