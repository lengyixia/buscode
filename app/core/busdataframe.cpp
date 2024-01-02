#include "busdataframe.h"
#include "conversion.h"

#include "connobject.h"
#include "projectobject.h"
#include "databasemanager.h"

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

static QMap<quint8,QString> linErrorMap {
    {0x00,"Success"},
};

BusDataFrame::BusDataFrame(BusDataFrame::FrameType type,const std::shared_ptr<RxDataMessage> &msg)
{
    time = getTimestampFromTSP(msg->m_timestamp.stamp);

    const QString rname = QString(msg->PortName);
    vname = AppSingleton<ConnObject>::instance().getVirualName(rname);

    DataBaseManager &dbobj = AppSingleton<DataBaseManager>::instance();
    if(type == FrameType::Can)
    {
        Vector::DBC::Message *dbmsg = nullptr;
        auto network = dbobj.getDbcNetwork(vname);
        if(network) dbmsg = network->findMsgByID(msg->m_Id.canId);
        if(dbmsg) msgname = dbmsg->name;

        id = msg->m_Id.canId;
        frametype = FrameType::Can;
        iscanfd = msg->option.CanOption.option & 0x80;
        isbrs = msg->option.CanOption.option & 0x40;
    }
    else if(type == FrameType::Lin)
    {
        //从数据库导入名字

        id = msg->m_Id.linId.linId;
        frametype = FrameType::Lin;
    }

    istx = msg->isTx;
    info = errorMap.contains(msg->m_errCode.errCode) ? errorMap[msg->m_errCode.errCode] : "Other Error";
    datalen = msg->dataLeng;
    data = QByteArray((char*)msg->data,msg->dataLeng);
    showTime = AppSingleton<ProjectObject>::instance().getRelativeTime(time);

    fillSigInfo();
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

void BusDataFrame::fillSigInfo()
{
    if(frametype == FrameType::Can)
    {
        fillCanSigInfo();
    }
}

void BusDataFrame::fillCanSigInfo()
{
    bool ok = false;
    auto dbcmsg = AppSingleton<DataBaseManager>::instance().getDbcMessage(vname,id,ok);
    if(ok)
    {
        for(auto it = dbcmsg.m_signals.constBegin();it!=dbcmsg.m_signals.constEnd();++it)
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
}
