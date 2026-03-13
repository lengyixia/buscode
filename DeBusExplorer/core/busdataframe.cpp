#include "busdataframe.h"
#include "utils.h"
#include "devicelinkmanager.h"
#include "projectobject.h"
#include "databasemanager.h"

#include "Debus_Common.h"
#include "Debus_LIN.h"
#include "Debus_FLEXRAY.h"
#include "conversion.h"
#include "ethernetarxmlparse.h"
#include "autosarArxmlHandle.h"

static QMap<quint8,QString> errorMap {
    {0x00,"Success"},
    //can
    {0x1C,"Wrong Length"},
    {0x22,"ACK Error"},
    {0x23,"Bit0 Error"},
    {0x24,"Stuff Error"},
    {0x25,"Form Error"},
    {0x26,"CRC Error"},
    {0x41,"Data Bit Error"},
    {0x42,"Data Stuff Error"},
    {0x43,"Data Form Error"},
    {0x44,"Data CRC Error"},
    {0x61,"Time Out"},
    //lin
    {0x5A,"Get Wrong Pid"},
    {0x5B,"Wrong Frame Format"},
    {0x5C,"Wrong Checksum"},
    {0x5D,"No Response"},
    {0x64,"LIN Send Response Error"},
    {0x52,"LIN Wrong Version"},
    {0x53,"LIN Wrong ID"},
    {0x57,"LIN Wrong Baudrate"},
    {0x58,"LIN Wrong Sync"},
    {0x59,"LIN Get Header Timeout"},
    {0x5E,"LIN ID Message Not Config"},
    {0x60,"LIN Queue Full"},
    {0x6D,"LIN Static Table Full"}
};

BusDataFrame::BusDataFrame()
{
    rxMsg = std::make_shared<RxDataMessage>();
    memset(rxMsg.get(),0,sizeof(RxDataMessage));
}

BusDataFrame::BusDataFrame(const std::shared_ptr<RxDataMessage> &msg)
    : rxMsg(msg)
{
    vChnName = AppSingleton<DeviceLinkManager>::instance().getVirualName(QString(msg->chnName));
    currentTime = getTimestampFromTSP(msg->m_timestamp.stamp);
    absolutTime = impl.calAbsoluteTime(currentTime);
    relativeTime = impl.calRelativeTime(getFrameKey(),absolutTime);
    //去除lin的校验和

    if(rxMsg->protocol==BusLIN && rxMsg->dataLeng>=1)
    {
        --rxMsg->dataLeng;
        m_linChecksum=rxMsg->data.normalLenData[rxMsg->dataLeng];
        rxMsg->data.normalLenData[rxMsg->dataLeng] = 0;
    }
}

void BusDataFrame::fillDbSigInfo()
{
    if(rxMsg->protocol == BusCAN) fillCanDbSigInfo();
    else if(rxMsg->protocol == BusLIN) fillLinDbSigInfo();
    else if(rxMsg->protocol == BusFLEXRAY) fillFxrDbSigInfo();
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
    if(errorMap.contains(rxMsg->m_errCode.errCode.codeNumber))
    {
        return "("+QString::number(rxMsg->m_errCode.errCode.codeNumber)+")"+errorMap[rxMsg->m_errCode.errCode.codeNumber];
    }
    return "Other Error";
}

bool BusDataFrame::isDiagnoseData()
{
    if(rxMsg->protocol==BusCAN)
    {
        if((rxMsg->option.CanOption.option&0x04))
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    else if(rxMsg->protocol==BusLIN)
    {
        c_uint32_t linId=rxMsg->m_Id.linId.linId;
        if(linId==0x3c||linId==0x3d)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    return false;
}

//返回帧对应的key，该key可以区分是否为同一帧。计算和上一帧间隔的时间会用到
QString BusDataFrame::getFrameKey()
{
    if(rxMsg->protocol == BusCAN)
    {
        return QString("%1:%2").arg(vChnName).arg(rxMsg->m_Id.canId);
    }
    else if(rxMsg->protocol == BusLIN)
    {
        return QString("%1:%2").arg(vChnName).arg(rxMsg->m_Id.linId.linId);
    }
    else if(rxMsg->protocol == BusFLEXRAY)
    {
        return QString("%1:%2,%3,%4").arg(vChnName).arg(rxMsg->m_Id.flexrayId.slotId)
                                                   .arg(rxMsg->m_Id.flexrayId.offset)
                                                   .arg(rxMsg->m_Id.flexrayId.repetition);
    }
    return "";
}

QString BusDataFrame::getFlexrayChannel()
{
    if(rxMsg->protocol==BusFLEXRAY)
    {
        if ((rxMsg->option.FrOption.frOption & 0x40) && (rxMsg->option.FrOption.frOption & 0x80))
        {
            return "(AB)";
        }
        if (rxMsg->option.FrOption.frOption & 0x80)
            return "(A)";
        if (rxMsg->option.FrOption.frOption & 0x40)
            return "(B)";
    }
    return "";
}

BUSPROTOCOL BusDataFrame::getProtocol() const
{
    return rxMsg->protocol;
}

const QMap<QString, SigValueInfo> &BusDataFrame::getSigMap()
{
  if(!sigMapHasAnlysis)
  {
     sigMapHasAnlysis=true;
     fillDbSigInfo();
  }
  return sigMap;
}

const QString &BusDataFrame::getFrameName()
{
    if(!frameNameHasAnlasis)
    {
        frameNameHasAnlasis=true;
        fillDbFrameNameInfo();
    }
    return frameName;
}

void BusDataFrame::sendMessage()
{
    if(rxMsg->protocol == BusCAN) sendCanMessage();
    else if(rxMsg->protocol == BusLIN) sendLinMessage();
    else if(rxMsg->protocol == BusFLEXRAY) sendFxrMessage();
    else Q_ASSERT(false);
}

QString BusDataFrame::getLinChecksum()
{
    if(BUSPROTOCOL::BusLIN==rxMsg->protocol)
    {
        return QString::number(m_linChecksum,16).toUpper();
    }
    else
    {
        return "";
    }
}


void BusDataFrame::fillDbFrameNameInfo()
{
    if(rxMsg->protocol == BusCAN) fillCanDbFrameNameInfo();
    else if(rxMsg->protocol == BusLIN) fillLinDbFrameNameInfo();
    else if(rxMsg->protocol == BusFLEXRAY) fillFxrDbFrameNameInfo();
}

void BusDataFrame::fillCanDbFrameNameInfo()
{
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(CAN,vChnName));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(vChnName);
        if(!AutosarArxmlHandle)
            return;
        auto frame=AutosarArxmlHandle->getCanFrameById(rxMsg->m_Id.canId);
        if(!frame)
            return;
        frameName = frame->name.data();
    }
    else
    {
        auto dbcMsg = AppSingleton<DataBaseManager>::instance().getDbcMessagePtr(vChnName,rxMsg->m_Id.canId);
        if(!dbcMsg) return;
        frameName = dbcMsg->name;
    }
}

void BusDataFrame::fillLinDbFrameNameInfo()
{
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(LIN,vChnName));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getLinAutosarArxmlHandle(vChnName);
        if(!AutosarArxmlHandle)
            return;
        auto frame=AutosarArxmlHandle->getLinFrameById(rxMsg->m_Id.linId.linId);
        if(!frame)
            return;
        frameName=frame->name.data();
    }
    else
    {
        auto ldfFrame = AppSingleton<DataBaseManager>::instance().getLdfFrame(vChnName,rxMsg->m_Id.linId.linId);
        if(!ldfFrame) return;
        frameName = ldfFrame->name();
    }
}

void BusDataFrame::fillFxrDbFrameNameInfo()
{
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,vChnName));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(vChnName);
        if(!AutosarArxmlHandle)
            return;
        auto fbFrame=AutosarArxmlHandle->getFbFrame(rxMsg->m_Id.flexrayId.slotId,rxMsg->option.FrOption.cycleCount);
        if(!fbFrame)
            return;
        frameName = fbFrame->name.data();
        rxMsg->m_Id.flexrayId.offset = fbFrame->offset;
        rxMsg->m_Id.flexrayId.repetition = fbFrame->repetation;
    }
    else
    {
        auto fxrFrame = AppSingleton<DataBaseManager>::instance().getFbFrame(vChnName,rxMsg->m_Id.flexrayId.slotId,rxMsg->option.FrOption.cycleCount);
        if(!fxrFrame) return;

        frameName = fxrFrame->name();
        rxMsg->m_Id.flexrayId.offset = fxrFrame->m_baseCycle;
        rxMsg->m_Id.flexrayId.repetition = fxrFrame->m_cycleRepetition;
    }
}

void BusDataFrame::fillCanDbSigInfo()
{
    Channel chn(CAN,vChnName);
    if(AppSingleton<DataBaseManager>::instance().isLoadArxml(chn))
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(vChnName);
        if(!AutosarArxmlHandle)
            return;
        auto objFrame=AutosarArxmlHandle->getCanFrameById(rxMsg->m_Id.canId);
        if(!objFrame)
            return;
        for(const auto &pdu:objFrame->containPdus)
        {
            for(const auto &signal:pdu->containSignals)
            {
                SigValueInfo info;
                auto pduPtr=signal->belongPdu.lock();
                if(pduPtr)
                {
                    auto tmpData=pduPtr->decodeDataFromFrameData(std::vector<uint8_t>(rxMsg->data.normalLenData,rxMsg->data.normalLenData+rxMsg->dataLeng));
                    info.rawValue=signal->decodeRawFromPduData(tmpData.data(),tmpData.size());
                    info.phyValue=signal->convertRawToPhysical(info.rawValue);
                    info.unit = signal->getUnit().data();
                    info.maxRawValue = signal->maximumRawValue();
                    info.minRawValue = signal->minimumRawValue();
                    std::string valueString;
                    std::string descriptionString;
                    signal->getTextValues(tmpData.data(),valueString,descriptionString);
                    info.valueString=valueString.data();
                    info.valueDescription=descriptionString.data();
                    sigMap.insert(signal->name.data(),info);
                }
            }
        }
    }
    else
    {
        auto dbcMsg = AppSingleton<DataBaseManager>::instance().getDbcMessagePtr(vChnName,rxMsg->m_Id.canId);
        if(!dbcMsg) return;
        for(auto it = dbcMsg->m_signals.constBegin();it!=dbcMsg->m_signals.constEnd();++it)
        {
            Vector::DBC::PSignal sig = it.value();
            SigValueInfo info;
            info.rawValue = sig->decode(rxMsg->data.normalLenData);
            info.phyValue = sig->rawToPhysicalValue(info.rawValue);
            info.unit = sig->unit;
            info.description = sig->comment;
            info.maxRawValue = sig->maximumRawValue();
            info.minRawValue = sig->minimumRawValue();
            bool ret = sig->getTextValues(rxMsg->data.normalLenData,info.valueString,info.valueDescription);
            if(ret) sigMap.insert(sig->name,info);
        }
    }
}

void BusDataFrame::fillLinDbSigInfo()
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(LIN,vChnName));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getLinAutosarArxmlHandle(vChnName);
        if(!AutosarArxmlHandle)
            return;
        auto linFrame=AutosarArxmlHandle->getLinFrameById(rxMsg->m_Id.linId.linId);
        if(!linFrame)
            return;
        for(const auto &pdu:linFrame->containPdus)
        {
            for(const auto &signal:pdu->containSignals)
            {
                SigValueInfo info;
                auto pduPtr=signal->belongPdu.lock();
                if(pduPtr)
                {
                    auto tmpData=pduPtr->decodeDataFromFrameData(std::vector<uint8_t>(rxMsg->data.normalLenData,rxMsg->data.normalLenData+rxMsg->dataLeng));
                    info.rawValue=signal->decodeRawFromPduData(tmpData.data(),tmpData.size());
                    info.phyValue=signal->convertRawToPhysical(info.rawValue);
                    info.unit=signal->getUnit().data();
                    std::string valueString,valueDescription;
                    signal->getTextValues(tmpData.data(),valueString,valueDescription);
                    info.valueString=valueString.data();
                    info.valueDescription=valueDescription.data();
                    info.valueDescription=valueDescription.data();
                    sigMap.insert(signal->name.data(),info);
                }
            }
        }
    }
    else
    {
        auto ldfFrame = AppSingleton<DataBaseManager>::instance().getLdfFrame(vChnName,rxMsg->m_Id.linId.linId);
        if(!ldfFrame) return;
        for(auto it = ldfFrame->mySignals().constBegin();it!=ldfFrame->mySignals().constEnd();++it)
        {
            auto sig = it->signal;
            SigValueInfo info;
            info.rawValue = ldfFrame->decode(rxMsg->data.normalLenData,it.value().signal->name());
            info.phyValue = sig->rawToPhysicalValue(info.rawValue);
            info.unit = sig->getUnit();
            sig->getValueDescription(info.rawValue,info.valueDescription);
            sigMap.insert(it.key(),info);
        }
    }
}

void BusDataFrame::fillFxrDbSigInfo()
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,vChnName));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(vChnName);
        if(!AutosarArxmlHandle)
            return;
        auto fbFrame=AutosarArxmlHandle->getFbFrame(rxMsg->m_Id.flexrayId.slotId,rxMsg->option.FrOption.cycleCount);
        if(!fbFrame)
            return;
        if(fbFrame->length<=rxMsg->dataLeng)
        {
            for(const auto &pdu:fbFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    SigValueInfo info;
                    auto pduPtr=signal->belongPdu.lock();
                    if(pduPtr)
                    {
                        auto tmpData=pduPtr->decodeDataFromFrameData(std::vector<uint8_t>(rxMsg->data.normalLenData,rxMsg->data.normalLenData+rxMsg->dataLeng));
                        info.rawValue=signal->decodeRawFromPduData(tmpData.data(),tmpData.size());
                        info.phyValue=signal->convertRawToPhysical(info.rawValue);
                        info.unit=signal->getUnit().data();
                        std::string valueString,valueDescription;
                        signal->getTextValues(tmpData.data(),valueString,valueDescription);
                        info.valueString=valueString.data();
                        info.valueDescription=valueDescription.data();
                        qDebug()<<QByteArray::fromRawData((char*)tmpData.data(),tmpData.size()).toHex();
                        qDebug()<<info.phyValue<<info.valueString;
                        sigMap.insert(signal->name.data(),info);
                    }
                }
            }
        }
    }
    else
    {
        auto fxrFrame = AppSingleton<DataBaseManager>::instance().getFbFrame(vChnName,rxMsg->m_Id.flexrayId.slotId,rxMsg->option.FrOption.cycleCount);
        if(!fxrFrame) return;
        if(fxrFrame->byteLength()<=rxMsg->dataLeng)
        {
            for(const auto &it : fxrFrame->m_signals)
            {
                SigValueInfo info;
                info.rawValue = it->decode(rxMsg->data.normalLenData);
                info.phyValue = it->rawToPhysicalValue(info.rawValue);
                info.unit = it->m_unit;
                info.description = it->description();
                it->getTextValues(rxMsg->data.normalLenData,info.valueString,info.valueDescription);
                sigMap.insert(it->name(),info);
            }
        }
    }
}

void BusDataFrame::sendCanMessage()
{
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    if(realChannel.isEmpty()) return;
    TxDataMessage message;
    message.m_Id.canId = rxMsg->m_Id.canId;
    message.dataLen = rxMsg->dataLeng;
    message.data = rxMsg->data.normalLenData;
    memcpy(&message.option,&rxMsg->option,sizeof(message.option));

    //回放的时候解析出来的数据已经包含e2e数据，不需要再进行计算
//    auto rawData = QByteArray(reinterpret_cast<const char*>(rxMsg->data), rxMsg->dataLeng);
//    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(vChnName);
//    if(network)
//    {

//        network->e2eVerification(rxMsg->m_Id.canId,rawData,AppSingleton<ProjectObject>::instance().e2ePram.poly,
//                                 AppSingleton<ProjectObject>::instance().e2ePram.init,
//                                 AppSingleton<ProjectObject>::instance().e2ePram.xorout);

//        message.dataLen = rawData.length();
//        message.data = new c_uint8_t[rawData.size()];
//        memcpy(message.data, rawData.constData(), rawData.size());
//    }

    SendMsg(realChannel.toLatin1().data(),&message);

//    if (network)
//    {
//        delete[] message.data;
//    }
}

void BusDataFrame::sendLinMessage()
{
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    if(realChannel.isEmpty()) return;
    LinMasterSendHeadWithData(realChannel.toLatin1().data(),
                                rxMsg->m_Id.linId.linId,
                                rxMsg->data.normalLenData,
                                rxMsg->dataLeng,
                                1);
}

void BusDataFrame::sendFxrMessage()
{
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(vChnName);
    if(realChannel.isEmpty()) return;

    quint8 option = 0x04;
    quint8 offset = 0;
    quint8 repetition = 1;
    auto fxrFrame = AppSingleton<DataBaseManager>::instance().getFbFrame(vChnName,rxMsg->m_Id.flexrayId.slotId,rxMsg->option.FrOption.cycleCount);
    /// @date: 2024.08.28 change by mahg
    /// @brief:数据库中找不到的帧不发送
//    if(fxrFrame)
//    {
//        offset = fxrFrame->m_baseCycle;
//        repetition = fxrFrame->m_cycleRepetition;
//    }
    //改为
    if(!fxrFrame)
        return;
    offset = fxrFrame->m_baseCycle;
    repetition = fxrFrame->m_cycleRepetition;

    int ret = 0;
    ret = SendFrMsg(realChannel.toLatin1().data(),
                      option,
                      rxMsg->m_Id.flexrayId.slotId,
                      offset,
                      repetition,
                      rxMsg->data.normalLenData,
                      rxMsg->dataLeng);
    if(ret != SUCCESS) qDebug() << ret;
}
