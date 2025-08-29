#ifndef USERTOPORT_H
#define USERTOPORT_H
#include "wizbus_basic_c++.h"
#include "blockingconcurrentqueue.h"
#include "GlobalDefine.h"
#include <shared_mutex>
#include <unordered_map>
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
typedef std::function<void(int/*Fr:cycylecount,Others:not used*/,MessageID&,std::string& msgName)> IdCalcFunc;
class Filter
{
public:
    Filter(WizbusProtocol p,const wbMessageFilter* f)
        :directionFilter(f->directionFilter),filterType(f->filterType),filterMode(f->filterMode)
        ,protocol(f->protocol)
    {
        wb_uint32_t idLen=2;
        if(filterType==2)
            idLen= f->idLeng;

        switch (p) {
        case WizbusCAN:
            idList.insert(idList.end(),(uint32_t*)f->idList,(uint32_t*)f->idList+idLen);
             break;
        case WizbusLIN:
            for(wb_uint32_t i=0;i<idLen;i++){
                idList.emplace_back((uint32_t)f->idList[i].linId.linId);
            }
            break;
        case WizbusFLEXRAY:
            for(wb_uint32_t i=0;i<idLen;i++){
                idList.emplace_back((uint32_t)f->idList[i].flexrayId.slotId);
            }
            break;
        default:
            break;
        }
    }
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
    enum RecvResult{
        RecvSuccess=0,
        DataLengthError=1,
        NotListend=2,
        FilterNotMatch=3
    };
    PortBasic(uint16_t maxbuffer,bool enablePolling);
    virtual ~PortBasic();
    void addMessageFilter(WizbusProtocol,const wbMessageFilter*);
    bool getMessageFilter(WizbusProtocol p, wbMessageFilter*);
    void clearFilter();
    RecvResult recvDataMessage(const SPData& data,const std::string& portName);
    void recvBusLoadMessage(const SPData& data,const std::string& portName);
    void recvBusErrorMessage(const SPData& data,const std::string& portName);
    int readDataMessages(RxDataMessage* msg, wb_uint32_t *realnum, uint64_t waitTime);//读取数据
    int readDataMessages(PRxMsgVec& vec,wb_uint32_t *realnum,uint64_t waitTime);//读取数据
    int readDataMessagesBlocked(RxDataMessage* msg, wb_uint32_t *realnum, uint64_t waitTime);//堵塞读取数据，一直等到读取到最多，或返回超时（每读到最大个数）
    int readDataMessagesBlocked(PRxMsgVec& vec,wb_uint32_t *realnum,uint64_t waitTime);//堵塞读取数据，一直等到读取到最多，或返回超时（每读到最大个数）
    int getMsgNum()const;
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
    virtual void clearDiagRespBuffer();
    virtual bool ifMessageMatchFilter(const SPData& data);
    virtual bool ifPortListened(const std::string& str);
    virtual void addListenPort(const std::string& str);
    virtual void removeListenPort(const std::string& str);

protected:
    uint16_t maxDataBufferLen;
    DevData DeviceRawData;//原始数据

    std::mutex cbFunctionMutex;
    RECV_FUNCITON_OBJECT callBackFunction=nullptr;
    BUSLOAD_FUNCTION_OBJ busLoadCallback=nullptr;
    BUS_ERROR_FUNCTION_OBJ effCallback=nullptr;

    std::mutex filterMutex;
    typedef std::shared_ptr<Filter> PFilter;

    std::unordered_map<WizbusProtocol,PFilter> msgFilterMap;

    BusLoad  busLoad; //负载率
    BusError busError;  //错误帧
    void checkRxBufferSize();
    int allThrowAway=0;
    bool m_enablePolling;


};

#endif // USERTOPORT_H
