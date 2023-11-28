#include "logparser.h"
#include <QMessageBox>
#include "iproject.h"
#include "utils.h"
#include "logformat.h"
#include "databasemanager.h"
#include "xbusframe.h"
#include <QTextCodec>
#include <QApplication>


LogParser::LogParser(IProject *pro, const QString &fileName, QObject *parent)
    :m_pro(pro),
     m_fileName(fileName)
{

}

size_t LogParser::getDataReadSize()
{
    QMutexLocker lock(&mutex);
    return allLogData.size();
}

void LogParser::pushBack(const XFrameData &newdata)
{
  QMutexLocker lock(&mutex);
    allLogData.enqueue(newdata);
}

XFrameData LogParser::getFirst()
{
  QMutexLocker lock(&mutex);
    return  allLogData.dequeue();
}

XFrameData LogParser::refFirst()
{
   QMutexLocker lock(&mutex);
    return allLogData.first();
}

bool LogParser::dataEmpty()
{
   QMutexLocker lock(&mutex);
    return allLogData.isEmpty();

}

QQueue<XFrameData> LogParser::getQueue()
{
    QMutexLocker lock(&mutex);
    return allLogData;
}

void LogParser::cancelParse()
{
    m_parseState = ParseStopped;
}


ASCLogParser::ASCLogParser(IProject *pro, const QString &fileName, QObject *parent)
    :LogParser(pro, fileName, parent)
{
    ascFile = new QFile(m_fileName);
    if (!ascFile->open(QIODevice::ReadOnly)) {
        return;
    }
    stream = new QTextStream(ascFile) ;
    //qInfo()<<"stream line"<<stream->readAll();
    qInfo()<<"stream file load";
    qInfo()<<"stream :"<<stream->readAll();
}

ASCLogParser::~ASCLogParser()
{
    if (stream != nullptr) {
        delete stream;
    }
    if (ascFile != nullptr && ascFile->isOpen()) {
        ascFile->close();
        delete ascFile;
        ascFile = nullptr;
    }
}
quint8 ASCLogParser::getHeadLines() {
    quint64 pos = ascFile->pos();
    QTextStream stream(ascFile);
    quint8 lines = 0;
    ascFile->seek(0);
    QString lineRead = stream.readLine().simplified();
    QStringList frameInfo = lineRead.split(' ');
    bool ok = false;
    frameInfo.at(0).toDouble(&ok);
    while(!ok) {
        lines++;
        QString lineRead = stream.readLine().simplified();
        QStringList frameInfo = lineRead.split(' ');
        frameInfo.at(0).toDouble(&ok);
    }
    ascFile->seek(pos);
    return lines;
}

quint64 ASCLogParser::skipToFrameAndGetPos(quint64 n) {  //跳转到第n个帧的上一行结尾pos
    stream->seek(0);
    quint8 headLines = getHeadLines();
    for(quint64 i = 1; i < n + headLines; i++) {
        stream->readLine();
        if(ascFile->atEnd()) {
            return ULONG_LONG_MAX;
        }
    }
    return stream->pos();
}

bool ASCLogParser::isCan(QString line)
{
    QStringList fields = line.split(QRegExp("\\s+"));

    //qInfo()<<"fields size"<<fields.size();
    if(fields.size() == 1 || fields.size() == 2){
        return false;
    }

    //abandon the extra "" element
    if (fields.first().isEmpty()) {
        fields.takeFirst();
    }

    if (fields.last().isEmpty()) {
        fields.takeLast();
    }

    QString first = fields.at(0);
    if(first == "TESTER:" || first == "VCU1:"){
        fields.takeFirst();
    }

    QString busStr = fields.at(FR_ASC_LOG_BUS_TYPE);
    if(busStr == "Fr"){
        return false;
    }

    return true;
}

static quint64 convertTimeStoMs(float ts)
{
    // s to ms
    return (ts * 10000 + 2) /10;
}

bool ASCLogParser::parseLineToFrame(QString &line, XFrameData *frame)
{
    int data_offset = 6;
    quint32 msgId = 0;
    BUS_TYPE bus = BUS_INVALID;
    ReplayMode dir;
    int dlcDeltOffset = 0;
    bool isCanFdFrame = false;
    int protocolId;

    int commentIndex = -1;
    if ((commentIndex = line.indexOf("//")) != -1) {
        line = line.mid(0, commentIndex);
    }

    QStringList fields = line.split(QRegExp("\\s+"));
    if (fields.size() < 2) {
        return false;
    }

    //abandon the extra "" element
    if (fields.first().isEmpty()) {
        fields.takeFirst();
    }

    if (fields.last().isEmpty()) {
        fields.takeLast();
    }

    if (fields.size() < 2) {
        return false;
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
    if (fields.at(1) == "CANFD") {
        isCanFdFrame = true;
    }
    QString channel;
    QString idStr;
    QString dirStr;
    QString SymbolicName;
    QString strDataLen;

    if (isCanFdFrame) {
        if (fields.size() < 10) {
            return false;
        }
        channel = fields.at(2);
        if (channel == "1") {
            protocolId = PROTOCOL_ID_CAN1_FD;
        } else if (channel == "2") {
            protocolId = PROTOCOL_ID_CAN2_FD;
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

        strDataLen = fields.at(8 + dlcDeltOffset);
        data_offset = 9 + dlcDeltOffset;
        dlcDeltOffset = 0;
    } else {
        if (fields.size() < 6) {
            return false;
        }
        channel = fields.at(1);
        if (channel == "1") {
            protocolId = PROTOCOL_ID_CAN1;
        } else if (channel == "2") {
            protocolId = PROTOCOL_ID_CAN2;
        }

        idStr = fields.at(2);

        // skip if the data is not regular format
        dirStr = fields.at(3);
        strDataLen = fields.at(5);
        data_offset = 6;
    }

    // when size is not satified skip the loop suggest the logic of judging
    // size place here if fd.dlc convert failed skip the loop when fd.dlc
    // is converted successfully, judge the situation of size of including
    // bitCount and excluding bitCount, if the data does not match, skip
    // the loop

    bool isOk = false;
    int dlc = strDataLen.toInt(&isOk, 10);
    if( !isOk ) {
        return false;
    }

    // according the log, 6 is the part of bits from 0 ~ 5, dlc is the data
    // length, +9 is the log including the bitCount

    if (isCanFdFrame) {
        if((fields.size() !=  (10 + dlc) // include SymbolicName len without tail params
            && (fields.size() !=  (9 + dlc)) // exclude SymbolicName len  without tail params
            && (fields.size() !=  (18 + dlc)) // include SymbolicName len with tail params
            && (fields.size() !=  (17 + dlc)))) { // exclude SymbolicName len with tail params
            return false;
        }
    } else {
        if((fields.size() != (6 + dlc)) && (fields.size() != (6 + dlc + 9))) {
            return false;
        }
    }

    // msgId
    isOk = false;
    if (idStr.endsWith("x", Qt::CaseInsensitive)) {
        idStr = idStr.mid(0, idStr.size() - 1);
    }
    msgId = idStr.toUInt(&isOk, 16);
    if (!isOk || msgId == 0) {
        return false;
    }
    int idx = channel.toInt() - 1;
    bus = static_cast<BUS_TYPE>(idx);
    if (bus <= BUS_INVALID || bus > BUS_NUMBER) {
        return false;

    }
    if (channel == "1") {
        channel = "CAN 1";
    } else if (channel == "2") {
        channel = "CAN 2";
    } else {
        return false;
    }
    dir = (dirStr == "Tx") ? ReplayTx : ReplayRx;

    int dataLen = strDataLen.toInt();
    // add comment why comment
//    if (fields.size() != (data_offset + dataLen)) {
//        return false;
//    }
    QString dataHex;
    for(int i = 0; i < dataLen; i ++) {
        dataHex.append(fields.at(data_offset + i));
    }

    if (bus == BUS_CANFD1) {
        bus = BUS_CAN1;
    } else if (bus == BUS_CANFD2) {
        bus = BUS_CAN2;
    }

//    XFrameData fd(msgId, m_pro->getDbcNetwork(bus), bus);
    frame->setId(msgId);
    frame->setEnable(true);
    frame->setData(Utils::Base::hexString2ByteArray(dataHex));
    frame->setChannel(channel);
    frame->setFlexibleDataRateFormat(isCanFdFrame);
    frame->setProtocol(protocolId);
    //fd.setCompleteCode(completeCode);
    frame->setIsTxFrame(dir == ReplayTx);
    frame->setTimestamp(convertTimeStoMs(tsStr.toFloat()));
//    isCanFdFrame = false;
    return true;
}

bool ASCLogParser::parseLineToFrFrame(QString &line, XFrameData *frame)
{
    quint32 msgId = 0;
    QString bus = "FlexRay 1";

    QStringList fields = line.split(QRegExp("\\s+"));

    qInfo()<<"fields size"<<fields.size();
    if(fields.size() == 1 || fields.size() == 2){
        return false;
    }

    //abandon the extra "" element
    if (fields.first().isEmpty()) {
        fields.takeFirst();
    }

    if (fields.last().isEmpty()) {
        fields.takeLast();
    }

    if (fields.size() < 7) {
        qInfo()<<"size < 7 return false";
        return false;
    }

    QString first = fields.at(0);
    if(first == "TESTER:" || first == "VCU1:"){
        fields.takeFirst();
    }

    QString tsStr = fields.at(FR_ASC_LOG_TIMESTAMP);
    bool isOk = false;
    tsStr.toDouble(&isOk);
    if (!isOk) {
        qInfo()<<"toDouble error return false";
       return false;
    }
    QString busStr = fields.at(FR_ASC_LOG_BUS_TYPE);
    QString eventStr = fields.at(FR_ASC_LOG_EVENT_TYPE);
    if (eventStr != "RMSG") {
        return false;
    }
    QString channelMaskStr = fields.at(FR_ASC_LOG_CHANNEL_MASK);

    if ( fields.size() <= FR_ASC_LOG_BUFFER_LENGTH ) {
        qInfo()<<"filed size:"<<fields.size();
        return false;
    }

    QString slotIDStr = fields.at(FR_ASC_LOG_SLOT_ID);
    QString cycleNoStr = fields.at(FR_ASC_LOG_CYCLE_NO);
    QString dirStr = fields.at(FR_ASC_LOG_DIRECTION);
    QString flagsStr = fields.at(FR_ASC_LOG_FLAGS);
    QString bufLengthStr = fields.at(FR_ASC_LOG_BUFFER_LENGTH);

    int dlc = bufLengthStr.toInt(&isOk, 16);
    if( !isOk ) {
        return false;
    }

    if (fields.size() != FR_ASC_LOG_BUFFER_LENGTH + dlc + 4 && fields.size() != FR_ASC_LOG_BUFFER_LENGTH + dlc + 5) {
        return false;
    }

    msgId = slotIDStr.toUInt(&isOk, 16);
    if (!isOk || msgId == 0) {
        return false;
    }

    QString dataHex;
    for(int i = 0; i < dlc; i ++) {
        dataHex.append(fields.at(FR_ASC_LOG_BUFFER_LENGTH + i + 1));
    }

    frame->setProtocol(PROTOCOL_ID_FLEXRAY);
    frame->setChannel(bus);
    frame->setId(msgId);
    frame->setEnable(true);
    frame->setData(Utils::Base::hexString2ByteArray(dataHex));
    frame->setIsTxFrame(dirStr == "Tx");
    frame->setTimestamp(convertTimeStoMs(tsStr.toFloat()));
    frame->setFrCycleCount(cycleNoStr.toUInt(&isOk, 16));
    int channelMask = channelMaskStr.toInt(&isOk, 10);
    //in xbusframe 1 means channelB, 2 means channelA.....
    if (channelMask == 2) {
        channelMask = 1;
    } else if (channelMask == 1) {
        channelMask = 2;
    }
    frame->setFrChannel(channelMask);

    //temp solution
    frame->setFrFlags(0x0020);

    return true;
}

bool ASCLogParser::parseFileToList()
{
    qInfo()<<"into";
    if (m_fileName.isEmpty()) {
        return false;
    }
    static unsigned k = 0;
    quint64 totalFileSize = ascFile->size();
    quint64 preReadPos = 0;
    //static bool isFirst = true;
    bool isFirst = true;
    m_parseState = ParseRunning;
    if (isFirst) {
        skipToFrameAndGetPos(1);
        isFirst = false;
    }
    while (true) {
        if(!m_running)
        {
            break;
        }
        if (k++ % 500 == 0) {
            QCoreApplication::processEvents();
        }
        if(getDataReadSize()>=m_maxFramesNum-5000)
        {
            qInfo()<<"buffer is two large,read later!";
            QThread::msleep(10);
            continue;
        }

        if(stream->atEnd())
        {
            qInfo()<<"read to end";
            break;
        }

        QString line = stream->readLine();

        XFrameData fd;
        XFrameData xfd;
         if(isCan(line)){
            if (!parseLineToFrame(line, &fd)) {
                continue;
            }

            DataBaseManager &dbobj = AppSingleton<DataBaseManager>::instance();
            xfd = XFrameData(fd.id(), dbobj.getDbcNetwork(fd.chnName()), fd.bus());
            xfd.setEnable(true);
            xfd.setData(fd.data());
            xfd.setFlexibleDataRateFormat(fd.hasFlexibleDataRateFormat());
            //fd.setCompleteCode(completeCode);
            xfd.setIsTxFrame(!fd.isReceived());
            xfd.setTimestamp(fd.timestamp());
            pushBack(xfd);
        }
        else{
            if (!parseLineToFrFrame(line, &fd)) {
                qInfo()<<"continue";
                continue;
            }
            //根据数据库解析暂未实现
/*
//            ASAM::FIBEX::File *pFibexFile = nullptr;
//            DataBaseManager &dbobj = AppSingleton<DataBaseManager>::instance();
//            if ((pFibexFile = DataBaseManager::Instance()->getFibexHandler(BUS_FLEXRAY1)) != nullptr) {
//                ASAM::FIBEX::FBChannel *fbChannel = pFibexFile->fibex()->m_channels.values().at(0);
//                QList<ASAM::FIBEX::FBFrame*> matchedFrames = fbChannel->m_slotFrames.values(fd.id());
//                ASAM::FIBEX::FBFrame *fbFrame = nullptr;
//                for (auto f : matchedFrames) {
//                    if (!((fd.frCycleCount() - f->m_baseCycle) % (f->m_cycleRepetition))
//                        ) {
//                        fbFrame = f;
//                        break;
//                    }
//                }
//                if(fbFrame == nullptr) {
//                    FibexFrameKey msgkey = FibexFrameKey(fd.id(), 0, 0);
//                    xfd = XFrameData(msgkey);
//                    xfd.setEnable(true);
//                    xfd.setData(fd.data());
//                    xfd.setId(fd.id());
//                    qInfo()<<"id:"<<xfd.id();
//                    xfd.setFrCycleCount(fd.frCycleCount());
//                    xfd.setProtocol(PROTOCOL_ID_FLEXRAY);
//                    xfd.setFlexibleDataRateFormat(fd.hasFlexibleDataRateFormat());
//                    xfd.setIsTxFrame(!fd.isReceived());
//                    xfd.setTimestamp(fd.timestamp());
//                    pushBack(xfd);
//                    continue;
//                }
//                FibexFrameKey msgkey = FibexFrameKey(fbFrame->m_slotId, fbFrame->m_baseCycle, fbFrame->m_cycleRepetition);
//                xfd = XFrameData(msgkey, DataBaseManager::Instance()->getFibexNetwork(0), fd.bus());

//            }
*/
            xfd.setEnable(true);
            xfd.setData(fd.data());
            xfd.setId(fd.id());
            xfd.setFrCycleCount(fd.frCycleCount());
            xfd.setProtocol(PROTOCOL_ID_FLEXRAY);
            xfd.setFlexibleDataRateFormat(fd.hasFlexibleDataRateFormat());
            xfd.setIsTxFrame(!fd.isReceived());
            xfd.setTimestamp(fd.timestamp());
            pushBack(xfd);
        }
        quint64 curPos = ascFile->pos();
        if ((((curPos - preReadPos) * 1.0) / totalFileSize) >= 0.01) {
            preReadPos = curPos;
            emit sigCurrentParseProgress(QVariant(curPos / (totalFileSize * 1.0) * 100).toInt());
            QApplication::processEvents();
        }
    }
    m_running = false;

    emit sigCurrentParseProgress(100);

    m_parseState = ParseStopped;

    return true;
}

/**********************************************************************/
BLFLogParser::BLFLogParser(IProject *pro, const QString &fileName, QObject *parent)
    :LogParser(pro, fileName, parent)
{
    QByteArray arr=fileName.toLatin1();
    blfFile = BLCreateFile(arr.data(),GENERIC_READ);

//    blfFile = BLCreateFile(filePath, GENERIC_READ);
//    if (INVALID_HANDLE_VALUE == blfFile) {

//        return;
//    }

    //这位置写的什么意思？
    /*
    VBLFileStatisticsEx fileStatistics = { sizeof(fileStatistics) };
    totalObjectsNum = fileStatistics.mObjectCount;

    // 当totalObjectsNum == 0，表示blf log文件有可能异常关闭，所以通过顺序读取来获取帧总数
    if (totalObjectsNum == 0)
*/
//      parseBlfLogPosToFrameIndex(arr);
}

BLFLogParser::~BLFLogParser()
{
    if (INVALID_HANDLE_VALUE != blfFile) {
        if (BLCloseHandle(blfFile)) {
            qInfo()<<"file close successfully!";
        } else {
            qInfo()<<"file close failed!";
        }
    }
    qInfo()<<"handle has closed!";
}

//将 BLF 日志文件中的 CAN 或 CANFD 数据解析为 XFrameData 对象。
bool BLFLogParser::parseObjectToCanFrame(bool IsCAN, VBLCANMessage2 &canMsg, VBLCANFDMessage64 &canFdMsg, XFrameData *frame)
{
    BUS_TYPE bus;
    int protocol;
    quint32 msgId;
    QByteArray data;
    QString channel;
    double ts;
    if (IsCAN) {
        msgId = canMsg.mID;
        if(canMsg.mDLC > 8) {
            return false;
        }
        for (int i = 0; i < canMsg.mDLC; i++) {
            data += canMsg.mData[i];
        }
        if (canMsg.mChannel == 1) {
            channel = "CAN 1";
            bus = BUS_CAN1;
            protocol =  PROTOCOL_ID_CAN1 ;
        } else {
            channel = "CAN 2";
            bus = BUS_CAN2;
            protocol =  PROTOCOL_ID_CAN2 ;
        }
        ts = (double)canMsg.mHeader.mObjectTimeStamp / 1000000000;

        frame->setFlexibleDataRateFormat(false);
        frame->setIsTxFrame(CAN_MSG_DIR(canMsg.mFlags));
    } else {
        msgId = canFdMsg.mID;
        if (canFdMsg.mDLC > 15 ||canFdMsg.mDLC < 0) {
            return false;
        }
        for (int i = 0; i < frame->dataSizeList(XBusFrame::FormatCANFD).at(canFdMsg.mDLC).toInt() ; i++){
            data += canFdMsg.mData[i];
        }
//        qInfo()<<"DLC"<<canFdMsg.mDLC<<"data:"<<data.toHex(' ');
        if (canFdMsg.mChannel == 1) {
            channel = "CANFD 1";
            bus = BUS_CAN1;
            protocol = PROTOCOL_ID_CAN1_FD;
        } else {
            channel = "CANFD 2";
            bus = BUS_CAN2;
            protocol = PROTOCOL_ID_CAN2_FD;

        }
        ts = (double)canFdMsg.mHeader.mObjectTimeStamp / 1000000000;
        frame->setDataLen(frame->dataSizeList(XBusFrame::FormatCANFD).at(canFdMsg.mDLC).toUInt());
        frame->setFlexibleDataRateFormat(true);
        frame->setIsTxFrame(canFdMsg.mDir);
    }
    frame->setProtocol(protocol);
    frame->setId(msgId);
    frame->setEnable(true);
    frame->setData(data);
    frame->setChannel(channel);
    frame->setBus(bus);
    frame->setTimestamp(convertTimeStoMs(ts));
    frame->chnName() = channel;
    return true;
}

bool BLFLogParser::parseObjectToFlexRayFrame(VBLFLEXRAYVFrReceiveMsgEx &flexRayMsg, XFrameData *frame)
{
    quint32 msgId = flexRayMsg.mFrameId;
    QString bus;
    if (flexRayMsg.mChannel== 0)
        bus = "Reserved or Invalid";
    else if (flexRayMsg.mChannel == 1)
        bus = "FlexRay 1";
    else if (flexRayMsg.mChannel == 2)
        bus = "FlexRay 2";
    else if (flexRayMsg.mChannel == 3)
        bus = "FlexRay 1 and 2";
    QByteArray data;
    for (int i = 0;i < flexRayMsg.mDataCount; i++) {
        data += flexRayMsg.mDataBytes[i];
    }
    QString dir = "";
    if (flexRayMsg.mDir == 0)
        dir = "Rx";
    else if (flexRayMsg.mDir == 1)
        dir = "Tx";
    else if (flexRayMsg.mDir == 2)
        dir = "Tx Request";

    float ts = (float)flexRayMsg.mHeader.mObjectTimeStamp / 1000000000;

    quint16 cycle = flexRayMsg.mCycle;

    quint8 channelMask = flexRayMsg.mChannelMask;

    if (channelMask == 2)
        channelMask = 1;
    else if (channelMask == 1)
        channelMask = 2;

    quint16 flag = 0x0020;

    if (!(flexRayMsg.mFrameFlags  & FLAG_NULL_FRAME)) {
        flag = (quint16)XBusFrame::FRFrameFlag::eNullFrame;
    } else {
        flag = 0x0000;
    }
    frame->setProtocol(PROTOCOL_ID_FLEXRAY);
    frame->setChannel(bus);
    frame->setId(msgId);
    frame->setEnable(true);
    frame->setData(data);
    frame->setIsTxFrame(dir == "Tx");
    frame->setTimestamp(convertTimeStoMs(ts));
    frame->setFrCycleCount(cycle);
    frame->setBus(BUS_FLEXRAY1);
    frame->setFrChannel(channelMask);
    frame->setFrFlags(flag);

    frame->FramFlag=flexRayMsg.mFrameFlags;
    return true;
}
bool BLFLogParser::parseObjectToLinFrame(VBLLINMessage2 &linMsg, XFrameData *frame)
{
    BUS_TYPE bus;
    int protocol;
    quint32 msgId = linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mID;
    QByteArray data;
    for (int i = 0;i < linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mDLC;i++) {
        data += linMsg.mData[i];
    }
    QString channel;
    quint8 ch = linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mLinSynchFieldEvent.mLinBusEvent.mChannel;
    if(ch == 1) {
        bus = BUS_LIN1;
        channel = "LIN 1";
        protocol = PROTOCOL_ID_LIN1;
    } else {
        bus = BUS_LIN2;
        channel = "LIN 2";
        protocol = PROTOCOL_ID_LIN2;
    }
    double ts = (double)linMsg.mHeader.mObjectTimeStamp / 1000000;
    QString dir;
    if (linMsg.mDir == 0)
        dir = "Rx";
    else if (linMsg.mDir == 1)
        dir = "Tx";
    else dir = "Tx Request";

    frame->setEnable(true);
    frame->setChannel(channel);
    frame->setBus(bus);
    frame->setProtocol(protocol);  //protocol must be ensured before ID
    frame->setId(msgId);
    frame->setData(data);
    frame->setDataLen(linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mDLC);
    frame->setDlc(linMsg.mLinTimestampEvent.mLinMsgDescrEvent.mDLC);
    frame->setIsTxFrame(dir == "Tx");
    frame->setTimestamp(ts);
    return true;
}

//解析 BLF 日志文件并将解析后的数据存储到日志数据队列中
bool BLFLogParser::parseFileToList()
{
    QByteArray arr=m_fileName.toLatin1();
    blfFile = BLCreateFile(arr.data(),GENERIC_READ);
    if (INVALID_HANDLE_VALUE == blfFile)
    {
        qInfo()<<"invalid blffile handle!";
        return false;
    }
    BOOL bSuccess = true;
    VBLFLEXRAYVFrReceiveMsgEx flexrayFrm;
    VBLCANMessage2 canFrm;
    VBLCANFDMessage64 canFdFrm;
    VBLLINMessage2 linFrm;
    VBLObjectHeaderBase base;
    m_parseState = ParseRunning;
    static unsigned k = 0;
    while (true) {
        if(!m_running)
        {
            qInfo()<<"stop parse!";
            break;
        }

        if (k++ % 500 == 0) {
            QCoreApplication::processEvents();
        }
        if ((getDataReadSize() >= (m_maxFramesNum - 5000))) {
            QThread::msleep(10);
            continue;
        }

            if(!(bSuccess &&
                  BLPeekObject(blfFile, &base)))
            {
                qInfo()<<"read blf file err or read to the end!";
                break;
            }

        bool IsCAN = false;

        switch(base.mObjectType) {
        case BL_OBJ_TYPE_CAN_MESSAGE:
        {
            canFrm.mHeader.mBase = base;
            bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFrm.mHeader.mBase, sizeof(canFrm));
            IsCAN = true;
        }
        case BL_OBJ_TYPE_CAN_FD_MESSAGE_64:
        {
            if(!IsCAN) {
                canFdFrm.mHeader.mBase = base;
                bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFdFrm.mHeader.mBase, sizeof(canFdFrm));
            }
            XFrameData fd;
            XFrameData xfd;
            qDebug()<<"transmit";
            if (!parseObjectToCanFrame(IsCAN, canFrm, canFdFrm, &fd)) {
                continue;
            }

            DataBaseManager &dbobj = AppSingleton<DataBaseManager>::instance();
            xfd = XFrameData(fd.id(), dbobj.getDbcNetwork(fd.chnName()), fd.bus());
            //xfd = XFrameData(fd.id(), DataBaseManager::Instance()->getDbcNetwork(fd.bus()), fd.bus());
            xfd.setEnable(true);
            xfd.setData(fd.data());
            xfd.setProtocol(fd.protocolId());
            qDebug()<<"fd.channel()";
            xfd.setChannel(fd.channel()); //报错
            xfd.setFlexibleDataRateFormat(fd.hasFlexibleDataRateFormat());
            xfd.setDataLen(fd.dataLen());
            xfd.setIsTxFrame(!fd.isReceived());
            xfd.setTimestamp(fd.timestamp());
            pushBack(xfd);
            if(bSuccess && IsCAN) {
                bSuccess = bSuccess && BLFreeObject(blfFile, &canFrm.mHeader.mBase);
            } else if(bSuccess){
                bSuccess = bSuccess && BLFreeObject(blfFile, &canFdFrm.mHeader.mBase);
            }
            break;
        }

        case BL_OBJ_TYPE_FR_RCVMESSAGE_EX:
        {

            flexrayFrm.mHeader.mBase = base;
            bSuccess = bSuccess && BLReadObjectSecure(blfFile, &flexrayFrm.mHeader.mBase, sizeof(flexrayFrm));
            if (bSuccess) {
                if(flexrayFrm.mFrameFlags&FLAG_PDU_EVENT) //存储的为PDU信息不发
                    continue;
                XFrameData fd;
                if(!parseObjectToFlexRayFrame(flexrayFrm, &fd)) {
                    continue;
                }
//                ASAM::FIBEX::File *pFibexFile = nullptr;
                XFrameData xfd;
//                if ((pFibexFile = DataBaseManager::Instance()->getFibexHandler(BUS_FLEXRAY1)) != nullptr) {
//                    ASAM::FIBEX::FBChannel *fbChannel = pFibexFile->fibex()->m_channels.values().at(0);
//                    QList<ASAM::FIBEX::FBFrame*> matchedFrames = fbChannel->m_slotFrames.values(fd.id());
//                    ASAM::FIBEX::FBFrame *fbFrame = nullptr;
//                    for (auto f : matchedFrames) {
//                        if (!((fd.frCycleCount() - f->m_baseCycle) % (f->m_cycleRepetition))) {
//                            fbFrame = f;
//                            break;
//                        }
//                    }

//                    if(fbFrame == nullptr) {
//                        continue;
//                    }
//                    FibexFrameKey msgkey = FibexFrameKey(fbFrame->m_slotId, fbFrame->m_baseCycle, fbFrame->m_cycleRepetition);
//                    xfd = XFrameData(msgkey, DataBaseManager::Instance()->getFibexNetwork(0), fd.bus());
//                }


                xfd.setProtocol(fd.protocolId());
                xfd.setEnable(true);
                xfd.setData(fd.data());
                xfd.setId(fd.id());
                xfd.setFrChannel(fd.frChannel());
                xfd.setBus(fd.bus());
                //                xfd.setFormat(fd.format());
                xfd.setFrFlags(fd.frFlags());
                xfd.setFrCycleCount(fd.frCycleCount());
                //                xfd.setFlexibleDataRateFormat(fd.hasFlexibleDataRateFormat());
                xfd.setIsTxFrame(!fd.isReceived());
                xfd.setTimestamp(fd.timestamp());
                pushBack(xfd);

            }
            if (bSuccess) {
                bSuccess = BLFreeObject(blfFile, &flexrayFrm.mHeader.mBase);
            }
            break;
        }
        case BL_OBJ_TYPE_LIN_MESSAGE2:
        {
            linFrm.mHeader.mBase = base;
            bSuccess = bSuccess && BLReadObjectSecure(blfFile, &linFrm.mHeader.mBase, sizeof(linFrm));
            if(bSuccess) {
                XFrameData fd;
                XFrameData xfd;
                if (!parseObjectToLinFrame(linFrm, &fd)) {
                    continue;
                }
                //暂未支持数据库
//                DataBaseManager &dbobj = AppSingleton<DataBaseManager>::instance();
//                xfd = XFrameData(fd.id(), dbobj.getLdfNetwork(fd.chnName()), fd.bus());
                xfd.setEnable(true);
                xfd.setData(fd.data());
                xfd.setProtocol(fd.protocolId());
                xfd.setBus(fd.bus());
                xfd.setChannel(fd.channel());
                //  xfd.setFlexibleDataRateFormat(fd.hasFlexibleDataRateFormat());
                xfd.setDataLen(fd.dataLen());
                xfd.setIsTxFrame(!fd.isReceived());
                xfd.setTimestamp(fd.timestamp());
                pushBack(xfd);
            }
            if(bSuccess) {
                bSuccess = bSuccess && BLFreeObject(blfFile, &linFrm.mHeader.mBase);
            }
            break;
        }
        default:
            /* skip all other objects */
            bSuccess = bSuccess && BLSkipObject(blfFile, &base);
            break;
        }
    }

    m_parseState = ParseStopped;
    m_running=false;
    BLCloseHandle(blfFile);
    blfFile=INVALID_HANDLE_VALUE;
    return true;
}

//跳转到指定索引的帧对象
bool BLFLogParser::skipToFrameObiect(int index)
{
    if (blfFile != INVALID_HANDLE_VALUE) {
        BLCloseHandle(blfFile);
        blfFile = INVALID_HANDLE_VALUE;
    }
    VBLObjectHeaderBase base;
    QTextCodec *code = QTextCodec::codecForName("GB2312");
    LPCSTR  filePath = code->fromUnicode(m_fileName).data();
    blfFile = BLCreateFile(filePath, GENERIC_READ);
    if(blfFile == INVALID_HANDLE_VALUE)
        return false;
    for (int i = 1; i <= index; i++) {
        if (BLPeekObject(blfFile, &base) && BLSkipObject(blfFile, &base)) {
            continue;
        } else {
            return false;
        }
    }
    return true;
}
//解析 BLF 日志文件，获取文件中帧对象的总数
void BLFLogParser::parseBlfLogPosToFrameIndex(const QByteArray &arr)
{

    blfFile = BLCreateFile(arr.data(),GENERIC_READ);
    if (INVALID_HANDLE_VALUE == blfFile)
    {
       qInfo()<<"file can not be opened!";
        return;
    }

    VBLObjectHeaderBase base;
    totalObjectsNum = 0;
    while (BLPeekObject(blfFile, &base)) {
           totalObjectsNum++;
           BLSkipObject(blfFile, &base);
    }

    BLCloseHandle(blfFile);
    blfFile=INVALID_HANDLE_VALUE;
}


/*********************************************************************************/

BINLogParser::BINLogParser(IProject *pro, const QString &fileName, QObject *parent)
    :LogParser(pro,fileName, parent)
{

}

BUS_TYPE getBus(quint8 busInfo)
{
    switch (busInfo & 0x78) {
        case 0x10:
            return BUS_CAN1;
        case 0x18:
            return BUS_CAN2;
        case 0x20:
            return BUS_CANFD1;
        case 0x28:
            return BUS_CANFD2;
        case 0x30:
            return BUS_LIN1;
        case 0x38:
            return BUS_LIN2;
        default:
            break;
    }
    return BUS_INVALID;
}

bool BINLogParser::parseSegToFrame(QDataStream &stream, XFrameData *fd)
{
    quint32 timestamp = 0;
    quint8 msgLen = 0;
    quint32 msgId = 0;
    quint8 idFmtTestByte = 0;
    QByteArray data;
    quint8 byte;
    quint8 dataLen = 0;

    quint8 busInfo = 0;
    BUS_TYPE bus = BUS_INVALID;


    stream >> timestamp >> msgLen >> busInfo >> idFmtTestByte;
    // TX OR RX
    ReplayMode dir = (busInfo & 0x02) ? ReplayTx : ReplayRx;

    bus = getBus(busInfo);

    if ((idFmtTestByte & 0x80) != 0) {
        //extended can id
        idFmtTestByte &= (~0x80);
        msgId = (idFmtTestByte << 24);
        //get the 3 bytes left, total 4 bytes
        for (quint32 i = 0; i < sizeof(quint32) - 1; i++) {
            stream >> byte;
            msgId |= (byte << (8 * (2 - i)));
        }
        dataLen = msgLen - sizeof(msgId) - 1;  // decrease the one byte busInfo
    } else {
        //normal can id
        quint16 normId = (idFmtTestByte << 8);
        dataLen = msgLen - sizeof(normId) - 1;  // decrease the one byte busInfo
        stream >> byte;
        normId |= byte;
        msgId = normId;
    }

    // msgLen is the length include msgId and data field and the error code
    for (int i = 0; i < dataLen - 1; i++) {
        stream >> byte;
        data.append(byte);
    }

    quint8 completeCode = 0;
    stream >> completeCode;
    if (bus <= BUS_INVALID || bus > BUS_NUMBER) {
        return false;
    }

//    if (!isMsgFiltered(msgId, bus, dir)) {
//        return false;
//    }

    //qDebug() << "Format:bin ->" << QString::number(timestamp, 16) <<" "<< QString::number(msgLen, 16) << " " << bus <<" "<< QString::number(msgId, 16) << "Data:"<< data.toHex(' ').constData();

    //TODO for canfd, 2bytes msgId, extendedId

    bool isCanfdFrame = false;
    if (bus == BUS_CANFD1) {
        isCanfdFrame = true;
        bus = BUS_CAN1;
    } else if (bus == BUS_CANFD2) {
        isCanfdFrame = true;
        bus = BUS_CAN2;
    }

    fd->setEnable(true);
    fd->setData(data);
    fd->setFlexibleDataRateFormat(isCanfdFrame);
    fd->setCompleteCode(completeCode);
    fd->setIsTxFrame(dir == ReplayTx);
    fd->setTimestamp(timestamp);
    return true;
}

bool BINLogParser::parseFileToList()
{
    if (m_fileName.isEmpty()) {
        return false;
    }
    QFile file(m_fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(nullptr, QObject::tr("Open File Failed"), QObject::tr("open log bin file failed"));
        return false;
    }
    QDataStream stream(&file);

    m_parseState = ParseRunning;
    quint32 totalFileSize = file.size();
    quint32 preReadPos = 0;

    quint32 timestamp = 0;
    quint8 msgLen = 0;
    quint32 msgId = 0;
    quint8 idFmtTestByte = 0;
    QByteArray data;
    quint8 byte;
    quint8 dataLen = 0;
    /*
     *   Bit 7: 保留位，暂时一直为0
     *   Bit 6~3: 总线端口段，0x10：CAN1， 0x18: CAN2, 0x20: CANFD1, 0x28: CANFD2, 0x30: LIN1, 0x38: LIN2
     *   Bit 2: 1-> 配置命令消息， 0->数据消息
     *   Bit 1: 1->Tx, 0->Rx
     *   Bit 0: 保留
     *
     */
    quint8 busInfo = 0;
    BUS_TYPE bus = BUS_INVALID;

    if (!parseLogHead(stream, file)) {
        return false;
    }
    qDebug()<<"test";
    while(!stream.atEnd() && (m_parseState == ParseRunning)) {
        data.clear();
        stream >> timestamp >> msgLen >> busInfo >> idFmtTestByte;
        // TX OR RX
        ReplayMode dir = (busInfo & 0x02) ? ReplayTx : ReplayRx;

        bus = getBus(busInfo);

        if ((idFmtTestByte & 0x80) != 0) {
            //extended can id
            idFmtTestByte &= (~0x80);
            msgId = (idFmtTestByte << 24);
            //get the 3 bytes left, total 4 bytes
            for (quint32 i = 0; i < sizeof(quint32) - 1; i++) {
                stream >> byte;
                msgId |= (byte << (8 * (2 - i)));
            }
            dataLen = msgLen - sizeof(msgId) - 1;  // decrease the one byte busInfo
        } else {
            //normal can id
            quint16 normId = (idFmtTestByte << 8);
            dataLen = msgLen - sizeof(normId) - 1;  // decrease the one byte busInfo
            stream >> byte;
            normId |= byte;
            msgId = normId;
        }

        // msgLen is the length include msgId and data field and the error code
        for (int i = 0; i < dataLen - 1; i++) {
            stream >> byte;
            data.append(byte);
        }

        quint8 completeCode = 0;
        stream >> completeCode;
        if (bus <= BUS_INVALID || bus > BUS_NUMBER) {
            continue;
        }

        bool isCanfdFrame = false;
        if (bus == BUS_CANFD1) {
            isCanfdFrame = true;
            bus = BUS_CAN1;
        } else if (bus == BUS_CANFD2) {
            isCanfdFrame = true;
            bus = BUS_CAN2;
        }

        DataBaseManager &dbobj = AppSingleton<DataBaseManager>::instance();
        //xfd = XFrameData(fd.id(), dbobj.getDbcNetwork(fd.chnName()), fd.bus());
        XFrameData fd(msgId, dbobj.getDbcNetwork(fd.chnName()), bus);
        fd.setEnable(true);
        fd.setData(data);
        fd.setFlexibleDataRateFormat(isCanfdFrame);
        fd.setCompleteCode(completeCode);
        fd.setIsTxFrame(dir == ReplayTx);
        fd.setTimestamp(timestamp);

        allLogData.push_back(fd);

        quint64 curPos = file.pos();
        if ((((curPos - preReadPos) * 1.0) / totalFileSize) >= 0.01) {
            preReadPos = curPos;
            emit sigCurrentParseProgress(QVariant(curPos / (totalFileSize * 1.0) * 100).toInt());
            QApplication::processEvents();
        }
    }
    emit sigCurrentParseProgress(QVariant(file.pos() / (totalFileSize * 1.0) * 100).toInt());
    file.close();
    if (m_parseState == ParseStopped) {
        return false;
    }
    return true;
}

bool BINLogParser::parseLogHead(QDataStream &stream, QFile &file)
{
    // parse head start
    // version 1 12byte head
    quint8 byte;
    QByteArray head;
    QByteArray option;
    for (int i = 0; i < m_headLen; i++) {
        stream >> byte;
        head.append(byte);
    }
    QByteArray badeviceName = head.left(8);
    QString deviceName = QString::fromLatin1(badeviceName);
    if (deviceName == m_wizBusVersionName) {
        m_logHeadVersion = static_cast<LogHeadVersion>(head.at(9));
        m_logVersion = static_cast<LogVersion>((quint8)head.at(10));
        quint8 optionLen = head.at(11);
        for (int i = 0; i < optionLen - m_headLen; i++) {
            stream >> byte;
            option.append(byte);
        }
    } else {
        file.seek(0);
        // not return false because we should handle the old log format;
    }
    return true;
}

CSVLogParser::CSVLogParser(IProject *pro,const QString &fileName, QObject *parent)
    :LogParser(pro, fileName, parent)
{

}

bool CSVLogParser::parseLineToFrame(QString &line, XFrameData *frame)
{
    if (frame == nullptr) {
        return false;
    }
    int data_offset = 12;
    if (line.size() <= 3) {
        return false;
    }
    line = line.left(line.size() - 3);
    QStringList sl = line.split(",");

    quint32 msgId = 0;
    BUS_TYPE bus = BUS_INVALID;
    ReplayMode dir = ReplayTx;
    bool isCanFdFrame = false;
    if (sl.size() < 10) {
        return false;
    }
    QString ss = sl.at(9);
    bool ok = false;

    dir = (sl.at(5) == "T" ? ReplayTx : ReplayRx);
    msgId = ss.toUInt(&ok, 16);
    if (!ok) {
        //qDebug() << "lineIndex:" << lineIndex << " " << msgId << " " << ss;
        return false;
    }
    if (sl.at(7) == "HS CAN") {
        bus = BUS_CAN1;
    } else if (sl.at(7) == "MS CAN") {
        bus = BUS_CAN2;
    }

//    if (!isMsgFiltered(msgId, bus, dir)) {
//        return false;
//    }

    int strDataLen = sl.size() - data_offset;
    QByteArray dataHex;
    for(int i = 0; i < strDataLen; i ++) {
        QString item = sl.at(data_offset + i);
        bool ok = false;
        dataHex.append((quint8)item.toInt(&ok, 16));
        if (!ok) {
            return false;
        }
    }
    QString tsStr = sl.at(1);
    //qDebug() << "msgId:" << msgId << " dir:" << dir << " bus:" << bus << "data:" << dataHex;

    frame->setBus(bus);
    frame->setEnable(true);
    frame->setData(dataHex);
    frame->setFlexibleDataRateFormat(isCanFdFrame);
    //fd.setCompleteCode(completeCode);
    frame->setIsTxFrame(dir == ReplayTx);
    frame->setTimestamp(convertTimeStoMs(tsStr.toDouble()));
    return true;
}

bool CSVLogParser::parseFileToList()
{
    // 1. parse head

    // 2. open file

    // 3. parse to framelist
//    bool isCanFdFrame = false;
//    int dlcDeltOffset = 0;
    if (m_fileName.isEmpty()) {
        return false;
    }
    QFile file(m_fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(nullptr, QObject::tr("Open File Failed"), QObject::tr("open log bin file failed"));
        return false;
    }
    QTextStream stream(&file);

    QString softwareVersion, m_saveDate, m_saveTime, m_startDate, m_startTime, m_systemTime;

    qint64 totalFileSize = file.size();
    qint64 preReadPos = 0;

    m_parseState = ParseRunning;
    // there are 37 lines of head info
    // parse 6 head lines
    const int headlinesNum = 37;
    // software version
    softwareVersion = stream.readLine();
    m_saveDate = stream.readLine().split(",").back();
    m_saveTime = stream.readLine().split(",").back();
    m_startDate = stream.readLine().split(",").back();
    m_startTime = stream.readLine().split(",").back();
    m_systemTime = stream.readLine().split(",").back();
    for(int i = 0; i < headlinesNum - 6; i++){
           stream.readLine();
    }
    while (!stream.atEnd() && (m_parseState == ParseRunning)) {
        // 1,33607.906592525,0,67371012,F,F,HS CAN $18F00503,HS CAN,,18F00503,F,T,7D,09,00,7D,B2,00,21,2F"

        QString line = stream.readLine();
        XFrameData fd;
        if (parseLineToFrame(line, &fd)) {
            continue;
        }

        DataBaseManager &dbobj = AppSingleton<DataBaseManager>::instance();
        //xfd = XFrameData(fd.id(), dbobj.getDbcNetwork(fd.chnName()), fd.bus());
        XFrameData xfd(fd.id(), dbobj.getDbcNetwork(fd.chnName()), fd.bus());
        xfd.setEnable(true);
        xfd.setData(fd.data());
        xfd.setFlexibleDataRateFormat(fd.hasFlexibleDataRateFormat());
        //fd.setCompleteCode(completeCode);
        xfd.setIsTxFrame(!fd.isReceived());
        xfd.setTimestamp(fd.timestamp());

        allLogData.push_back(xfd);
        quint64 curPos = file.pos();
        if ((((curPos - preReadPos) * 1.0) / totalFileSize) >= 0.01) {
            preReadPos = curPos;
            emit sigCurrentParseProgress(QVariant(curPos / (totalFileSize * 1.0) * 100).toInt());
            QApplication::processEvents();
        }
//        isCanFdFrame = false;
#ifndef F_NO_DEBUG
            //qDebug() << tr("append cycle time = %1").arg(tg.milliseconds);
#endif
    }

    emit sigCurrentParseProgress(QVariant(file.pos() / (totalFileSize * 1.0) * 100).toInt());
    file.close();
    if (m_parseState == ParseStopped) {
        return false;
    }
    return true;
}
