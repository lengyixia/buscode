#include "logwriter.h"
#include "utils.h"
#include <QFile>
#include <QDataStream>
#include <QTextStream>
#include <QFileInfo>
#include <QTextCodec>
/// @date: 2023.08.30 change by name
/// @brief:
LogWriter::LogWriter(const QString &fileName, quint32 maxfileSize, quint32 maxBackupFiles, QObject *parent)
    : QObject(parent),
      m_file(nullptr),
      m_blfFile(INVALID_HANDLE_VALUE),
      m_fileName(fileName),
      m_maxFileSize(maxfileSize),
      m_maxBackupFiles(maxBackupFiles),
      m_curFileIndex(0),
      m_fileSize(0),
      m_isFirstWrite(true),
      m_bSuccess(false),
      m_mode(QIODevice::WriteOnly)
{
    QFileInfo fileInfo(fileName);
    m_fileBase = fileInfo.path() + "/" + fileInfo.completeBaseName();
    m_fileExt = fileInfo.suffix();
}


LogWriter::~LogWriter()
{

}


QString LogWriter::buildFileName(int fileIndex)
{
    if (m_maxBackupFiles == 0 && m_maxFileSize == 0) {
        return m_fileName;
    } else {
        QString fileName;
        fileName = m_fileBase;
        if (fileIndex >= 0) {
            fileName += QString("_%1").arg(fileIndex);
        }
        fileName += QString(".%1").arg(m_fileExt);
        return fileName;
    }
}


void LogWriter::closeFile()
{
    if (m_file != nullptr && m_file->isOpen()) {
        m_file->close();
        delete m_file;
        m_file = nullptr;
    }
}


bool LogWriter::openFile()
{
    m_fileName = buildFileName(m_curFileIndex);
    if(QFile::exists(m_fileName)) {
        if(!QFile::remove(m_fileName)) {
            return false;
        }
    }
    if(m_fileName.endsWith("blf")) {
        QTextCodec *code = QTextCodec::codecForName("GB2312");
        LPCSTR  fileName = code->fromUnicode(m_fileName).data();
        m_blfFile = BLCreateFile(fileName, GENERIC_WRITE);
        if(INVALID_HANDLE_VALUE == m_blfFile){
            qInfo() << "open file failed";
            return false;
        }
    } else {
        m_file = new QFile(m_fileName);
        if (!m_file->open(m_mode)) {
#ifdef F_NO_DEBUG
            qDebug() << "open file failed";
#endif
            return false;
        }
#ifdef F_NO_DEBUG
    qDebug() << "open file " << m_fileName << " sucessfully";
#endif
    }
    return true;
}


bool LogWriter::rollOver()
{
    closeFile();
    m_fileSize = 0;
    m_isFirstWrite = true;
    if (m_curFileIndex >= m_maxBackupFiles) {
#ifndef F_NO_DEBUG
        qDebug() << "file has reach max count";
#endif
        m_curFileIndex = 0;
        return false;
    } else {
        ++m_curFileIndex;
        return true;
    }



#if 0
    QString fileName = buildFileName(m_maxBackupFiles);
    QFile f(fileName);
    if (f.exists() && !f.remove()) {
        return -1;
    }

    for (int fileIdx = m_maxBackupFiles - 1; fileIdx >= 0; --fileIdx)
    {
        QString currentFileName = buildFileName(fileIdx);
        QString nextFileName = buildFileName(fileIdx + 1);
        QFile::rename(currentFileName, nextFileName);
    }
#endif
}

CANASCLogWriter::CANASCLogWriter(const QString &fileName, quint32 maxfileSize, quint32 maxBackupFiles, QObject *parent)
    :LogWriter(fileName, maxfileSize, maxBackupFiles, parent),
      m_stream(new QTextStream)
{
    m_mode |= QIODevice::Text;
}

CANASCLogWriter::~CANASCLogWriter()
{
    closeFile();
    if (m_stream) {
        delete m_stream;
        m_stream = nullptr;
    }
}
void CANASCLogWriter::closeFile()
{
    if (m_file && m_file->isOpen()) {
        writeTail();
        m_stream->flush();
        m_file->close();
        delete m_file;
        m_file = nullptr;
    }
}

void CANASCLogWriter::writeFrame(const FrameData &frame)
{
    if (m_isFirstWrite) {
        if (!openFile()) {
            return;
        }
        m_stream->setDevice(m_file);
        m_isFirstWrite = false;
        writeHead();
    }
    TransformFrameToCanoeFormat(frame);
    if ((m_maxFileSize > 0) && (m_fileSize > m_maxFileSize)) {
        if (!rollOver()) {
            return;
        }
    }
}

void CANASCLogWriter::TransformFrameToCanoeFormat(const FrameData &frame)
{
    // CAN message format <Time> <Channel> <ID> <Dir> d <DLC> <D0> <D1>...<D8>
    // <MessageFlags>

    /* CAN FD log format
     * 1.<Time> CANFD <Channel> <Dir> <ID> <SymbolicName> <BRS> <ESI> <DLC>
     *   <DataLength> <D1> … <D64> <MessageDuration> <MessageLength> <Flags>
     *   <CRC> <BitTimingConfArb> <BitTimingConfData> <BitTimingConfExtArb>
     *   <BitTimingConfExtData>
     * 2. SymbolicName can be omitted!
     * 3. data after <D1> ... <D64> can be omitted!
     */
    QString trs_ts = QString::number(frame.ts.toDouble(), 'f', 6);
    QString msgId = QString::number(frame.message_id.toUInt(nullptr, 16), 16);
    m_stream->setFieldAlignment(QTextStream::AlignRight);
    writeSpace();
    writeWithFieldWidth(m_timeStampFieldWidth, trs_ts);
    writeSpace();
    if (frame.format == "CAN FD") {
        //QString msgId;
        QString SymbolicName = frame.name;
        QString BRS = "1";
        QString ESI = "0";
        QString DLC = "";//QString::number(XBusFrame::dataSize2Dlc(frame.data.size()), 16);

        m_stream->setFieldAlignment(QTextStream::AlignLeft);
        writeWithFieldWidth(m_canFdBusFieldWidth, m_canFdBusFormat);
        writeSpace();

        writeWithFieldWidth(m_channelFieldWidth, QString::number(/*XBusFrame::getBusTypeByDescription(frame.chn) + */1));
        writeSpace();

        writeWithFieldWidth(m_dirFieldWidth, frame.dir);
        writeSpace();

        m_stream->setFieldAlignment(QTextStream::AlignRight);

        writeWithFieldWidth(m_canFdMsgIdFieldWidth, msgId);
        writeSpace();
        writeSpace();

        m_stream->setFieldAlignment(QTextStream::AlignLeft);
        writeWithFieldWidth(m_symbolicNameFieldWidth, SymbolicName);
        writeSpace();

        writeWithFieldWidth(m_canFdBRSFieldWidth, BRS);
        writeSpace();

        writeWithFieldWidth(m_canFdESIFieldWidth, ESI);
        writeSpace();

        writeWithFieldWidth(m_canFdDLCFieldWidth, DLC);
        writeSpace();

        m_stream->setFieldAlignment(QTextStream::AlignRight);
        writeWithFieldWidth(m_canFdDataLenFieldWidth, frame.dataLen);

    } else {
        //f.chn "CAN 1" or "CAN 2"
        // CAN 1 -> 1
        // CAN 2 -> 2
        m_stream->setFieldAlignment(QTextStream::AlignLeft);
        writeWithFieldWidth(m_channelFieldWidth, QString::number(/*XBusFrame::getBusTypeByDescription(frame.chn) +*/ 1));
        writeSpace();
        writeSpace();

        m_stream->setFieldAlignment(QTextStream::AlignLeft);
        writeWithFieldWidth(m_stdMsgIdFieldWidth, msgId);
        writeSpace();

        writeWithFieldWidth(m_dirFieldWidth, frame.dir);
        writeSpace();
        writeSpace();
        writeSpace();
        writeWithFieldWidth(m_stdDFieldWidth, "d");
        writeSpace();
        writeWithFieldWidth(m_stdDataLenFieldWidth, frame.dataLen);
    }
    writeSpace();
    QString msgData = Utils::Base::formatByteArray(&frame.data);
    m_stream->setFieldAlignment(QTextStream::AlignLeft);
    writeWithFieldWidth(msgData.size(), msgData);
    if(frame.format == "CAN FD") {
        QString MessageDuration = "100000";  //the current solution,the value is not right
        QString MessageLength = "139";  //the current solution,the value is not right
        QString Flags = "3000";  //hex value
        writeSpace();
        writeSpace();
        writeSpace();
        writeWithFieldWidth(m_canFdMsgDurationWidth, MessageDuration);
        writeSpace();
        writeSpace();
        writeWithFieldWidth(m_canFdMsgLenWidth, MessageLength);
        writeSpace();
        writeSpace();
        writeSpace();
        writeWithFieldWidth(m_canFdFlagsWidth, Flags);
        writeSpace();
        writeWithFieldWidth(1, "0");
        writeSpace();
        writeWithFieldWidth(1, "0");
        writeSpace();
        writeWithFieldWidth(1, "0");
        writeSpace();
        writeWithFieldWidth(1, "0");
        writeSpace();
        writeWithFieldWidth(1, "0");
    }
    writeNewLine();
}

void CANASCLogWriter::writeWithFieldWidth(int width, QString content)
{
    m_fileSize += width;
    (*m_stream) << qSetFieldWidth(width) << content;
}

void CANASCLogWriter::writeNewLine()
{
    writeWithFieldWidth(m_singleCharFieldWidth, m_newLine);
}

void CANASCLogWriter::writeSpace()
{
    writeWithFieldWidth(m_singleCharFieldWidth, m_space);
}

void CANASCLogWriter::writeHead()
{
    //write the head lines
    QDateTime date = QDateTime::currentDateTime();
    QLocale local = QLocale::English;
    QString strFormat = "ddd MMM d hh:mm:ss.zzz ap yyyy";
    QString strDatatime = local.toString(date, strFormat);
    QString log_head;
    log_head += "date";
    log_head += " ";
    log_head += strDatatime;
    log_head += "\n";
    log_head += "base";
    log_head += " ";
    log_head += "hex  timestamps absolute";
    log_head += "\n";
    log_head += "internal events logged";
    log_head += "\n";
    log_head += "// version 10.0.1";
    log_head += "\n";
    log_head += "Begin Triggerblock ";
    log_head += strDatatime;
    log_head += "\n";
    log_head += "Start of measurement";
    log_head += "\n";

    (*m_stream) << log_head;
    //m_stream->flush();
}

void CANASCLogWriter::writeTail()
{
    //write log tail to be compatible with CANOE log
    QString tail("End TriggerBlock");
    writeWithFieldWidth(tail.size(), tail);
}

/*********************************************************************************************************/

BINLogWriter::BINLogWriter(const QString &fileName, quint32 maxfileSize, quint32 maxBackupFiles, QObject *parent)
    : LogWriter(fileName, maxfileSize, maxBackupFiles, parent),
      m_stream(new QDataStream)
{

}

BINLogWriter::~BINLogWriter()
{
    closeFile();
    if (m_stream) {
        delete m_stream;
    }
}
/*
 *   Bit 7: reversed, now 0
 *   Bit 6~3: bus ，0x10：CAN1， 0x18: CAN2, 0x20: CANFD1, 0x28: CANFD2, 0x30: LIN1, 0x38: LIN2
 *   Bit 2: 1-> cmd， 0->data
 *   Bit 1: 1->Tx, 0->Rx
 *   Bit 0: reversed
 *
 */
quint8 BINLogWriter::getBusInfo(const FrameData &frame)
{
    quint8 busInfo = 0;
    /*
    if (frame.chn.contains("1")) {
        if (frame.chn.contains("CAN", Qt::CaseInsensitive) && frame.format.contains("CAN FD", Qt::CaseInsensitive)) {
            //CAN FD 1
            busInfo = 0x20;
        } else if (frame.chn.contains("CAN", Qt::CaseInsensitive)) {
            busInfo = 0x10;
        } else if (frame.chn.contains("LIN", Qt::CaseInsensitive)) {
            busInfo = 0x30;
        }
    } else if (frame.chn.contains("2")){
        if (frame.chn.contains("CAN", Qt::CaseInsensitive) && frame.format.contains("CAN FD", Qt::CaseInsensitive)) {
            //CAN FD 1
            busInfo = 0x28;
        } else if (frame.chn.contains("CAN", Qt::CaseInsensitive)) {
            busInfo = 0x18;
        } else if (frame.chn.contains("LIN", Qt::CaseInsensitive)) {
            busInfo = 0x38;
        }
    }
    */
    if (frame.chn.contains("CAN", Qt::CaseInsensitive)) {
        if (frame.format.contains("CAN FD", Qt::CaseInsensitive)) {
            if (frame.chn.contains("1")) {
                busInfo = 0x20;
            } else {
                busInfo = 0x28;
            }
        } else if (frame.format.contains("CAN STD", Qt::CaseInsensitive)){
            if (frame.chn.contains("1")) {
                busInfo = 0x10;
            } else {
                busInfo = 0x18;
            }
        } else {
            //wrong information
            return 0;
        }
    } else if (frame.chn.contains("LIN", Qt::CaseInsensitive)) {
        if (frame.chn.contains("1")) {
            busInfo = 0x30;
        } else if (frame.chn.contains("2")){
            busInfo = 0x38;
        } else {
            //wrong information
            return 0;
        }
    } else {
        return 0;
    }

    if (frame.dir.contains("T", Qt::CaseInsensitive)) {
        busInfo |= 0x02;
    } else if (frame.dir.contains("R", Qt::CaseInsensitive)){
        busInfo &= (~0x02);
    } else {
        return 0;
    }
    return busInfo;
}

void BINLogWriter::writeFrame(const FrameData &frame)
{
    if(m_isFirstWrite) {
        if (!openFile()) {
            return;
        }

        m_stream->setDevice(m_file);
        m_isFirstWrite = false;
    }

    bool ok = false;
    //ts 1.234s to ms
    quint32 ts = frame.ts.toDouble(&ok) * 1000;
    if (!ok) {
        return;
    }

    (*m_stream) << ts;

    quint8 dataLen = frame.dataLen.toUInt(&ok, 10);
    if (!ok) {
        return;
    }
    quint32 id = frame.message_id.toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    quint8 busInfo = getBusInfo(frame);
    quint8 idLen = 0;
    quint8 totalLen;
    if (id > 0x7FF) {
        //extended id
        idLen = sizeof(id);

        id |= (1<<31);
        totalLen = dataLen + idLen + 2; //busInfo and error code
        (*m_stream) << totalLen << busInfo << id;
    } else {
        //normal id
        quint16 normalId = id;
        idLen = sizeof(normalId);
        totalLen = dataLen + idLen + 2;
        (*m_stream) << totalLen << busInfo << normalId;
    }
    for (int i = 0; i < dataLen; i++) {
        (*m_stream) << (quint8)frame.data.at(i);
    }

    (*m_stream) << frame.m_completeCode;

    //qDebug() << m_stream->status();
    //qDebug() << ts << " " << dataLen + idLen << " " << QString(id, 16) << " " << frame.data.toHex(' ') ;
    m_fileSize += sizeof(quint32) + sizeof(quint8) + idLen + dataLen;

    if ((m_maxFileSize > 0) && (m_fileSize > m_maxFileSize)) {
        if (!rollOver()) {
            return;
        }
    }

}



/*********************************************************************************************************/
UDSLogWriter::UDSLogWriter(const QString &fileName, quint32 maxFileSize, quint32 maxBackupFiles, QObject *parent)
    : LogWriter(fileName, maxFileSize, maxBackupFiles, parent),
      m_stream(new QTextStream)
{

}

UDSLogWriter::~UDSLogWriter()
{
    if (m_file->isOpen()) {
        closeFile();
    }
    if (m_file) {
        delete m_file;
    }
    if (m_stream) {
        delete m_stream;
    }
}

void UDSLogWriter::writeFrame(const UdsLogFormat &logFrame)
{
    if (m_isFirstWrite) {
        if (!openFile()) {
            return;
        }
        m_stream->setDevice(m_file);
        m_isFirstWrite = false;
        writeHead();
    }

    QDateTime date = QDateTime::currentDateTime();
    QString tab = "\t";
    QString dir = logFrame.dir == SEND ? "Tx" : "Rx";
    QString state = parseUdsLogState(logFrame.state);
    QString description = "";

    (*m_stream) << "\t" << date.toString("hh:mm:ss.zzz") << tab << dir << tab << state << tab << QString("0x") + QString::number(logFrame.serviceId, 16) << tab \
                << logFrame.data.toHex(' ') << tab << tab << tab << tab << description << "\n";
    //m_stream->flush();
}

QString UDSLogWriter::parseUdsLogState(int state)
{
    UDSReply::Error replay = static_cast<UDSReply::Error>(state);
    switch (replay) {
    case UDSReply::NoError:
        return QString("Success");
    case UDSReply::TimeoutError:
        return QString("Timeout");
    case UDSReply::NegativePending:
        return QString("Pending");
    default:
        return QString("Unkown");
    }
}

void UDSLogWriter::writeHead()
{
    //write the head lines
    QDateTime date = QDateTime::currentDateTime();
    QString log_head;
    log_head += "date";
    log_head += " ";
    log_head += date.toString("ddd MMM d hh:mm:ss.zzz ap yyyy");
    log_head += "\n";
    log_head += "base";
    log_head += " ";
    log_head += "hex  timestamps absolute";
    log_head += "\n";
    log_head += "internal events logged";
    log_head += "\n";
    log_head += "// SAPA tech UDS Log version 1.0.0";
    log_head += "\n";
    log_head += "Begin SAPA UDS LOG ";
    log_head += date.toString("ddd MMM d hh:mm:ss.zzz ap yyyy");
    log_head += "\n";

    (*m_stream) << log_head;
}

void UDSLogWriter::writeTail()
{
    QString tail("End SAPA UDS LOG");
    (*m_stream) << tail;
}

void UDSLogWriter::closeFile()
{
    if (m_file && m_file->isOpen()) {
        writeTail();
        m_stream->flush();
        m_file->close();
    }
}

/*********************************************************************************************************/
LINBlfLogerWriter::LINBlfLogerWriter(const QString &fileName, quint32 maxFileSize, quint32 maxBackupFiles, QObject *parent)
    :LogWriter(fileName, maxFileSize, maxBackupFiles, parent)
{

}

LINBlfLogerWriter::~LINBlfLogerWriter()
{
    closeFile();
}

void LINBlfLogerWriter::closeFile() {
    if (INVALID_HANDLE_VALUE != m_blfFile) {
        BLCloseHandle(m_blfFile);
        m_blfFile = INVALID_HANDLE_VALUE;
    }
}

void LINBlfLogerWriter::setHead() {
     m_bSuccess = BLSetApplication(m_blfFile, BL_APPID_UNKNOWN, 1, 0, 0);
     m_bSuccess = m_bSuccess && BLSetWriteOptions(m_blfFile, 6, 0);
     if(m_bSuccess){
          memset(&m_linFrm,0,sizeof(VBLLINMessage2));
          m_linFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
          m_linFrm.mHeader.mBase.mHeaderSize = sizeof(m_linFrm.mHeader);
//          m_linFrm.mHeader.mBase.mHeaderVersion = 1;
          m_linFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_LIN_MESSAGE2;
          m_linFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
          m_linFrm.mHeader.mBase.mObjectSize = sizeof(VBLLINMessage2);
     }
}

void LINBlfLogerWriter::writeFrame(const FrameData &frame)
{
    if (m_isFirstWrite) {
        if (!openFile()) {
            return;
        }
        m_isFirstWrite = false;
        setHead();
    }
    if(m_bSuccess) {
        quint8 channel = /*XBusFrame::getBusTypeByDescription(frame.chn) -*/ 1;
        m_linFrm.mLinTimestampEvent.mLinMsgDescrEvent.mID = frame.message_id.toUInt();
        m_linFrm.mHeader.mObjectTimeStamp = frame.ts.toDouble() * 1000000000;
        m_linFrm.mHeader.mObjectVersion = 2;
        m_linFrm.mDir = frame.dir == "Rx" ? 0 : 1;
        bool ok = false;
        m_linFrm.mLinTimestampEvent.mLinMsgDescrEvent.mID = frame.message_id.toInt(&ok, 16);
        if(!ok)
            return;
        m_linFrm.mLinTimestampEvent.mLinMsgDescrEvent.mDLC = frame.dataLen.toInt();
        memcpy(m_linFrm.mData, frame.data.data(), frame.dataLen.toUShort());
        m_linFrm.mLinTimestampEvent.mLinMsgDescrEvent.mLinSynchFieldEvent.mLinBusEvent.mChannel = channel;
        m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_linFrm.mHeader.mBase);
        m_bSuccess = m_bSuccess &&  BLGetFileStatisticsEx(m_blfFile, &fileStatistics);
        if ((m_maxFileSize > 0) && (fileStatistics.mFileSize > m_maxFileSize)) {
            if (!rollOver()) {
                return;
            }
        }
    }
}


/*********************************************************************************************************/

FlexrayAscLogWriter::FlexrayAscLogWriter(const QString &fileName, quint32 maxFileSize, quint32 maxBackupFiles, IProject *p, QObject *parent)
    :LogWriter(fileName, maxFileSize, maxBackupFiles, parent),
      m_stream(new QTextStream),
      m_pro(p)
{

}

FlexrayAscLogWriter::~FlexrayAscLogWriter()
{
    closeFile();
    if (m_stream) {
        delete m_stream;
        m_stream = nullptr;
    }
}

void FlexrayAscLogWriter::closeFile()
{
    if (m_file && m_file->isOpen()) {
        writeTail();
        m_stream->flush();
        m_file->close();
        delete m_file;
        m_file = nullptr;
    }
}

void FlexrayAscLogWriter::writeTail()
{
    //write log tail to be compatible with CANOE log
    QString tail("End TriggerBlock");
    (*m_stream) << tail;
}

void FlexrayAscLogWriter::writeHead()
{
    //write the head lines
    QDateTime date = QDateTime::currentDateTime();
    QLocale local = QLocale::English;
    QString strFormat = "ddd MMM d hh:mm:ss.zzz ap yyyy";
    QString strDatatime = local.toString(date, strFormat);
    QString log_head;
    log_head += "date";
    log_head += " ";
    log_head += strDatatime;
    log_head += "\n";
    log_head += "base";
    log_head += " ";
    log_head += "hex  timestamps absolute";
    log_head += "\n";
    log_head += "internal events logged";
    log_head += "\n";
    log_head += "Begin Triggerblock ";
    log_head += strDatatime;
    log_head += "\n";
    log_head += "Start of measurement";
    log_head += "\n";

    (*m_stream) << log_head;
    //m_stream->flush();
}

void FlexrayAscLogWriter::writeFrame(const FrameData &frame)
{
    if (m_isFirstWrite) {
        if (!openFile()) {
            return;
        }
        m_stream->setDevice(m_file);
        m_isFirstWrite = false;
        writeHead();
    }

    bool ok = false;

    QString space = " ";
    QString timeStamp = frame.ts;
    QString eventType = "RMSG";
    QString busType = "Fr";
    quint32 channelMask =0;//rame.m_bfPtr->frChannel();

    //in xbusframe 1 means channelB, 2 means channelA.....
    if (channelMask == 2) {
        channelMask = 1;
    } else if (channelMask == 1) {
        channelMask = 2;
    }

    quint32 channelNr = 1;
    quint32 clusterNr = 0;
    quint32 clientID = 0;
    QString slotID = QString::number(frame.message_id.toUInt(&ok, 16), 16);
    if (!ok) {
        return;
    }
    QString cycle = "";//QString::number(frame.m_bfPtr->frCycleCount(), 16);
    QString dir = frame.dir;
    quint32 reserved = 0;
    quint32 flags = 0;
    if (frame.format == "Null Frame") {
        flags |= FLAG_NULL_FRAME;
    }
    flags |= FLAG_DATA_VALID;
    flags |= FLAG_SEPARATE_LOGGING;
    QString strFlags = QString::number(flags, 16);
    quint32 CC_Type = 0;
    quint32 CC_Data = 0;
    quint32 headerCRC = 0;
    QString name = "x";
    QString payloadLength = QString::number(frame.dataLen.toUInt(&ok, 10), 16);
    QString bufLength = payloadLength;
    QByteArray data = frame.data.toHex(' ');
    quint32 frameCRC = 0;
    quint32 spyFlag = 0;
    quint32 frameLengthNS = 0;

    //11 means all temporarily fixed fileds size(because we don't need them now, maybe change in the future)
    //22 means 22 blanks size
    quint32 oneLineSize = timeStamp.size() + busType.size() + eventType.size() + 11 + slotID.size()
                + cycle.size() + dir.size() + strFlags.size() + payloadLength.size() + bufLength.size()
                + data.size() + 22;

    m_fileSize += oneLineSize;

    //adjust if need to add pdu log
    {
        quint32 pduFlags = flags;
        pduFlags |= FLAG_PDU_EVENT;
        pduFlags |= FLAG_PDU_VALID;
        pduFlags &= ~FLAG_SEPARATE_LOGGING;
        QString strPduFlags = QString::number(pduFlags, 16);

        //the last "0" just fixed temporary means a pdu don't have an update bit
        (*m_stream) << timeStamp << space << busType << space << "PDU" << space << clusterNr << space
                    << clientID << space << channelNr << space << channelMask << space << slotID << space
                    << cycle << space << dir << space << reserved << space << strPduFlags << space
                    << CC_Type << space << CC_Data << space << headerCRC << space << name << space
                    << payloadLength << space << bufLength << space << data << space << frameCRC << space
                    << spyFlag << space << frameLengthNS << space << "0" << endl;

        m_fileSize += oneLineSize;

    }

    (*m_stream) << timeStamp << space << busType << space << eventType << space << clusterNr << space
                << clientID << space << channelNr << space << channelMask << space << slotID << space
                << cycle << space << dir << space << reserved << space << strFlags << space
                << CC_Type << space << CC_Data << space << headerCRC << space << name << space
                << payloadLength << space << bufLength << space << data << space << frameCRC << space
                << spyFlag << space << frameLengthNS << endl;

    if ((m_maxFileSize > 0) && (m_fileSize > m_maxFileSize)) {
        if (!rollOver()) {
            return;
        }
    }

}
/************************************************************************************************/
CANBlfLogWritter::CANBlfLogWritter(const QString &fileName, quint32 maxFileSize, quint32 maxBackupFiles, QObject *parent)
    :LogWriter(fileName, maxFileSize, maxBackupFiles, parent) {

}

CANBlfLogWritter::~CANBlfLogWritter() {
    closeFile();
}

void CANBlfLogWritter::closeFile() {
    if (INVALID_HANDLE_VALUE != m_blfFile) {
        BLCloseHandle(m_blfFile);
        m_blfFile = INVALID_HANDLE_VALUE;
    }
}

void CANBlfLogWritter::setHead() {
     m_bSuccess = BLSetApplication(m_blfFile, BL_APPID_UNKNOWN, 1, 0, 0);
     m_bSuccess = m_bSuccess && BLSetWriteOptions(m_blfFile, 6, 0);
     if(m_bSuccess){
          memset(&m_canFrm, 0, sizeof(VBLCANMessage2));
          m_canFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
          m_canFrm.mHeader.mBase.mHeaderSize = sizeof(m_canFrm.mHeader);
          m_canFrm.mHeader.mBase.mHeaderVersion = 1;
          m_canFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_CAN_MESSAGE;
          m_canFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
          m_canFrm.mHeader.mBase.mObjectSize = sizeof(VBLCANMessage2);
          m_canFdFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
          m_canFdFrm.mHeader.mBase.mHeaderSize = sizeof(m_canFdFrm.mHeader);
          m_canFdFrm.mHeader.mBase.mHeaderVersion = 1;
          m_canFdFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_CAN_FD_MESSAGE_64;
          m_canFdFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
          m_canFdFrm.mHeader.mBase.mObjectSize = sizeof(VBLCANFDMessage64);
     }
}
void CANBlfLogWritter::writeFrame(const FrameData &frame) {
//    qInfo() << __func__ << frame.m_bfPtr.data()->isCanFrame();
    if (m_isFirstWrite) {
        if (!openFile()) {
            return;
        }
        m_isFirstWrite = false;
        setHead();
    }
    if (m_bSuccess) {
        if (frame.format == "CAN STD") {
            m_canFrm.mHeader.mObjectTimeStamp = frame.ts.toDouble() * 1000000000;
            quint8 channel =/* XBusFrame::getBusTypeByDescription(frame.chn) +*/ 1;
            m_canFrm.mChannel = channel;
            m_canFrm.mDLC = frame.dataLen.toUShort();
            memcpy(m_canFrm.mData, frame.data.data(), frame.dataLen.toUShort());
            bool ok = false;
            m_canFrm.mID = frame.message_id.toUInt(&ok, 16);
            if (!ok) {
                return;
            }
            quint8 dir = frame.dir == "Rx" ? 0 : 1;
            BYTE flags = CAN_MSG_FLAGS(dir, 0);
            m_canFrm.mFlags = flags;
            m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_canFrm.mHeader.mBase);
        } else {
            m_canFdFrm.mHeader.mObjectTimeStamp = frame.ts.toDouble() * 1000000000;
            quint8 channel =/* XBusFrame::getBusTypeByDescription(frame.chn) +*/ 1;
            m_canFdFrm.mChannel = channel;
            m_canFdFrm.mDLC =/* XBusFrame::dataSize2Dlc(frame.data.size())*/0;
            bool ok = false;
            m_canFdFrm.mID = frame.message_id.toUInt(&ok, 16);
            m_canFdFrm.mFlags = 0x1000;  //indicate the frame is CANFD
            if (!ok) {
                return;
            }
            memcpy(m_canFdFrm.mData, frame.data.data(), frame.data.size());
            m_canFdFrm.mDir = frame.dir == "Rx" ? 0 : 1;
            m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_canFdFrm.mHeader.mBase);
        }
        m_bSuccess = m_bSuccess &&  BLGetFileStatisticsEx(m_blfFile, &fileStatistics);
        if ((m_maxFileSize > 0) && (fileStatistics.mFileSize > m_maxFileSize)) {
            if (!rollOver()) {
                return;
            }
        }
    }
}

/************************************************************************************************/
FlexrayBlfLogWriter::FlexrayBlfLogWriter(const QString &fileName, quint32 maxFileSize, quint32 maxBackupFiles, IProject *p, QObject *parent)
    :LogWriter(fileName, maxFileSize, maxBackupFiles, parent),
     m_pro(p)
{

}

FlexrayBlfLogWriter::~FlexrayBlfLogWriter()
{
    closeFile();
}

void FlexrayBlfLogWriter::closeFile()
{
    if (INVALID_HANDLE_VALUE != m_blfFile) {
        if(BLCloseHandle(m_blfFile)) {
            m_blfFile = INVALID_HANDLE_VALUE;
        } else {
            return;
        }
    }
}

void FlexrayBlfLogWriter::setHead()
{
     m_bSuccess = BLSetApplication(m_blfFile, BL_APPID_UNKNOWN, 1, 0, 0);
     m_bSuccess = m_bSuccess && BLSetWriteOptions(m_blfFile, 6, 0);
     if (m_bSuccess){
          memset(&m_flexrayFrm,0,sizeof(VBLFLEXRAYVFrReceiveMsgEx));
          m_flexrayFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
          m_flexrayFrm.mHeader.mBase.mHeaderSize = sizeof(m_flexrayFrm.mHeader);
          m_flexrayFrm.mHeader.mBase.mHeaderVersion = 1;
          m_flexrayFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_FR_RCVMESSAGE_EX;
          m_flexrayFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
          m_flexrayFrm.mHeader.mBase.mObjectSize = sizeof(VBLFLEXRAYVFrReceiveMsgEx);
     }
}

void FlexrayBlfLogWriter::writeFrame(const FrameData &frame)
{
    if (m_isFirstWrite) {
        if (!openFile()) {
            return;
        }
        m_isFirstWrite = false;
        setHead();
    }
    if (m_bSuccess) {
        m_flexrayFrm.mHeader.mObjectTimeStamp = frame.ts.toDouble() * 1000000000;
        quint8 channelMask = 0;//frame.m_bfPtr->frChannel();
        if (channelMask == 2) {
            channelMask = 1;
        } else if (channelMask == 1) {
            channelMask = 2;
        }
        m_flexrayFrm.mChannelMask = channelMask;
        m_flexrayFrm.mChannel = m_flexrayFrm.mChannelMask;
        m_flexrayFrm.mClusterNo = 0;
        m_flexrayFrm.mVersion = 1;
        bool ok;
        m_flexrayFrm.mFrameId = frame.message_id.toUInt(&ok, 16);
        if (!ok){
            return;
        }
        m_flexrayFrm.mCycle = 0;//frame.m_bfPtr->frCycleCount();
        m_flexrayFrm.mDir = frame.dir == "Rx" ? 0 : 1;
        m_flexrayFrm.mReservedW = 0;
        quint32 flags = 0;
        if (frame.format == "Null Frame") {
            flags |= FLAG_NULL_FRAME;
        }
        flags |= FLAG_DATA_VALID;
        flags |= FLAG_SEPARATE_LOGGING;
        m_flexrayFrm.mData = 5;
        m_flexrayFrm.mHeaderCRC1 = 0;
        m_flexrayFrm.mHeaderCRC2 = 0;
        m_flexrayFrm.mByteCount = frame.dataLen.toUShort();
        m_flexrayFrm.mDataCount = m_flexrayFrm.mByteCount;
        memcpy(m_flexrayFrm.mDataBytes, frame.data.data(), frame.dataLen.toUShort());
        m_flexrayFrm.mFrameCRC = 0;
        m_flexrayFrm.mFrameLengthNS = 0;
        //PDU
        QSharedPointer<XBusFrame> bfPtr = frame.m_bfPtr;

//        ASAM::FIBEX::File *pFibexFile = NULL;
//        if ((pFibexFile = DataBaseManager::Instance()->getFibexHandler(bfPtr->bus())) == NULL)
//            return;
//        ASAM::FIBEX::FBChannel *fbChannel = pFibexFile->fibex()->m_channels.values().at(0);
//        ASAM::FIBEX::FBFrame *fbFrame = fbChannel->m_frames[FibexFrameKey(bfPtr->id(), bfPtr->frOffset(), bfPtr->frRepetition())];

//        if (fbFrame && !(fbFrame->m_pdus.empty())) {
            quint32 PDUFlag = flags;
            PDUFlag |= FLAG_PDU_EVENT;
            PDUFlag |= FLAG_PDU_VALID;
            PDUFlag &= ~FLAG_SEPARATE_LOGGING;
        m_flexrayFrm.mFrameFlags = PDUFlag;
        m_flexrayFrm.mFrameId1 = frame.message_id.toUInt(&ok, 16);
        m_flexrayFrm.mPDUOffset = 0;
        m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_flexrayFrm.mHeader.mBase);
//        }
        m_flexrayFrm.mFrameFlags = flags;
        m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_flexrayFrm.mHeader.mBase);
        m_bSuccess = m_bSuccess &&  BLGetFileStatisticsEx(m_blfFile, &fileStatistics);
        if ((m_maxFileSize > 0) && (fileStatistics.mFileSize > m_maxFileSize)) {
            if (!rollOver()) {
                return;
            }
        }
    }
}


BlfLogWritter::BlfLogWritter(const QString &fileName, quint32 maxFileSize, quint32 maxBackupFiles, QObject *parent)
    :LogWriter(fileName, maxFileSize, maxBackupFiles, parent)
{

}

BlfLogWritter::~BlfLogWritter()
{
    closeFile();
}

void BlfLogWritter::writeFrame(const FrameData &frame)
{
    if (m_isFirstWrite) {
        if (!openFile()) {
            return;
        }
        m_isFirstWrite = false;
        setHead();
    }
    if (m_bSuccess) {
        if (!frame.m_bfPtr.isNull() /*&& frame.m_bfPtr.data()->isFlexRayFrame()*/) {
            m_flexrayFrm.mHeader.mObjectTimeStamp = frame.ts.toDouble() * 1000000000;
            quint8 channelMask = 0;//frame.m_bfPtr->frChannel();
            if (channelMask == 2) {
                channelMask = 1;
            } else if (channelMask == 1) {
                channelMask = 2;
            }
            m_flexrayFrm.mChannelMask = channelMask;
            m_flexrayFrm.mChannel = m_flexrayFrm.mChannelMask;
            m_flexrayFrm.mClusterNo = 0;
            m_flexrayFrm.mVersion = 1;
            bool ok;
            m_flexrayFrm.mFrameId = frame.message_id.toUInt(&ok, 16);
            if (!ok){
                return;
            }
            m_flexrayFrm.mCycle = 0;//frame.m_bfPtr->frCycleCount();
            m_flexrayFrm.mDir = frame.dir == "Rx" ? 0 : 1;
            m_flexrayFrm.mReservedW = 0;
            quint32 flags = 0;
            if (frame.format == "Null Frame") {
                flags |= FLAG_NULL_FRAME;
            }
            flags |= FLAG_DATA_VALID;
            flags |= FLAG_SEPARATE_LOGGING;
            m_flexrayFrm.mData = 5;
            m_flexrayFrm.mHeaderCRC1 = 0;
            m_flexrayFrm.mHeaderCRC2 = 0;
            m_flexrayFrm.mByteCount = frame.dataLen.toUShort();
            m_flexrayFrm.mDataCount = m_flexrayFrm.mByteCount;
            memcpy(m_flexrayFrm.mDataBytes, frame.data.data(), frame.dataLen.toUShort());
            m_flexrayFrm.mFrameCRC = 0;
            m_flexrayFrm.mFrameLengthNS = 0;
            //PDU
            QSharedPointer<XBusFrame> bfPtr = frame.m_bfPtr;

    //        ASAM::FIBEX::File *pFibexFile = NULL;
    //        if ((pFibexFile = DataBaseManager::Instance()->getFibexHandler(bfPtr->bus())) == NULL)
    //            return;
    //        ASAM::FIBEX::FBChannel *fbChannel = pFibexFile->fibex()->m_channels.values().at(0);
    //        ASAM::FIBEX::FBFrame *fbFrame = fbChannel->m_frames[FibexFrameKey(bfPtr->id(), bfPtr->frOffset(), bfPtr->frRepetition())];

    //        if (fbFrame && !(fbFrame->m_pdus.empty())) {
                quint32 PDUFlag = flags;
                PDUFlag |= FLAG_PDU_EVENT;
                PDUFlag |= FLAG_PDU_VALID;
                PDUFlag &= ~FLAG_SEPARATE_LOGGING;
            m_flexrayFrm.mFrameFlags = PDUFlag;
            m_flexrayFrm.mFrameId1 = frame.message_id.toUInt(&ok, 16);
            m_flexrayFrm.mPDUOffset = 0;
            m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_flexrayFrm.mHeader.mBase);
    //        }
            m_flexrayFrm.mFrameFlags = flags;
            m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_flexrayFrm.mHeader.mBase);
        } else if (!frame.m_bfPtr.isNull() /*&& frame.m_bfPtr.data()->isCanFrame()*/) {
            if (frame.format == "CAN STD") {
                m_canFrm.mHeader.mObjectTimeStamp = frame.ts.toDouble() * 1000000000;
                quint8 channel = 0;//XBusFrame::getBusTypeByDescription(frame.chn) + 1;
                m_canFrm.mChannel = channel;
                m_canFrm.mDLC = frame.dataLen.toUShort();
                memcpy(m_canFrm.mData, frame.data.data(), frame.dataLen.toUShort());
                bool ok = false;
                m_canFrm.mID = frame.message_id.toUInt(&ok, 16);
                if (!ok) {
                    return;
                }
                quint8 dir = frame.dir == "Rx" ? 0 : 1;
                BYTE flags = CAN_MSG_FLAGS(dir, 0);
                m_canFrm.mFlags = flags;
                m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_canFrm.mHeader.mBase);
            } else {
                m_canFdFrm.mHeader.mObjectTimeStamp = frame.ts.toDouble() * 1000000000;
                quint8 channel = 0;//XBusFrame::getBusTypeByDescription(frame.chn) + 1;
                m_canFdFrm.mChannel = channel;
                m_canFdFrm.mDLC = 0;//XBusFrame::dataSize2Dlc(frame.data.size());
                bool ok = false;
                m_canFdFrm.mID = frame.message_id.toUInt(&ok, 16);
                m_canFdFrm.mFlags = 0x1000;  //indicate the frame is CANFD
                if (!ok) {
                    return;
                }
                memcpy(m_canFdFrm.mData, frame.data.data(), frame.data.size());
                m_canFdFrm.mDir = frame.dir == "Rx" ? 0 : 1;
                m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_canFdFrm.mHeader.mBase);
            }
        }
        m_bSuccess = m_bSuccess &&  BLGetFileStatisticsEx(m_blfFile, &fileStatistics);
        if ((m_maxFileSize > 0) && (fileStatistics.mFileSize > m_maxFileSize)) {
            if (!rollOver()) {
                return;
            }
        }
    }
}

void BlfLogWritter::setHead()
{
    m_bSuccess = BLSetApplication(m_blfFile, BL_APPID_UNKNOWN, 1, 0, 0);
    m_bSuccess = m_bSuccess && BLSetWriteOptions(m_blfFile, 6, 0);
    if(m_bSuccess){
        // CAN HEAD
        memset(&m_canFrm, 0, sizeof(VBLCANMessage2));
        m_canFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
        m_canFrm.mHeader.mBase.mHeaderSize = sizeof(m_canFrm.mHeader);
        m_canFrm.mHeader.mBase.mHeaderVersion = 1;
        m_canFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_CAN_MESSAGE;
        m_canFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
        m_canFrm.mHeader.mBase.mObjectSize = sizeof(VBLCANMessage2);
        m_canFdFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
        m_canFdFrm.mHeader.mBase.mHeaderSize = sizeof(m_canFrm.mHeader);
        m_canFdFrm.mHeader.mBase.mHeaderVersion = 1;
        m_canFdFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_CAN_FD_MESSAGE_64;
        m_canFdFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
        m_canFdFrm.mHeader.mBase.mObjectSize = sizeof(VBLCANFDMessage64);

        // Flexray HEAD
        memset(&m_flexrayFrm, 0, sizeof(VBLFLEXRAYVFrReceiveMsgEx));
        m_flexrayFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
        m_flexrayFrm.mHeader.mBase.mHeaderSize = sizeof(m_flexrayFrm.mHeader);
        m_flexrayFrm.mHeader.mBase.mHeaderVersion = 1;
        m_flexrayFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_FR_RCVMESSAGE_EX;
        m_flexrayFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
        m_flexrayFrm.mHeader.mBase.mObjectSize = sizeof(VBLFLEXRAYVFrReceiveMsgEx);
    }
}

void BlfLogWritter::closeFile()
{
    if (INVALID_HANDLE_VALUE != m_blfFile) {
        BLCloseHandle(m_blfFile);
        m_blfFile = INVALID_HANDLE_VALUE;
    }
}
