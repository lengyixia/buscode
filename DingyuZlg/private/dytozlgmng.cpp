#include "dytozlgmng.h"
#include "wizbus_devsetting.h"
#include "wizbus_can.h"
#include "wizbus_lin.h"
#include <chrono>
#include <thread>
#include "wizbus_basic.h"
#include "wizbus_devsetting.h"
#include <cstring>
#include <vector>
#include <algorithm>
#include <cmath>

void uint32_to_ipv4(uint32_t ip, char *buffer) {
    // 提取IP地址的四个字节
    unsigned char bytes[4];
    bytes[0] = (ip >> 24) & 0xFF;
    bytes[1] = (ip >> 16) & 0xFF;
    bytes[2] = (ip >> 8) & 0xFF;
    bytes[3] = ip & 0xFF;

    // 格式化为点分十进制字符串
    sprintf(buffer, "%u.%u.%u.%u", bytes[0], bytes[1], bytes[2], bytes[3]);
}

uint32_t ipv4_to_uint32(const char *ip_str) {
    uint32_t result = 0;
    char *copy = strdup(ip_str); // 复制字符串以便修改
    if (!copy) return 0;         // 内存分配失败

    char *token = strtok(copy, ".");
    for (int i = 0; i < 4; i++) {
        if (!token) {
            free(copy);
            return 0; // 格式错误：字段不足
        }

        unsigned long byte = strtoul(token, NULL, 10);
        if (byte > 255) {
            free(copy);
            return 0; // 格式错误：字节超出范围
        }

        result = (result << 8) | byte;
        token = strtok(NULL, ".");
    }

    // 检查是否有多余字段
    if (token) {
        free(copy);
        return 0; // 格式错误：字段过多
    }

    free(copy);
    return result;
}

// string转为vector<char>
std::vector<std::string> Stringsplit(const std::string& str, const std::string& split)
{
    std::vector<std::string> res;
    size_t curpos=0;
    size_t pos=str.find(split,curpos);
    int step = split.size();
    while(pos!=str.npos)
    {
        auto mid=str.substr(curpos,pos-curpos);
        curpos=(pos+step);
        pos=str.find(split,curpos);
        if(mid.empty())
            continue;
        res.emplace_back(mid);
    }
    if(curpos==str.size()) //以分隔符结尾
        return res;

    std::string last=str.substr(curpos,str.size()-curpos);
    if(!last.empty())
        res.emplace_back(last);
    return res;
}

// vector<char>转换为string
std::string StringJoin(const std::vector<std::string>& strs, const std::string& delimiter) {
    if (strs.empty()) return "";  // 处理空向量

    std::string result = strs[0];  // 初始化结果为第一个元素

    // 从第二个元素开始，逐个添加分隔符和元素
    for (size_t i = 1; i < strs.size(); ++i) {
        result += delimiter + strs[i];
    }

    return result;
}


xl_device_t allDevice[10];
size_t size=sizeof(allDevice)/sizeof(xl_device_t);
std::map<void*,HandInfo> DyToZlgMng::AllHandle;
DyToZlgMng::DyToZlgMng()
{

}

DyToZlgMng::DyToZlgMng(UINT type, UINT index, UINT reserve)
    :device_type(type),reserved(reserve),indexd(index),device(allDevice[index]),
      deviceName(device.serial),canChnName(device.canChnName),linChnName(device.linChnName)
{
    WzConfig config;
    config.type=0xff;
    AllHandle[(void*)this]=std::make_pair(config,this);

    wb_uint16_t maxbuffer = 1000;
    wbCreateRecvHandle(&handle,maxbuffer);
}

DyToZlgMng::~DyToZlgMng()
{
    for(auto p:myOpendChn)
    {
        delete (char*)p;
        AllHandle.erase(p);
    }
    AllHandle.erase(this);
}

UINT DyToZlgMng::getDeviceInfo(ZCAN_DEVICE_INFO *zinfo)
{
    ChannelInfo info[10];
    wb_uint16_t len = sizeof (info);
    wbGetChnsByDev(getDevName(),info,&len);

    int canNum = 0;
    int isCan = 0;
    for (size_t i = 0; i < len; ++i)
    {
        if(info[i].protocol == 0 && canNum <= info[i].index)
        {
            isCan = 1;
            canNum = info[i].index;
        }
    }

    if(isCan)
        ++canNum;

    zinfo->can_Num = canNum;
    zinfo->hw_Version=3;
    zinfo->fw_Version=3;
    zinfo->in_Version=1;
    zinfo->dr_Version=1;
    zinfo->irq_Num=0;

    std::string str("Wizbus-CFD6200");
    strcpy((char*)zinfo->str_hw_Type,str.c_str());

    strcpy((char*)zinfo->str_Serial_Num,deviceName.c_str());
    return 1;
}

bool DyToZlgMng::getIsOnline()
{
    if(deviceName.empty())
        return false;
    for(size_t i=0;i<size;i++)
    {
        if(strcmp(allDevice[i].serial,deviceName.c_str())==0)
        {
            ChannelInfo info;
            wb_uint16_t len = sizeof (info);
            wbGetChnsByDev(getDevName(),&info,&len);
            if(len == 0)
            {
                return false;
            }else {
                return true;
            }
        }
    }

    return false;
}

CHANNEL_HANDLE DyToZlgMng::openCanChannel(UINT chn, ZCAN_CHANNEL_INIT_CONFIG *config)
{
    int ret;
    wb_uint16_t bufferSize = 1000;
    ret = wbOpenChn(canChnName[chn].c_str(),bufferSize);
    if(ret != 0)
        return 0;
    wbBindChnToHandle(handle,canChnName[chn].c_str());

    if(config->can_type)
        ret = wbSetCanfdOption(canChnName[chn].c_str(),1,1); //使能brs 打开canfd
    else
        ret = wbSetCanfdOption(canChnName[chn].c_str(),0,1); //brs暂时停用
    if(ret!=0)
        return nullptr;


    if(config->can.mode == 1)
        ret = wbSetCanWorkMode(canChnName[chn].c_str(),1);  //1:只听模式
    else
        ret = wbSetCanWorkMode(canChnName[chn].c_str(),0);  //0:默认模式
    if(ret!=0)
        return nullptr;

    char* c=new char;
    WzConfig conf;
    conf.type=0;
    conf.index=chn;
    conf.canConfig=*config;
    AllHandle[c]=std::make_pair(conf,this);

    myOpendChn.push_back(c); // 将句柄存入myOpendChn中
    return c;
}

CHANNEL_HANDLE DyToZlgMng::openLinChannel(UINT chn, PZCAN_LIN_INIT_CONFIG linconfig)
{
    int ret;
    wb_uint16_t bufferSize = 1000;
    ret = wbOpenChn(linChnName[chn].c_str(),bufferSize);
    if(ret != 0)
        return 0;

    ret = wbSetLinBaudrate(linChnName[chn].c_str(),(wb_uint16_t)linconfig->linBaud);
    if(ret != 0)
        return 0;

    //设定校验版本
    wb_uint16_t linVersion;
    if((wb_uint16_t)linconfig->chkSumMode == 2 || (wb_uint16_t)linconfig->chkSumMode == 3)
    {
        linVersion = 1;
    }
    else {
        linVersion = 0;
    }

    ret = wbSetLinVersion(linChnName[chn].c_str(),linVersion);
    if(ret != 0)
        return 0;

    char* c=new char;
    WzConfig conf;
    conf.type=1;
    conf.index=chn;
    conf.linConfig= linconfig;
    AllHandle[c]=std::make_pair(conf,this);

    myOpendChn.push_back(c); // 将句柄存入myOpendChn中
    return c;
}

int DyToZlgMng::updateDevcie(char *name, uint16_t len)
{
    int ret;
    wb_int8_t nameList[100];
    ret = wbGetDevNames(nameList,sizeof (nameList));
    if(ret != 0 )
        return 0;
    memcpy(name, nameList, sizeof (nameList));
    char* token = std::strtok(nameList, ",");
    size_t deviceIndex = 0;
    while (token != nullptr && deviceIndex < 10) {
        // 拷贝设备名到 allDevice 数组中
        std::strncpy(allDevice[deviceIndex].serial, token, DEVICE_SERIAL_LEN - 1);
        allDevice[deviceIndex].serial[DEVICE_SERIAL_LEN - 1] = '\0';
        ChannelInfo info[10];
        wb_uint16_t len = sizeof (info);
        wbGetChnsByDev(allDevice[deviceIndex].serial,info,&len);
        size_t i = 0;

        for(; i < len; ++i)
        {
            if(info[i].protocol == 0)
            {
                std::string str(info[i].name);
                allDevice[deviceIndex].canChnName[info[i].index] = str;
            }

            if(info[i].protocol == 1)
            {
                std::string str(info[i].name);
                allDevice[deviceIndex].linChnName[info[i].index] = str;
            }
        }

        token = std::strtok(nullptr, ","); // 从下一个逗号重新开始分割
        deviceIndex++;
    }

    return 1;
}

int DyToZlgMng::setAbitRate(uint8_t chn, uint64_t rate)
{
    wb_uint16_t bufferSize = 1000;
    int ret;

    ret = wbOpenCanChn(canChnName[chn].c_str(),bufferSize);
    if(ret != 0)
        return 0;
    ret = wbSetCanBaudrate(canChnName[chn].c_str(),rate);
    if(ret == 0)
        return 1;

    return 0;
}

int DyToZlgMng::setDBitRate(uint8_t chn, uint64_t rate)
{
    wb_uint16_t bufferSize = 1000;
    int ret;

    ret = wbOpenCanChn(canChnName[chn].c_str(),bufferSize);
    if(ret != 0)
        return 0;
    ret = wbSetCanDataBaudrate(canChnName[chn].c_str(),rate);
    if(ret == 0)
        return 1;

    return 0;
}

int DyToZlgMng::setFilter(uint8_t chn)
{
    int ret;

    filter.idList = idlist;
    filter.idFilterType = IdFilterType::IdSegment;  //id段过滤
    filter.idFilterMode = IdFilterMode::White;  //白名单
    ret = wbSetCanRecvFilter(canChnName[chn].c_str(),&filter);
    if(ret == 0)
        return 1;

    return 0;
}

int DyToZlgMng::clearFilter(uint8_t chn)
{
    int ret;

    ret = wbClearCanRecvFilter(canChnName[chn].c_str());
    if(ret == 0)
        return 1;

    return 0;
}

int DyToZlgMng::setFilterMode(uint8_t)
{
//    filter.filterMode = mode;
    filter.idFilterMode = IdFilterMode::White;//始终白名单
    return 1;
}

int DyToZlgMng::setFilterEnable(uint8_t chn, uint8_t en)
{
    int ret;

    if(en)
        ret = wbSetCanRecvFilter(canChnName[chn].c_str(),&filter);
    else
        ret = wbClearRecvFilter(canChnName[chn].c_str());

    if(ret == 0)
        return 1;

    return 0;
}

int DyToZlgMng::changeFilter(uint8_t chn, uint8_t type, uint8_t mode, uint32_t p1, uint32_t p2)
{
    if(mode)
        filter.idFilterMode = IdFilterMode(mode);
    if(type)
        filter.idFilterType = IdFilterType(type);
    if(p1)
        filter.idList[0].msgid = p1;
    if(p2)
        filter.idList[1].msgid = p2;

    int ret = wbSetRecvFilter(canChnName[chn].c_str(),&filter);
    if(ret != 0)
        return 0;
    return 1;
}

int DyToZlgMng::InitenalResistance(uint8_t chn, uint8_t en)
{
    int ret;

    ret = wbEnableCanResistor(canChnName[chn].c_str(),en);
    if(ret == 0)
        return 1;
    return 0;
}

int DyToZlgMng::setperiodmessage(TxDataMessage *msg, uint8_t index, uint32_t cycle, uint8_t delay, uint8_t chn,uint8_t )
{
    int ret;

    ret = wbSetCycleMsgInHw(canChnName[chn].c_str(),index,cycle,delay,msg);
    if(ret == 0)
        return 1;

    return 0;
}

int DyToZlgMng::applyPeriodmessage(uint8_t chn)
{
    int ret = wbEnableCycleMsgInHw(canChnName[chn].c_str(),-1,1);
    if(ret == 0)
        return 1;

    return 0;
}

int DyToZlgMng::delperiodmessage(uint8_t instance)
{
    int ret;
    ret = wbDelCycleMsgInHw(canChnName[instance].c_str(),-1);
    if(ret == 0)
        return 1;

    return 0;
}

int DyToZlgMng::setRecvMode(bool enable)
{    
    if(enable){
        for (const auto& pair : canChnName) {
            wbBindChnToHandle(handle, pair.second.c_str());
        }

        for (const auto& pair : linChnName) {
            wbBindChnToHandle(handle, pair.second.c_str());
        }

        recv_mode = 1;
    }

    return 1;
}

bool DyToZlgMng::checkHdValid(void *h)
{
    return AllHandle.find(h)!=AllHandle.end();
}

HandInfo DyToZlgMng::getHandleInfo(void *h)
{
    return AllHandle[h];
}

const void* DyToZlgMng::getBusLaod(int index)
{
    wbEnableCanBusloadCal(canChnName[index].c_str(),1);

    int ret = wbReadCanBusLoad(canChnName[index].c_str(),&test.nBusUsage,&test.nTimeStampBegin);
    if(ret != 0)
        return 0;

    return static_cast<const void *>(&test);;
}

const void* DyToZlgMng::getRecvMode()
{
    return static_cast<const void *>(&recv_mode);;
}

const void *DyToZlgMng::getAvailableCount()
{
    return static_cast<const void *>(&availablesendCount);;
}

int DyToZlgMng::start(const WzConfig &config)
{
    wb_uint16_t bufferSize = 1000;
    if(config.type == 0)
    {
        int ret = wbOpenChn(canChnName[config.index].c_str(),bufferSize);
        if(ret != 0)
            return 0;
        wbEnableRecvByChn(canChnName[config.index].c_str(),1);
    }else if(config.type == 1){
        int ret = wbOpenChn(linChnName[config.index].c_str(),bufferSize);
        if(ret != 0)
            return 0;
        wbEnableRecvByChn(linChnName[config.index].c_str(),1);
    }
    return 1;
}

int DyToZlgMng::reset(const WzConfig &config)
{
    if(config.type == 0)
    {
        wbEnableRecvByChn(canChnName[config.index].c_str(),0);
        int ret = wbCloseChn(canChnName[config.index].c_str());
        if(ret != 0)
            return 0;
    }else if(config.type == 1){
        wbEnableRecvByChn(linChnName[config.index].c_str(),0);
        int ret = wbCloseChn(linChnName[config.index].c_str());
        if(ret != 0)
            return 0;
    }
    return 1;
}

void DyToZlgMng::clearRxBuff(const WzConfig &config)
{
    wbClearRecvQueue(canChnName[config.index].c_str());
    wbClearRecvQueue(linChnName[config.index].c_str());  //都清空
}

void DyToZlgMng::readChnErrInfo(const WzConfig &, ZCAN_CHANNEL_ERR_INFO *) const
{
    //暂不支持
    return;
}

void DyToZlgMng::readChnStatus(const WzConfig &, ZCAN_CHANNEL_STATUS *) const
{
    //暂不支持
    return;
}

int DyToZlgMng::setIP(uint32_t ip)
{

//    wbSetIpAddress(getDevName(),ip,)  //设置ip，子网掩码等
    //参数过少，暂不支持
    char buffer[16];
    uint32_to_ipv4(ip,buffer);
    std::vector<std::string> ipVec=Stringsplit(buffer,".");
    if(ipVec.size()!=4)
        return 0;
    ipVec.pop_back();
    ipVec.push_back("1");
    std::string gateWay=StringJoin(ipVec,".");
    std::string mask="255.255.255.0";
    uint32_t gateWayInt=0,maskInt=0;
    int maskArray[4]={0},gateWayArray[4]={0};
    sscanf(mask.c_str(),"%d.%d.%d.%d",&maskArray[3],&maskArray[2],&maskArray[1],&maskArray[0]);
    sscanf(gateWay.c_str(),"%d.%d.%d.%d",&gateWayArray[3],&gateWayArray[2],&gateWayArray[1],&gateWayArray[0]);
    std::vector<unsigned char> btMask;
    std::vector<unsigned char> btGateWay;
    btMask.push_back(maskArray[0]);
    btMask.push_back(maskArray[1]);
    btMask.push_back(maskArray[2]);
    btMask.push_back(maskArray[3]);
    memcpy(&maskInt,btMask.data(),btMask.size());
    btGateWay.push_back(gateWayArray[0]);
    btGateWay.push_back(gateWayArray[1]);
    btGateWay.push_back(gateWayArray[2]);
    btGateWay.push_back(gateWayArray[3]);
    memcpy(&gateWayInt,btGateWay.data(),btGateWay.size());
    wbSetIpAddress(getDevName(),ip,maskInt,gateWayInt);
    return 0;
}

int DyToZlgMng::setPort(uint32_t port)
{
    int ret = wbSetUdpPort(getDevName(),port);
    if(ret == 0)
        return 1;

    return 0;
}

int DyToZlgMng::getRecvNnum(const WzConfig &config, BYTE )
{
    wb_uint32_t count;
    if(config.type == 0){
        wbGetMsgNumInRecvQueue(canChnName[config.index].c_str(),&count);
        return count;
    }
    else if(config.type == 1){
        wbGetMsgNumInRecvQueue(linChnName[config.index].c_str(),&count);
        return count;
    }
    return 0;
}

char *DyToZlgMng::getDevName()
{
    strncpy(devName, deviceName.c_str(), sizeof(devName)-1);
    devName[sizeof(devName)-1] = '\0';

    return devName;
}

int DyToZlgMng::transmit(const WzConfig &config, CustomTxDataMessage *msg, int len)
{
    int num=0;

    for(int i=0;i<len;i++)
    {
        int ret;
        if(config.type == 0){
            ret = wbSendMsg(canChnName[msg[i].chn].c_str(),&msg[i].message);
        }
        else{
            ret = wbLinMasterSendHead(linChnName[msg[i].chn].c_str(),
                                            msg[i].message.m_Id.linId.linId); //发送lin请求头

            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        if(ret==0)
            num++;
    }
    return num;
}

int DyToZlgMng::recvmsg(const WzConfig &config, RxDataMessage *recvMsg, int len, int wait_time, bool )
{
    int ret;
     wb_uint32_t num=len;
     wb_uint32_t maxWaitTime = (uint32_t)wait_time;

     if(config.type == 0)
     {
         wbEnableRecvByCanChn(canChnName[config.index].c_str(),1);
         ret = wbRecvMsg(canChnName[config.index].c_str(),recvMsg,&num,maxWaitTime);
         if(ret == -5) //在MaxWaitTime中没有接收到消息
             return 0;
     }
     else if(config.type == 1)
     {
         wbEnableRecvByLinChn(linChnName[config.index].c_str(),1);
         ret = wbRecvMsg(linChnName[config.index].c_str(),recvMsg,&num,maxWaitTime);
         if(ret == -5)//在MaxWaitTime中没有接收到消息
             return 0;
     }

     return num;
}

int DyToZlgMng::recvDevicemsg(const WzConfig& ,RxDataMessage *recvMsg, int len, int wait_time)
{
    wb_uint32_t num=len;
    wb_uint32_t maxWaitTime = (uint32_t)wait_time;

    int ret = wbRecvMsgByHandle(handle,recvMsg,&num,maxWaitTime);
    if(ret != 0)
        return 0;
\
    wbClearRecvQueueByHandle(handle);   //清除handle接收缓冲区数据

    return num;
}

int DyToZlgMng::setLinSlaveMsg(const WzConfig &config, uint8_t id, uint8_t *data, uint8_t len)
{
    int ret = wbSetLinSlaveData(linChnName[config.index].c_str(),id,data,len,1); //默认需要checksum
    if(ret !=0)
        return 0;

    return wbEnableLinSlaveData(linChnName[config.index].c_str(),id,1);

}

void DyToZlgMng::clearLinSlaveMsg(const WzConfig &config, uint8_t id)
{
    wbClearLinSlaveData(linChnName[config.index].c_str(),id);
}

int DyToZlgMng::SetBaudrate(UINT channelIdx, UINT baudrate)
{
    wb_uint16_t bufferSize = 1000;
    int ret;
    ret = wbOpenChn(canChnName[channelIdx].c_str(),bufferSize);
    if(ret != 0)
        return 0;
    ret = wbSetCanBaudrate(canChnName[channelIdx].c_str(),baudrate);
    if(ret == 0)
        return 1;

    return 0;
}

int DyToZlgMng::SetDataBaudrate(UINT channelIdx, UINT baudrate)
{
    wb_uint16_t bufferSize = 1000;
    int ret;
    ret = wbOpenChn(canChnName[channelIdx].c_str(),bufferSize);
    if(ret != 0)
        return 0;
    ret = wbSetCanDataBaudrate(canChnName[channelIdx].c_str(),baudrate);
    if(ret == 0)
        return 1;

    return 0;
}

int DyToZlgMng::setSamplePoint(UINT channelIdx, float sampling)
{
    wb_uint16_t bufferSize = 1000;
    int ret;
    ret = wbOpenChn(canChnName[channelIdx].c_str(),bufferSize);
    if(ret != 0)
        return 0;
    uint64_t rate;
    ret=wbGetCanBaudrate(canChnName[channelIdx].c_str(),&rate);
    if(ret != 0)
        return 0;
    SamplePoint sampleArray[1024];
    wb_uint16_t len=1024;
    ret=wbGetCanSamplePointList(canChnName[channelIdx].c_str(),rate,sampleArray,&len,0);
    if(ret != 0||len==0)
        return 0;
    // 获取采样点列表中与用户采样点相差最少的采样点信息
    SamplePoint useSamplePoint;
    int diff=INT_MAX;
    for(int i=0;i<len;i++)
    {
        if(abs(sampleArray[i].sample-sampling)<diff)
        {
            diff=abs(sampleArray[i].sample-sampling);
            useSamplePoint=sampleArray[i];
        }
    }
    ret = wbSetCanSamplePoint(canChnName[channelIdx].c_str(),&useSamplePoint,0,0);
    if(ret!=0)
        return 0;

    return 1;
}

int DyToZlgMng::setDataSamplePoint(UINT channelIdx, float sampling)
{
    wb_uint16_t bufferSize = 1000;
    int ret;
    ret = wbOpenChn(canChnName[channelIdx].c_str(),bufferSize);
    if(ret != 0)
        return 0;
    uint64_t rate;
    ret=wbGetCanBaudrate(canChnName[channelIdx].c_str(),&rate);
    if(ret != 0)
        return 0;
    SamplePoint sampleArray[1024];
    wb_uint16_t len=1024;
    ret=wbGetCanSamplePointList(canChnName[channelIdx].c_str(),rate,sampleArray,&len,0);
    if(ret != 0||len==0)
        return 0;
    // 获取采样点列表中与用户采样点相差最少的采样点信息
    SamplePoint useSamplePoint;
    int diff=INT_MAX;
    for(int i=0;i<len;i++)
    {
        if(abs(sampleArray[i].sample-sampling)<diff)
        {
            diff=abs(sampleArray[i].sample-sampling);
            useSamplePoint=sampleArray[i];
        }
    }
    ret = wbSetCanSamplePoint(canChnName[channelIdx].c_str(),&useSamplePoint,0,1);
    if(ret!=0)
        return 0;

    return 1;
}

int DyToZlgMng::set_cn(const std::string& cn)
{
    m_cn = cn;
    return 1;
}

char *DyToZlgMng::getCnName()
{
    strncpy(cnName, m_cn.c_str(), sizeof(cnName)-1);
    cnName[sizeof(cnName)-1] = '\0';

    return cnName;
}

const void* DyToZlgMng::getAutoSendCount(const WzConfig& config)
{
    auto_send_can = 0;
    RxDataMessage msg;
    wb_uint8_t enable;
    wb_uint16_t cycle;
    wb_uint16_t delay;
    int ret;
    for(int i = 0;i < 16;i++){
        ret = wbGetCycleMsgInHw(canChnName[config.index].c_str(),i,&enable,&cycle,&delay,&msg);
        if(ret == 0 && msg.option.CanOption.option == 0) //can消息
        {
            auto_send_can++;
        }
    }

    return static_cast<const void *>(&auto_send_can);
}

const void *DyToZlgMng::getAutoSendCanfdCount(const WzConfig &config)
{
    auto_send_canfd = 0;
    RxDataMessage msg;
    wb_uint8_t enable;
    wb_uint16_t cycle;
    wb_uint16_t delay;
    int ret;
    for(int i = 0;i < 16;i++){
        ret = wbGetCycleMsgInHw(canChnName[config.index].c_str(),i,&enable,&cycle,&delay,&msg);
        if(ret == 0 && msg.option.CanOption.option != 0)  //canfd周期消息
        {
            auto_send_canfd++;
        }
    }

    return static_cast<const void *>(&auto_send_canfd);
}

const void *DyToZlgMng::getAutoSendData(const WzConfig &config)
{
    int ret;
    RxDataMessage msg[auto_send_can];
    wb_uint8_t enable;
    wb_uint16_t cycle;
    wb_uint16_t delay;

    int j = 0;
    for(int i = 0;i < 16;i++){
        ret = wbGetCycleMsgInHw(canChnName[config.index].c_str(),i,&enable,&cycle,&delay,&msg[j]);
        if(ret == 0 && msg[j].option.CanOption.option == 0)  //can周期消息
        {
            auto& reg = reinterpret_cast<RxDataMessage&>(msg[j]);
            auto& ref = AutoCan[j];
            ref.enable = enable;
            ref.index = i;
            ref.interval = reg.m_timestamp.alltime;
            ref.obj.frame.can_dlc = reg.dataLeng;
            ref.obj.frame.can_id = reg.m_Id.canId;
            memcpy(ref.obj.frame.data,reg.data.normalLenData,reg.dataLeng);
            j++;
        }

        if(j == auto_send_can)
            break;
    }

    return static_cast<const void*>(AutoCan);
}

const void *DyToZlgMng::getAutoSendCanfdData(const WzConfig &config)
{
    int ret;
    RxDataMessage msg[auto_send_canfd];
    wb_uint8_t enable;
    wb_uint16_t cycle;
    wb_uint16_t delay;

    int j = 0;
    for(int i = 0;i < 16;i++){
        ret = wbGetCycleMsgInHw(canChnName[config.index].c_str(),i,&enable,&cycle,&delay,&msg[j]);
        if(ret == 0 && msg[j].option.CanOption.option != 0)  //canfd周期消息
        {
            auto& reg = reinterpret_cast<RxDataMessage&>(msg[j]);
            auto& ref = AutoCanfd[j];
            ref.enable = enable;
            ref.index = i;
            ref.interval = reg.m_timestamp.alltime;
            ref.obj.frame.len = reg.dataLeng;
            ref.obj.frame.can_id = reg.m_Id.canId;
            memcpy(ref.obj.frame.data,reg.data.normalLenData,reg.dataLeng);
            j++;
        }

        if(j == auto_send_canfd)
            break;
    }

    return static_cast<const void*>(AutoCanfd);
}

