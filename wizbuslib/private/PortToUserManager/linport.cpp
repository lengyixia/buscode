#include "linport.h"
#include "factoryglobal.h"
LinPort::LinPort(const std::string &portname, const PortOption &opt, uint16_t maxbuffer):
    ListenSendPort(portname,opt,maxbuffer)
{

}

LinPort::~LinPort()
{

}

bool LinPort::protocolMatch(WizbusProtocol type)
{
    return type==WizbusLIN||type==WizbusDOLIN||type==WizbusGLOBAL;
}

void LinPort::recvDiagnoseMessage(const SPData &data)
{
    bool isReqReturn=data->at(1)&0x40; //发送请求下位机的反馈
    if(isReqReturn) //
    {
        //处理下位机反馈
        return;
    }
    if(doLinRecvCallBack)
    {
        wb_uint8_t nad=data->at(6);
        wb_uint8_t id=data->at(5);
        wbByteArray arr(data->begin()+7,data->end()-8-2);
        doLinRecvCallBack(id,nad,arr.data(),arr.size());
        return;
    }
    PPortNameData dt(std::make_shared<PortNameData>("",data));
    DeviceDiagnoseData.try_enqueue(dt);
}

void LinPort::setDoLinRecvFunction(DOLINDATA_FUNCTION_OBJ obj)
{
    doLinRecvCallBack=obj;
}

void LinPort::clearDoLinRecvFunction()
{
    doLinRecvCallBack=nullptr;
}

void LinPort::packDataFrame(const TxDataMessage *message, bool isDiagnose, wbByteArray &dest)
{
    dest.emplace_back(isDiagnose?WizbusDOLIN:WizbusLIN);
    packInstance(false, dest);
    if(message->option.LinOption.needAddChecksum&0x1) //需要计算校验
    {
        dest.emplace_back(message->option.LinOption.needAddChecksum<<7); //告诉下位机由上位机计算校验和
    }
    else
    {
        dest.emplace_back(char(0x0)); //告诉下位机不需要计算校验和
    }
    wb_uint32_t id=changeEndian(message->m_Id.msgid);
    dest.insert(dest.end(),(wb_uint8_t*)&id,(wb_uint8_t*)&id+4);
    dest.insert(dest.end(),message->data,message->data+message->dataLen);
}

wbByteArray LinPort::packSendCommand(const wbByteArray &command, bool isDiagnose, wbByteArray &dest)
{
    packDataHead(dest);
    int size=dest.size();
    if(isDiagnose)
        dest.emplace_back(WizbusDOLIN);
    else
        dest.emplace_back(WizbusLIN);
    packInstance(true, dest);
    dest.insert(dest.end(),command.begin(),command.end());
    return wbByteArray(dest.begin()+size,dest.begin()+size+3);
}


