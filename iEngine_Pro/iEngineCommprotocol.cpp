#include "iEngineCommprotocol.h"
#include <QtEndian>
#include "userclientmanager.h"
#include <string.h>

const QByteArray endOfFrame=QByteArrayLiteral("\xFF\xBB");
const QByteArray startOfFrame=QByteArrayLiteral("\xFF\xAA");
const int StartFrameSize=startOfFrame.size();
const int EndFrameSize=endOfFrame.size();
const int headLeng=StartFrameSize+DATALENGSIZE+OPERATIONSIZE;

const int UserheadLeng=StartFrameSize+DATALENGSIZE;
Wizbus4USBCommProtocol::Wizbus4USBCommProtocol()
{

}

void Wizbus4USBCommProtocol::packDataToDev(QByteArray &data, uchar version, bool isSeprate, bool hasnext, uchar sequce)
{
    if(data.isEmpty()||data.length()>MAX_DATA_LENG)
        return;
    uchar ctr=0;
    ctr|=(version<<6);
    ctr|=(isSeprate<<5);
    ctr|=(hasnext<<4);
    quint16 size=data.size();
    qToBigEndian(size,&size);
    data.prepend((char*)&size,2);
    data.prepend(sequce);
    data.prepend(ctr);

    data.prepend(0xaa);
    data.prepend(0xff);

    data.append(0xff);
    data.append(0xbb);

}

void Wizbus4USBCommProtocol::packDataToDev(PByteArr &data, uchar version, bool isSeprate, bool hasnext, uchar sequce)
{
    if(data->isEmpty()||data->length()>MAX_DATA_LENG)
        return;
    uchar ctr=0;
    ctr|=(version<<6);
    ctr|=(isSeprate<<5);
    ctr|=(hasnext<<4);
    quint16 size=data->size();
    qToBigEndian(size,&size);
    data->prepend((char*)&size,2);
    data->prepend(sequce);
    data->prepend(ctr);

    data->prepend(0xaa);
    data->prepend(0xff);

    data->append(0xff);
    data->append(0xbb);
}

/*
void DeviceCommProtocol::seprateDataToLimitLengPack(PByteArr &data, PBConcurrentQue &que, uchar version)
{
    bool isSeperate=data->size()>MAX_DATA_LENG;
    char sequce=0;
    while(data->size()>MAX_DATA_LENG)
    {
//        PByteArr arr(new QByteArray(data.left(MAX_DATA_LENG)));
        PByteArr arr;
        if(USERMANAGER->tryGetPraw(arr))
            *arr=data->left(MAX_DATA_LENG);
        else
            arr=std::make_shared<QByteArray>(data->left(MAX_DATA_LENG));
        packDataToDev(*arr,version,isSeperate,true,sequce);
        que.enqueue(arr);
        data->remove(0,MAX_DATA_LENG);
        sequce++;
    }
    packDataToDev(*data,version,isSeperate,false,sequce);
    que.enqueue(data);

    if(que.size_approx()>MAX_TX_BUFFER_COUNT)//超出最大条数限制
    {
        std::vector<PByteArr> throwAway(MAX_TX_OVER_COUNT);
        que.try_dequeue_bulk(throwAway.begin(),MAX_TX_OVER_COUNT);
    }
}
*/

void UserCommProtocol::unpackDataFromUser(const QByteArray &mrxBuffer, size_t start, size_t leng, QList<PByteArr> &ret, QByteArray &left)
{
    decltype(mrxBuffer.begin()) begin=mrxBuffer.begin()+start;
    decltype(mrxBuffer.begin()) lastUseIter=begin;
    decltype(mrxBuffer.begin()) end=mrxBuffer.begin()+start+leng;
    decltype(mrxBuffer.begin()) iter=std::search(begin,end,startOfFrame.begin(),startOfFrame.end());
    while(iter!=end)
    {
        lastUseIter=iter;
        if(iter+UserheadLeng>end)//超出有效数据范围
            break;
        quint16 leng=*((quint16*)(iter+HEADSIZE));
        if(leng>USER_MAX_DATA_LENG) //长度值不可能这么大
        {
            lastUseIter=iter+HEADSIZE;
            iter=std::search(lastUseIter,end,startOfFrame.begin(),startOfFrame.end());
            continue;
        }
        if(iter+UserheadLeng+leng+EndFrameSize>end)//长度过短
        {
            break;
        }
        quint16 willDataLeng=UserheadLeng+leng+EndFrameSize;
        QByteArray data(mrxBuffer.data()+(iter-mrxBuffer.begin()),willDataLeng);

        if(data.endsWith(endOfFrame))//数据正确
        {
            data.detach();
            data.remove(0,UserheadLeng);
            data.remove(data.size()-EndFrameSize,EndFrameSize);

            PByteArr rt(new QByteArray);
            rt->swap(data);
            ret.append(rt);
            lastUseIter=iter+willDataLeng;
            iter=std::search(lastUseIter,end,startOfFrame.begin(),startOfFrame.end());
            continue;
        }
        else //数据不正确，移除到head字段后继续重新找头部
        {
            lastUseIter=iter+startOfFrame;
            iter=std::search(lastUseIter,end,startOfFrame.begin(),startOfFrame.end());
            continue;
        }
    }
    if(end!=lastUseIter)
    {
        left=mrxBuffer.mid(lastUseIter-mrxBuffer.begin(),end-lastUseIter);
    }
    else
        left.clear();
}

void UserCommProtocol::analysisDataFromUser(QByteArray& sorcedata,QList<PByteArr> &ret)
{
    int startindex=sorcedata.indexOf(startOfFrame);
    int headleng=HEADSIZE+2;
    while(startindex!=-1)
    {
        if((startindex+headleng)>sorcedata.size())//长度过短
            break;
        quint16 leng=*((quint16*)(sorcedata.data()+startindex+2));
        if(leng>4096) //长度值不可能这么大，防止下面计算长度溢出
        {
            sorcedata.remove(0,headleng);
            startindex=sorcedata.indexOf(startOfFrame);
            continue;
        }
        if(startindex+headleng+leng+HEADSIZE>sorcedata.size())//长度过短
            break;
        quint16 willDataLeng=startindex+headleng+leng+TAILSIZE;
        QByteArray arr=sorcedata.left(willDataLeng);
        if(arr.endsWith(endOfFrame))//数据正确
        {
            arr.remove(0,startindex+HEADSIZE);
            arr.remove(arr.size()-TAILSIZE,TAILSIZE);
            sorcedata.remove(0,willDataLeng);
            arr.remove(0,2);
//            PByteArr dt(new QByteArray);
            //改为
            PByteArr dt;
            if(!USERMANAGER->tryGetPraw(dt))
                dt=std::make_shared<QByteArray>();
            //-------
            dt->swap(arr);
            ret.append(dt);
        }
        else //数据不正确，移除到leng字段后继续重新找头部
        {
            sorcedata.remove(0,headleng+startindex);
            startindex=sorcedata.indexOf(startOfFrame);
            continue;
        }
    }
}

void UserCommProtocol::packedDataToUser(Function func, IEngFunction func2, const QByteArray &data, QByteArray &dest)
{
    QByteArray arr;
    arr.reserve(1024);
    arr.append(func);
    arr.append(func2);
    arr.append(data);
    packedDataToUser(arr);
    dest.swap(arr);
    return;
}

void UserCommProtocol::packedDataToUser(PChMessage &msg, QByteArray &dest)
{
    int size=0;
    dest.append(0xff).append(0xaa);
    size=msg->name.size()+1+1+msg->data->size();
    dest.append((char*)&size,2);
    dest.append(msg->isPortData);
    dest.append(msg->name).append('\0');
    dest.append(*msg->data);
    dest.append(0xff);
    dest.append(0xbb);

    USERMANAGER->tryPushPraw(msg->data);
    USERMANAGER->tryPushMsg(msg);
}

void UserCommProtocol::packedDataToUser(QByteArray &data)
{
    quint16 size=data.size();
    data.prepend((char*)&size,2);
    data.prepend(0xaa);
    data.prepend(0xff);
    data.append(0xff);
    data.append(0xbb);
}

void Wizbus3USBCommProtocol::packDataToDev(QByteArray &data, QByteArray &ret)
{
    for(auto& byte:data)
    {
        ret.append(byte);
        if((uchar)byte==0xff)
            ret.append(byte);
    }
    ret.append(0xff).append((char)0x00);
}

void Wizbus3USBCommProtocol::packDataToDev(PByteArr &data, PByteArr &ret)
{
    if(!ret||!data)
        return;
    for(auto& byte:*data)
    {
        ret->append(byte);
        if((uchar)byte==0xff)
            ret->append(byte);
    }
    ret->append(0xff).append((char)0x00);
}

void Wizbus3USBCommProtocol::packDataToDev(PByteArr &data)
{
    if(!data)
        return;
    QByteArray arr;
    arr.swap(*data);
    for(auto& byte:arr)
    {
        data->append(byte);
        if((uchar)byte==0xff)
            data->append(byte);
    }
    data->append(0xff).append((char)0x00);
}
