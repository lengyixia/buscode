#include "busdataframe.h"
#include "conversion.h"
#include "utils.h"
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

BusDataFrame::BusDataFrame()
{
    rxMsg = std::make_shared<RxDataMessage>();
    memset(rxMsg.get(),0,sizeof(RxDataMessage));
}

BusDataFrame::BusDataFrame(const std::shared_ptr<RxDataMessage> &msg)
    : rxMsg(msg)
{
    vChnName = AppSingleton<ConnObject>::instance().getVirualName(QString(msg->chnName));
    currentTime = getTimestampFromTSP(msg->m_timestamp.stamp);
    absolutTime = calAbsoluteTime();
    relativeTime = calRelativeTime();

    //去除lin的校验和
    if(rxMsg->protocol==BusLIN && rxMsg->dataLeng>=1)
    {
        --rxMsg->dataLeng;
        rxMsg->data[rxMsg->dataLeng] = 0;
    }
    fillDbInfo();
}

void BusDataFrame::fillDbInfo()
{
    if(!sigMap.isEmpty()) return;

    if(rxMsg->protocol == BusCAN) fillCanDbInfo();
    else if(rxMsg->protocol == BusLIN) fillLinDbInfo();
    else if(rxMsg->protocol == BusFLEXRAY) fillFxrDbInfo();
}

quint32 BusDataFrame::getId()
{
    if(rxMsg->protocol==BusCAN) return rxMsg->m_Id.canId;
    else if(rxMsg->protocol==BusLIN) return rxMsg->m_Id.linId.linId;
    else if(rxMsg->protocol==BusFLEXRAY) return rxMsg->m_Id.flexrayId.slotId;
    return -1;
}

QString BusDataFrame::getIdStr()
{
    if(rxMsg->protocol==BusCAN) return Utils::Base::formatHexNum(rxMsg->m_Id.canId);
    else if(rxMsg->protocol==BusLIN) return Utils::Base::formatHexNum(rxMsg->m_Id.linId.linId);
    else if(rxMsg->protocol==BusFLEXRAY) return Utils::Base::formatHexNum(rxMsg->m_Id.flexrayId.slotId)+QString(" [%1,%2]").arg(rxMsg->m_Id.flexrayId.offset).arg(rxMsg->m_Id.flexrayId.repetition);
    return QString();
}

QString BusDataFrame::getFrameTypeStr()
{
    QString typeStr;
    if(rxMsg->protocol == BusCAN)
    {
        if(rxMsg->option.CanOption.option & 0x80) typeStr = "CAN FD";
        else typeStr = "CAN STD";
    }
    else if(rxMsg->protocol == BusLIN)
    {
        typeStr = "LIN STD";
    }
    else if(rxMsg->protocol == BusFLEXRAY)
    {
        typeStr = "Raw Frame";
    }
    return typeStr;
}

bool BusDataFrame::isBrs()
{
    if(rxMsg->protocol==BusCAN && (rxMsg->option.CanOption.option & 0x40))
    {
        return true;
    }
    return false;
}

QString BusDataFrame::getBrsStr()
{
    if(rxMsg->protocol==BusCAN)
    {
        if(rxMsg->option.CanOption.option & 0x40) return "Yes";
        else return "No";
    }
    return "";
}

QString BusDataFrame::getCycleStr()
{
    if(rxMsg->protocol==BusFLEXRAY)
    {
        return QString::number(rxMsg->option.FrOption.cycleCount);
    }
    return "";
}

QString BusDataFrame::getInfo()
{
    return errorMap.contains(rxMsg->m_errCode.errCode) ? errorMap[rxMsg->m_errCode.errCode] : "Other Error";
}

void BusDataFrame::fillCanDbInfo()
{
    bool ok = false;
    auto dbcMsg = AppSingleton<DataBaseManager>::instance().getDbcMessage(vChnName,rxMsg->m_Id.canId,ok);
    if(!ok) return;

    nodeName = dbcMsg.name;
    for(auto it = dbcMsg.m_signals.constBegin();it!=dbcMsg.m_signals.constEnd();++it)
    {
        Vector::DBC::Signal sig = it.value();
        SigValueInfo info;
        info.rawValue = sig.decode(rxMsg->data);
        info.phyValue = sig.rawToPhysicalValue(info.rawValue);
        info.unit = sig.unit;
        info.description = sig.comment;
        info.maxRawValue = sig.maximumRawValue();
        info.minRawValue = sig.minimumRawValue();
        bool ret = sig.getTextValues(rxMsg->data,info.valueString,info.valueDescription);
        if(ret) sigMap.insert(sig.name,info);
    }
}

void BusDataFrame::fillLinDbInfo()
{
    auto ldfFrame = AppSingleton<DataBaseManager>::instance().getLdfFrame(vChnName,rxMsg->m_Id.linId.linId);
    if(!ldfFrame) return;

    nodeName = ldfFrame->name();
    for(auto it = ldfFrame->mySignals().constBegin();it!=ldfFrame->mySignals().constEnd();++it)
    {
        auto sig = it->signal;
        SigValueInfo info;
        info.rawValue = ldfFrame->decode(rxMsg->data,it.value().signal->name());
        info.phyValue = sig->rawToPhysicalValue(info.rawValue);
        info.unit = sig->getUnit();
        sig->getValueDescription(info.rawValue,info.valueDescription);
        sigMap.insert(it.key(),info);
    }
}

void BusDataFrame::fillFxrDbInfo()
{
    auto fxrFile = AppSingleton<DataBaseManager>::instance().getFibexHandle(vChnName);
    if(!fxrFile) return;

    auto fxrChannel = fxrFile->fibex()->m_channels.begin().value();
    auto fxrFrames = fxrChannel->m_slotFrames.values(rxMsg->m_Id.flexrayId.slotId);
    ASAM::FIBEX::FBFrame *fxrFrame = nullptr;
    for(auto &frame : fxrFrames)
    {
        if((rxMsg->option.FrOption.cycleCount - frame->m_baseCycle) % frame->m_cycleRepetition==0)
        {
            fxrFrame = frame;
            break;
        }
    }
    if(!fxrFrame) return;

    nodeName = fxrFrame->name();
    rxMsg->m_Id.flexrayId.offset = fxrFrame->m_baseCycle;
    rxMsg->m_Id.flexrayId.repetition = fxrFrame->m_cycleRepetition;
    if(fxrFrame->byteLength()<=rxMsg->dataLeng)
    {
        for(const auto &it : fxrFrame->m_signals)
        {
            SigValueInfo info;
            info.rawValue = it->decode(rxMsg->data);
            info.phyValue = it->rawToPhysicalValue(info.rawValue);
            info.unit = it->m_unit;
            info.description = it->description();
            it->getTextValues(rxMsg->data,info.valueString,info.valueDescription);
            sigMap.insert(it->name(),info);
        }
    }
}

qint64 BusDataFrame::calAbsoluteTime()
{
    if(m_startTime == 0)
    {
        m_startTime = currentTime;
    }
    return currentTime - m_startTime;
}

qint64 BusDataFrame::calRelativeTime()
{
    const QString key = vChnName + ":" + QString::number(getId());
    qint16 ret = 0;
    if(m_lastTime.contains(key))
    {
        qint64 pre = m_lastTime[key];
        ret = currentTime - pre;
    }
    m_lastTime[key] = currentTime;
    return ret;
}
