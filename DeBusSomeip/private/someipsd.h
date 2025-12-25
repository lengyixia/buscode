#ifndef SOMEIPSD_H
#define SOMEIPSD_H

#include <map>
#include <stdint.h>
#include <vector>
#include <memory>
#include "Debus_SomeIpDefine.h"
#include "someipmessagehead.h"
#include "CommunicationEndPoint.h"
#include <set>
#include <shared_mutex>
#include <chrono>
using namespace std;

#define SDEntrySize 16
namespace DySomeIp {
typedef shared_lock<shared_mutex>  ReadLock;
typedef unique_lock<shared_mutex>  WriteLock;

struct SdDestAddressInfo{
    string addr;
    int port;
    bool operator>(const SdDestAddressInfo& other){
        if(addr>other.addr)
            return true;
        else if(addr==other.addr)
        {
            return port>other.port;
        }
        else
            return false;
    }
    bool operator==(const SdDestAddressInfo& other)
    {
        return addr==other.addr&&port==other.port;
    }
};

ByteArray makeByteArrFromFieldValue(const FieldValue& v);
FieldValue makeFieldValueFromByteArr(const ByteArray& v);
struct OptionReferenced{
    uint8_t option1index;
    uint8_t option2index;
    union{
        struct {
            uint8_t numberOfOpt2:4;
            uint8_t numberOfOpt1:4;
        }numberOfOpt;
        uint8_t numberOfOptByte;
    }numberOfOpts;
};

typedef shared_ptr<OptionDataBase> POption;
class OptionDataBase{
public:
    OptionDataBase(OptionType optType):type(optType),reserved(0){}
    uint16_t len;
    OptionType type;
    uint8_t reserved=0x0;
    virtual ByteArray makeOptionData()const=0;
    virtual bool isRelyable()const{return false;} //是否可信（TCP）
    bool operator==(const OptionDataBase& other)
    {
        return makeOptionData()==other.makeOptionData();
    }

    virtual POption copyNew()const=0;
    virtual void setOptionIpAddr(const char*){return;}
};


int find(const POption& op, const vector<POption> &opList);
struct UsedOptionIp{
    IpFamily family;
    string ipAddr;
};
typedef unique_ptr<UsedOptionIp> PUsedOptionIp;
class SdEntryBase{
public:
    ServiceEntryType type;
    ServiceId serviceId;
    ServiceInsId instanceId;
    uint8_t majorVersion;
    uint32_t makeEventKey(EventGroupId evetgroupid)const{return ((uint32_t)serviceId<<16)+evetgroupid;}
    union{
        struct{
//重要字段，可以管理SD的生命周期
// TTL 字段表示服务发现信息（如服务的可用性、服务实例的状态等）的有效时长。当服务提供者通过 SOME/IP - SD 报文宣告服务时，会在报文中设置该服务的 TTL 值。这个值定义了从当前时刻开始，该服务发现信息在网络中被认为是有效的时间长度。
//         作用
// 1. 服务可用性管理
//   动态更新服务状态：TTL 机制允许服务提供者动态地管理服务的可用性。服务提供者可以根据自身的状态（如资源是否充足、是否正常运行等）设置合适的 TTL 值。例如，当服务提供者需要进行维护时，可以设置一个较短的 TTL，这样在 TTL 到期后，服务消费者将不再认为该服务可用，从而避免向其发送请求。
//  自动移除不可用服务：如果服务提供者意外崩溃或者网络连接中断，由于它无法及时更新 TTL，当 TTL 到期后，服务消费者会自动将该服务从可用服务列表中移除，保证系统不会尝试访问不可用的服务。
// 2. 减少网络流量
//   避免频繁宣告：服务提供者不需要持续不断地发送服务宣告报文来表明服务的可用性。通过设置合理的 TTL 值，服务提供者可以在 TTL 到期前定期发送更新报文，减少了网络中服务发现报文的数量，从而降低了网络负载。
//   优化服务发现过程：服务消费者可以根据 TTL 值来缓存服务发现信息，在 TTL 有效期内直接使用缓存的信息，避免了重复的服务发现请求，提高了服务发现的效率。
// 3. 适应动态网络环境
//    应对网络延迟和变化：在动态的网络环境中，网络延迟和拓扑结构可能会频繁变化。TTL 机制可以帮助系统适应这些变化，即使服务提供者的状态发生了改变，服务消费者也能在一定时间后及时更新服务信息。
//   示例
// 假设服务提供者 A 宣告一个服务，并设置 TTL 为 60 秒。服务消费者 B 接收到该宣告报文后，会记录该服务的信息，并在接下来的 60 秒内认为该服务是可用的。在这 60 秒内，B 可以直接向 A 发送服务请求。如果在 60 秒内 A 没有更新 TTL，60 秒过后，B 会认为该服务不可用，不再向其发送请求。而 A 可以在 60 秒到期前，重新发送宣告报文并更新 TTL，以延长服务的有效时长
            uint32_t ttl:24;
            uint32_t notUsed:8;
        } ttlRaw;
        uint32_t ttlInt;
        uint8_t ttlBytes[3];
    } ttlTime; //单位s
    OptionReferenced optionRefer;
    PUsedOptionIp userOptionIp;
protected:
    //在生成SD数据时，要先调用此函数
    virtual void dealOptionData(vector<POption>& optionUsedList)=0;
    void notifierEventValueToUser(const uint16_t &serviceId, const EventId &eventId, const char* name, const FieldValue &);

};

typedef shared_ptr<SdEntryBase> PSdEntryBase;
typedef std::pair<POption/*对方的EndPoint*/,PComEndPiont/*我方发数据使用的socket*/> CommInfo;
typedef set<uint16_t> Events;
struct FieldParamitForServer{
    string fieldName;
    NotifierId notifierId;
    ByteArray fieldValue;
};
typedef shared_ptr<FieldParamitForServer> PFieldParamitServer;

struct FieldParamitForClient{
    string fieldName;
    MethodId setterId;
    MethodId getterId;
    ByteArray fieldValue;
};

struct MethodCallParamit{
    //用于记录最后一次调用的记录
    ByteArray inParamit;
    ByteArray outParamit;
    char returnCode;
};

struct ServerMethodCallForClient{
   MethodCallRunObj methodCallback=nullptr;
   MethodCallParamit lastCallInfo;
};

typedef shared_ptr<FieldParamitForClient> PFieldParamitClient;


struct SDMsgData{
    bool type=false;/*是否为offer：1：是*/
    uint16_t port/*port*/;
    ByteArray data;/*data*/
};
typedef map<string,SDMsgData> AllSdMsg;
typedef std::set<EventGroupId> EventGroups;
typedef std::set<EventId> Events;

class ProvideServiceEntryInfo:public SdEntryBase{

public:
    uint32_t minVersion;
    void makeOfferEntryDataFromThis(AllSdMsg& ret,vector<POption>& optionList); //用于发布服务
    void makeOfferEntryDataFromThis(ByteArray& ret, vector<POption>& optionList);//用于回复别人的find

    const vector<POption>& getOptions(){return m_optionList;}
    bool addOption(const POption& opt);
    //用于对方订阅时，init_flag为1时发送一次数据
    void getFieldNotifierValue(MethodId e/*event ID*/, ByteArray& ret, SomeIpReturnCode &rcode);

    void clientCallMethodWithNoParamit(MethodId e/*event ID*/, ByteArray& ret, SomeIpReturnCode &rcode);
    void clientCallMethodWithParamit(MethodId e,ByteArray& inParamit,ByteArray& ret,SomeIpReturnCode &rcode);

    void setServiceMethodCallRunObj(MethodId,MethodCallRunObj);
    //用于用户层设定和读取值
    int getEventValuePhy(const char* name,FieldValue& value);
    int setEventValuePhy(const char* name, const FieldValue &value);
    string OfferSdAddress;
    uint16_t OfferSdTargetPort=30490;
    int readLastMethodCallInfo(MethodId id,FieldValue& in,FieldValue& out,char& returnCode);
    DataTransmitProtocol transProtocol;
private:
    vector<POption> m_optionList;//提供服务时的选项列表,只在解析别人提供的服务时使用
    void dealOptionData(vector<POption>& optionUsedList)override;
    //存储 getter、setter,notifier,事件对应的值，getter 和 notifier和setter可能指向同一个值
    //因为此处3个map值在添加服务时就添加了，所以不需要加锁
    map<string/*field名称*/,PFieldParamitServer/*对应的属性值，可能多个事件对应一个值*/> notifierValueMap; //事件/属性值列表
    map<EventId/*事件*/,PFieldParamitServer/*对应的属性值，可能多个事件对应一个值*/> getterValueMap; //事件/属性值列表
    map<EventId/*事件*/,PFieldParamitServer/*对应的属性值，可能多个事件对应一个值*/> setterValueMap; //事件/属性值列表

    map<EventId/*event*/,EventGroups/*event groups*/> eventOfGroup; //只存储了notifier事件对应的组
    map<EventGroupId/*event*/,Events/*event groups*/> eventGroups; //提供了哪些事件组,和事件组中包含的事件
    //用于处理客户端的远程调用，方法可以在程序运行中添加，所以需要加锁
    shared_mutex MethodCallRunMapMutex;
    map<MethodId,ServerMethodCallForClient> MethodCallRunParamitMap;

    map<EventGroupId,uint64_t> subscriptedTimePiontMap;//事件组被订阅的最后时间点，用来判断是否被订阅

    friend class SomeIpSd;
    friend class ServieEntryData;
    friend class SomeIpManager;

};
typedef shared_ptr<ProvideServiceEntryInfo> ProviceServiceEntry;

class RequiredServiceEventEntryInfo:public SdEntryBase{
public:

    uint32_t minVersion;
    bool subscritptWhenFound=false; //当发现服务时是否需要订阅
    bool isReliable=false; //是否必须可信;如果为真，当远端提供TCP选项时，使用TCP连接
    union{
        struct{
            uint8_t counter:4; //不使用，置为0
            uint8_t reserved2:3;
            uint8_t initialDataRequestFlag:1;
        }flag;
        uint8_t flagsRaw;
    }flags;

    /// @date: 2025.04.17 change by mahg
    /// @brief:存在订阅一个服务中的多个事件组的情形，所以此处改为动态数组存储
    vector<EventGroupId> eventGroupIdsToSubscript;

    //用于服务订阅控制
    RequiredServiceFindState findState=INIT;
    map<EventGroupId,EventGroupSubsriptState> groupSubscritState;


    void makeFindEntryDataFromThis(AllSdMsg& ret);
    void setRemoteServerOption(const vector<POption>& list);
    POption creatSubsCriptOption(); //创建订阅时使用的Option;

    //用于软件内部接收和发送
    void setEventValueByNotifier(EventId e/*event ID*/,ByteArray value);
    void dealMethodCallResp(MethodId id, const ByteArray& value, char returnCode);

    //用于发送远程调用函数
    int sendRemoteCallMethod(MethodId id, const FieldValue *value, bool needResp);
    //用于用户层设定和读取值
    int getEventValuePhy(const char* e,FieldValue& value);
    int setEventValuePhy(const char* e, const FieldValue &value);

    string RequiredSdAddress;
    uint16_t RequiredSdTargetPort=30490;
    int readLastMethodCallInfo(MethodId id,FieldValue& in,FieldValue& out,char& returnCode);
private:
    void dealOptionData(vector<POption>&)override;
    //服务端提供此服务的接口信息，远端提供此服务的端口信息，用于 getter和setter时发信息

    mutex remoteOptionListMutex;
    vector<POption> remoteServerOptionList;
    map<EventId/*事件*/,PFieldParamitClient/*对应的属性值，可能多个事件对应一个值*/> setterValueMap; //事件/属性值列表
    map<EventId/*事件*/,PFieldParamitClient/*对应的属性值，可能多个事件对应一个值*/> getterValueMap; //事件/属性值列表
    map<EventId/*事件*/,PFieldParamitClient/*对应的属性值，可能多个事件对应一个值*/> notifierValueMap; //事件/属性值列表

    PComEndPiont endPointForSubscript=nullptr;
    //发送method call 数据（setter也属于methodcall），
    int sendMethodCallMsg(MethodId id, ByteArray &data, bool needResp);
    int sendFieldData(MethodId id, ByteArray data, bool needResp);
    void sendGetterDataMsg(MethodId method);

    //用于记录客户端的远程调用结果
    shared_mutex MethodCallHistoryMapMutex;
    map<MethodId,MethodCallParamit> MethodCallHistory;

    POption getSuiltableRemoteOption(bool towrite)const;//寻找合适的远端端点

    map<EventGroupId,uint64_t> subscriptedTimePiontMap;//事件组订阅成功的最后时间点，用来判断是否订阅成功

    friend class SomeIpSd;
    friend class ServieEntryData;
    friend class SomeIpManager;

};

typedef shared_ptr<RequiredServiceEventEntryInfo> RequiredServiceEntry;

//订阅服务：解析时一个（事件组）订阅一个SubcriptServiceEventEntryInfo
class SubcriptServiceEventEntryInfo:public SdEntryBase{
public:
    uint8_t reserved=0x00;
    union{
        struct{
            uint8_t counter:4; //不使用，置为0
            uint8_t reserved2:3;
            uint8_t initialDataRequestFlag:1;
        }flag;
        uint8_t flagsRaw;
    }flags;

    EventGroupId eventGroupIdToSubscript;
    //用于处理对方的请求时存储Option
    void setOption(const POption& opt){optionForSubscript=opt;}
    POption getOption()const{return optionForSubscript;}

    void makeSubscriptEntryDataFromThis(ByteArray& ret,vector<POption>& optionList);


private:
    void dealOptionData(vector<POption>& optionUsedList)override;
    POption optionForSubscript=nullptr;//订阅服务时提供的option列表
};
typedef shared_ptr<SubcriptServiceEventEntryInfo> SubscriptServiceEntry;
//注意：除了OfferService,StopOfferService,Subscribe Event Group,Stop Subscribe Event Group 方法，
//其他方法都不允许带EndPointOptionOption
class Ipv4EndPointOption:public OptionDataBase{
public:
    Ipv4EndPointOption():OptionDataBase(Ipv4EndPointOption_Tp){}
    Ipv4EndPointOption(const Ipv4EndPointOption& other);
    bool isRelyable()const override{return L4Protocol==0x6;}
    POption copyNew()const override{return POption(new Ipv4EndPointOption(*this));}
    void setOptionIpAddr(const char* addr)override;
    uint32_t ipV4Addr;
    uint8_t reserved2=0x0;
    uint8_t L4Protocol;//TCP(0x6) Or Udp(0x11)
    uint16_t portNumber;
    ByteArray makeOptionData()const override;
};
class Ipv6EndPointOption:public OptionDataBase{
public:
    Ipv6EndPointOption():OptionDataBase(Ipv6EndPointOption_Tp){}
    bool isRelyable()const override{return L6Protocol==0x6;}
    POption copyNew()const override{return POption(new Ipv6EndPointOption(*this));}
    ByteArray ipv6Addr;
    uint8_t reserved2=0x0;
    uint8_t L6Protocol;//TCP(0x6) Or Udp(0x11)
    uint16_t portNumber;
    ByteArray makeOptionData()const override;
};

class MulticastIpv4Option:public OptionDataBase{
public:
    MulticastIpv4Option():OptionDataBase(Ipv4MultiEndPointOption_Tp){}
    POption copyNew()const override{return POption(new MulticastIpv4Option(*this));}
    uint32_t multiAddr;
    uint8_t reserved2=0;
    uint8_t L4Protocol;//TCP(0x6) Or Udp(0x11)
    uint16_t portNumber;
    ByteArray makeOptionData()const override;
};

class MulticastIpv6Option:public OptionDataBase{
public:
    MulticastIpv6Option():OptionDataBase(Ipv6MultiEndPointOption_Tp){}
    POption copyNew()const override{return POption(new MulticastIpv6Option(*this));}
    ByteArray ipv6MultiAddr;
    uint8_t reserved2=0x0;
    uint8_t L6Protocol;//TCP(0x6) Or Udp(0x11)
    uint16_t portNumber;
    ByteArray makeOptionData()const override;
};

class LoadBalencingOption:public OptionDataBase{
public:
    LoadBalencingOption():OptionDataBase(LoadBalenceOption_Tp){}
    POption copyNew()const override{return POption(new LoadBalencingOption(*this));}
    uint16_t priority;
    uint16_t weight;
    ByteArray makeOptionData()const override;
};

//Ipv4EndpointSdOption::
// 包含次数：规定任何SD消息中该选项最多只能包含一次，这是为了避免信息冗余，确保消息结构高效且规范。
// 包含条件：只有当SOME/IP - SD消息通过IPv4传输时，才应包含IPv4 SD端点选项，以此保证与传输协议的一致性，避免接收方处理时产生混淆或错误。
// 在选项数组位置：若该选项存在，它必须是选项数组中的第一个选项，这样便于接收方快速、准确地获取发送方的关键端点信息，从而提高处理效率。
// 与SD条目引用关系：该选项不能被任何SOME/IP - SD条目引用，以避免在消息处理过程中出现循环引用或不必要的复杂依赖关系，确保协议的简洁性和稳定性。
// 接收方处理规则：如果SD消息中包含IPv4 SD端点选项，接收方的SD实现应使用该选项的内容来替代源IP地址和源端口。这在复杂网络环境（如网络地址转换、代理服务器存在等）下，能确保通信和服务发现的准确性与可靠性，对于回应接收到的SD消息以及重启检测都非常重要
class Ipv4EndpointSdOption:public Ipv4EndPointOption{
public:
    Ipv4EndpointSdOption(){
        type=Ipv4SdEndPointOption_Tp;
    }
    POption copyNew()const override{return POption(new Ipv4EndpointSdOption(*this));}
};

// Ipv6EndpointSdOption
// 包含次数：规定在任何SD消息中，IPv6 SD端点选项最多只能被包含一次，以避免信息冗余。
// 在选项数组位置：若存在IPv6 SD端点选项，它必须是选项数组中的第一个选项。
// 与SD条目引用关系：明确IPv6 SD端点选项不能被任何SOME/IP - SD条目引用，避免消息处理中出现循环引用或复杂依赖关系。
// 接收方处理规则：若SD消息包含IPv6 SD端点选项，接收方的SD实现应使用该选项内容替代源IP地址和源端口。在复杂网络环境（如NAT、代理服务器等导致源IP和源端口不可靠时），IPv6 SD端点选项能提供更准确稳定的端点信息，确保通信和服务发现的准确性与可靠性，对回应SD消息及重启检测至关重要。
class Ipv6EndpointSdOption:public Ipv6EndPointOption{
public:
    Ipv6EndpointSdOption(){
        type=Ipv6SdEndPointOption_Tp;
    }
    POption copyNew()const override{return POption(new Ipv6EndpointSdOption(*this));}
};

class ConfigrationOption:public OptionDataBase{
public:
    ConfigrationOption():OptionDataBase(ConfigOption_Tp){}
    POption copyNew()const override{return POption(new ConfigrationOption(*this));}
    vector<string> configData;
    ByteArray makeOptionData()const override;
};

typedef pair<uint16_t,ByteArray> EventValuePair;

class ServieEntryData{
public:
    union{
        struct{
            uint8_t reserved:5;
            uint8_t explicitInitDataCtrFlag:1;
            uint8_t unicastFlag:1;
            uint8_t rebootFlag:1;
        }flagbit;
        uint8_t flagByte;
    }flags;


    map<ServiceId,ProviceServiceEntry>offerService;
    map<ServiceId,RequiredServiceEntry>findService;

    //仅用于接收sd消息的处理
    vector<SubscriptServiceEntry> subscriptEvent;

    //用于发布消息时处理Option
    map<string,vector<POption>> OfferServiceOptionMap;

public:
    AllSdMsg makeSDEntryData();
    ByteArray makeSDEntryDataForRespFind(vector<POption>& optionList);
    ByteArray makeSDDataForOneService(const ServiceId&,vector<POption>& optionList);

    //生成订阅数据
    ByteArray makeSubscriptData(vector<POption>& optionList);
    //处理订阅事件，并生成回复消息
    ByteArray makeSubcpriptRequestAck(SubscriptServiceEntry&, bool needSendInit, uint8_t &serviceVersion, vector<EventValuePair> &evalues);
    //停止订阅请求
    void stopSubcriptRequest(SubscriptServiceEntry &);
    ByteArray getOptionData(const string& sdAdddr);
};


//用于管理本地的服务（someipmanager中成员）和 接受到对方的SD数据解析（局部变量）
class SomeIpSd
{
public:
    SomeIpSd(UINT16 clinetId);
    SomeIpSd(const SomeIpMessageHead& head);
    ServieEntryData entryes;

    AllSdMsg makeSdMessage();
    ByteArray makeSdMessage(const ServiceId& id);//单独做一个Sd message，用户回复别人的发现
    ByteArray makeSdMessageForRespFind();//用于回复别人的发现
    ByteArray makeSubscriptData();//用于生成订阅数据
    void setSdInterfaceVersion(int version);
    void deCodeSdDataFromRaw(ByteArray& data);//只解析Sd数据部分
    const SomeIpMessageHead& getHead()const{return someIpMsgHead;}

    vector<POption> optionListOfRecvSd;
private:
    SomeIpMessageHead someIpMsgHead;
    bool decodeOptionsFromRaw(ByteArray& data);
    void decodeEntrysFromRaw(ByteArray& data);

};
typedef shared_ptr<SomeIpSd> PSomeIpSd;

POption creatOptionFromRaw(OptionType tp,ByteArray &data);
}
#endif // SOMEIPSD_H


