#include "canconnection.h"
#include "iEngineCommprotocol.h"
#include "QtEndian"
#include "userclientmanager.h"
#include "QsLog.h"

CANConnection::CANConnection(QString connName,  QObject *parent, int maxpacksize)
    :QObject(parent),connectName(connName), m_Enable(1),dataToTxDev(10),maxPackSize(maxpacksize)
{

}

CANConnection::~CANConnection()
{
}

void CANConnection::startWriteThread()
{
    writeThread=QThread::create(&CANConnection::sendPackedDataToDev,this);
    writeThread->start(QThread::NormalPriority);
}

void CANConnection::PackDataAndSendToDev(PByteArr data, uchar version)
{
    if(!sendEnable)
    {
        writeCv.notify_all();
        return;
    }
    bool isSeperate=data->size()>MAX_DATA_LENG;
    char sequce=0;
    while(data->size()>MAX_DATA_LENG)
    {
        PByteArr arr;
        if(Q_LIKELY(USERMANAGER->tryGetPraw(arr)))
            *arr=data->left(MAX_DATA_LENG);
        else
            arr=std::make_shared<QByteArray>(data->left(MAX_DATA_LENG));
        Wizbus4USBCommProtocol::packDataToDev(*arr,version,isSeperate,true,sequce);
        dataToTxDev.enqueue(arr);
        data->remove(0,MAX_DATA_LENG);
        sequce++;
    }

    Wizbus4USBCommProtocol::packDataToDev(*data,version,isSeperate,false,sequce);
    dataToTxDev.enqueue(data);

    if(dataToTxDev.size_approx()>MAX_TX_BUFFER_COUNT)//超出最大条数限制
    {
        std::vector<PByteArr> throwAway(MAX_TX_OVER_COUNT);
        dataToTxDev.try_dequeue_bulk(throwAway.begin(),MAX_TX_OVER_COUNT);
        QLOG_ERROR()<<QString("[Tx Buffer Full:] device %1 tx buffer full,throw away 1000 buffer lines ")
                            .arg(connectName);
    }
    writeCv.notify_all();
}

void CANConnection::requestDeviceInfo()
{
    requestDeviceName();
    requestDeviceFirmWare();
    requestPowerList();
}

void CANConnection::procRXChar(const QByteArray& mrxBuffer,size_t start,size_t dtleng,QByteArray& left)
{
    decltype(mrxBuffer.begin()) begin=mrxBuffer.begin()+start;
    decltype(mrxBuffer.begin()) lastUseIter=begin;
    decltype(mrxBuffer.begin()) end=mrxBuffer.begin()+start+dtleng;
    decltype(mrxBuffer.begin()) iter=std::search(begin,end,startOfFrame.begin(),startOfFrame.end());
    PBList list(new QList<PByteArr>());
    while(iter<end)
    {
        lastUseIter=iter;
        if(iter+headLeng>=end)//超出有效数据范围
            break;
        quint16 leng=*((quint16*)(iter+HEADSIZE+OPERATIONSIZE));
        qToBigEndian(leng,&leng);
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
                            PByteArr rt;
                            if(!Q_LIKELY(USERMANAGER->tryGetPraw(rt)))
                                rt=std::make_shared<QByteArray>(0,'\0');
                            rt->swap(seperateLongData);
                            list->append(rt);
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
            PByteArr dt;
            if(!Q_LIKELY(USERMANAGER->tryGetPraw(dt)))
                dt=std::make_shared<QByteArray>(0,'\0');
            dt->swap(data);
            list->append(dt);
            lastUseIter=iter+willDataLeng;
            if(lastUseIter>=end-headLeng) //剩余的数据不足
                break;
            iter=std::search(lastUseIter,end,startOfFrame.begin(),startOfFrame.end());
        }
        else //数据不正确，移除到head字段后继续重新找头部
        {
            QLOG_ERROR()<<QString("!!!!find wrong data: %1 ,index:%2").arg(QString(mrxBuffer.mid(start,dtleng).toHex(' ')))
                .arg(iter-begin);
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
    if(!list->isEmpty())
       emit recievedFrameData(list);

}

void CANConnection::procRXChar(const QByteArray& mrxBuffer, size_t start, size_t dtleng, QList<PByteArr> &ret, QByteArray& left)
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
       qToBigEndian(leng,&leng);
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
                            PByteArr rt;
                            if(!Q_LIKELY(USERMANAGER->tryGetPraw(rt)))
                                rt=std::make_shared<QByteArray>(0,'\0');
                            rt->swap(seperateLongData);
                            ret.append(rt);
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
            PByteArr dt;
            if(!Q_LIKELY(USERMANAGER->tryGetPraw(dt)))
                dt=std::make_shared<QByteArray>(0,'\0');
            dt->swap(data);
            ret.append(dt);
            lastUseIter=iter+willDataLeng;
            if(lastUseIter>=end-headLeng) //剩余的数据不足
                break;
            iter=std::search(lastUseIter,end,startOfFrame.begin(),startOfFrame.end());
       }
       else //数据不正确，移除到head字段后继续重新找头部
       {
            QLOG_ERROR()<<QString("!!!!find wrong data: %1 ,index:%2").arg(QString(mrxBuffer.mid(start,dtleng).toHex(' ')))
                                .arg(iter-begin);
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

void CANConnection::sendPackedDataToDev()
{ 
    PByteArr txdata=nullptr;
    PByteArr arr;
    while(true)
    {
       while(dataToTxDev.try_dequeue(arr))
       {
            int sz=txdata==nullptr?0:txdata->size();
            if(sz+arr->size()>maxPackSize)
            {
                write(std::move(txdata));
                txdata.reset();
                txdata.swap(arr);
                continue;
            }
            if(txdata==nullptr)
                txdata.swap(arr);
            else
            {
                txdata->append(*arr);
                arr->clear();
                USERMANAGER->tryPushPraw(arr);
            }
       }
       if(txdata!=nullptr)
       {
            write(std::move(txdata));
            txdata=nullptr;
       }
       if(!sendEnable)
       {
            break;
       }
       QThread::msleep(1);
    }
}

void CANConnection::requestDeviceName()
{
    PByteArr arr;
    if(Q_LIKELY(USERMANAGER->tryGetPraw(arr)))
    {
       *arr=QByteArrayLiteral("\xaf\x80\xa5");
    }
    else
       arr=std::make_shared<QByteArray>("\xaf\x80\xa5");
    Wizbus4USBCommProtocol::packDataToDev(arr,0,false,false,0);
    write(arr);
}

void CANConnection::requestPowerList()
{    
    PByteArr arr;
    if(Q_LIKELY(USERMANAGER->tryGetPraw(arr)))
    {
       *arr=QByteArrayLiteral("\xaf\x80\xfc");
    }
    else
       arr=std::make_shared<QByteArray>("\xaf\x80\xfc");

    Wizbus4USBCommProtocol::packDataToDev(arr,0,false,false,0);
    write(arr);

}

void CANConnection::requestDeviceFirmWare()
{
    PByteArr arr;
    if(Q_LIKELY(USERMANAGER->tryGetPraw(arr)))
    {
       *arr=QByteArrayLiteral("\xaf\x80\x92");
    }
    else
       arr=std::make_shared<QByteArray>("\xaf\x80\x92");
    Wizbus4USBCommProtocol::packDataToDev(arr,0,false,false,0);
    write(arr);
}

void CANConnection::setDeviceTime()
{
    PByteArr arr;
    if(Q_LIKELY(USERMANAGER->tryGetPraw(arr)))
    {
        *arr=QByteArrayLiteral("\xaf\x80\xfe");
    }
    else
        arr=std::make_shared<QByteArray>("\xaf\x80\xfe");

    std::chrono::microseconds ss = std::chrono::duration_cast< std::chrono::microseconds >(
        std::chrono::system_clock::now().time_since_epoch()
        );
    uint64_t timet_us=ss.count();
    timet_us=qToBigEndian(timet_us);
    arr->append((char*)&timet_us,sizeof(timet_us));
    Wizbus4USBCommProtocol::packDataToDev(arr,0,false,false,0);
    write(arr);
}



