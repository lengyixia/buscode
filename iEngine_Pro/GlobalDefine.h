#ifndef GLOBALDEFINE_H
#define GLOBALDEFINE_H
#include <QSharedPointer>
#include <QByteArray>
#include "concurrentqueue.h"
enum BusType:unsigned char{
    BUS_CAN = 0,
    BUS_LIN,
    BUS_FLEXRAY,
    BUS_ETHERNET,
    BUS_IOCONTROLLER,
    BUS_AToB,    //A2B
    BUS_UNKNWON=0XFF
};
Q_DECLARE_METATYPE(BusType)

typedef enum DevType:unsigned char{
    Wizbus=0,  //Wizbus模块
    WizbusWithIOController=Wizbus,//Wizbus和IO混合模块
    WizbusA2B=Wizbus,//A2B
    EthGateWay,//以太网网关
    WizbusWithEthGateWay=EthGateWay,//以太网网关和Wizbus混合模块
    UNKNOWN=0xff
}TagDeviceType;

struct BusIdentifier{
    BusType busType;
    DevType devType;
    const char* devFindName; //设备发现时的名字
    const char* displayName; //
    const char* sdkUsedName; //
};

constexpr BusIdentifier busIdentifier[]={
    {BUS_CAN,Wizbus,"Can","CAN","can"},
    {BUS_LIN,Wizbus,"Lin","LIN","lin"},
    {BUS_FLEXRAY,Wizbus,"Fr","Flexray","flexray"},
    {BUS_ETHERNET,EthGateWay,"Eth","Ethernet","ethernet"},
    {BUS_IOCONTROLLER,WizbusWithIOController,"IO","IOModule","iocontroller"},
    {BUS_AToB,WizbusA2B,"A2B","A2B","a2b"}

};


enum Function{
    ToDevice = 0,
    ToPort =1,
    OnlyToIengine
};

enum IEngFunction{
    RequestPort = 0,
    RequestDevice ,
    AddListenPort,
    RmListenPort,
    EnableHighSpeedMode,
    DisableHighSpeedMode,
    SetWorkMode,  //指明连接方的功能： 0：Wizbus,1:Someip
    SomeIpData,  //传输的是SomeIp数据
};
namespace CANCon {

/**
     * @brief The status enum
     */
enum Status
{
    NOT_CONNECTED,  /*!< device is not connected */
    CONNECTED       /*!< device is connected */
};

enum Connect_Type
{
    FTDI_USB,  //FTDI公司USB
    FTDI_SERIAL,
    NET_UDP,
    NET_ALL,
#ifdef VPIPE_SUPPORT
    VIRTUAL_PIPE_END,
#endif
    XILINX_ZYNQ_USB, // XILINX_ZYNQ 7000系列
    UNKNOWN=0xf
};
}


struct ConnectKey{
    ConnectKey()=delete;
    ConnectKey(const QString& nm, CANCon::Connect_Type tp):connectName(nm),cType(tp){
      connectKey= connectName+QString::number(cType,16);
    }
    ConnectKey(const ConnectKey& other):connectName(other.connectName),cType(other.cType),
    connectKey(other.connectKey){}
    void operator =(const ConnectKey& other){
        connectName=other.connectName;
        cType=other.cType;
        connectKey=other.connectKey;
    }
    void operator =(ConnectKey&& other){
        connectName=std::move(other.connectName);
        cType=other.cType;
        connectKey=std::move(other.connectKey);

    }
    bool operator ==(const ConnectKey& other)const
    {
        return connectKey==other.connectKey;
    }
    bool operator <(const ConnectKey& other)const{
        return connectKey<other.connectKey;
    }
    const QString& getConnectKeyStr()const{return connectKey;}
    const QString& getConnectName()const{return connectName;}
    const CANCon::Connect_Type& getConnectType()const{return cType;}
    static QString makeConnectKeyStr(const QString& nm, CANCon::Connect_Type tp){
        return nm+QString::number(tp,16);
    }
private:
  QString connectName;
  CANCon::Connect_Type cType;
  QString connectKey;
};

struct DeviceIpAddrInfo{
    QString ip;
    QString mask;
    bool operator!=(const DeviceIpAddrInfo& other)const{
        return ip!=other.ip||mask!=other.mask;
    }
};

/// @date: 2025.02.12 change by mahg
/// @brief:tianjia
template <typename T>
T changeEndian(T& t){
    T t1(t);
    std::reverse((char*)&t1,(char*)&t1+sizeof(T));
    return t1;
}

typedef std::shared_ptr<QByteArray> PByteArr;
typedef moodycamel::ConcurrentQueue<QByteArray> PBConcurrentQue
    ;
const QByteArray endTagV1 = QByteArrayLiteral("\xFF\x00");
const int endTagV1Size=endTagV1.size();
#define ICITS_VENDOR_ID         0x0630UL
#define SAINT_VENDOR_ID         0x0E46UL

#define WIZBUS4_XILINX_ZYNQ_USB_VID         0x0D7DUL
#define WIZBUS4_XILINX_ZYNQ_USB_PID         0x1234UL
#define g_isVendorSupport(v)    (((v) == ICITS_VENDOR_ID) || ((v) == SAINT_VENDOR_ID))
#define g_isWizbus4_Usb(v,p) ((v)==WIZBUS4_XILINX_ZYNQ_USB_VID&&(p)==WIZBUS4_XILINX_ZYNQ_USB_PID)


#endif // GLOBALDEFINE_H
