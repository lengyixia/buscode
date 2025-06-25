#ifndef DYTOZLGMNG_H
#define DYTOZLGMNG_H

#include "config.h"
#include <map>
#include "wizbus_message.h"

using namespace wizbus;


struct CustomTxDataMessage {
    wizbus::TxDataMessage message;
    int chn; //zlg通道值
};

struct WzConfig
{
    uint8_t type; //类型，决定使用哪个配置文件，为0xff为设备
    uint8_t index; //端口序号
    ZCAN_CHANNEL_INIT_CONFIG canConfig;
    PZCAN_LIN_INIT_CONFIG linConfig;
};
class DyToZlgMng;
typedef std::pair<WzConfig,DyToZlgMng*> HandInfo;
class DyToZlgMng
{
public:
    DyToZlgMng();
    DyToZlgMng(UINT type,UINT device_index,UINT reserved);
    ~DyToZlgMng();

    static bool checkHdValid(void*);
    static HandInfo getHandleInfo(void*);
    //设备初始化
    bool getIsOnline();
    UINT getDeviceInfo(ZCAN_DEVICE_INFO*);
    CHANNEL_HANDLE openCanChannel(UINT chn,ZCAN_CHANNEL_INIT_CONFIG*);
    CHANNEL_HANDLE openLinChannel(UINT chn,PZCAN_LIN_INIT_CONFIG);
    static int updateDevcie(char* name,uint16_t len);
    int start(const WzConfig&);
    int reset(const WzConfig&);

    //设置波特率
    int setAbitRate(uint8_t chn,uint64_t rate);
    int setDBitRate(uint8_t chn,uint64_t rate);
    int SetBaudrate(UINT channelIdx, UINT baudrate);
    int SetDataBaudrate(UINT channelIdx, UINT baudrate);
    int setSamplePoint(UINT channelIdx, float sampling);
    int setDataSamplePoint(UINT channelIdx, float sampling);

    //设置filter
    int setFilter(uint8_t chn);
    int clearFilter(uint8_t chn);
    int setFilterMode(uint8_t mode);
    int setFilterEnable(uint8_t chn,uint8_t en);
    int changeFilter(uint8_t chn,uint8_t type,uint8_t mode,uint32_t p1,uint32_t p2);

    //设置终端电阻
    int InitenalResistance(uint8_t chn,uint8_t en);

    //设置周期性消息
    int setperiodmessage(TxDataMessage* msg,uint8_t index,uint32_t cycle,uint8_t delay,uint8_t chn,uint8_t enable);
    int applyPeriodmessage(uint8_t chn);
    int delperiodmessage(uint8_t instance);

    //消息收发
    int  getRecvNnum(const WzConfig&,BYTE option);
    char *getDevName();
    int setRecvMode(bool mode);
    int transmit(const WzConfig&,CustomTxDataMessage*,int len);
    int recvmsg(const WzConfig&,RxDataMessage*,int len,int wait_time,bool option);
    int recvDevicemsg(const WzConfig&,RxDataMessage*,int len,int wait_time);
    int setLinSlaveMsg(const WzConfig&,uint8_t id, uint8_t *data, uint8_t len);
    void clearLinSlaveMsg(const WzConfig&,uint8_t id);
    void clearRxBuff(const WzConfig&);
    void readChnErrInfo(const WzConfig&,ZCAN_CHANNEL_ERR_INFO *)const;
    void readChnStatus(const WzConfig&,ZCAN_CHANNEL_STATUS *)const;

    //设置ip
    int setIP(uint32_t ip);
    int setPort(uint32_t);

    //设定序列号等
    int set_cn(const std::string&);
    char* getCnName();

    const void* getAutoSendCount(const WzConfig&);
    const void* getAutoSendCanfdCount(const WzConfig&);
    const void* getAutoSendData(const WzConfig&);
    const void* getAutoSendCanfdData(const WzConfig&);
    const void* getBusLaod(int);
    const void* getRecvMode();
    const void* getAvailableCount();

    wbMessageFilter filter;
    MessageID idlist[2];
private:
    UINT device_type;
    UINT reserved;
    UINT indexd;

    xl_device_t device;
    std::string deviceName;
    char devName[20];
    std::string m_cn;  //自定义序列号
    char cnName[20];
    std::vector<void*> myOpendChn;

    BusUsage test;
    int recv_mode = 0;
    int availablesendCount = 1000;
    int auto_send_can = 0;
    int auto_send_canfd = 0;
    ZCAN_AUTO_TRANSMIT_OBJ AutoCan[16];
    ZCANFD_AUTO_TRANSMIT_OBJ AutoCanfd[16];

    static std::map<void*,HandInfo> AllHandle;
    WB_HANDLE handle;

    std::map<wb_uint8_t,std::string> canChnName;  //can通道名字对应index
    std::map<wb_uint8_t,std::string> linChnName;  //lin通道名字对应index
};

#endif // DYTOZLGMNG_H
