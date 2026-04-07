#include "zlgcan.h"
#include "dytozlgmng.h"
#include "globalfunction.h"
#include "wizbus_devsetting.h"
#include "wizbus_types.h"
#include "wizbus_basic.h"
#include "wizbus_can.h"
#include <algorithm>
#include <stdlib.h>

#define CHECK_BIT(var, pos) ((var) & (1 << (pos)))

UINT WB_GetAllDevice(BYTE *deviceName, UINT len)
{
    int ret=DyToZlgMng::updateDevcie((char*)deviceName,len);
    return ret;
}

DEVICE_HANDLE ZCAN_OpenDevice(UINT device_type, UINT device_index, UINT reserved)
{
    wbLibInit();
    char chn[100];
    wbGetDevNames(chn,sizeof (chn));
    wbGetAvaliableChns(chn,sizeof (chn));

    wb_uint16_t port;
    wb_uint8_t state;
    wbGetPortCommWithIengine(&port,&state);
    if(state != 1)
        return nullptr;

    BYTE name[1024];
    WB_GetAllDevice(name,1024);

    auto p=  new DyToZlgMng(device_type,device_index,reserved);

    return DEVICE_HANDLE(p);
}

UINT ZCAN_CloseDevice(DEVICE_HANDLE device_handle)
{
    if(!DyToZlgMng::checkHdValid(device_handle))
        return 0;
    auto p=static_cast<DyToZlgMng*>(device_handle);
    delete p;
    return 1;
}

UINT ZCAN_SetValue(DEVICE_HANDLE device_handle, const char *path, const void *value)
{
    if(!DyToZlgMng::checkHdValid(device_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(device_handle);
    DyToZlgMng* p=info.second;

    std::string mpath(path);
    std::vector<std::string> strvec;
    Stringsplit(mpath,"/",strvec);

    if(strvec.size() < 2)  //可能会有size为3的情况
        return 0;
    int index=atoi(strvec.at(0).c_str());

    int ret=0;

    if(strvec.at(1)==ZLG_FUNC_PARA_ABIT)
    {
       int rate=atoi((char*)value);
       ret= p->setAbitRate(index,rate);
       return ret;
    }

    if(strvec.at(1)==ZLG_FUNC_PARA_DBIT)
    {
       int rate=atoi((char*)value);
       ret=p->setDBitRate(index,rate);
       return ret;
    }

    if(strvec.at(1)==ZLG_FUNC_FILTER_START)
    {
       std::string strs((char*)value);
       int start=stoi(strs,0,16);
       p->idlist[0].canId = start;
       return 1;
    }

    if(strvec.at(1)==ZLG_FUNC_FILTER_MODE)
    {
        std::string strs((char*)value);
        int mode=stoi(strs,0,16);
        ret=p->setFilterMode(mode);
        return ret;
    }

    if(strvec.at(1)==ZLG_FUNC_FILTER_END)
    {
       std::string strs((char*)value);
       int end=stoi(strs,0,16);
       p->idlist[1].canId = end;
       return 1;
    }
    if(strvec.at(1)==ZLG_FUNC_FILTER_ENABLE)
    {
       ret=p->setFilter(index);
       return ret;
    }
    if(strvec.at(1)==ZLG_FUNC_FILTER_CLEAR)
    {
       ret=p->clearFilter(index);
       return ret;
    }
    if(strvec.at(1)==ZLG_CANFD_STANDARD)
    {
        ret=ZCAN_SetCANFDStandard(device_handle,index,0);
        return ret;
    }
    if(strvec.at(1)==ZLG_DEVICE_RECV_MERGE)
    {
        int mg=atoi((char*)value);
        ret=ZCAN_SetRecvMerge(device_handle,index,mg);
        return ret;
    }

    if(strvec.at(1)==ZLG_BAUDRATE_CUSTOM)
    {
        //此函数还未写完
        ret=ZCAN_SetBaudRateCustom(device_handle,index,(char*)value);
        return ret;
    }
    if(strvec.at(1)==ZLG_SEND_TYPE)
    {
        //此字段含义未知
        ret=1;
    }
    if(strvec.at(1) == ZLG_INITERNAL_RESISTANCE)
    {
        std::string strs((char*)value);
        int mode=stoi(strs,0,16);
        ret= p->InitenalResistance(index,mode);
        return ret;
    }

    if(strvec.at(1)==ZLG_AUTO_SEND)
    {
        ret= ZCAN_SetAutoSend(device_handle,index,(ZCAN_AUTO_TRANSMIT_OBJ*)value);
       return ret;
    }

    if(strvec.at(1)==ZLG_AUTO_SEND_CANFD)
    {
        ret= ZCAN_SetAutoSendFD(device_handle,index,(ZCANFD_AUTO_TRANSMIT_OBJ*)value);
        return ret;
    }

    if(strvec.at(1)==ZLG_APPLY_AUTO_SEND)
    {
        ret= ZCAN_ApplyAutoSend(device_handle,index);
        return ret;
    }

    if(strvec.at(1)==ZLG_CLEAR_AUTO_SEND)
    {
        ret= ZCAN_ClearAutoSend(device_handle,index);
        return ret;
    }

    if(strvec.at(1)==ZLG_BAUD_RATE)
    {
        int rate=atoi((char*)value);
        ret= WB_SetCanBaudrate(device_handle,index,rate);
        return ret;
    }

    if(strvec.at(1) == ZLG_TX_TIMEOUT)
    {
        //通道发送超时时间，不支持
        return 1;
    }

    if(strvec.at(1) == ZLG_SET_CN)
    {
        std::string strs((char*)value);
        int ret = p->set_cn(strs);
        return ret;
    }

    if(strvec.at(1) == ZLG_CLEAR_DELAY_SEND_QUEUE)
    {
        p->clearRxBuff(info.first);
        return 1;
    }

    if(strvec.at(1) == ZLG_IP)
    {
        int ip[4]={0};
        sscanf((char*)value,"%d.%d.%d.%d",&ip[3],&ip[2],&ip[1],&ip[0]);
        std::vector<unsigned char> ipVec;
        ipVec.push_back(ip[0]);
        ipVec.push_back(ip[1]);
        ipVec.push_back(ip[2]);
        ipVec.push_back(ip[3]);
        uint32_t ipInt=0;
        memcpy(&ipInt,ipVec.data(),ipVec.size());
        int ret = p->setIP(ipInt);
        return ret;
    }

    if(strvec.at(1) == ZLG_PORT)
    {
        int rate=atoi((char*)value);
        int ret = p->setIP(rate);
        return ret;
    }

    return ret;
}

UINT WB_SetCanBaudrate(DEVICE_HANDLE hDev, UINT channelIdx, UINT baudrate)
{
    if(!DyToZlgMng::checkHdValid(hDev))
        return 0;
    auto p=static_cast<DyToZlgMng*>(hDev);

    int ret = p->SetBaudrate(channelIdx,baudrate);

    return ret;
}

UINT WB_SetCanDataBaudrate(DEVICE_HANDLE hDev, UINT channelIdx, UINT baudrate)
{
    if(!DyToZlgMng::checkHdValid(hDev))
        return 0;
    auto p=static_cast<DyToZlgMng*>(hDev);

    int ret = p->SetDataBaudrate(channelIdx,baudrate);

    return ret;
}

UINT ZCAN_GetDeviceInf(DEVICE_HANDLE device_handle, ZCAN_DEVICE_INFO *pInfo)
{
    if(!DyToZlgMng::checkHdValid(device_handle))
        return 0;
    auto p=static_cast<DyToZlgMng*>(device_handle);
    return p->getDeviceInfo(pInfo);
}

UINT ZCAN_IsDeviceOnLine(DEVICE_HANDLE device_handle)
{
    if(!DyToZlgMng::checkHdValid(device_handle))
        return 0;
    auto p=static_cast<DyToZlgMng*>(device_handle);
    return p->getIsOnline();
}

CHANNEL_HANDLE ZCAN_InitCAN(DEVICE_HANDLE device_handle, UINT can_index, ZCAN_CHANNEL_INIT_CONFIG *pInitConfig)
{
    if(!DyToZlgMng::checkHdValid(device_handle))
        return nullptr;
    auto p=static_cast<DyToZlgMng*>(device_handle);
    auto h=p->openCanChannel(can_index,pInitConfig);
    return h;
}

UINT ZCAN_StartCAN(CHANNEL_HANDLE channel_handle)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);
    return info.second->start(info.first);
}

UINT ZCAN_ResetCAN(CHANNEL_HANDLE channel_handle)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);
    return info.second->reset(info.first);
}

UINT ZCAN_ClearBuffer(CHANNEL_HANDLE channel_handle)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);
    info.second->clearRxBuff(info.first);
    return 1;
}

UINT ZCAN_ReadChannelErrInfo(CHANNEL_HANDLE channel_handle, ZCAN_CHANNEL_ERR_INFO *pErrInfo)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);
    info.second->readChnErrInfo(info.first,pErrInfo);
    return 1;
}

UINT ZCAN_ReadChannelStatus(CHANNEL_HANDLE channel_handle, ZCAN_CHANNEL_STATUS *pCANStatus)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);
    info.second->readChnStatus(info.first,pCANStatus);
    return 1;
}

UINT ZCAN_GetReceiveNum(CHANNEL_HANDLE channel_handle, BYTE type)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);

    return info.second->getRecvNnum(info.first,type);
}

UINT ZCAN_Transmit(CHANNEL_HANDLE channel_handle, ZCAN_Transmit_Data *pTransmit, UINT len)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);

    std::vector<CustomTxDataMessage> msg(len);
    for(UINT i=0;i<len;i++)
    {
        auto& ref = pTransmit[i];
        CustomTxDataMessage& customMsg = msg[i];
        customMsg.chn = info.first.index;
        TxDataMessage* canmsf = reinterpret_cast<TxDataMessage*>(&customMsg.message);

        int id=ref.frame.can_id&0x1fffffff;
        canmsf->m_Id.canId = id;
        canmsf->dataLen = ref.frame.can_dlc;
        canmsf->data=ref.frame.data;
        canmsf->option.CanOption.option = 0;
        canmsf->option.CanOption.frameType = 0;
    }
    return info.second->transmit(info.first,msg.data(),len);
}

UINT ZCAN_Receive(CHANNEL_HANDLE channel_handle, ZCAN_Receive_Data* pReceive, UINT len, int wait_time)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);

    std::vector<RxDataMessage> message(len);
    if(wait_time<0)
        wait_time=0;
    int num=info.second->recvmsg(info.first,message.data(),len,wait_time,0);

    if(num>0)
    {
        for(int i=0;i<num;i++)
        {
            auto& reg=reinterpret_cast<RxDataMessage&>(message[i]);
            auto& msg=pReceive[i];

            msg.timestamp=reg.m_timestamp.stamp.time_t;
            msg.frame.can_id = reg.m_Id.canId;
            msg.frame.can_dlc=reg.dataLeng;
            memcpy(msg.frame.data,reg.data.normalLenData,reg.dataLeng);
        }
        return num;
    }else {
        return 0;
    }
}

UINT ZCAN_TransmitFD(CHANNEL_HANDLE channel_handle, ZCAN_TransmitFD_Data *pTransmit, UINT len)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);

         std::vector<CustomTxDataMessage> msg(len);
    for(UINT i=0;i<len;i++)
    {
        auto& ref = pTransmit[i];

        CustomTxDataMessage& customMsg = msg[i];
        customMsg.chn = info.first.index;
        TxDataMessage* canmsf = reinterpret_cast<TxDataMessage*>(&customMsg.message);

        canmsf->option.CanOption.option |= 0x80;  //bit7:0:std,1:canfd    bit6:是否使用brs
        int id=ref.frame.can_id&0x1fffffff;
        canmsf->m_Id.canId = id;
        canmsf->dataLen=ref.frame.len;
        canmsf->data=ref.frame.data;
    }
    return info.second->transmit(info.first,msg.data(),len);
}

UINT ZCAN_ReceiveFD(CHANNEL_HANDLE channel_handle, ZCAN_ReceiveFD_Data* pReceive, UINT len, int wait_time)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);

    std::vector<RxDataMessage> msg(len);
    if(wait_time<0)
        wait_time=0;
    int num=info.second->recvmsg(info.first,msg.data(),len,wait_time,1);
    if(num>0)
    {
        for(int i=0;i<num;i++)
        {
            auto& reg=msg[i];
            auto& msg=pReceive[i];

            msg.timestamp=reg.m_timestamp.alltime;
            msg.frame.can_id = reg.m_Id.msgid;
            msg.frame.len=reg.dataLeng;
            memcpy(msg.frame.data,reg.data.normalLenData,reg.dataLeng);
        }
        return num;
    }
    else
        return 0;
}
UINT ZCAN_TransmitData(DEVICE_HANDLE device_handle, ZCANDataObj *pTransmit, UINT len)
{
    if(!DyToZlgMng::checkHdValid(device_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(device_handle);
    std::vector<CustomTxDataMessage> msg(len);
    for(UINT i=0;i<len;i++)
    {
        auto& ref = pTransmit[i];
        if(ref.dataType==ZCAN_DT_ZCAN_CAN_CANFD_DATA)
        {
            CustomTxDataMessage& customMsg = msg[i];

            customMsg.chn = ref.chnl;
            TxDataMessage* canmsg = reinterpret_cast<TxDataMessage*>(&customMsg.message);

            if(ref.data.zcanCANFDData.flag.unionVal.frameType==1)
                canmsg->option.CanOption.option |= 0x80;
            else
                canmsg->option.CanOption.option = 0;
            int id=ref.data.zcanCANFDData.frame.can_id&0x1fffffff;
            canmsg->m_Id.canId = id;
            canmsg->dataLen=ref.data.zcanCANFDData.frame.len;
            canmsg->data=ref.data.zcanCANFDData.frame.data;
            canmsg->option.CanOption.frameType = 0;
            info.first.type = 0;   //修改dev的type值
        }
        else if(ref.dataType==ZCAN_DT_ZCAN_LIN_DATA)
        {
            CustomTxDataMessage& customMsg = msg[i];
            customMsg.chn = ref.chnl;
            TxDataMessage* linmsg = reinterpret_cast<TxDataMessage*>(&customMsg.message);

            linmsg->m_Id.linId.linId = ref.data.zcanLINData.PID.rawVal;
            linmsg->data=ref.data.zcanLINData.RxData.data;
            linmsg->dataLen = ref.data.zcanLINData.RxData.dataLen;
            info.first.type = 1;  //修改dev的type值
        }

    }
    return info.second->transmit(info.first,msg.data(),len);
}

UINT ZCAN_ReceiveData(DEVICE_HANDLE device_handle, ZCANDataObj* pReceive, UINT len, int wait_time)
{
    if(!DyToZlgMng::checkHdValid(device_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(device_handle);

     std::vector<RxDataMessage> msg(len);
    if(wait_time<0)
        wait_time=0;
    int num=info.second->recvDevicemsg(info.first,msg.data(),len,wait_time);

    for(int i=0;i<num;i++)
    {
        auto& ref=msg[i];
        auto& dest=pReceive[i];
        switch (ref.protocol) {
        case 0:
        {
            auto& canmsg=reinterpret_cast<RxDataMessage&>(ref);

            dest.chnl = ref.chnName[3] - '0'; //若修改通道名称，通道值会有问题

            dest.dataType=ZCAN_DT_ZCAN_CAN_CANFD_DATA;
            if(CHECK_BIT(canmsg.option.CanOption.option,7) != 0){  //判断是否是canfd消息
                dest.data.zcanCANFDData.flag.unionVal.frameType=1;
            }
            else{
                dest.data.zcanCANFDData.flag.unionVal.frameType=0;
            }

            if(static_cast<int>(canmsg.isTx) != 0){
                dest.data.zcanCANFDData.flag.unionVal.txEchoed = 1;
            }
            else {
                dest.data.zcanCANFDData.flag.unionVal.txEchoed= static_cast<int>(canmsg.isTx);
            }

            dest.data.zcanCANFDData.frame.can_id=canmsg.m_Id.canId;
            if(canmsg.m_Id.canId > 0x7ff)  //判断是否是扩展帧
               dest.data.zcanCANFDData.frame.can_id|=0x80000000;
            dest.data.zcanCANFDData.frame.len=canmsg.dataLeng;
            dest.data.zcanCANFDData.timeStamp=canmsg.m_timestamp.stamp.time_t;
            memcpy(dest.data.zcanCANFDData.frame.data,canmsg.data.normalLenData,canmsg.dataLeng);
        }
            break;
        case 1:
        {
            auto& linmsg=reinterpret_cast<RxDataMessage&>(ref);
            dest.chnl = ref.chnName[3] - '0'; //若修改通道名称，通道值会有问题
            dest.dataType=ZCAN_DT_ZCAN_LIN_DATA;

            if(static_cast<int>(linmsg.isTx) != 0){
                dest.data.zcanLINData.RxData.dir = 1;
            }
            else {
                dest.data.zcanLINData.RxData.dir =static_cast<int>(linmsg.isTx);
            }

            dest.data.zcanLINData.PID.unionVal.ID=linmsg.m_Id.linId.linId;
            dest.data.zcanLINData.RxData.timeStamp=linmsg.m_timestamp.stamp.time_t;
            dest.data.zcanLINData.RxData.dataLen=linmsg.dataLeng;
            memcpy(dest.data.zcanLINData.RxData.data,linmsg.data.normalLenData,linmsg.dataLeng);
        }
        break;
        default:
            break;
        }
    }
    return num;
}

const void *ZCAN_GetValue(DEVICE_HANDLE device_handle, const char *path)
{
    if(!DyToZlgMng::checkHdValid(device_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(device_handle);
    DyToZlgMng* p=info.second;

    std::string mpath(path);
    std::vector<std::string> strvec;
    Stringsplit(mpath,"/",strvec);

    if(strvec.size() < 2)
        return 0;
    int index=atoi(strvec.at(0).c_str());

    if(ZLG_GET_CN == strvec.at(1))
    {
        return p->getCnName();
    }

    if(strvec.at(1) == ZLG_GET_AVAILABLE_COUNT)
    {
        return p->getAvailableCount();
    }

    if(strvec.at(1) == ZLG_GET_AUTOSEND_COUNT)
    {
        return p->getAutoSendCount(info.first);
    }

    if(strvec.at(1) == ZLG_GET_AUTOSEND_DATA)
    {
        return p->getAutoSendData(info.first);
    }

    if(strvec.at(1) == ZLG_GET_AUTOSEND_CANFD_COUNT)
    {
        return p->getAutoSendCanfdCount(info.first);
    }

    if(strvec.at(1) == ZLG_GET_AUTOSEND_CANFD_DATA)
    {
        return p->getAutoSendCanfdData(info.first);
    }

    if(strvec.at(1) == ZLG_GET_BUSLOAD)
    {
        return p->getBusLaod(index);
    }

    if(strvec.at(1) == ZLG_GET_DEVICE_RECV_MERGE)
    {
        return p->getRecvMode();
    }

    //待完成...
    return nullptr;
}

static DEVICE_HANDLE stHandle;
std::vector<IProperty*> iPropertyVecvotr;
ConfigNode cfgNode;

int WB_SetValue2(const char *path, const char *value)
{
    return ZCAN_SetValue(stHandle,path,value);
}
const char *WB_GetValue2(const char *path)
{
    return (char*)ZCAN_GetValue(stHandle,path);
}

const ConfigNode* GetPropertysFuncCall()
{
    return &cfgNode;
}

IProperty *GetIProperty(DEVICE_HANDLE device_handle)
{
    if(!DyToZlgMng::checkHdValid(device_handle))
        return 0;
    stHandle=device_handle;
    IProperty* ip=new IProperty();
    ip->GetValue=WB_GetValue2;
    ip->SetValue=WB_SetValue2;
    ip->GetPropertys=GetPropertysFuncCall;
    iPropertyVecvotr.emplace_back(ip);
    return ip;
}

UINT ReleaseIProperty(IProperty *pIProperty)
{
    auto iter=std::find(iPropertyVecvotr.begin(),iPropertyVecvotr.end(),pIProperty);
    if(iter==iPropertyVecvotr.end())
       return 0;
    delete pIProperty;
    iPropertyVecvotr.erase(iter);
    return 1;
}

CHANNEL_HANDLE ZCAN_InitLIN(DEVICE_HANDLE device_handle, UINT can_index, PZCAN_LIN_INIT_CONFIG pLINInitConfig)
{
    if(!DyToZlgMng::checkHdValid(device_handle))
        return nullptr;
    auto p=static_cast<DyToZlgMng*>(device_handle);
    auto h=p->openLinChannel(can_index,pLINInitConfig);
    return h;
}

UINT ZCAN_StartLIN(CHANNEL_HANDLE channel_handle)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);
    return info.second->start(info.first);
}

UINT ZCAN_ResetLIN(CHANNEL_HANDLE channel_handle)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);
    return info.second->reset(info.first);
}

UINT ZCAN_TransmitLIN(CHANNEL_HANDLE channel_handle, PZCAN_LIN_MSG pSend, UINT len)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);
    std::vector<CustomTxDataMessage> msg(len);
    for(UINT i=0;i<len;i++)
    {
        CustomTxDataMessage& customMsg = msg[i];
        TxDataMessage* linmsg = reinterpret_cast<TxDataMessage*>(&customMsg.message);

        auto& ref=pSend[i];
        customMsg.chn = (int)ref.chnl;
        linmsg->m_Id.linId.linId = ref.data.zcanLINData.PID.unionVal.ID;
        linmsg->dataLen=ref.data.zcanLINData.RxData.dataLen;
        linmsg->data=ref.data.zcanLINData.RxData.data;
        linmsg->option.LinOption.needAddChecksum = 1;
    }
    return info.second->transmit(info.first,msg.data(),len);
}

UINT ZCAN_GetLINReceiveNum(CHANNEL_HANDLE channel_handle)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);

    return info.second->getRecvNnum(info.first,0);
}

UINT ZCAN_ReceiveLIN(CHANNEL_HANDLE channel_handle, PZCAN_LIN_MSG pReceive, UINT Len, int WaitTime)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);

    std::vector<RxDataMessage> msg(Len);
    if(WaitTime<0)
        WaitTime=0;
    int num=info.second->recvmsg(info.first,msg.data(),Len,WaitTime,0);
    if(num>0)
    {
        for(int i=0;i<num;i++)
        {
            auto& linmsg=reinterpret_cast<RxDataMessage&>(msg[i]);
            auto& ref=pReceive[i];
            ref.chnl = linmsg.chnName[3] - '0'; //若修改通道名称，通道值会有问题
            if(static_cast<int>(linmsg.isTx) != 0){
                ref.data.zcanLINData.RxData.dir = 1;
            }
            else {
                ref.data.zcanLINData.RxData.dir =static_cast<int>(linmsg.isTx);
            }
            ref.dataType=0; //0：lin数据 1：错误数据
            ref.data.zcanLINData.RxData.timeStamp=linmsg.m_timestamp.stamp.time_t;
            ref.data.zcanLINData.PID.unionVal.ID=linmsg.m_Id.linId.linId;
            ref.data.zcanLINData.RxData.dataLen=linmsg.dataLeng;
            memcpy(ref.data.zcanLINData.RxData.data,linmsg.data.normalLenData,linmsg.dataLeng);
        }
        return num;
    }
    else
        return 0;
}

UINT ZCAN_SetLINSlaveMsg(CHANNEL_HANDLE channel_handle, PZCAN_LIN_MSG pSend, UINT nMsgCount)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);
    for(UINT i=0;i<nMsgCount;i++)
    {
        auto& ref=pSend[i];
        info.second->setLinSlaveMsg(info.first,ref.data.zcanLINData.PID.unionVal.ID,
                                    ref.data.zcanLINData.RxData.data,
                                    ref.data.zcanLINData.RxData.dataLen);
    }
    return 1;
}

UINT ZCAN_ClearLINSlaveMsg(CHANNEL_HANDLE channel_handle, BYTE *pLINID, UINT nIDCount)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);
    for(UINT i=0;i<nIDCount;i++)
        info.second->clearLinSlaveMsg(info.first,pLINID[i]);

    return 1;
}

UINT ZCAN_SetCANFDStandard(DEVICE_HANDLE , UINT , int )
{
    return 1;
}

UINT ZCAN_SetAbitBaud(DEVICE_HANDLE hDev, UINT channelIdx, UINT abitbaud)
{
    if(!DyToZlgMng::checkHdValid(hDev))
        return 0;
     auto info= DyToZlgMng::getHandleInfo(hDev);
    return info.second->setAbitRate(channelIdx,abitbaud);
}

UINT ZCAN_SetDbitBaud(DEVICE_HANDLE hDev, UINT channelIdx, UINT dbitbaud)
{
    if(!DyToZlgMng::checkHdValid(hDev))
        return 0;
     auto info= DyToZlgMng::getHandleInfo(hDev);
    return info.second->setDBitRate(channelIdx,dbitbaud);
}

UINT ZCAN_SetBaudRateCustom(DEVICE_HANDLE hDev, UINT channelIdx, char *absBaudRate)
{
    try
    {
        std::string absBaudStr(absBaudRate);
        std::vector<std::string> absBaudVec;
        Stringsplit(absBaudStr,",",absBaudVec);
        if(absBaudVec.size()<1)
            return 0;
        {
            int knitIndex1=absBaudVec[0].find("Kbps");
            int knitIndex2=absBaudVec[0].find("Mbps");
            if(knitIndex1==-1&&knitIndex2==-1)
                return 0;
            if(knitIndex1!=-1&&knitIndex1!=0)
            {
                float baudRate=std::stof(absBaudVec[0].substr(0,knitIndex1+1))*1000;
                WB_SetCanBaudrate(hDev,channelIdx,baudRate);
            }
            else if(knitIndex2!=-1&&knitIndex2!=0)
            {
                float baudRate=std::stof(absBaudVec[0].substr(0,knitIndex2+1))*1000000;
                WB_SetCanBaudrate(hDev,channelIdx,baudRate);
            }
        }
        {
            int lIndex=absBaudVec[0].find("(");
            int rIndex=absBaudVec[0].find(")");
            if(lIndex==-1||rIndex==-1||(lIndex+1>=rIndex))
                return 0;
            float sampling=std::stof(absBaudVec[0].substr(lIndex+1,absBaudVec[0].size()-lIndex-1));
            WB_SetCanSamplePoint(hDev,channelIdx,sampling);
        }
        if(absBaudVec.size()<2)
            return 0;
        {
            int knitIndex1=absBaudVec[1].find("Kbps");
            int knitIndex2=absBaudVec[1].find("Mbps");
            if(knitIndex1==-1&&knitIndex2==-1)
                return 0;
            if(knitIndex1!=-1&&knitIndex1!=0)
            {
                float baudRate=std::stof(absBaudVec[1].substr(0,knitIndex1+1))*1000;
                WB_SetCanBaudrate(hDev,channelIdx,baudRate);
            }
            else if(knitIndex2!=-1&&knitIndex2!=0)
            {
                float baudRate=std::stof(absBaudVec[1].substr(0,knitIndex2+1))*1000000;
                WB_SetCanDataBaudrate(hDev,channelIdx,baudRate);
            }
        }
        {
            int lIndex=absBaudVec[1].find("(");
            int rIndex=absBaudVec[1].find(")");
            if(lIndex==-1||rIndex==-1||(lIndex+1>=rIndex))
                return 0;
            float sampling=std::stof(absBaudVec[1].substr(lIndex+1,absBaudVec[1].size()-lIndex-1));
            std::cout<<absBaudVec[0].substr(lIndex+1,absBaudVec[0].size()-lIndex-1)<<std::endl;
            WB_SetDataCanSamplePoint(hDev,channelIdx,sampling);
        }
    }
    catch (...) {
        return 0;
    }

    //待完善
    return 1;
}

UINT ZCAN_FilterClear(DEVICE_HANDLE hDev, UINT channelIdx, int )
{
    if(!DyToZlgMng::checkHdValid(hDev))
        return 0;
     auto info= DyToZlgMng::getHandleInfo(hDev);
    return info.second->clearFilter(channelIdx);
}

UINT ZCAN_FilterAck(DEVICE_HANDLE hDev, UINT channelIdx, int ack)
{
    if(!DyToZlgMng::checkHdValid(hDev))
        return 0;
     auto info= DyToZlgMng::getHandleInfo(hDev);
    return info.second->setFilterEnable(channelIdx,ack);
}

UINT ZCAN_FilterMode(DEVICE_HANDLE hDev, UINT channelIdx, int send_type)
{
    if(!DyToZlgMng::checkHdValid(hDev))
        return 0;
     auto info= DyToZlgMng::getHandleInfo(hDev);
    wb_uint8_t tp=send_type;
    return info.second->changeFilter(channelIdx,0,tp,0,0);
}

UINT ZCAN_FilterStart(DEVICE_HANDLE hDev, UINT channelIdx, char *filter_start)
{
    if(!DyToZlgMng::checkHdValid(hDev))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(hDev);
    char* ch;
    long id=strtol(filter_start,&ch,16);
    return  info.second->changeFilter(channelIdx,0,0,id,0);
}

UINT ZCAN_FilterEnd(DEVICE_HANDLE hDev, UINT channelIdx, char *filter_end)
{
    if(!DyToZlgMng::checkHdValid(hDev))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(hDev);

    char* ch;
    long id=strtol(filter_end,&ch,16);
    return  info.second->changeFilter(channelIdx,0,0,0,id);
}

UINT ZCAN_SetAutoSend(DEVICE_HANDLE hDev, UINT channelIdx, ZCAN_AUTO_TRANSMIT_OBJ *pData)
{
    if(!DyToZlgMng::checkHdValid(hDev))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(hDev);

    TxDataMessage msg;
    msg.option.CanOption.option = 0;  //非canfd消息
    msg.m_Id.canId = pData->obj.frame.can_id;
    msg.dataLen = pData->obj.frame.can_dlc;
    msg.data = pData->obj.frame.data;

    return info.second->setperiodmessage(&msg,pData->index,pData->interval,0,channelIdx,pData->enable);
}

UINT ZCAN_SetAutoSendFD(DEVICE_HANDLE hDev, UINT channelIdx, ZCANFD_AUTO_TRANSMIT_OBJ *pData)
{
    if(!DyToZlgMng::checkHdValid(hDev))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(hDev);

    TxDataMessage msg;
    msg.option.CanOption.option |= 0x80;  //启用CAN-FD
    msg.m_Id.canId = pData->obj.frame.can_id;
    msg.dataLen = pData->obj.frame.len;
    msg.data = pData->obj.frame.data;

    return info.second->setperiodmessage(&msg,pData->index,pData->interval,0,channelIdx,pData->enable);
}

UINT ZCAN_ApplyAutoSend(DEVICE_HANDLE hDev, UINT channelIdx)
{
    //使能定时发送
    if(!DyToZlgMng::checkHdValid(hDev))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(hDev);

    return info.second->applyPeriodmessage(channelIdx);
}

UINT ZCAN_ClearAutoSend(DEVICE_HANDLE hDev, UINT channelIdx)
{
    if(!DyToZlgMng::checkHdValid(hDev))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(hDev);
    return info.second->delperiodmessage(channelIdx);
}

UINT ZCAN_SetRecvMerge(DEVICE_HANDLE hDev, UINT, UINT enable)
{
    if(!DyToZlgMng::checkHdValid(hDev))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(hDev);
    int ret= info.second->setRecvMode(enable);
    return ret;
}

UINT ZCAN_SetLINSubscribe(CHANNEL_HANDLE, PZCAN_LIN_SUBSCIBE_CFG, UINT)
{
    //暂不支持此功能
    return 0;
}

UINT ZCAN_SetLINPublish(CHANNEL_HANDLE channel_handle, PZCAN_LIN_PUBLISH_CFG pSend, UINT nPublishCount)
{
    if(!DyToZlgMng::checkHdValid(channel_handle))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(channel_handle);
    int ret;
    for(UINT i=0;i<nPublishCount;i++)
    {
        auto& ref=pSend[i];
        ret = info.second->setLinSlaveMsg(info.first,ref.ID,
                                    ref.data,
                                    ref.dataLen);

        if(ret != 0)
            return 0;
    }
    return 1;
}

UINT WB_SetCanSamplePoint(DEVICE_HANDLE hDev, UINT channelIdx, float samplePoint)
{
    if(!DyToZlgMng::checkHdValid(hDev))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(hDev);
    int ret= info.second->setSamplePoint(channelIdx,samplePoint);
    return ret;
}

UINT WB_SetDataCanSamplePoint(DEVICE_HANDLE hDev, UINT channelIdx, float samplePoint)
{
    if(!DyToZlgMng::checkHdValid(hDev))
        return 0;
    auto info= DyToZlgMng::getHandleInfo(hDev);
    int ret= info.second->setDataSamplePoint(channelIdx,samplePoint);
    return ret;
}
