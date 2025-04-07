#include "someipsd.h"
#include "SomeIpDefine.h"
#include "datastream.h"
#include <iostream>
#include "someipmanager.h"
#include "ErrorDefine.h"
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
    stream<<type<<reserved;
    for(auto& str:configData)
        stream<<str;
    stream<<char('\0');

    uint16_t len=ret.size()-1; //不算type字段
    auto arr=changeEndian(len);
    ret.insert(ret.begin(),arr.begin(),arr.end());
    return ret;
}

ByteArray ServieEntryData::makeSDEntryData(vector<POption> &optionList)
{
    ByteArray serArray;
    for(auto& s:offerService)
        s.second->makeOfferEntryDataFromThis(serArray,optionList);
    for(auto&s:findService)
        if(s.second->state!=SUBSCRIPT_SUCCESS)
            s.second->makeFindEntryDataFromThis(serArray);
    for(auto&s:subscriptEvent)
        s.second->makeSubscriptEntryDataFromThis(serArray,optionList);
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

ByteArray ServieEntryData::makeSubcpriptRequestAck(SubscriptServiceEntry& entry,bool needSendInit,vector<EventValuePair>& evalues)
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
        if(offer->instanceId==entry->instanceId)
        {
            info.ttlTime.ttlRaw.ttl=0;
            auto& groups=offer->eventOfGroup;
            for(auto g:groups)
                if(g.second==entry->eventGroupId)
                {

                    //找到group了，才把端点信息添加到列表
                    auto key=offer->makeEventKey(entry->eventGroupId);
                    bool state=SomeIpMng->addNewSubcripted(key,entry->getOption());
                    if(state)
                      info.ttlTime.ttlRaw.ttl=3;
                    else  //没找到option对应的 tcp socket
                    {
                        cerr<<"opps: no tcp socket found!"<<endl;
                      info.ttlTime.ttlRaw.ttl=0;
                    }
                    if(needSendInit)//如果需要发送初始值
                    {
                        for(auto gr:groups)//查找该事件组的所有事件
                        {
                            if(gr.second==entry->eventGroupId)
                            {
                                ByteArray arr;
                                offer->getEventValue(gr.first,arr);
                                evalues.emplace_back(gr.first,arr);
                            }
                        }
                    }
                    break;
                }
        }
        else //没找到服务实例或者事件组
           info.ttlTime.ttlRaw.ttl=0;
    }
    catch(std::out_of_range)
    {
      info.ttlTime.ttlRaw.ttl=0;
    }

    info.flags.flagsRaw=0;
    info.eventGroupId=entry->eventGroupId;

    response.emplace_back(flags.flagByte);
    response.emplace_back('\0'); //reserved
    response.emplace_back('\0'); //reserved
    response.emplace_back('\0'); //reserved
    vector<POption> unUsed;
    ByteArray serArray;
    info.makeSubscriptEntryDataFromThis(serArray,unUsed);
    uint32_t len=serArray.size();
    auto arr=changeEndian(len);
    response.insert(response.end(),arr.begin(),arr.end());
    response.insert(response.end(),serArray.begin(),serArray.end());

    //option 0字节
    response.emplace_back(0);
    response.emplace_back(0);
    response.emplace_back(0);
    response.emplace_back(0);


    return response;

}

void ServieEntryData::stopSubcriptRequest(SubscriptServiceEntry& entry)
{
    try{
        auto& s=offerService.at(entry->serviceId);
      auto key=s->makeEventKey(entry->eventGroupId);
      SomeIpMng->clientStopSubcript(key,entry->getOption());
    }
    catch(std::out_of_range){
        cerr<<"no service find to stop"<<endl;
    }
}

SomeIpSd::SomeIpSd():someIpMsgHead()
{
    someIpMsgHead.serviceId=0xffff;
    someIpMsgHead.methodId=0x8100;
    someIpMsgHead.sessInfo.clientId=0;
    someIpMsgHead.sessInfo.sessionId=0;
    someIpMsgHead.interfaceVersion=1;
    someIpMsgHead.messageType=NOTIFYCATION;
}

SomeIpSd::SomeIpSd(const SomeIpMessageHead &head):someIpMsgHead(head)
{

}

ByteArray SomeIpSd::makeSdMessage(){
    auto arr=entryes.makeSDEntryData(optionList);
    if(arr.empty())
        return arr;
    ByteArray arr2,arr3;
    for(auto& op:optionList)
    {
        arr3=op->makeOptionData();
        arr2.insert(arr2.end(),arr3.begin(),arr3.end());
    }
    uint32_t len=arr2.size();
    arr3=changeEndian(len);

    arr.insert(arr.end(),arr3.begin(),arr3.end());
    arr.insert(arr.end(),arr2.begin(),arr2.end());
    someIpMsgHead.sessInfo.sessionId++;
    return someIpMsgHead.makeSomeIpMsgData(ByteArray(),arr);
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
    someIpMsgHead.sessInfo.sessionId++;
    return someIpMsgHead.makeSomeIpMsgData(ByteArray(),arr);
}

void SomeIpSd::setSdInterfaceVersion(int version)
{
    someIpMsgHead.interfaceVersion=version;
}

void SomeIpSd::setSdClientId(int id)
{
    someIpMsgHead.sessInfo.clientId=id;
}

void SomeIpSd::deCodeDataFromRaw(ByteArray &data)
{
    ByteArray sdData;
    if(!someIpMsgHead.makeSomeIpMessageFromRaw(data,sdData))
        return;
    DataStream stream(sdData);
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

    //解析entry数据
    decodeEntrysFromRaw(entryData);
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
        optionList.emplace_back(p);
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
        if(entry->optionRefer.numberOfOpts.numberOfOptByte&0xf0){
            entry->addOption(optionList.at(entry->optionRefer.option1index));
        }
        if(entry->optionRefer.numberOfOpts.numberOfOptByte&0x0f){
            entry->addOption(optionList.at(entry->optionRefer.option2index));
        }
        stream>>entry->serviceId;
        stream>>entry->instanceId;
        stream>>entry->majorVersion;
        ByteArray ttl(3,'\0');
        stream>>ttl;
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
       memcpy(entry->ttlTime.ttlBytes,ttl.data(),3);
       stream>>entry->reserved;
       stream>>entry->flags.flagsRaw;
       stream>>entry->eventGroupId;
       return PSdEntryBase(entry);
    }
    return nullptr;
}

void SomeIpSd::decodeEntrysFromRaw(ByteArray &data)
{
    DataStream stream(data);
    ByteArray arr(16,'\0');
    while(data.size()>=16){
        stream>>arr;
        PSdEntryBase entry= creatEntryFromRaw(arr,optionList);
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
                entryes.subscriptEvent[entry->serviceId]=static_pointer_cast<SubcriptServiceEventEntryInfo>(entry);
            }
        }
    }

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

void ProvideServiceEntryInfo::getEventValue(int e, ByteArray &value)
{
    try{
        auto & val=eventValueMap.at(e);
        value=val->fieldValue.second;
    }
    catch(std::out_of_range)
    {
        cerr<<"no such event value!"<<endl;
    }
}

bool ProvideServiceEntryInfo::setEventValue(int e, ByteArray &value)
{
    try {
        auto& filed=eventValueMap.at(e);
        filed->fieldValue.second=value;
        decodeValueFromRaw(filed->fieldValue);
        notifierEventValueToUser(serviceId,e,filed->fieldName.c_str(),filed->fieldValue.first); //通知应用层

        //通知其他订阅了该事件的客户端
        vector<int> groups;
        auto range=eventOfGroup.equal_range(e);
        for(auto iter=range.first;iter!=range.second;iter++)
        {
            groups.push_back(iter->second);
        }
        //通知订阅了该事件的客户端
        for(auto &g:groups)
            SomeIpMng->sendNotifierDataMsg(makeEventKey(g),e,filed->fieldValue.second);

        return true;
    }
    catch(std::out_of_range)
    {
       cerr<<"set value fail,field not find!"<<endl;
       return false;
    }
}

int ProvideServiceEntryInfo::getEventValuePhy(const char *name, ElementValue &value)
{
    string nm(name);
    if(nm.empty())
        return FIELD_NOT_FOUND;
    for(auto & v:eventValueMap)
    {
        if(v.second->fieldName==nm)
        {
            value=v.second->fieldValue.first;
            return  SUCCESS;
        }
    }
    return FIELD_NOT_FOUND;
}

void ProvideServiceEntryInfo::dealOptionData(vector<POption> &optionUsedList)
{
    if(m_optionList.empty())
    {
        optionRefer.option1index=0;
        optionRefer.numberOfOpts.numberOfOpt.numberOfOpt1=0;
        optionRefer.option2index=0;
        optionRefer.numberOfOpts.numberOfOpt.numberOfOpt2=0;
        return;
    }
    for(int i=0;i<m_optionList.size();i++)
    {
        switch (i) {
        case 0:
            optionRefer.numberOfOpts.numberOfOpt.numberOfOpt1=1;
            if(optionUsedList.empty())
            {
                optionUsedList.emplace_back(m_optionList.at(i));
                optionRefer.option1index=0;
            }
            else
            {
                int pos=find(m_optionList.at(i),optionUsedList);
                if(pos>=0){
                    optionRefer.option1index=pos;
                }
                else
                {
                    optionRefer.option1index=optionUsedList.size();
                    optionUsedList.emplace_back(m_optionList.at(i));
                }
            }
            break;
        case 1:
            optionRefer.numberOfOpts.numberOfOpt.numberOfOpt2=1;
            if(optionUsedList.empty())
            {
                optionUsedList.emplace_back(m_optionList.at(i));
                optionRefer.option2index=0;
            }
            else
            {
                int pos=find(m_optionList.at(i),optionUsedList);
                if(pos>=0){
                    optionRefer.option2index=pos;
                }
                else
                {
                    optionRefer.option2index=optionUsedList.size();
                    optionUsedList.emplace_back(m_optionList.at(i));
                }
            }
            break;
        default:
            break;
        }
    }
}

bool decodeValueFromRaw(FieldValue &field)
{
    DataStream stream(field.second);
    auto& value=field.first;
    value.clear();
    switch(value.elementType)
    {
    case E_UNKOWN_TYPE:
        return false;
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
        stream.test(value.Data.ullData);
        break;
    case E_DOUBLE:
        stream.test(value.Data.dbData);
        break;
    case E_STRING:
        value.Data.stringData=(int8_t*)field.second.data();
        break;
    case E_STUCTURE:
        value.Data.structureData=(int8_t*)field.second.data();
        value.structureDataLen=field.second.size();
        break;
    default:
        ;

    }
    return true;
}

bool encodeVlaueToRaw(FieldValue &field)
{
    field.second.clear();
    DataStream stream(field.second);
    auto& value=field.first;
    switch (value.elementType) {
    case E_UNKOWN_TYPE:
        return false;
    case E_CHAR:
    case E_UCHAR:
        stream<<value.Data.uchData;
        break;
    case E_WORD:
    case E_UWORD:
        stream<<value.Data.ushData;
        break;
    case E_INT:
    case E_UINT:
        stream<<value.Data.inData;
        break;
    case E_FLOAT:
        stream<<value.Data.flData;
        break;
    case E_LONGLONG:
        stream<<value.Data.llData;
        break;
    case E_DOUBLE:
        stream<<value.Data.dbData;
        break;
    case E_STRING:
        stream<<value.Data.stringData;
        break;
    case E_STUCTURE:
    {
        ByteArray dt((char*)value.Data.structureData,(char*)value.Data.structureData+value.structureDataLen);
        stream<<dt;
    }
    break;
    default:
        break;
    }
    return true;
}

void RequiredServiceEventEntryInfo::makeFindEntryDataFromThis(ByteArray &ret)
{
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

POption RequiredServiceEventEntryInfo::creatSubsCriptOption()
{
    if(remoteServerOptionList.empty())//远端提供的服务Option为空
    {
        cerr<<"The server supplyed option is empty,we wIll use UDP!"<<endl;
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
                  auto endPointForSubscript=SomeIpMng->makeCommunicationEndPoint(makeEventKey(eventGroupId),op);
                    if(!endPointForSubscript)
                  {
                      cerr<<"no tcp enpoint found!"<<endl;
                        return nullptr;
                    }
                    auto op=endPointForSubscript->copyComOption();
                    if(endPiontIpWillUse)
                        op->setOptionIpAddr(endPiontIpWillUse->ipAddr.c_str());
                    return op;
                }
            }
            //没找到TCP
            cerr<<"Not Find Server TCP Option!"<<endl;
            auto usedRemoteOption=remoteServerOptionList.at(0);
            auto endPointForSubscript=SomeIpMng->makeCommunicationEndPoint(makeEventKey(eventGroupId),usedRemoteOption);
            if(!endPointForSubscript)
                return nullptr;
            auto op=endPointForSubscript->copyComOption();
            if(endPiontIpWillUse)
                op->setOptionIpAddr(endPiontIpWillUse->ipAddr.c_str());
            return op;
        }
        else
        {
            for(auto& op:remoteServerOptionList)
            {
                if(!op->isRelyable())//UDP或组播
                {
                    auto endPointForSubscript=SomeIpMng->makeCommunicationEndPoint(makeEventKey(eventGroupId),op);
                    if(!endPointForSubscript)
                        return nullptr;
                    auto op=endPointForSubscript->copyComOption();
                    if(endPiontIpWillUse)
                        op->setOptionIpAddr(endPiontIpWillUse->ipAddr.c_str());
                    return  op;
                }
            }
            auto usedRemoteOption=remoteServerOptionList.at(0);
            auto endPointForSubscript=SomeIpMng->makeCommunicationEndPoint(makeEventKey(eventGroupId),usedRemoteOption);
            if(!endPointForSubscript)
                return nullptr;
            auto op=endPointForSubscript->copyComOption();
            if(endPiontIpWillUse)
                op->setOptionIpAddr(endPiontIpWillUse->ipAddr.c_str());
            return  op;
        }
    }
}

void RequiredServiceEventEntryInfo::setEventValueByNotifier(int e, ByteArray value)
{
    try{
        auto& fieldV=eventValueMap.at(e);
        fieldV->fieldValue.second=value;
        decodeValueFromRaw(fieldV->fieldValue);
        notifierEventValueToUser((int)serviceId,e,fieldV->fieldName.c_str(),fieldV->fieldValue.first);
    }
    catch(std::out_of_range)
    {
        cerr<<"Event Not find!"<<endl;
    }
}


int RequiredServiceEventEntryInfo::getEventValuePhy(const char *e, ElementValue &value)
{
    string name(e);
    if(name.empty())
        return FIELD_NOT_FOUND;
    for(auto& v:eventValueMap )
    {
        if(v.second->fieldName==name)
        {
            value=v.second->fieldValue.first;
            return SUCCESS;
        }
    }
    return FIELD_NOT_FOUND;
}

int RequiredServiceEventEntryInfo::setEventValuePhy(const char *e, const ElementValue &value)
{
    string name(e);
    if(name.empty())
        return FIELD_NOT_FOUND;
    for(auto& v:eventValueMap)
    {
        if(v.second->fieldName==name){
            v.second->fieldValue.first=value;
            encodeVlaueToRaw(v.second->fieldValue);
            if(v.second->setterId>0)
                SomeIpMng->sendSetterDataMsg(makeEventKey(eventGroupId),v.second->setterId,v.second->fieldValue.second);
            return SUCCESS;
        }
    }

    return FIELD_NOT_FOUND;
}

void RequiredServiceEventEntryInfo::dealOptionData(vector<POption> &)
{
    //nothing to do  :服务发现时不需要附带 option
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
    arr=changeEndian(eventGroupId);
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

void SdEntryBase::notifierEventValueToUser(const uint16_t &serviceId, const uint16_t &eventId, const char *name, const ElementValue& value)
{
    SomeIpMng->notifierEventValueToUser(serviceId,eventId,name,value);
}


int DySomeIp::ProvideServiceEntryInfo::setEventValuePhy(const char *name, const ElementValue &value)
{
    string nm(name);
    if(nm.empty())
        return FIELD_NOT_FOUND;
    for(auto& v:eventValueMap)
    {
        if(v.second->fieldName==nm)
        {
            v.second->fieldValue.first=value;
            encodeVlaueToRaw(v.second->fieldValue);
            //通知其他订阅了该事件的客户端
            vector<int> groups;
            auto range=eventOfGroup.equal_range(v.second->notifierId);
            for(auto iter=range.first;iter!=range.second;iter++)
            {
                groups.push_back(iter->second);
            }
            //通知订阅了该事件的客户端
            for(auto &g:groups)
                SomeIpMng->sendNotifierDataMsg(makeEventKey(g),v.second->notifierId,v.second->fieldValue.second);
            return SUCCESS;
        }
    }
    return FIELD_NOT_FOUND;

}
}//namespace
