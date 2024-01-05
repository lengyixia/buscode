#include "canport.h"
#include "factoryglobal.h"
CanPort::CanPort(const std::string &portname, const PortOption &op, wb_uint16_t maxbuffer):
    ListenSendPort(portname,op,maxbuffer)
{

}

CanPort::~CanPort()
{

}

void CanPort::packDataFrame(const TxDataMessage *message, bool isDiagnose, wbByteArray &dest)
{
    char option;
    wbByteArray id;
    uint32_t mid=0;
    if(isDiagnose)
    {
        option=WizbusISO15765; //ISO15765-2诊断数据
    }
    else
    {
        option=WizbusCAN;
        mid=message->m_Id.canId;
    }
    dest.emplace_back(option);//协议头
    packInstance(false, dest);
    option=(message->option.CanOption.option);
    dest.emplace_back(option);  //控制是否为canfd    
    changeEndian(mid,id);
    dest.insert(dest.end(),id.begin(),id.end());
    dest.insert(dest.end(),message->data,message->data+message->dataLen);
}

wbByteArray CanPort::packSendCommand(const wbByteArray &command, bool isDiagnose, wbByteArray &dest)
{
    packDataHead(dest);
    int size=dest.size();
    if(isDiagnose)
         dest.emplace_back(WizbusISO15765);
     else
         dest.emplace_back(WizbusCAN);

    packInstance(true, dest);
    dest.insert(dest.end(),command.begin(),command.end());
    return wbByteArray(dest.begin()+size,dest.begin()+size+3);
}

bool CanPort::protocolMatch(WizbusProtocol type)
{
    return type==WizbusCAN||type==WizbusISO15765||type==WizbusGLOBAL;
}

bool CanPort::ifMessageMatchFilter(const SPData &data)
{
    std::unique_lock<std::mutex> lock(filterMutex);
    if(!messageFilter)
            return true;
    bool istx=data->at(1)&0x40;
    switch (messageFilter->directionFilter) {
    case 0:
            if(istx)
                return false;
            break;
    case 1:
            if(!istx)
                return false;
            break;
    default:
            break;
    }
    switch(messageFilter->protocol)
    {
    case 1:
            if(data->at(2)&0x80) //canfd
                return false;
            break;
    case 2:
            if((data->at(2)&0x80)==0) //can
                return false;
            break;
    default:;
    }

    wb_uint32_t id;
    memcpy(&id,data->data()+3,sizeof(MessageID));
    id=changeEndian(id);
    switch (messageFilter->filterType) {
    case 0:
            if(messageFilter->filterMode==0)
                return (id>=messageFilter->idList[0])&&(id<=messageFilter->idList[1]);
            else
                return !((id>=messageFilter->idList[0])&&(id<=messageFilter->idList[1]));
            break;
    case 1:
    {
            uint32_t fil=  (messageFilter->idList[0])&messageFilter->idList[1];
            uint32_t recf=id&messageFilter->idList[1];
            if(messageFilter->filterMode==0)
                return fil==recf;
            else
                return fil!=recf;
    }
    break;
    case 2: //按用户定义列表过滤
    {
            if(messageFilter->filterMode==0)
                return contains(messageFilter->idList,id);
            else
                return !contains(messageFilter->idList,id);
            break;
    }
    default:
            break;
    }
    return false;

}

void CanPort::setDoCanRecvFunc(DOCANDATA_FUNCTION_OBJ obj)
{
    f_DiagnoseData=obj;
}

void CanPort::clearDoCanRecvFunc()
{
    f_DiagnoseData=nullptr;
}

void CanPort::recvDiagnoseMessage(const SPData &data)
{
    bool isReqReturn=data->at(1)&0x40; //发送请求下位机的反馈
    if(isReqReturn) //
    {
            //处理下位机反馈
            return;
    }
    if(f_DiagnoseData)
    {
            wbByteArray arr(data->begin()+7,data->end()-8-2);
            f_DiagnoseData(arr.data(),arr.size());
            return;
    }
    PPortNameData dt(std::make_shared<PortNameData>("",data));
    DeviceDiagnoseData.try_enqueue(dt);
}

