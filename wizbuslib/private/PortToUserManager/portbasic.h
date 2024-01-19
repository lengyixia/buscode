#ifndef USERTOPORT_H
#define USERTOPORT_H
#include "wizbus_basic_c++.h"
#include "blockingconcurrentqueue.h"
#include "GlobalDefine.h"
#include <shared_mutex>
#include <unordered_map>>
using namespace wizbus;

enum FilterType:unsigned char{
    NoFilter=0,
    BlackFilter=1,
    WhileFilter=2
};

enum WIZBUS_PROTOCOL_VERSION
{
    WIZBUS_V1,
    WIZBUS_V2
};
typedef TxDataArray SPData;
typedef std::pair<std::string,SPData> PortNameData;
typedef std::shared_ptr<PortNameData> PPortNameData;
typedef moodycamel::BlockingConcurrentQueue<PPortNameData> DevData;
typedef std::pair<std::atomic_uint64_t,std::atomic_uint16_t> BusLoad;
typedef std::tuple<std::atomic_uint64_t,
                   std::atomic_uint8_t,
                   std::atomic_uint8_t,
                   std::atomic_uint32_t
                   > BusError;

typedef std::function<void(int/*cycylecount*/,MessageID&,std::string& msgName)> FrIdCalcFunc;

class Filter
{
public:
    Filter(const wbMessageFilter* f)
        :directionFilter(f->directionFilter),filterType(f->filterType),filterMode(f->filterMode)
        ,protocol(f->protocol)
    {
        if(filterType==2)
        {
            idList.insert(idList.end(),(uint32_t*)f->idList,(uint32_t*)f->idList+f->idLeng);
            return;
        }
        idList.insert(idList.end(),(uint32_t*)f->idList,(uint32_t*)f->idList+2);
        };
    ~Filter(){}
    wb_uint8_t directionFilter;
    wb_uint8_t filterType;
    wb_uint8_t filterMode;
    wb_uint8_t  protocol;
    std::vector<uint32_t> idList;
    wb_uint32_t reserved[4]; //保留字节,扩展用
};

//用户连接端口/设备的实例
class PortBasic
{
public:
    PortBasic(uint16_t maxbuffer,bool enablePolling);
    virtual ~PortBasic();
    void addMessageFilter(const wbMessageFilter*);
    bool getMessageFilter(wbMessageFilter*);
    void clearFilter();
    void recvDataMessage(const SPData& data,const std::string& portName);
    int readDataMessages(RxDataMessage* msg, wb_uint16_t *realnum,uint64_t waitTime);//读取数据
    int readDataMessages(PRxMsgVec& vec,wb_uint16_t *realnum,uint64_t waitTime);//读取数据
    void regesterRecvCallBack(RECV_FUNCITON_OBJECT obj);
    void clearRecvCallBack();
    virtual void setEnalbePolling(bool v){m_enablePolling=v;}
    //注册负载率的回调函数
    void regestBusLoadCallBack(BUSLOAD_FUNCTION_OBJ);
    void clearBusLoadCallBack();
    void regestBusEffCallBack(BUS_ERROR_FUNCTION_OBJ);
    void clearBusEffCallBack();
    void readBusLoad(wb_uint64_t*,wb_uint16_t*);
    void readBusError(wb_uint64_t*, wb_uint8_t*rxeff, wb_uint8_t *txeff, wb_uint32_t *lost);
    virtual void clearRxBuffer()=0;//清空当前缓冲区数据
    virtual bool ifMessageMatchFilter(const SPData& data);
    virtual bool ifPortListened(const std::string& str);
    virtual void addListenPort(const std::string& str);
    virtual void removeListenPort(const std::string& str);

    static void registerFrIdCalcFunc(const std::string&,const FrIdCalcFunc&);
    static void delFrIdCalcFunc(const std::string&);

protected:
    uint16_t maxDataBufferLen;
    DevData DeviceRawData;//原始数据
    RECV_FUNCITON_OBJECT callBackFunction=nullptr;
    BUSLOAD_FUNCTION_OBJ busLoadCallback=nullptr;
    BUS_ERROR_FUNCTION_OBJ effCallback=nullptr;

    std::mutex filterMutex;
    std::shared_ptr<Filter> messageFilter;

    BusLoad busLoad; //负载率
    BusError  busError;  //错误帧
    void checkRxBufferSize();
    int allThrowAway=0;
    bool m_enablePolling;

    static std::unordered_map<std::string,FrIdCalcFunc> FrIdCalcFuncMap; //计算flexray id 的函数
    static std::shared_mutex FrIdCalcFuncMapMutex;
};

#endif // USERTOPORT_H
