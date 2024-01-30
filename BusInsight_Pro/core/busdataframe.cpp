#include "busdataframe.h"
#include "conversion.h"

#include "connobject.h"
#include "databasemanager.h"

qint64 BusDataFrame::m_startTime = 0;
QMap<QString,qint64> BusDataFrame::m_lastTime;

static QMap<quint8,QString> errorMap {
    {0x00,"Success"},
    //can
    {0x1C,"Wrong Length"},
    {0x22,"ACK Error"},{0x23,"Bit0 Error"},{0x24,"Stuff Error"},{0x25,"Form Error"},{0x26,"CRC Error"},
    {0x41,"Data Bit Error"},{0x42,"Data Stuff Error"},{0x43,"Data Form Error"},{0x44,"Data CRC Error"},
    {0x61,"Time Out"},
    //lin
    {0x5A,"Get Wrong Pid"},{0x5B,"Wrong Frame Format"},{0x5C,"Wrong Checksum"},{0x5D,"No Response"},
};

BusDataFrame::BusDataFrame(BusDataFrame::FrameType type,const std::shared_ptr<RxDataMessage> &msg)
{
    const QString rname = QString(msg->chnName);
    vname = AppSingleton<ConnObject>::instance().getVirualName(rname);

    if(type == FrameType::Can)
    {
        id = msg->m_Id.canId;
        frametype = FrameType::Can;
        iscanfd = msg->option.CanOption.option & 0x80;
        isbrs = msg->option.CanOption.option & 0x40;
    }
    else if(type == FrameType::Lin)
    {
        id = msg->m_Id.linId.linId;
        frametype = FrameType::Lin;
    }

    currentTime = getTimestampFromTSP(msg->m_timestamp.stamp);
    absolutTime = calAbsoluteTime();
    relativeTime = calRelativeTime();

    istx = msg->isTx;
    info = errorMap.contains(msg->m_errCode.errCode) ? errorMap[msg->m_errCode.errCode] : "Other Error";
    datalen = msg->dataLeng;
    data = QByteArray((char*)msg->data,msg->dataLeng);

    fillDbInfo();
}

QString BusDataFrame::getFrameTypeStr()
{
    QString typestr;
    if(frametype == FrameType::Can)
    {
        if(iscanfd) typestr = "CAN FD";
        else typestr = "CAN STD";
    }
    else if(frametype == FrameType::Lin)
    {
        typestr = "LIN STD";
    }
    return typestr;
}

void BusDataFrame::fillDbInfo()
{
    if(!sigmap.isEmpty()) return;

    if(frametype == FrameType::Can) fillCanDbInfo();
    else if(frametype == FrameType::Lin) fillLinDbInfo();
}

void BusDataFrame::fillCanDbInfo()
{
    bool ok = false;
    auto dbcMsg = AppSingleton<DataBaseManager>::instance().getDbcMessage(vname,id,ok);
    if(!ok) return;

    msgname = dbcMsg.name;
    for(auto it = dbcMsg.m_signals.constBegin();it!=dbcMsg.m_signals.constEnd();++it)
    {
        Vector::DBC::Signal sig = it.value();
        SigValueInfo info;
        info.rawValue = sig.decode((unsigned char*)data.data());
        info.phyValue = sig.rawToPhysicalValue(info.rawValue);
        info.unit = sig.unit;
        info.description = sig.comment;
        info.maxRawValue = sig.maximumRawValue();
        info.minRawValue = sig.minimumRawValue();
        bool ret = sig.getTextValues((unsigned char*)data.data(), info.valueString, info.valueDescription);
        if(ret) sigmap.insert(sig.name,info);
    }
}

void BusDataFrame::fillLinDbInfo()
{
    auto ldfFrame = AppSingleton<DataBaseManager>::instance().getLdfFrame(vname,id);
    if(!ldfFrame) return;

    msgname = ldfFrame->name();
    for(auto it = ldfFrame->mySignals().constBegin();it!=ldfFrame->mySignals().constEnd();++it)
    {
        auto sig = it->signal;
        SigValueInfo info;
        info.rawValue = ldfFrame->decode((unsigned char*)data.data(),it.value().signal->name());
        info.phyValue = sig->rawToPhysicalValue(info.rawValue);
        info.unit = sig->getUnit();
        sig->getValueDescription(info.rawValue,info.valueDescription);
        sigmap.insert(it.key(),info);
    }
}

qint64 BusDataFrame::calAbsoluteTime()
{
    if(m_startTime == 0)
    {
        m_startTime = currentTime;
        return 0;
    }
    return currentTime - m_startTime;
}

qint64 BusDataFrame::calRelativeTime()
{
    const QString key = vname + ":" + QString::number(id);
    qint16 ret = 0;
    if(m_lastTime.contains(key))
    {
        qint64 pre = m_lastTime[key];
        ret = currentTime - pre;
    }
    m_lastTime[key] = currentTime;
    return ret;
}
