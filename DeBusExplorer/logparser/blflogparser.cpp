#include "blflogparser.h"
#include "busdataframe.h"
#include "conversion.h"


BlfLogParser::BlfLogParser(qint64 recordTime)
    : m_recordTime(recordTime)
{
}

std::shared_ptr<BusDataFrame> BlfLogParser::parseObjectToCanFrame(const VBLCANMessage1 &canMsg)
{
    if(canMsg.mDLC>8) return nullptr;

    auto frame = std::make_shared<BusDataFrame>();
    frame->vChnName = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
    frame->rxMsg->m_Id.canId = canMsg.mID&0x1fffffff;
    frame->rxMsg->protocol = BusCAN;
    frame->rxMsg->isTx = CAN_MSG_DIR(canMsg.mFlags);
    frame->rxMsg->m_errCode.errCode.codeNumber = EXEC_SUCCESS;
    frame->rxMsg->dataLeng = dlc2DataSize(canMsg.mDLC);
    memcpy(frame->rxMsg->data.normalLenData,canMsg.mData,frame->rxMsg->dataLeng);
    frame->absolutTime = canMsg.mHeader.mObjectTimeStamp / 1000;
    frame->relativeTime = calRelativeTime(frame->getFrameKey(),frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime);
    return frame;
}

std::shared_ptr<BusDataFrame> BlfLogParser::parseObject2ToCanFrame(const VBLCANMessage2_t &canMsg)
{
    if(canMsg.mDLC>8) return nullptr;

    auto frame = std::make_shared<BusDataFrame>();
    frame->vChnName = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
    frame->rxMsg->m_Id.canId = canMsg.mID&0x1fffffff;
    frame->rxMsg->protocol = BusCAN;
    frame->rxMsg->isTx = CAN_MSG_DIR(canMsg.mFlags);
    frame->rxMsg->m_errCode.errCode.codeNumber = EXEC_SUCCESS;
    frame->rxMsg->dataLeng = dlc2DataSize(canMsg.mDLC);
    memcpy(frame->rxMsg->data.normalLenData,canMsg.mData,frame->rxMsg->dataLeng);
    frame->absolutTime = canMsg.mHeader.mObjectTimeStamp / 1000;
    frame->relativeTime = calRelativeTime(frame->getFrameKey(),frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime);
    return frame;
}

std::shared_ptr<BusDataFrame> BlfLogParser::parseErrObjectToCanFrame(const VBLCANErrorFrameExt &canMsg)
{
    if(canMsg.mDLC>15) return nullptr; //错误帧有可能长度>8

    auto frame = std::make_shared<BusDataFrame>();
    frame->vChnName = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
    frame->rxMsg->m_Id.canId = canMsg.mID&0x1fffffff;
    frame->rxMsg->protocol = BusCAN;
    frame->rxMsg->isTx = CAN_MSG_DIR(canMsg.mFlags);
    frame->rxMsg->m_errCode.errCode.codeNumber = ErrorCode(canMsg.mFlagsExt);
    frame->rxMsg->dataLeng = dlc2DataSize(canMsg.mDLC);
    memcpy(frame->rxMsg->data.normalLenData,canMsg.mData,frame->rxMsg->dataLeng);
    frame->absolutTime = canMsg.mHeader.mObjectTimeStamp / 1000;
    frame->relativeTime = calRelativeTime(frame->getFrameKey(),frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime);

    return frame;
}

std::shared_ptr<BusDataFrame> BlfLogParser::parseObjectToCanFdFrame(const VBLCANFDMessage64_1 &canFdMsg)
{
    if(canFdMsg.mDLC>15) return nullptr;

    auto frame = std::make_shared<BusDataFrame>();
    frame->vChnName = QString("CAN-%1").arg(static_cast<int>(canFdMsg.mChannel));
    frame->rxMsg->m_Id.canId = canFdMsg.mID&0x1fffffff;
    frame->rxMsg->protocol = BusCAN;
    frame->rxMsg->option.CanOption.option |= 0x80;
    if(canFdMsg.mBtrCfgArb != canFdMsg.mBtrCfgData) frame->rxMsg->option.CanOption.option |= 0x40;
    frame->rxMsg->isTx = canFdMsg.mDir;
    frame->rxMsg->m_errCode.errCode.codeNumber = EXEC_SUCCESS;
    frame->rxMsg->dataLeng = dlc2DataSize(canFdMsg.mDLC);
    memcpy(frame->rxMsg->data.normalLenData,canFdMsg.mData,frame->rxMsg->dataLeng);
    frame->absolutTime = canFdMsg.mHeader.mObjectTimeStamp / 1000;
    frame->relativeTime = calRelativeTime(frame->getFrameKey(),frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime);
    return frame;
}

std::shared_ptr<BusDataFrame> BlfLogParser::parseObjectToCanFdFrame(const VBLCANFDMessage64_2 &canFdMsg)
{
    if(canFdMsg.mDLC>15) return nullptr;

    auto frame = std::make_shared<BusDataFrame>();
    frame->vChnName = QString("CAN-%1").arg(static_cast<int>(canFdMsg.mChannel));
    frame->rxMsg->m_Id.canId = canFdMsg.mID&0x1fffffff;
    frame->rxMsg->protocol = BusCAN;
    frame->rxMsg->option.CanOption.option |= 0x80;
    if(canFdMsg.mBtrCfgArb != canFdMsg.mBtrCfgData) frame->rxMsg->option.CanOption.option |= 0x40;
    frame->rxMsg->isTx = canFdMsg.mDir;
    frame->rxMsg->m_errCode.errCode.codeNumber = EXEC_SUCCESS;
    frame->rxMsg->dataLeng = dlc2DataSize(canFdMsg.mDLC);
    memcpy(frame->rxMsg->data.normalLenData,canFdMsg.mData,frame->rxMsg->dataLeng);
    frame->absolutTime = canFdMsg.mHeader.mObjectTimeStamp / 1000;
    frame->relativeTime = calRelativeTime(frame->getFrameKey(),frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime);
    return frame;
}

std::shared_ptr<BusDataFrame> BlfLogParser::parseObjectToCanFdFrame(const VBLCANFDMessage &canFdMsg)
{
    if(canFdMsg.mDLC>15) return nullptr;

    auto frame = std::make_shared<BusDataFrame>();
    frame->vChnName = QString("CAN-%1").arg(static_cast<int>(canFdMsg.mChannel));
    frame->rxMsg->m_Id.canId = canFdMsg.mID&0x1fffffff;
    frame->rxMsg->protocol = BusCAN;
    frame->rxMsg->option.CanOption.option |= 0x80;
    if(canFdMsg.mCANFDFlags) frame->rxMsg->option.CanOption.option |= 0x40;
    frame->rxMsg->isTx = bool(canFdMsg.mFlags);
    frame->rxMsg->m_errCode.errCode.codeNumber = EXEC_SUCCESS;
    frame->rxMsg->dataLeng = dlc2DataSize(canFdMsg.mDLC);
    memcpy(frame->rxMsg->data.normalLenData,canFdMsg.mData,frame->rxMsg->dataLeng);
    frame->absolutTime = canFdMsg.mHeader.mObjectTimeStamp / 1000;
    frame->relativeTime = calRelativeTime(frame->getFrameKey(),frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime);
    return frame;
}

std::shared_ptr<BusDataFrame> BlfLogParser::parseErrObjectToCanFdFrame(const VBLCANFDErrorFrame64 &canFdMsg)
{
    if(canFdMsg.mDLC>15) return nullptr;

    auto frame = std::make_shared<BusDataFrame>();
    frame->vChnName = QString("CAN-%1").arg(static_cast<int>(canFdMsg.mChannel));
    frame->rxMsg->m_Id.canId = canFdMsg.mID&0x1fffffff;
    frame->rxMsg->protocol = BusCAN;
    frame->rxMsg->option.CanOption.option =canFdMsg.mExtFlags;
    if(canFdMsg.mBtrCfgArb != canFdMsg.mBtrCfgData) frame->rxMsg->option.CanOption.option |= 0x40;
    frame->rxMsg->isTx = canFdMsg.mFlags;
    frame->rxMsg->m_errCode.errCode.codeNumber = ErrorCode(canFdMsg.mErrorCodeExt);
    frame->rxMsg->dataLeng = dlc2DataSize(canFdMsg.mDLC);
    memcpy(frame->rxMsg->data.normalLenData,canFdMsg.mData,frame->rxMsg->dataLeng);
    frame->absolutTime = canFdMsg.mHeader.mObjectTimeStamp / 1000;
    frame->relativeTime = calRelativeTime(frame->getFrameKey(),frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime);
    return frame;
}

std::shared_ptr<BusDataFrame> BlfLogParser::parseObjectToLinFrame(const VBLLINMessage &linMsg)
{
    auto frame = std::make_shared<BusDataFrame>();
    frame->vChnName = QString("LIN-%1").arg(static_cast<int>(linMsg.mChannel));
    frame->rxMsg->m_Id.linId.linId = linMsg.mID;
    frame->rxMsg->protocol = BusLIN;
    frame->rxMsg->option.CanOption.option |= 0x80;
    frame->rxMsg->isTx = linMsg.mDir;
    frame->rxMsg->m_errCode.errCode.codeNumber = EXEC_SUCCESS;
    frame->rxMsg->dataLeng = linMsg.mDLC;
    memcpy(frame->rxMsg->data.normalLenData,linMsg.mData,frame->rxMsg->dataLeng);
    frame->absolutTime = linMsg.mHeader.mObjectTimeStamp / 1000;
    frame->relativeTime = calRelativeTime(frame->getFrameKey(),frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime);
    return frame;
}

std::shared_ptr<BusDataFrame> BlfLogParser::parseObject2ToLinFrame(const VBLLINMessage2 &linMsg)
{
    auto frame = std::make_shared<BusDataFrame>();
    frame->vChnName = QString("LIN-%1").arg(static_cast<int>(linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mLinSynchFieldEvent.mLinBusEvent.mChannel));
    frame->rxMsg->m_Id.linId.linId = linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mID;
    frame->rxMsg->protocol = BusLIN;
    frame->rxMsg->option.CanOption.option |= 0x80;
    frame->rxMsg->isTx = linMsg.mDir;
    frame->rxMsg->m_errCode.errCode.codeNumber = EXEC_SUCCESS;
    frame->rxMsg->dataLeng = linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mDLC;
    memcpy(frame->rxMsg->data.normalLenData,linMsg.mData,frame->rxMsg->dataLeng);
    frame->absolutTime = linMsg.mHeader.mObjectTimeStamp / 1000;
    frame->relativeTime = calRelativeTime(frame->getFrameKey(),frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime);
    return frame;
}

std::shared_ptr<BusDataFrame> BlfLogParser::parseObjectToFxrFrame(const VBLFLEXRAYVFrReceiveMsg &fxrMsg)
{
    auto frame = std::make_shared<BusDataFrame>();
    frame->vChnName = QString("FlexRay-%1").arg(static_cast<int>(fxrMsg.mChannel));
    frame->rxMsg->m_Id.flexrayId.slotId = fxrMsg.mFrameId;
    frame->rxMsg->option.FrOption.cycleCount = fxrMsg.mCycle;
    frame->rxMsg->protocol = BusFLEXRAY;
    frame->rxMsg->isTx = (fxrMsg.mDir != 0);
    frame->rxMsg->m_errCode.errCode.codeNumber = EXEC_SUCCESS;
    frame->rxMsg->dataLeng = fxrMsg.mDataCount;
    memcpy(frame->rxMsg->data.normalLenData,fxrMsg.mDataBytes,frame->rxMsg->dataLeng);
    frame->absolutTime = fxrMsg.mHeader.mObjectTimeStamp / 1000;
    frame->relativeTime = calRelativeTime(frame->getFrameKey(),frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime);
    return frame;
}

std::shared_ptr<BusDataFrame> BlfLogParser::parseObjectExToFxrFrame(const VBLFLEXRAYVFrReceiveMsgEx &fxrMsg)
{
    auto frame = std::make_shared<BusDataFrame>();
    frame->vChnName = QString("FlexRay-%1").arg(static_cast<int>(fxrMsg.mChannel));
    frame->rxMsg->m_Id.flexrayId.slotId = fxrMsg.mFrameId;
    frame->rxMsg->option.FrOption.cycleCount = fxrMsg.mCycle;
    frame->rxMsg->protocol = BusFLEXRAY;
    frame->rxMsg->isTx = (fxrMsg.mDir != 0);
    frame->rxMsg->m_errCode.errCode.codeNumber = EXEC_SUCCESS;
    frame->rxMsg->dataLeng = fxrMsg.mDataCount;
    memcpy(frame->rxMsg->data.normalLenData,fxrMsg.mDataBytes,frame->rxMsg->dataLeng);
    frame->absolutTime = fxrMsg.mHeader.mObjectTimeStamp / 1000;
    frame->relativeTime = calRelativeTime(frame->getFrameKey(),frame->absolutTime);
    frame->currentTime = calCurrentTime(frame->absolutTime);
    return frame;
}

qint64 BlfLogParser::calRelativeTime(const QString &key, qint64 absolutTime)
{
    int lastTime = m_lastTimeMap.contains(key) ? m_lastTimeMap[key] : 0;
    int ret = absolutTime - lastTime;
    m_lastTimeMap[key] = absolutTime;
    return ret;
}

qint64 BlfLogParser::calCurrentTime(qint64 absolutTime)
{
    return m_recordTime + absolutTime;
}

AscLogParser::AscLogParser()
{
    monthMap.insert("Jan", 1);
    monthMap.insert("Feb", 2);
    monthMap.insert("Mar", 3);
    monthMap.insert("Apr", 4);
    monthMap.insert("May", 5);
    monthMap.insert("Jun", 6);
    monthMap.insert("Jul", 7);
    monthMap.insert("Aug", 8);
    monthMap.insert("Sep", 9);
    monthMap.insert("Oct", 10);
    monthMap.insert("Nov", 11);
    monthMap.insert("Dec", 12);
}

std::shared_ptr<BusDataFrame> AscLogParser::parseObjectToFrame(QString &line)
{
    auto frame = std::make_shared<BusDataFrame>();
    int data_offset = 6;
    quint32 msgId = 0;
    int dlcDeltOffset = 0;
    bool isCanFdFrame = false;

    int commentIndex = -1;
    if ((commentIndex = line.indexOf("//")) != -1) {
        line = line.mid(0, commentIndex);
    }

    QStringList fields = line.split(QRegExp("\\s+"));
    if (fields.size() < 2) {
        return nullptr;
    }

    if (fields.size() == 8  || fields.size() == 7) {
        int month = monthMap.value(fields.at(2));
        if(month == 0) return nullptr;

        QRegExp rx("\\.\\d+"); // 正则表达式匹配毫秒部分
        QString formatString = "hh:mm:ss"; // 默认格式字符串，不包含毫秒部分

        if(rx.indexIn(fields[4]) != -1) { // 如果时间字符串包含毫秒部分
            formatString += ".zzz"; // 添加毫秒部分到格式字符串
        }

        if(fields[5] == "pm"){
            QTime time = QTime::fromString(fields[4], formatString);
            QTime newTime = time.addSecs(12 * 60 * 60);
            fields[4] = newTime.toString("hh:mm:ss.zzz");
        }

        QString dateString = fields[6] + "-" + QString::number(month) + "-" + fields[3] + " " + fields[4];
        qInfo() << "datastring : " << dateString;
        QDateTime dateTime = QDateTime::fromString(dateString, "yyyy-M-d hh:mm:ss.zzz");
        qint64 timestamp = dateTime.toMSecsSinceEpoch();
        qInfo() << "time : "<< timestamp;
        m_originalTimeStamp = timestamp * 1000;
        if (dateTime.isValid()) {
            qInfo() << "Formatted Time: " << dateTime.toString("yyyy-MM-dd hh:mm:ss.zzz");
        } else {
           qInfo() << "Invalid date string";
        }
    }

    //abandon the extra "" element
    if (fields.first().isEmpty()) {
        fields.takeFirst();
    }

    if (fields.last().isEmpty()) {
        fields.takeLast();
    }

    if (fields.size() < 7) {
        return nullptr;
    }

    //now the info is below
    // CAN message format
    // <Time> <Channel> <ID> <Dir> d <DLC> <D0> <D1>...<D8> <MessageFlags>


    /* CAN FD log format
     * 1. SymbolicName can be omitted!
     * 2. data after <D1> ... <D64> can be omitted!
     * <Time> CANFD <Channel> <Dir> <ID> <SymbolicName> <BRS> <ESI> <DLC>
        <DataLength> <D1> … <D64> <MessageDuration> <MessageLength> <Flags>
        <CRC> <BitTimingConfArb> <BitTimingConfData> <BitTimingConfExtArb>
        <BitTimingConfExtData>
    */
    //shave
    QString tsStr = fields.at(0);

    //（FlexRay客户特殊情况）
    if(tsStr == "TESTER:" || tsStr == "VCU1:"){
        fields.takeFirst();
        tsStr = fields.at(0);
    }
    bool isOk = false;
    tsStr.toDouble(&isOk);
    if (!isOk) {
        qInfo()<<"toDouble error return false";
       return nullptr;
    }


    if (fields.at(1) != "Fr") {

        if(fields.at(1) == "CANFD")
        {
            isCanFdFrame = true;
        }

        int channel;
        QString idStr;
        QString dirStr;
        QString SymbolicName;
        QString strDataLen;

        if (isCanFdFrame) {
            if (fields.size() < 10) {
                return nullptr;
            }
            bool ischannel = false;
            channel = fields.at(2).toInt(&ischannel);
            if(!ischannel)
            {
                return nullptr;
            }

            dirStr = fields.at(3);
            idStr = fields.at(4);
            SymbolicName = fields.at(5);
            bool ok = false;
            int tmp = SymbolicName.toInt(&ok);
            if (!ok) {
                // this is a msg name
                // so offset is +1
                dlcDeltOffset = 1;
            }

            strDataLen = fields.at(9 + dlcDeltOffset);
            data_offset = 10 + dlcDeltOffset;
            dlcDeltOffset = 0;

            frame->rxMsg->option.CanOption.option |= 0x80;
            if(tmp == 1) frame->rxMsg->option.CanOption.option |= 0x40;

            msgId = idStr.toUInt(&isOk,16);
            if (!isOk || msgId == 0) {
                return nullptr;
            }
        } else {
            if (fields.size() < 6) {
                return nullptr;
            }

            bool ischannel = false;
            channel = fields.at(1).toInt(&ischannel);

            idStr = fields.at(2);

            // skip if the data is not regular format
            dirStr = fields.at(3);
            strDataLen = fields.at(5);
            data_offset = 6;

            msgId = idStr.toUInt(&isOk);
            if (!isOk || msgId == 0) {
                return nullptr;
            }
        }

        bool isOk = false;
        strDataLen.toInt(&isOk, 10);
        if( !isOk ) {
            return nullptr;
        }

        isOk = false;
        if (idStr.endsWith("x", Qt::CaseInsensitive)) {
            idStr = idStr.mid(0, idStr.size() - 1);
        }

//        msgId = idStr.toUInt(&isOk, 16);
//        if (!isOk || msgId == 0) {
//            return nullptr;
//        }

        int dataLen = strDataLen.toInt();
        QString dataHex;

        if((dataLen+data_offset)>fields.size())
            return nullptr;

        QByteArray data;
        if(isCanFdFrame){
            for(int i = 0; i < dataLen; i ++) {
                dataHex.append(fields.at(data_offset + i));
            }
            data = QByteArray::fromHex(dataHex.toLatin1());
        }else{
            for(int i = 0; i < dataLen; i ++) {
                bool ok;
                int value = fields.at(data_offset + i).toInt(&ok); // 将字符串转换为十进制数值
                if(ok) {
                    QString hexString = QString::number(value, 16); // 将十进制数值转换为十六进制字符串
                    data.append(QByteArray::fromHex(hexString.toLatin1())); // 将十六进制字符串转换为字节数组并添加到data中
                }
            }
        }

        frame->vChnName = QString("CAN-%1").arg(static_cast<int>(channel));
        frame->rxMsg->m_Id.canId = msgId;
        frame->rxMsg->protocol = BusCAN;
        frame->rxMsg->isTx = dirStr == "Tx" ? 1:0;
        frame->rxMsg->m_errCode.errCode.codeNumber = EXEC_SUCCESS;
        frame->rxMsg->dataLeng = data.size();
        memcpy(frame->rxMsg->data.normalLenData,data,frame->rxMsg->dataLeng);
        frame->absolutTime =  tsStr.toDouble() * 1000000;
        frame->relativeTime = calRelativeTime(frame->getFrameKey(),frame->absolutTime);
        frame->currentTime = calCurrentTime(tsStr.toDouble() * 1000000);

        return frame;
    }else {
        QString busStr = fields.at(1);
        QString eventStr = fields.at(2);
        if (eventStr != "RMSG") {
            return nullptr;
        }
        QString channelMaskStr = fields.at(6);

        if ( fields.size() <= 17 ) {
            qInfo()<<"filed size:"<<fields.size();
            return nullptr;
        }

        QString slotIDStr = fields.at(7);
        QString cycleNoStr = fields.at(8);
        QString dirStr = fields.at(9);
        QString flagsStr = fields.at(11);
        QString bufLengthStr = fields.at(17);

        int dlc = bufLengthStr.toInt(&isOk, 16);
        if( !isOk ) {
            return nullptr;
        }

        if (fields.size() != 17 + dlc + 4 && fields.size() != 17 + dlc + 5) {
            return nullptr;
        }

        msgId = slotIDStr.toUInt(&isOk, 16);
        if (!isOk || msgId == 0) {
            return nullptr;
        }

        QString dataHex;
        for(int i = 0; i < dlc; i ++) {
            dataHex.append(fields.at(17 + i + 1));
        }

        QByteArray data;
        data = QByteArray::fromHex(dataHex.toLatin1());
        int channel = channelMaskStr.toInt(&isOk,10);

        frame->vChnName = QString("FlexRay-%1").arg(static_cast<int>(channel));
        frame->rxMsg->m_Id.flexrayId.slotId = msgId;
        frame->rxMsg->option.FrOption.cycleCount = cycleNoStr.toUInt();
        frame->rxMsg->protocol = BusFLEXRAY;
        frame->rxMsg->isTx = dirStr == "Tx" ? 1:0;
        frame->rxMsg->m_errCode.errCode.codeNumber= EXEC_SUCCESS;
        frame->rxMsg->dataLeng = data.size();
        memcpy(frame->rxMsg->data.normalLenData,data,frame->rxMsg->dataLeng);
        frame->absolutTime =  tsStr.toDouble() * 1000000;
        frame->relativeTime = calRelativeTime(frame->getFrameKey(),frame->absolutTime);
        frame->currentTime = calCurrentTime(tsStr.toDouble() * 1000000);

        return frame;
    }
}

quint64 AscLogParser::getTimeStamp()
{
    return m_originalTimeStamp;
}

void AscLogParser::setTimeStamp(quint64 &time)
{
    m_originalTimeStamp = time;
}

qint64 AscLogParser::calRelativeTime(const QString &key, qint64 absolutTime)
{
    int lastTime = m_lastTimeMap.contains(key) ? m_lastTimeMap[key] : 0;
    int ret = absolutTime - lastTime;
    m_lastTimeMap[key] = absolutTime;
    return ret;
}

qint64 AscLogParser::calCurrentTime(qint64 absolutTime)
{
    return m_originalTimeStamp + absolutTime;
}


