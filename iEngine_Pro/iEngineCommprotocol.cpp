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


//与SDK通信包格式
constexpr int headleng=2;//startOfFrame.size();
constexpr int tailLeng=2;
constexpr int optionLen=1; //指示是否为超长字节
constexpr int dataLenLen=4;

constexpr int allHeadLen=headleng+optionLen+dataLenLen;
constexpr int dataLenPosition=headleng+optionLen;
constexpr int minFrameSize=allHeadLen+tailLeng;

/// @date: 2024.05.07 change by mahg
/// @brief:Wizbus3超长帧标识
const QByteArray FtUsbLongFrameIndicator=QByteArrayLiteral("\xF8\xcc\x80\x10");

Wizbus4CommProtocol::Wizbus4CommProtocol()
{

}

void Wizbus4CommProtocol::packDataToDev(QByteArray &data, uchar version, bool isSeprate, bool hasnext, uchar sequce)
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

void Wizbus4CommProtocol::packDataToDev(PByteArr &data, uchar version, bool isSeprate, bool hasnext, uchar sequce)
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
*/

void UserCommProtocol::analysisDataFromUser(QByteArray& sorcedata,LPChMessage &ret)
{
    int startindex=sorcedata.indexOf(startOfFrame);
    while(startindex!=-1)
    {
        if((startindex+allHeadLen)>sorcedata.size())//长度过短
            break;
        char option=sorcedata.at(headleng);
        quint32 leng=*((quint32*)(sorcedata.data()+startindex+dataLenPosition));
        if(leng>65535&&!option)//长度格式错误，移除错误的数据，重新查找
            {
            sorcedata.remove(0,headleng+startindex);
            startindex=sorcedata.indexOf(startOfFrame);
            continue;
        }
        quint32 willDataLeng=startindex+minFrameSize+leng;
        if(willDataLeng>sorcedata.size())//长度过短
            break;

        QByteArray arr=sorcedata.left(willDataLeng);
        if(arr.endsWith(endOfFrame))//数据正确
        {
            arr.remove(0,startindex+allHeadLen);
            arr.remove(arr.size()-tailLeng,tailLeng);
            sorcedata.remove(0,willDataLeng);
            PChMessage msg;
            if(Q_UNLIKELY(!userClientMng->tryGetMsg(msg)))
                msg.reset(new ChMessage());

            msg->data.swap(arr);
            ret.append(msg);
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
    size=msg->name.size()+1+1+msg->data.size();
    dest.append(size>65535?1:0);
    dest.append((char*)&size,4);
    dest.append(msg->isPortData);
    dest.append(msg->name.toLatin1()).append('\0');
    dest.append(msg->data);
    dest.append(0xff);
    dest.append(0xbb);

    if(msg.use_count()==1)
        userClientMng->tryPushMsg(msg);
}

void UserCommProtocol::packedSomeIpDataToUser(const QByteArray &SomeIpData, QByteArray &dest)
{
    dest.append(0xff);
    dest.append(0xaa);

    quint32 size=SomeIpData.size();
    dest.append(size>65535?1:0);
    dest.append((char*)&size,4);
    dest.append(SomeIpData);

    dest.append(0xff);
    dest.append(0xbb);

}

void UserCommProtocol::packedDataToUser(QByteArray &data)
{
    quint32 size=data.size();
    data.prepend((char*)&size,4);
    data.prepend(size>65535?1:0);
    data.prepend(0xaa);
    data.prepend(0xff);
    data.append(0xff);
    data.append(0xbb);
}

void Wizbus3USBCommProtocol::packDataToDev(const QByteArray &data, QByteArray &ret)
{

    int size=data.size();
    for(auto& byte:data)
    {
        ret.append(byte);
        if((uchar)byte==0xff)
            ret.append(byte);
    }
    ret.append(0xff).append((char)0x00);
    /// @date: 2024.05.07 change by mahg
    /// @brief:下位机数据超长要加上超长帧标识
    if(size>76)
        ret.prepend(FtUsbLongFrameIndicator);


}

void Wizbus3USBCommProtocol::packDataToDev(PByteArr &data, PByteArr &ret)
{
    if(!ret||!data)
        return;
    int sz=data->size();
    for(auto& byte:*data)
    {
        ret->append(byte);
        if((uchar)byte==0xff)
            ret->append(byte);
    }
    ret->append(0xff).append((char)0x00);
    if(sz>76)
        ret->prepend(FtUsbLongFrameIndicator);
}

void Wizbus3USBCommProtocol::packDataToDev(QByteArray &data)
{
    if(data.isEmpty())
        return;
    QByteArray arr;
    arr.swap(data);
    int sz=arr.size();
    for(auto& byte:arr)
    {
        data.append(byte);
        if((uchar)byte==0xff)
            data.append(byte);
    }
    data.append(0xff).append((char)0x00);
    if(sz>76)
        data.prepend(FtUsbLongFrameIndicator);
}
