#ifndef SOMEIPDEFINE_H
#define SOMEIPDEFINE_H

#include <stdint.h>
#include <vector>
#include <algorithm>
#include <functional>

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
    ERROR_ACK =0xc1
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
E_WRONG_MESSAGE_TYPE =	0x0A //	消息类型错误。

};

enum RequiredServiceEventState{
    INIT = 0,
    SERVICE_FOUND=1,//服务已经发现
    SUBSCRIPT_REQUEST_SEND=2,//订阅请求已发送
    SUBSCRIPT_SUCCESS=3, //订阅成功
    SERVICE_SERVER_STOP=0,
};

enum UseOptionType{
    UseUdpAndTcpOption = 0,
    UseUdpOptionOnly = 1,
    UseTcpOptionOnly = 2
};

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

enum ElementValueType:char{
    E_UNKOWN_TYPE=0,
    E_CHAR=1,
    E_UCHAR=2,
    E_WORD=3,
    E_SHORT=E_WORD,
    E_UWORD=4,
    E_USHORT=E_UWORD,
    E_DWORD=5,
    E_INT=E_DWORD,
    E_UDWORD=6,
    E_UINT=E_UDWORD,
    E_FLOAT=7,
    E_LONGLONG=8,
    E_DOUBLE=9,
    E_STRING=10, //string类型
    E_STUCTURE //结构体类型
};

struct ElementValue{
    ElementValueType elementType=E_UNKOWN_TYPE;
    union{
        int8_t chData;
        uint8_t uchData;
        int16_t shData;
        uint16_t ushData;
        int32_t  inData;
        uint32_t uinData;
        float    flData;
        int64_t  llData;
        uint64_t ullData;
        double   dbData;
        uint8_t  rawData[8];
        int8_t*  stringData;
        int8_t*  structureData;
    } Data;
    uint32_t structureDataLen;
    int getTypeLen()const{
        if(elementType==E_STUCTURE)
            return structureDataLen;
        return getTypeLen(elementType);
    }
    static int getTypeLen(ElementValueType type){
        switch (type) {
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
        case E_DOUBLE:
            return 8;
        case E_STUCTURE:
        case E_STRING:
        case E_UNKOWN_TYPE:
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

    void setStructureValue(void* p,int len){
        Data.structureData=(int8_t*)p;
        structureDataLen=len;
    }
    void clear(){
        Data.ullData=0;
        structureDataLen=0;
    }
};
typedef uint16_t ServiceId;
typedef uint16_t ServiceInsId;
typedef uint16_t MethodId;
typedef uint16_t NotifierId;

typedef std::vector<char> ByteArray;

struct FieldFunction{
    MethodId getter = -1;
    MethodId setter = -1;
    NotifierId notify = -1;
};

struct SessionInfo{
    uint16_t clientId=0;
    uint16_t sessionId=1;
};

struct ServiceField{
    char* fieldName;
    ElementValue fieldValue;
    FieldFunction fieldFunction;
};
struct EventGroupInfo
{
    uint16_t eventGroupId;
    NotifierId *notifierId;
    uint16_t idNumber;
};

struct SomeIpSdAddressParamit{
    const char* destSdIp;
    int destPort;
};
//用于提供服务
struct OfferServiceInfo{
    ServiceId serviceId;
    ServiceInsId instanceId;
    uint16_t majorVersion;
    uint32_t ttl;
    uint32_t minorVersion;

    ServiceField* field;
    uint16_t fieldNumber;
    EventGroupInfo* eventGroup;
    uint16_t eventGroupNumber;

    SomeIpSdAddressParamit sdAddrParamit;
};

//用于订阅服务
struct EventGroupInfoForSuscript{
    uint32_t ttl;
    bool initialData;
    bool subscritptWhenFound=true; //当发现服务时是否需要订阅
    bool isReliable=false; //是否必须可信;如果为真，当远端提供TCP选项时，使用TCP连接

    uint16_t eventGroupId;
};
struct RequiredServiceInfo{
    ServiceId serviceId;
    ServiceInsId instanceId;
    uint16_t majorVersion;
    uint32_t ttl;
    uint32_t minorVersion;

    ServiceField* field;
    uint16_t fieldNumber;
    EventGroupInfoForSuscript groupToSubscript;

    SomeIpSdAddressParamit sdAddrParamit;
};


template<typename T>
ByteArray changeEndian(T& t){
    ByteArray arr=ByteArray((char*)&t,(char*)&t+sizeof(t));
    reverse(arr.begin(),arr.end());
    return arr;
}

template<typename T>
void changeEndianSelf(T& t){
    std::reverse((char*)&t,(char*)&t+sizeof(t));
}
constexpr uint32_t someIpMsgLen=sizeof(SessionInfo)
                                  +1/*SomeIp Version byte*/
                                  +1/*interface version byte*/
                                  +1/*message type*/
                                  +1/*return code*/;
typedef std::function<void(ServiceId serviceId,MethodId methodId,const char* fieldName,const ElementValue* value)> ValueCallBackObj;

#endif // SOMEIPDEFINE_H
