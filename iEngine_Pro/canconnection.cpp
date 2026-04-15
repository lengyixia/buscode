#include "canconnection.h"
#include "iEngineCommprotocol.h"
#include "userclientmanager.h"
#include "QsLog.h"
#include "devclient.h"
#include "GlobalDefine.h"

CANConnection::CANConnection(const ConnectKey& ckey,  QObject *parent, int maxpacksize, int period, int version)
    :QObject(parent),connectKey(ckey), m_Enable(1),dataToTxDev(10),maxPackSize(maxpacksize),
    m_sendPeriod(period),packedVersion(version)
{
    m_parentDev=qobject_cast<DevClient*>(parent);

}

CANConnection::~CANConnection()
{
	
	
}

void CANConnection::enquequeDataToSend(std::vector<QByteArray> &dataList)
{
    if(!sendEnable)
    {
        return;
    }
    dataToTxDev.enqueue_bulk(std::make_move_iterator(dataList.begin()),dataList.size());
    if(dataToTxDev.size_approx()>MAX_TX_BUFFER_COUNT)//超出最大条数限制
    {
        std::vector<QByteArray> throwAway(MAX_TX_OVER_COUNT);
        dataToTxDev.try_dequeue_bulk(throwAway.begin(),MAX_TX_OVER_COUNT);
        QLOG_ERROR()<<QString("[Tx Buffer Full:] device %1 tx buffer full,throw away 1000 buffer lines ")
                            .arg(connectKey.getConnectKeyStr());
    }
    if(immidiateMode==sendToDevMode)
    {
        newUserDataCome.store(true,std::memory_order_release);
        writeDataCv.notify_all();
    }
}

void CANConnection::enquequeDataToSend(QByteArray &data)
{
    if(!sendEnable)
    {
        return;
    }
    dataToTxDev.enqueue(std::move(data));
    if(dataToTxDev.size_approx()>MAX_TX_BUFFER_COUNT)//超出最大条数限制
    {
        std::vector<QByteArray> throwAway(MAX_TX_OVER_COUNT);
        dataToTxDev.try_dequeue_bulk(throwAway.begin(),MAX_TX_OVER_COUNT);
        QLOG_ERROR()<<QString("[Tx Buffer Full:] device %1 tx buffer full,throw away 1000 buffer lines ")
                            .arg(connectKey.getConnectKeyStr());
    }
    if(immidiateMode==sendToDevMode)
    {
        newUserDataCome.store(true,std::memory_order_release);
        writeDataCv.notify_all();
    }
}


void CANConnection::requestDeviceInfo()
{
    requestDeviceName();
    requestDeviceFirmWare();
    requestPowerList();
    requestDeviceFunction();
}

void CANConnection::procRXChar(const QByteArray& mrxBuffer,size_t start,size_t dtleng,QByteArray& left)
{
    decltype(mrxBuffer.begin()) begin=mrxBuffer.begin()+start;
    decltype(mrxBuffer.begin()) lastUseIter=begin;
    decltype(mrxBuffer.begin()) end=mrxBuffer.begin()+start+dtleng;
    decltype(mrxBuffer.begin()) iter=std::search(begin,end,startOfFrame.begin(),startOfFrame.end());
    LPDeviceMsg list;
    list.reserve(1024);
    while(iter<end)
    {
        lastUseIter=iter;
        if(iter+headLeng>=end)//超出有效数据范围
            break;
        quint16 leng=*((quint16*)(iter+HEADSIZE+OPERATIONSIZE));
        leng=changeEndian(leng);
        if(leng>MAX_DATA_LENG) //长度值不可能这么大
        {
            lastUseIter=iter+HEADSIZE;
            iter=std::search(lastUseIter,end,startOfFrame.begin(),startOfFrame.end());
            continue;
        }
        if(iter+headLeng+leng+EndFrameSize>end)//长度过短
        {
            break;
        }
        quint16 willDataLeng=headLeng+leng+EndFrameSize;
        QByteArray data(mrxBuffer.data()+(iter-mrxBuffer.begin()),willDataLeng);

        if(data.endsWith(endOfFrame))//数据正确
        {        
            data.remove(data.size()-EndFrameSize,EndFrameSize);
            uchar byte0=data.at(2);
            uchar byte1=data.at(3);
            data.remove(0,headLeng);
            if((byte0>>5)&0x1) //分片包
            {
                if((byte0>>4)&0x1) //还有后续包
                {
                    if(leng==data.size())//长度没错
                    {
                        if(byte1==nextSeperateNumber)//序号没错
                        {
                            seperateLongData.append(data);
                            nextSeperateNumber++;
                        }
                        else
                        {
                            QLOG_ERROR()<<"Seprate Pack Number Wrong!";
                            seperateLongData.clear();
                            nextSeperateNumber=0;
                        }
                    }
                }
                else {
                    if(leng==data.size())
                    {
                        if(nextSeperateNumber==byte1)
                        {
                            seperateLongData.append(data);
                            PDeviceMsg pmsg=devCommManager->GetDevMsgMaked();
                            pmsg->data=std::move(seperateLongData);
                            list.append(pmsg);
                        }
                        else
                        {
                            QLOG_ERROR()<<"Seprate Pack Number Wrong!";
                            seperateLongData.clear();
                            nextSeperateNumber=0;
                        }
                    }
                    seperateLongData.clear();
                    nextSeperateNumber=0;
                }
                lastUseIter=iter+willDataLeng;
                if(lastUseIter>=end-headLeng) //剩余的数据不足
                    break;
                iter=std::search(lastUseIter,end,startOfFrame.begin(),startOfFrame.end());
                continue;
            }
            PDeviceMsg pmsg=devCommManager->GetDevMsgMaked();
            pmsg->data=std::move(data);
            list.append(pmsg);
            lastUseIter=iter+willDataLeng;
            if(lastUseIter>=end-headLeng) //剩余的数据不足
                break;
            iter=std::search(lastUseIter,end,startOfFrame.begin(),startOfFrame.end());
        }
        else //数据不正确，移除到head字段后继续重新找头部
        {
            QLOG_ERROR()<<QString("!![%4]find wrong data:position:%2,datalen:%3,data: %1").arg(QString(data.toHex(' ')))
                .arg(iter-begin).arg(willDataLeng).arg(connectKey.getConnectKeyStr());
            lastUseIter=iter+StartFrameSize;
            if(lastUseIter>=end-headLeng) //剩余的数据不足
                break;
            iter=std::search(lastUseIter,end,startOfFrame.begin(),startOfFrame.end());
            continue;
        }
    }
    if(end>lastUseIter)
    {
        left=mrxBuffer.mid(lastUseIter-mrxBuffer.begin(),end-lastUseIter);
    }
    else
        left.clear();
    if(!list.isEmpty())
        m_parentDev->recDevData(list);
}

void CANConnection::procRXChar(const QByteArray& mrxBuffer, size_t start, size_t dtleng, LPDeviceMsg &ret, QByteArray& left)
{
    decltype(mrxBuffer.begin()) begin=mrxBuffer.begin()+start;
    decltype(mrxBuffer.begin()) lastUseIter=begin;
    decltype(mrxBuffer.begin()) end=mrxBuffer.begin()+start+dtleng;
    decltype(mrxBuffer.begin()) iter=std::search(begin,end,startOfFrame.begin(),startOfFrame.end());
    while(iter<end)
    {
       lastUseIter=iter;
       if(iter+headLeng>=end)//超出有效数据范围
            break;
       quint16 leng=*((quint16*)(iter+HEADSIZE+OPERATIONSIZE));
       leng=changeEndian(leng);
       if(leng>MAX_DATA_LENG) //长度值不可能这么大
       {
            lastUseIter=iter+HEADSIZE;
            iter=std::search(lastUseIter,end,startOfFrame.begin(),startOfFrame.end());
            continue;
       }
       if(iter+headLeng+leng+EndFrameSize>end)//长度过短
       {
            break;
       }
       quint16 willDataLeng=headLeng+leng+EndFrameSize;
       QByteArray data(mrxBuffer.data()+(iter-mrxBuffer.begin()),willDataLeng);

       if(data.endsWith(endOfFrame))//数据正确
       {
            data.detach();
            data.remove(data.size()-EndFrameSize,EndFrameSize);
            uchar byte0=data.at(2);
            uchar byte1=data.at(3);
            data.remove(0,headLeng);
            if((byte0>>5)&0x1) //分片包
            {
                if((byte0>>4)&0x1) //还有后续包
                {
                    if(leng==data.size())//长度没错
                    {
                        if(byte1==nextSeperateNumber)//序号没错
                        {
                            seperateLongData.append(data);
                            nextSeperateNumber++;
                        }
                        else
                        {
                            QLOG_ERROR()<<"Seprate Pack Number Wrong!";
                            seperateLongData.clear();
                            nextSeperateNumber=0;
                        }
                    }
                }
                else {
                    if(leng==data.size())
                    {
                        if(nextSeperateNumber==byte1)
                        {
                            seperateLongData.append(data);
                            PDeviceMsg pmsg=devCommManager->GetDevMsgMaked();
                            pmsg->data=std::move(seperateLongData);
                            ret.append(pmsg);
                        }
                        else
                        {
                            QLOG_ERROR()<<"Seprate Pack Number Wrong!";
                            seperateLongData.clear();
                            nextSeperateNumber=0;
                        }
                    }
                    seperateLongData.clear();
                    nextSeperateNumber=0;
                }
                lastUseIter=iter+willDataLeng;
                if(lastUseIter>=end-headLeng) //剩余的数据不足
                    break;
                iter=std::search(lastUseIter,end,startOfFrame.begin(),startOfFrame.end());
                continue;
            }
            PDeviceMsg pmsg=devCommManager->GetDevMsgMaked();
            pmsg->data=std::move(data);
            ret.append(std::move(pmsg));
            lastUseIter=iter+willDataLeng;
            if(lastUseIter>=end-headLeng) //剩余的数据不足
                break;
            iter=std::search(lastUseIter,end,startOfFrame.begin(),startOfFrame.end());
       }
       else //数据不正确，移除到head字段后继续重新找头部
       {
           QLOG_ERROR()<<QString("!![%4]find wrong data:position:%2,datalen:%3,data: %1").arg(QString(data.toHex(' ')))
                               .arg(iter-begin).arg(willDataLeng).arg(connectKey.getConnectKeyStr());
            lastUseIter=iter+StartFrameSize;
            if(lastUseIter>=end-headLeng) //剩余的数据不足
                break;
            iter=std::search(lastUseIter,end,startOfFrame.begin(),startOfFrame.end());
            continue;
       }
    }
    if(end>lastUseIter)
    {
       left=mrxBuffer.mid(lastUseIter-mrxBuffer.begin(),end-lastUseIter);
    }
    else
       left.clear();
}


void CANConnection::requestDeviceName()
{
    QByteArray arr("\xaf\x80\xa5");
    Wizbus4CommProtocol::packDataToDev(arr,0,false,false,0);
    write(arr);
}

void CANConnection::requestPowerList()
{    
    QByteArray arr("\xaf\x80\xfc");
    Wizbus4CommProtocol::packDataToDev(arr,0,false,false,0);
    write(arr);

}

void CANConnection::requestDeviceFirmWare()
{
    QByteArray arr("\xaf\x80");
    if(m_parentDev->getDeviceRunState()==App)
        arr.append(0x92);
    else
        arr.append(0x91);
    Wizbus4CommProtocol::packDataToDev(arr,0,false,false,0);
    write(arr);
}

void CANConnection::requestDeviceFunction()
{
    QByteArray arr("\xaf\x80\xb8");
    Wizbus4CommProtocol::packDataToDev(arr,0,false,false,0);
    write(arr);
}

void CANConnection::setDeviceTime()
{
    QByteArray arr("\xaf\x80\xfe");
    std::chrono::microseconds ss = std::chrono::duration_cast< std::chrono::microseconds >(
        std::chrono::system_clock::now().time_since_epoch()
        );
    uint64_t timet_us=ss.count();
    timet_us=changeEndian(timet_us);
    arr.append((char*)&timet_us,sizeof(timet_us));
    Wizbus4CommProtocol::packDataToDev(arr,0,false,false,0);
    write(arr);
}

void CANConnection::setSendToDevMode(char mode)
{
    sendToDevMode=(SendToDevMode)mode;
}



