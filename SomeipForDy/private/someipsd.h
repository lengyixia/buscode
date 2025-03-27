#ifndef SOMEIPSD_H
#define SOMEIPSD_H

#include <map>
#include <stdint.h>
#include <vector>
#include <memory>
#include "SomeIpDefine.h"
#include "someipmessagehead.h"
#include "CommunicationEndPoint.h"
#include <functional>

using namespace std;
namespace DySomeIp {

typedef pair<ElementValue,ByteArray> FieldValue;
struct OptionReferenced{
    uint8_t option1index;
    uint8_t option2index;
    union{
        struct {
            uint8_t numberOfOpt1:4;
            uint8_t numberOfOpt2:4;
        }numberOfOpt;
        uint8_t numberOfOptByte;
    }numberOfOpts;
};


class OptionDataBase{
public:
    OptionDataBase(OptionType optType):type(optType),reserved(0){}
    OptionType type;
    uint8_t reserved;
    virtual ByteArray makeOptionData()const=0;
    virtual bool isRelyable()const{return false;} //是否可信（TCP）
    bool operator==(const OptionDataBase& other)
    {
        return makeOptionData()==other.makeOptionData();
    }
};
typedef shared_ptr<OptionDataBase> POption;
typedef std::function<void(int,int,ElementValue)> EventValueCallBack;

int find(const POption& op, const vector<POption> &opList);

class SdEntryBase{
public:
    ServiceEntryType type;
    ServiceId serviceId;
    ServiceInsId instanceId;
    uint8_t majorVersion;
    uint32_t makeEventKey(uint16_t evetgroupid)const{return ((uint32_t)serviceId<<16)+evetgroupid;}
    union{
        struct{
            uint32_t ttl:24;
            uint32_t notUsed:8;
        } ttlRaw;
        uint8_t ttlBytes[3];
    } ttlTime; //单位s
    OptionReferenced optionRefer;
    void setnNotifierEventValueCb(EventValueCallBack cb);
protected:
    //在生成SD数据时，要先调用此函数
    virtual void dealOptionData(vector<POption>& optionUsedList)=0;
    void notifierEventValueToUser(const int &serviceId, const int &eventId, const ElementValue &);
    bool decodeValueFromRaw(FieldValue& field);
    bool encodeVlaueToRaw(FieldValue& field);

private:
    EventValueCallBack callback=nullptr;
};

typedef shared_ptr<SdEntryBase> PSdEntryBase;
typedef std::pair<POption/*对方的EndPoint*/,PComEndPiont/*我方发数据使用的socket*/> CommInfo;
class ProvideServiceEntryInfo:public SdEntryBase{

public:
    uint32_t minVersion;
    void makeOfferEntryDataFromThis(ByteArray& ret,vector<POption>& optionList);

   //处理订阅事件，并生成回复消息
   ByteArray newSubcpriptRequest(int eveGroupId,POption option);
    //停止订阅请求
    void stopSubcriptRequest(int eveGroupId,POption option);

    const vector<POption>& getOptions(){return m_optionList;}
    bool addOption(const POption& opt);

    void getEventValue(int e/*event ID*/,ByteArray& value);
    void setEventValue(int e,ByteArray& value);

    //用于用户层设定和读取值
    void getEventValuePhy(int e,ElementValue& value);
    void setEventValuePhy(int e,ElementValue& value);
private:
    vector<POption> m_optionList;//提供服务时的选项列表
    void dealOptionData(vector<POption>& optionUsedList);
    map<int,FieldValue> eventValueMap; //事件/属性值列表
    map<int/*事件组*/,vector<int>/*事件列表*/> EventOfEventGroup; //事件和事件组关系

};
typedef shared_ptr<ProvideServiceEntryInfo> ProviceServiceEntry;



class RequiredServiceEventEntryInfo:public SdEntryBase{
public:

    uint32_t minVersion;
    bool subscritptWhenFound=false; //当发现服务时是否需要订阅
    bool isReliable=false; //是否必须可信;如果为真，当远端提供TCP选项时，使用TCP连接
    //以下数据用于订阅
    SUBSCRIPT_TYPE subscritptType;
    union{
        struct{
            uint8_t counter:4; //不使用，置为0
            uint8_t reserved2:3;
            uint8_t initialDataRequestFlag:1;
        }flag;
        uint8_t flagsRaw;
    }flags;
    uint16_t eventGroupId;

    //用于服务订阅控制
    RequiredServiceEventState state=INIT;


    void makeFindEntryDataFromThis(ByteArray& ret);
    void setRemoteServerOption(const vector<POption>& list){remoteServerOptionList=list;}
    POption creatSubsCriptOption(); //创建订阅时使用的Option;

    //用于软件内部接收和发送
    void setEventValue(int e/*event ID*/,ByteArray value);
    void getEventValue(int e,ByteArray& value);

    //用于用户层设定和读取值
    void getEventValuePhy(int e,ElementValue& value);
    void setEventValuePhy(int e,ElementValue& value);
private:
    void dealOptionData(vector<POption>&);
    vector<POption> remoteServerOptionList;//服务端提供此服务的接口信息，远端提供此服务的端口信息，用于 getter和setter时发信息
    map<int,FieldValue> EventValueMap;
};

typedef shared_ptr<RequiredServiceEventEntryInfo> RequiredServiceEntry;

//订阅服务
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
    uint16_t eventGroupId;
    //用于处理对方的请求时存储Option
    void setOption(const POption& opt){optionForSubscript=opt;}
    POption getOption()const{return optionForSubscript;}

    void makeSubscriptEntryDataFromThis(ByteArray& ret,vector<POption>& optionList);


private:
    void dealOptionData(vector<POption>& optionUsedList);
    POption optionForSubscript=nullptr;//订阅服务时提供的option列表
};
typedef shared_ptr<SubcriptServiceEventEntryInfo> SubscriptServiceEntry;
//注意：除了OfferService,StopOfferService,Subscribe Event Group,Stop Subscribe Event Group 方法，
//其他方法都不允许带EndPointOptionOption
class Ipv4EndPointOption:public OptionDataBase{
public:
    Ipv4EndPointOption():OptionDataBase(Ipv4EndPointOption_Tp){}
    bool isRelyable()const override{return L4Protocol==0x6;}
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
    ByteArray ipv6Addr;
    uint8_t reserved2=0x0;
    uint8_t L6Protocol;//TCP(0x6) Or Udp(0x11)
    uint16_t portNumber;
    ByteArray makeOptionData()const override;
};

class MulticastIpv4Option:public OptionDataBase{
public:
    MulticastIpv4Option():OptionDataBase(Ipv4MultiEndPointOption_Tp){}
    uint32_t multiAddr;
    uint8_t reserved2;
    uint8_t L4Protocol;//TCP(0x6) Or Udp(0x11)
    uint16_t portNumber;
    ByteArray makeOptionData()const override;
};

class MulticastIpv6Option:public OptionDataBase{
public:
    MulticastIpv6Option():OptionDataBase(Ipv6MultiEndPointOption_Tp){}
    ByteArray ipv6MultiAddr;
    uint8_t reserved2=0x0;
    uint8_t L6Protocol;//TCP(0x6) Or Udp(0x11)
    uint16_t portNumber;
    ByteArray makeOptionData()const override;
};

class LoadBalencingOption:public OptionDataBase{
public:
    LoadBalencingOption():OptionDataBase(LoadBalenceOption_Tp){}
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
};

class ConfigrationOption:public OptionDataBase{
public:
    ConfigrationOption():OptionDataBase(ConfigOption_Tp){}
    vector<string> configData;
    ByteArray makeOptionData()const override;
};


struct ServieEntryData{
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
    map<ServiceId,SubscriptServiceEntry> subscriptEvent;

public:
    ByteArray makeSDData(vector<POption>& optionList);
    ByteArray makeSDData(const ServiceId&,vector<POption>& optionList);
};


//在组装好各部分数据后填充到此结构体
class SomeIpSd
{
public:
    SomeIpSd();
    SomeIpSd(const SomeIpMessageHead& head);
    ServieEntryData entryes;
    vector<POption> optionList;
    ByteArray makeSdMessage();
    ByteArray makeSdMessage(const ServiceId& id);//单独做一个Sd message，用户回复别人的发现
    void setSdInterfaceVersion(int version);
    void setSdClientId(int id);

    void deCodeDataFromRaw(ByteArray& data); //解析完整的包
    void deCodeSdDataFromRaw(ByteArray& data);//只解析Sd数据部分
    SomeIpMessageHead& getHead() {return someIpMsgHead;}
private:
    SomeIpMessageHead someIpMsgHead;
    bool decodeOptionsFromRaw(ByteArray& data);
    void decodeEntrysFromRaw(ByteArray& data);
};
typedef shared_ptr<SomeIpSd> PSomeIpSd;
}
#endif // SOMEIPSD_H


