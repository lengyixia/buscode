#ifndef DEBUS_SOMEIPDEFINE_H
#define DEBUS_SOMEIPDEFINE_H
#include <stdint.h>
#include <vector>
#include <algorithm>
#include <functional>
#include <memory>
#include <cstring>
#include <atomic>


enum SomeIpError{
    SOMEIP_SUCCESS = 0,
    SOMEIP_LIB_NOT_INIT = -1,
    METHOD_NOT_FOUND =-2,
    SERVICE_NOT_FOUND =-3,
    NETWORK_INTERFACE_INVALID = -4,
    UDP_JOIN_MULTICAST_FAIL = -5,
    NO_OFFER_SERVICE_ENDPOINT_FOUND = -6,
    CREAT_ENDPOINT_TO_SENDDATA_FAIL = -7,
    BIND_SD_PORT_FAIL = -8,

    INVALID_ARXML_HANDLE = -100,
    NEED_MORE_SPACE = -101,
    SERVICE_NAME_NOT_FOUND = -102,
    FIELD_NAME_NOT_FOUND = -103,
    PATH_IS_INVALID = -104,
    ELEMENT_IS_NOT_VECTOR = -105,
    OVER_MAX_VECTOR_SIZE = -106,
    VALUE_TYPE_NOT_MATCH = -107,
    FUNCTION_PARAMIT_ERROR =-108,
    GET_FIELD_CPPINFO_FAIL =-109,
    GET_FIELD_CHILDREN_CPPINFO_FAIL =-110,
    GET_METHOD_ARGPARA_FAIL =-111,
    GET_METHOD_ARGPARA_CPP_FAIL =-112,
    GET_METHOD_ARGPARA_CPPINFO_FAIL =-113,
    METHOD_NAME_NOT_FOUND =-114,

    CONNECT_TO_IENGINE_FAIL = -201,

    ARXML_PARSER_SUCCESS=SOMEIP_SUCCESS,
    MSGPATH_NOT_FOUND_IN_ARXML = 1,
    NULLPTR_IN_ARXML = 2,
    ARXML_PARSE_FAIL = 3,
    PARSE_RAWDATA_ERROR = 4

};

enum ServiceEntryType:uint8_t{
    FINDSERVICE=0,
    OFFERSERVICE=1,            //当ttl=0时为停止服务
    SUBSCRIBE_EVENTGROUP=0x6,  //当ttl为0时是停止订阅
    SUBSCRIBE_ACK=0x7, //订阅结果回复,ttl=0为否定应答
};

enum SomeIpMsgType:uint8_t{
    REQUEST =0x0,
    REQUEST_NO_RETURN =0x1,
    NOTIFYCATION =0x2,
    REUQEST_ACK =0X40,
    REQUEST_NO_RETURN_ACK =0x41,
    NOTIFYCATION_ACK = 0x42,
    RESPONSE =0x80,
    ERROR_SM= 0x81,
    RESPONSE_ACK =0xc0,
    ERROR_ACK =0xc1,

    //SOMEIP TP(分包处理)
    TP_REQUEST =0x20,
    TP_REQUEST_NORETURN =0x21,
    TP_NOTIFYCATION =0x22,
    TP_RESSPONSE =0xA0,
    TP_ERROR =0xA1,
};

enum ServiceRole{
    UNKNOWN = 0,
    OFFER = 1,
    CUSTOMER = 2
};

enum MethodArgDirection{
    ARGIN = 0,
    ARGOUT =1
};

enum SomeIpReturnCode{
E_OK	= 0x00,	//操作成功。
E_NOT_OK =	0x01,	//一般错误。
E_UNKNOWN_SERVICE =	0x02,//	请求的服务未知。
E_UNKNOWN_METHOD =	0x03,//	请求的方法未知。
E_NOT_READY =	0x04,//	服务未准备好。
E_NOT_REACHABLE =	0x05,//	服务不可达。
E_TIMEOUT =	0x06,//	操作超时。
E_WRONG_PROTOCOL_VERSION =	0x07,//	协议版本不匹配。
E_WRONG_INTERFACE_VERSION =	0x08,//	接口版本不匹配。
E_MALFORMED_MESSAGE =	0x09,//	消息格式错误。
E_WRONG_MESSAGE_TYPE =	0x0A, //	消息类型错误。
E_E2E_REPEATED =	0x0B, //	E2E重复。
E_E2E_WRONG_SEQUENCE =	0x0C, //	E2E重复。
E_E2E =	0x0D, //	没有进一步的E2E。
E_E2E_NOT_AVALIABLE =	0x0E, //	没有进一步的E2E。
E_E2E_NO_NEW_DATA =	0x0F, //	没有进一步的E2E。

};

enum RequiredServiceFindState{
    INIT = 0,
    SERVICE_SERVER_STOP=0, //服务提供端已经停止提供服务
    SERVICE_FOUND=1,//服务已经发现
};
enum EventGroupSubsriptState{
    SUBSCRIPT_REQUEST_SEND=0,//订阅请求已发送
    SUBSCRIPT_FAIL=1,//订阅失败
    SUBSCRIPT_SUCCESS=2, //订阅成功
    SUBSCRIPT_REPEAT   //订阅成功后再发送订阅，进入此状态
};

//服务数据传输方式
enum DataTransmitProtocol{
    UseUdpOrTcp = 0, //可以使用UDP或TCP传输
    UseUdpOnly = 1,  //使用UDP传输
    UseTcpOnly = 2   //使用TCP传输
};

//IP地址种类
enum IpFamily{
    IpV4=0,
    IpV6=1
};

enum OptionType:char{
    ConfigOption_Tp = 0x1,
    LoadBalenceOption_Tp = 0x2,
    Ipv4EndPointOption_Tp = 0x4,
    Ipv6EndPointOption_Tp = 0x6,
    Ipv4MultiEndPointOption_Tp = 0x14,
    Ipv6MultiEndPointOption_Tp = 0x16,
    Ipv4SdEndPointOption_Tp = 0x24,
    Ipv6SdEndPointOption_Tp = 0x26,
};

struct EndPoint{
    IpFamily family;
    char* IpString;
};

//定义一个属性/事件值的类型
enum ElementValueType:int{
    E_UNKOWN_TYPE=0,
    E_BOOL,
    E_UCHAR,
    E_CHAR,
    E_UWORD,
    E_USHORT=E_UWORD,
    E_WORD,
    E_SHORT=E_WORD,
    E_UDWORD,
    E_UINT=E_UDWORD,
    E_DWORD,
    E_INT=E_DWORD,
    E_ULONGLONG,
    E_LONGLONG,
    E_FLOAT,
    E_DOUBLE,
    E_STRING, //string类型
    E_COMPLEX_TYPE, //复合类型类型，使用连续字节数组存储


};

struct ElementValue{
    union{
        int8_t boolData;
        int8_t chData;
        uint8_t uchData;
        int16_t shData;
        uint16_t ushData;
        int32_t  inData;
        uint32_t uinData;
        float    flData;
        int64_t  llData;
        uint64_t ullData=0;
        double   dbData;
        uint8_t  rawData[8];
        const char*  stringData;
        int8_t*  complexData;
    } Data;
    uint32_t complexDataLen=0; //复合类型
    ElementValueType elementType=E_UNKOWN_TYPE;
    int getTypeLen()const{
        if(elementType==E_UNKOWN_TYPE)
            return -1;
        if(elementType==E_COMPLEX_TYPE)
            return complexDataLen;
        if(elementType==E_STRING)
            return strlen((const char*)Data.stringData);
        return getTypeLen(elementType);
    }
    static int getTypeLen(ElementValueType type){
        switch (type) {
        case E_BOOL:
        case E_CHAR:
        case E_UCHAR:
            return 1;
        case E_WORD:
        case E_USHORT:
            return 2;
        case E_DWORD:
        case E_UDWORD:
        case E_FLOAT:
            return 4;
        case E_LONGLONG:
        case E_ULONGLONG:
        case E_DOUBLE:
            return 8;
        case E_STRING:
        case E_UNKOWN_TYPE:
        case E_COMPLEX_TYPE:
            return -1;

            break;
        default:
            return 0;
            break;
        }
    }
    void fillTypeByLen(int len){
        switch (len) {
        case 1:
            elementType=E_UCHAR;
            break;
        case 2:
            elementType=E_UWORD;
            break;
        case 4:
            elementType=E_UDWORD;
            break;
        case 8:
            elementType=E_LONGLONG;
            break;
        default:
            elementType=E_UNKOWN_TYPE;
            break;
        }
    }

    double value()const{
        switch (elementType) {
        case E_CHAR:
        case E_BOOL:
            return Data.chData;
        case E_UCHAR:
            return Data.uchData;
        case E_WORD:
            return Data.shData;
        case E_USHORT:
            return Data.ushData;
        case E_DWORD:
            return Data.inData;
        case E_UDWORD:
            return Data.uinData;
        case E_FLOAT:
            return Data.flData;
        case E_LONGLONG:
            return Data.llData;
        case E_ULONGLONG:
            return Data.ullData;
        case E_DOUBLE:
            return Data.dbData;
            break;
        default:
            return 0;
            break;
        }
    }
    bool setValue(ElementValueType type,double value){
        elementType=type;
        switch (type) {
        case E_CHAR:
        case E_BOOL:
            Data.chData=value;
            break;
        case E_UCHAR:
            Data.uchData=value;
            break;
        case E_WORD:
            Data.shData=value;
            break;
        case E_USHORT:
            Data.ushData=value;
            break;
        case E_DWORD:
            Data.inData=value;
            break;
        case E_UDWORD:
            Data.uinData=value;
            break;
        case E_FLOAT:
            Data.flData=value;
            break;
        case E_LONGLONG:
            Data.llData=value;
            break;
        case E_ULONGLONG:
            Data.ullData=value;
            break;
        case E_DOUBLE:
            Data.dbData=value;
            break;
        default:
            return false;
            break;
        }
        return true;
    }
    bool setValue(double value){
        return setValue(elementType,value);
    }

    void setComplexValue(ElementValueType type,void* p,int len){
        elementType=type;
        Data.complexData=(int8_t*)p;
        complexDataLen=len;
    }

    void clear(){
        Data.ullData=0;
        complexDataLen=0;
    }
};
typedef uint16_t ServiceId; //服务的ID
typedef uint16_t ServiceInsId; //服务的实例Id
typedef uint16_t EventGroupId; //事件组的ID
typedef uint16_t MethodId;  //方法的ID
typedef uint16_t NotifierId; //通知的ID
typedef MethodId EventId;  //事件ID

typedef std::vector<char> ByteArray;

struct FieldValue{
    char* value;
    uint32_t len=0;
};

typedef FieldValue MethodParamit;

//定义一个Field所支持的方法：65535代表不支持此方法
struct FieldFunction{
    MethodId getter = 65535;
    MethodId setter = 65535;
    NotifierId notify = 65535;
};

//定义一个属性的参数：包括名称、值、方法
struct ServiceField{
    const char* fieldName;
    FieldValue fieldValue;
    FieldFunction fieldFunction;
};
//定义事件组：事件组可能包括多个事件
struct EventGroupInfo
{
    NotifierId *notifierId;
    uint16_t idNumber;
    EventGroupId eventGroupId;
};


//定义添加提供服务时使用的结构体
struct OfferServiceInfo{
    ServiceId serviceId; //服务ID
    ServiceInsId instanceId; //服务实例的ID
    uint16_t majorVersion; //服务主版本
    uint16_t fieldNumber; //服务属性的个数
    ServiceField* field; //服务的field数组首地址
    uint32_t ttl = 3;        //服务的ttl时间，一般为3
    uint16_t reserved;
    uint16_t eventGroupNumber; //服务的事件组的个数
    EventGroupInfo* eventGroup;//事件组的数组的首地址
    uint32_t minorVersion; //服务子版本
    uint32_t methodIdNumber; //服务所支持的方法（远程调用）的个数
    MethodId* methodId;  //方法的数组首地址
    };

//定义事件组的详细信息
//该结构体在64位环境为8字节对齐，总大小16字节
//在32位环境为4字节对齐，总大小12字节
struct EventGroupInfoForSuscript{
    uint16_t* eventGroupId; //事件组的ID数组的首地址
    uint32_t ttl = 3;
    uint16_t eventGroupNum; //事件组的个数，可以为0，表示订阅全部事件组
    uint16_t initialData: 1; //订阅成功后是否需要服务提供端立即发送一次值
    uint16_t subscritptWhenFound: 1; //发现服务后是否立即订阅
    uint16_t isReliable: 1; //是否优先使用TCP传输
};

//定义添加订阅服务时用到的结构体
struct RequiredServiceInfo{
    ServiceId serviceId;
    ServiceInsId instanceId;
    uint16_t majorVersion;
    uint16_t fieldNumber;
    ServiceField* field;
    EventGroupInfoForSuscript groupToSubscript;
    uint32_t ttl = 3;
    uint32_t minorVersion;
    uint64_t reserved;
};



struct SubscriptState //订阅/被订阅状态
{
    ServiceId serviceId;
    bool state; //订阅状态
    EventGroupId groupId[64]; //订阅的EventGroup列表
    uint8_t groupIdNumber; //个数
    SubscriptState()=default;
    SubscriptState& operator=(const SubscriptState& other)
    {
        if (this!=&other) {
            serviceId=other.serviceId;
            state=other.state;
            groupIdNumber=other.groupIdNumber;
            std::memcpy(groupId,other.groupId,sizeof(groupId));
        }
        return *this;
    }
};

struct ServiceNotify{
    ServiceId serviceId;
    ServiceInsId instanceId;
    uint16_t majorVersion;
    uint32_t minorVersion;
};

typedef void(*SubscripteStateCallback)(const SubscriptState* OffersState,int OffersStateNumber,
                                        const SubscriptState* requiresState,int requiresNumber);
typedef std::function<void(const SubscriptState* OffersState,int OffersStateNumber,
                           const SubscriptState* requiresState,int requiresNumber)> SubscripteStateCallbackObj;


template <typename T>
struct MyAllocator {
    using value_type = T;

    T* allocate(size_t n) {
        // 自定义内存分配逻辑
        return static_cast<T*>(std::malloc(n +sizeof(T)));
    }
    void deallocate(T* p, size_t) {
        // 自定义内存释放逻辑
        std::free(p);
    }
};

template<typename T>
ByteArray changeEndian(T& t){
    static_assert(std::is_fundamental<T>::value,
                  "T must be a fundamental type");
    ByteArray arr=ByteArray((char*)&t,(char*)&t+sizeof(t));
    reverse(arr.begin(),arr.end());
    return arr;
}

template<>
inline ByteArray changeEndian<std::vector<char>>(std::vector<char>& t){
    ByteArray arr=ByteArray(t);
    reverse(arr.begin(), arr.end());
    return arr;
}

template<typename T>
void changeEndianSelf(T& t){
    static_assert(std::is_fundamental<T>::value,
                  "T must be a fundamental type");
    std::reverse((char*)&t,(char*)&t+sizeof(t));
}

template<>
inline void changeEndianSelf<ByteArray>(ByteArray& arr){
    std::reverse(arr.begin(),arr.end());
}

//以太网原始数据
class EthRawData{
public:
    static EthRawData* create(uint64_t datalen){
        return new(datalen)EthRawData;
    }

    EthRawData* makeCopy()const{
        EthRawData* copy=static_cast<EthRawData*>(std::malloc(sizeof(EthRawData)+dataLeng));
        memcpy(copy,this,sizeof(EthRawData)+dataLeng);
        return copy;
    }

    static void* operator new(size_t size,uint64_t datalen) {
        EthRawData* p=static_cast<EthRawData*>(std::malloc(size+datalen));
        if(!p)
            throw(std::bad_alloc());
        p->dataLeng=datalen;
        // 内存屏障,保证p->dataLeng赋值成功
        std::atomic_thread_fence(std::memory_order_seq_cst);
        // 或者可以添加一个空的asm语句防止优化
        // asm volatile("" : : : "memory");
        return p;
    }

    // 类特定的 delete 运算符
    static void operator delete(void* p) noexcept {
        std::free(p);
    }

private:

    void operator =(const EthRawData& other)=delete;

    //禁用数组形式
    static void* operator new[](size_t size) = delete;
    static void operator delete[](void* p) = delete;
    //禁用placement new
    static void* operator new(size_t size, void* ptr) =delete;
    EthRawData(){};
    //柔性数组无法字节拷贝,拷贝构造函数禁用
    EthRawData(const EthRawData& other)=delete;

public:
    uint8_t isTcp;
    uint8_t isTx;
    uint8_t isSomeIpSd;
    uint8_t ipLen;
    uint8_t remoteIp[16];//远端的地址，对于发送来说是目标地址，对于接收来说，是发送方的地址
    uint16_t remotePort;
    uint16_t reseved1;//填充字节，保留
    uint32_t reseved2[2];//保留
    uint64_t timeStamp;//us
    //数据长度，指示data中有效字节长度
    uint32_t dataLeng;
    uint8_t reserved3[3];
    //柔性数组，实际长度可能超过1
    uint8_t data[1];
};


typedef std::shared_ptr<EthRawData> PEthRawData;
typedef std::function<void(const PEthRawData&&)> EthRawDataCallbackObj;
typedef void (*EthRawDataCallback)(const EthRawData*);


typedef std::function<void(ServiceId serviceId,MethodId methodId,const FieldValue* value,char returnCode,const char* fieldName)> FieldValueMethodCallRespCallbackObj;
typedef std::function<void(ServiceId serviceId,MethodId methodId,const FieldValue* in,FieldValue* output)> MethodCallRunObj;
#endif // DEBUS_SOMEIPDEFINE_H
