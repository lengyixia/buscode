#include "blflogwritter.h"
#include "logformat.h"


#include <QDebug>
#include <QTextCodec>
#include <QFile>

#include "conversion.h"

static VBLFileStatisticsEx fileStatistics = { sizeof(VBLFileStatisticsEx) };
static quint32 MaxFileSize = 100 * 1024 * 1024;

BlfLogWritter::BlfLogWritter(const QString &fileName,int maxLogFileNumber,int maxLogFileSize,QObject *parent)
    : QObject(parent)
    , m_fileName(fileName)
    , m_maxLogFileNumber(maxLogFileNumber)
    , m_maxLogFileSize(maxLogFileSize*1024*1024)
{
}

BlfLogWritter::~BlfLogWritter()
{
    closeFile();
}

bool BlfLogWritter::appendNewFrame(const std::shared_ptr<BusDataFrame> &frame)
{
    if(!m_bSuccess)
    {
        closeFile();
        return false;
    }

    if(m_blfFile == INVALID_HANDLE_VALUE)
    {
        if(!openFile()) return false;
        if(!setCurrentTime(frame->currentTime))
        {
            closeFile();
            return false;
        }
        m_firstTime = frame->absolutTime;
    }

    QStringList list = frame->vChnName.split("-");
    if(list.size()!=2) return false;
    int chnIdx = list[1].toInt();

    if(frame->rxMsg->protocol == BusCAN) writeCanFrame(frame,chnIdx);
    else if(frame->rxMsg->protocol == BusLIN) writeLinFrame(frame,chnIdx);
    else if(frame->rxMsg->protocol == BusFLEXRAY) writeFxrFrame(frame,chnIdx);
    else return true;

    m_bSuccess = m_bSuccess && BLGetFileStatisticsEx(m_blfFile, &fileStatistics);
    if(fileStatistics.mFileSize > m_maxLogFileSize)
    {
        closeFile();
    }
    return true;
}

bool BlfLogWritter::initCanHead()
{
    m_bSuccess = BLSetApplication(m_blfFile, BL_APPID_UNKNOWN, 1, 0, 0);
    m_bSuccess = m_bSuccess && BLSetWriteOptions(m_blfFile, 6, 0);
    if(!m_bSuccess) return false;

    //can
    memset(&m_canFrm, 0, sizeof(VBLCANMessage1));
    m_canFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
    m_canFrm.mHeader.mBase.mHeaderSize = sizeof(m_canFrm.mHeader);
    m_canFrm.mHeader.mBase.mHeaderVersion = 1;
    m_canFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_CAN_MESSAGE;
    m_canFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
    m_canFrm.mHeader.mBase.mObjectSize = sizeof(VBLCANMessage1);
    memset(&m_canFdFrm, 0, sizeof(VBLCANFDMessage64_1));
    m_canFdFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
    m_canFdFrm.mHeader.mBase.mHeaderSize = sizeof(m_canFrm.mHeader);
    m_canFdFrm.mHeader.mBase.mHeaderVersion = 1;
    m_canFdFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_CAN_FD_MESSAGE_64;
    m_canFdFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
    m_canFdFrm.mHeader.mBase.mObjectSize = sizeof(VBLCANFDMessage64_1);
    //can error
    memset(&m_canErrFrm, 0, sizeof(VBLCANErrorFrameExt));
    m_canErrFrm.mHeader.mBase.mSignature=BL_OBJ_SIGNATURE;
    m_canErrFrm.mHeader.mBase.mHeaderSize=sizeof(VBLObjectHeader);
    m_canErrFrm.mHeader.mBase.mHeaderVersion=1;
    m_canErrFrm.mHeader.mBase.mObjectType=BL_OBJ_TYPE_CAN_ERROR_EXT;
    m_canErrFrm.mHeader.mObjectFlags=BL_OBJ_FLAG_TIME_ONE_NANS;
    m_canErrFrm.mHeader.mObjectVersion=1;
    m_canErrFrm.mHeader.mBase.mObjectSize=sizeof(VBLCANErrorFrameExt);

    //CAN FD Error
    memset(&m_canFdErrFrm, 0, sizeof(VBLCANFDErrorFrame64));
    m_canFdErrFrm.mHeader.mBase.mSignature=BL_OBJ_SIGNATURE;
    m_canFdErrFrm.mHeader.mBase.mHeaderSize=sizeof(VBLObjectHeader);
    m_canFdErrFrm.mHeader.mBase.mHeaderVersion=1;
    m_canFdErrFrm.mHeader.mBase.mObjectType=BL_OBJ_TYPE_CAN_FD_ERROR_64;
    m_canFdErrFrm.mHeader.mObjectFlags=BL_OBJ_FLAG_TIME_ONE_NANS;
    m_canFdErrFrm.mHeader.mObjectVersion=1;
    m_canFdErrFrm.mHeader.mBase.mObjectSize=sizeof(VBLCANFDErrorFrame64);

    //lin
    memset(&m_linFrm,0,sizeof(VBLLINMessage2));
    m_linFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
    m_linFrm.mHeader.mBase.mHeaderSize = sizeof(m_linFrm.mHeader);
    m_linFrm.mHeader.mBase.mHeaderVersion = 1;
    m_linFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_LIN_MESSAGE2;
    m_linFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
    m_linFrm.mHeader.mBase.mObjectSize = sizeof(VBLLINMessage2);

    //Lin Error
    memset(&m_LinRecvErrFrm,0,sizeof(VBLLINReceiveError_t));
    m_LinRecvErrFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
    m_LinRecvErrFrm.mHeader.mBase.mHeaderSize = sizeof(m_LinRecvErrFrm.mHeader);
    m_LinRecvErrFrm.mHeader.mBase.mHeaderVersion = 1;
    m_LinRecvErrFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_LIN_RCV_ERROR;
    m_LinRecvErrFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
    m_LinRecvErrFrm.mHeader.mBase.mObjectSize = sizeof(VBLLINReceiveError_t);

    memset(&m_LinSendErrFrm,0,sizeof(VBLLINSendError_t));
    m_LinSendErrFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
    m_LinSendErrFrm.mHeader.mBase.mHeaderSize = sizeof(m_LinSendErrFrm.mHeader);
    m_LinSendErrFrm.mHeader.mBase.mHeaderVersion = 1;
    m_LinSendErrFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_LIN_SND_ERROR;
    m_LinSendErrFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
    m_LinSendErrFrm.mHeader.mBase.mObjectSize = sizeof(VBLLINSendError_t);
    //fxr
    memset(&m_fxrFrm,0,sizeof(VBLFLEXRAYVFrReceiveMsgEx));
    m_fxrFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
    m_fxrFrm.mHeader.mBase.mHeaderSize = sizeof(m_fxrFrm.mHeader);
    m_fxrFrm.mHeader.mBase.mHeaderVersion = 1;
    m_fxrFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_FR_RCVMESSAGE_EX;
    m_fxrFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
    m_fxrFrm.mHeader.mBase.mObjectSize = sizeof(VBLFLEXRAYVFrReceiveMsgEx);

    return true;
}

//blf可以给日志设置一个开始的时间，方便replay和logView使用
//但该时间只能精确到毫秒
bool BlfLogWritter::setCurrentTime(qint64 startTime)
{
    /// @date: 2024.02.29 change by jyq
    /// @brief:blf设定绝对时间
    // 获取第一帧的时间
    QDateTime currentDateTime = QDateTime::fromMSecsSinceEpoch(startTime/1000);
    SYSTEMTIME sysTime;

    sysTime.wYear = currentDateTime.date().year();
    sysTime.wMonth = currentDateTime.date().month();
    sysTime.wDayOfWeek = currentDateTime.date().dayOfWeek();
    sysTime.wDay = currentDateTime.date().day();

    sysTime.wHour = currentDateTime.time().hour();

    sysTime.wMinute = currentDateTime.time().minute();
    sysTime.wSecond = currentDateTime.time().second();
    sysTime.wMilliseconds = currentDateTime.time().msec();
    bool succ = BLSetMeasurementStartTime(m_blfFile,&sysTime);

    return succ;
}

bool BlfLogWritter::openFile()
{
    QString fileName = m_fileName;
    if(m_curLogFileNumber != 0)
    {
        fileName.insert(fileName.size()-4,QString("_%1").arg(m_curLogFileNumber));
    }
    m_curLogFileNumber = (m_curLogFileNumber + 1) % m_maxLogFileNumber;

    if(QFile::exists(fileName) && !QFile::remove(fileName)) return false;
    QTextCodec *code = QTextCodec::codecForName("GB2312");
    m_blfFile = BLCreateFile(code->fromUnicode(fileName).data(), GENERIC_WRITE);
    if(INVALID_HANDLE_VALUE == m_blfFile) return false;

    if(!initCanHead())
    {
        closeFile();
        return false;
    }

    return true;
}

void BlfLogWritter::closeFile()
{
    if (INVALID_HANDLE_VALUE != m_blfFile) {
        BLCloseHandle(m_blfFile);
        m_blfFile = INVALID_HANDLE_VALUE;
    }
}

void BlfLogWritter::writeCanFrame(const std::shared_ptr<BusDataFrame> &frame,int chnIdx)
{
    /// @date: 2025.10.22 change by mahg
    /// @brief:添加CAN 错误标识写入功能
    if(frame->rxMsg->m_errCode.errCode.codeNumber)//帧有错误
    {
        if(frame->rxMsg->option.CanOption.option & 0x80)//canfd
        {
            //如果该帧的时间小于第一帧的时间，说明当前是多个设备再收发数据，直接记为0即可
            //写入blf日志进行存储的时间单位为纳秒，BusDataFrame中存储的项目时间为微秒，需要转换
            m_canFdErrFrm.mHeader.mObjectTimeStamp = (frame->absolutTime >= m_firstTime) ? (frame->absolutTime - m_firstTime) * 1000 : 0;
            m_canFdErrFrm.mChannel = chnIdx;
            m_canFdErrFrm.mDLC = dataSize2Dlc(frame->rxMsg->dataLeng);
            m_canFdErrFrm.mID = frame->getId();
            m_canFdErrFrm.mFlags = frame->rxMsg->isTx;
            m_canFdErrFrm.mExtFlags = frame->rxMsg->option.CanOption.option;
            m_canFdErrFrm.mErrorCodeExt = frame->rxMsg->m_errCode.errCode.codeNumber;  //indicate the frame is CANFD
            memcpy(m_canFdErrFrm.mData, frame->rxMsg->data.normalLenData, frame->rxMsg->dataLeng);
            m_canFdErrFrm.reserved1 = frame->rxMsg->isTx ? 1 : 0;
            m_canFdErrFrm.mBtrCfgArb = (frame->rxMsg->option.CanOption.option & 0x40) ? 1 : 0;//是否启用brs
            m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_canFdErrFrm.mHeader.mBase);
        }
        else//canstd
        {
            m_canErrFrm.mHeader.mObjectTimeStamp = (frame->absolutTime >= m_firstTime) ? (frame->absolutTime - m_firstTime) * 1000 : 0;
            m_canErrFrm.mChannel = chnIdx;
            m_canErrFrm.mDLC = dataSize2Dlc(frame->rxMsg->dataLeng);
            m_canErrFrm.mID = frame->getId();
            m_canErrFrm.mFlags =  frame->rxMsg->isTx;
            m_canErrFrm.mFlagsExt =  frame->rxMsg->m_errCode.errCode.codeNumber;
            memcpy(m_canErrFrm.mData, frame->rxMsg->data.normalLenData, frame->rxMsg->dataLeng);
            m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_canErrFrm.mHeader.mBase);
        }
        return;
    }

    if(frame->rxMsg->option.CanOption.option & 0x80)//canfd
    {
        //如果该帧的时间小于第一帧的时间，说明当前是多个设备再收发数据，直接记为0即可
        //写入blf日志进行存储的时间单位为纳秒，BusDataFrame中存储的项目时间为微秒，需要转换
        m_canFdFrm.mHeader.mObjectTimeStamp = (frame->absolutTime >= m_firstTime) ? (frame->absolutTime - m_firstTime) * 1000 : 0;
        m_canFdFrm.mChannel = chnIdx;
        m_canFdFrm.mDLC = dataSize2Dlc(frame->rxMsg->dataLeng);
        m_canFdFrm.mID = frame->getId();
        m_canFdFrm.mFlags = 0x1000;  //indicate the frame is CANFD
        memcpy(m_canFdFrm.mData, frame->rxMsg->data.normalLenData, frame->rxMsg->dataLeng);
        m_canFdFrm.mDir = frame->rxMsg->isTx ? 1 : 0;
        m_canFdFrm.mBtrCfgArb = (frame->rxMsg->option.CanOption.option & 0x40) ? 1 : 0;//是否启用brs
        m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_canFdFrm.mHeader.mBase);
    }
    else//canstd
    {
        m_canFrm.mHeader.mObjectTimeStamp = (frame->absolutTime >= m_firstTime) ? (frame->absolutTime - m_firstTime) * 1000 : 0;;
        m_canFrm.mChannel = chnIdx;
        m_canFrm.mDLC = frame->rxMsg->dataLeng;
        memcpy(m_canFrm.mData, frame->rxMsg->data.normalLenData, m_canFrm.mDLC);
        m_canFrm.mID = frame->getId();
        quint8 dir = frame->rxMsg->isTx ? 1 : 0;
        m_canFrm.mFlags = CAN_MSG_FLAGS(dir, 0);
        m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_canFrm.mHeader.mBase);
    }
}

void BlfLogWritter::writeLinFrame(const std::shared_ptr<BusDataFrame> &frame, int chnIdx)
{
    if(frame->rxMsg->m_errCode.errCode.codeNumber)//帧有错误
    {
        if(frame->rxMsg->isTx){
            m_LinSendErrFrm.mChannel=chnIdx;
            m_LinSendErrFrm.mHeader.mObjectTimeStamp = (frame->absolutTime >= m_firstTime) ? (frame->absolutTime - m_firstTime) * 1000 : 0;;
            m_LinSendErrFrm.mDLC = frame->rxMsg->dataLeng;
            m_LinSendErrFrm.mID = frame->rxMsg->m_Id.linId.linId;
            m_LinSendErrFrm.mFSMState = frame->rxMsg->m_errCode.errCode.codeNumber;
            m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_LinSendErrFrm.mHeader.mBase);
        }
        else
        {
            m_LinRecvErrFrm.mChannel=chnIdx;
            m_LinRecvErrFrm.mHeader.mObjectTimeStamp = (frame->absolutTime >= m_firstTime) ? (frame->absolutTime - m_firstTime) * 1000 : 0;;
            m_LinRecvErrFrm.mDLC = frame->rxMsg->dataLeng;
            m_LinRecvErrFrm.mID = frame->rxMsg->m_Id.linId.linId;
            m_LinRecvErrFrm.mFSMState = frame->rxMsg->m_errCode.errCode.codeNumber;
            m_LinRecvErrFrm.mShortError = frame->rxMsg->m_errCode.errCode.codeNumber;
            m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_LinRecvErrFrm.mHeader.mBase);
        }

        return;
    }
    m_linFrm.mLinTimestampEvent.mLinMsgDescrEvent.mID = frame->rxMsg->m_Id.linId.linId;
    m_linFrm.mHeader.mObjectTimeStamp = (frame->absolutTime >= m_firstTime) ? (frame->absolutTime - m_firstTime) * 1000 : 0;;
    //qInfo() << "lin time : "<< m_linFrm.mHeader.mObjectTimeStamp;
    m_linFrm.mDir = frame->rxMsg->isTx ? 1 : 0;
    m_linFrm.mLinTimestampEvent.mLinMsgDescrEvent.mDLC = frame->rxMsg->dataLeng;
    memcpy(m_linFrm.mData,frame->rxMsg->data.normalLenData,frame->rxMsg->dataLeng);
    m_linFrm.mLinTimestampEvent.mLinMsgDescrEvent.mLinSynchFieldEvent.mLinBusEvent.mChannel = chnIdx;
    m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_linFrm.mHeader.mBase);
}

void BlfLogWritter::writeFxrFrame(const std::shared_ptr<BusDataFrame> &frame,int chnIdx)
{
    m_fxrFrm.mHeader.mObjectTimeStamp = (frame->absolutTime >= m_firstTime) ? (frame->absolutTime - m_firstTime) * 1000 : 0;;
    m_fxrFrm.mChannelMask = chnIdx;
    m_fxrFrm.mChannel = m_fxrFrm.mChannelMask;
    m_fxrFrm.mClusterNo = 0;
    m_fxrFrm.mVersion = 2;
    m_fxrFrm.mFrameId = frame->rxMsg->m_Id.flexrayId.slotId;
    m_fxrFrm.mCycle = frame->rxMsg->option.FrOption.cycleCount;
    m_fxrFrm.mDir = frame->rxMsg->isTx ? 1 : 0;
    m_fxrFrm.mReservedW = 0;
    m_fxrFrm.mData = 5;
    m_fxrFrm.mHeaderCRC1 = 0;
    m_fxrFrm.mHeaderCRC2 = 0;
    m_fxrFrm.mByteCount = frame->rxMsg->dataLeng;
    m_fxrFrm.mDataCount = m_fxrFrm.mByteCount;
    memcpy(m_fxrFrm.mDataBytes,frame->rxMsg->data.normalLenData,frame->rxMsg->dataLeng);
    m_fxrFrm.mFrameCRC = 0;
    m_fxrFrm.mFrameLengthNS = 0;

    quint32 flag = 0;
    flag |= FLAG_DATA_VALID;
    flag |= FLAG_SEPARATE_LOGGING;
    quint32 pduFlag = flag;
    pduFlag |= FLAG_PDU_EVENT;
    pduFlag |= FLAG_PDU_VALID;
    pduFlag &= ~FLAG_SEPARATE_LOGGING;
    m_fxrFrm.mFrameFlags = pduFlag;
    m_fxrFrm.mFrameId1 = frame->rxMsg->m_Id.flexrayId.slotId;
    m_fxrFrm.mPDUOffset = 0;
    m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile,&m_fxrFrm.mHeader.mBase);

    m_fxrFrm.mFrameFlags = flag;
    m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile,&m_fxrFrm.mHeader.mBase);
}

AscLogWritter::AscLogWritter(const QString &fileName, int maxLogFileNumber, int maxLogFileSize, QObject *parent)
    : QObject(parent)
    , m_fileName(fileName)
    , m_maxLogFileNumber(maxLogFileNumber)
    , m_maxLogFileSize(maxLogFileSize*1024*1024)
    , m_mode(QIODevice::WriteOnly | QIODevice::Text)
    , m_stream(new QTextStream)
{

    DLCMap.insert(1,"1");
    DLCMap.insert(2,"2");
    DLCMap.insert(3,"3");
    DLCMap.insert(4,"4");
    DLCMap.insert(5,"5");
    DLCMap.insert(6,"6");
    DLCMap.insert(7,"7");
    DLCMap.insert(8,"8");
    DLCMap.insert(12,"9");
    DLCMap.insert(16,"a");
    DLCMap.insert(20,"b");
    DLCMap.insert(24,"c");
    DLCMap.insert(32,"d");
    DLCMap.insert(48,"e");
    DLCMap.insert(64,"f");
}

AscLogWritter::~AscLogWritter()
{
    closeFile();
    if (m_stream) {
        delete m_stream;
        m_stream = nullptr;
    }
}

bool AscLogWritter::appendNewFrame(const std::shared_ptr<BusDataFrame> &frame)
{
//    if(!m_bSuccess)
//    {
//        closeFile();
//        return false;
//    }
    if (m_isFirstWrite) {
        openFile();
        m_stream->setDevice(m_file);
        if(m_file){
            m_isFirstWrite = false;
            m_firstTime = frame->currentTime;
            if(frame->rxMsg->protocol == BusCAN || frame->rxMsg->protocol == BusLIN)
                writeHead(0);
            else
                writeHead(1);
        }else
            return false;
    }
    QStringList list = frame->vChnName.split("-");
    if(list.size()!=2) return false;
    int chnIdx = list[1].toInt();

    if(frame->rxMsg->protocol == BusCAN) writeCanFrame(frame,chnIdx);
    else if(frame->rxMsg->protocol == BusLIN) writeLinFrame(frame,chnIdx);
    else if(frame->rxMsg->protocol == BusFLEXRAY) writeFxrFrame(frame,chnIdx);
    else return true;

    //如果文件大小 m_fileSize 超过了设置的最大文件大小，
    if(m_file->size() > m_maxLogFileSize)
    {
        closeFile();
    }

    return true;
}

void AscLogWritter::closeFile()
{
    if (m_file && m_file->isOpen()) {
        writeTail();
        m_stream->flush();
        m_file->close();
        delete m_file;
        m_file = nullptr;
    }

    m_isFirstWrite = true;
    m_firstTime = 0;
}

bool AscLogWritter::openFile()
{
    QString fileName = m_fileName;
    if(m_curLogFileNumber != 0)
    {
        fileName.insert(fileName.size()-4,QString("_%1").arg(m_curLogFileNumber));
    }
    m_curLogFileNumber = (m_curLogFileNumber + 1) % m_maxLogFileNumber;

    if(QFile::exists(fileName) && !QFile::remove(fileName))
    {
        qInfo() << "test ";
        return false;
    }
    qInfo() << "filename : "<<m_fileName;

    m_file = new QFile(fileName);
    qInfo() << "filename : "<<fileName;
    if (!m_file->open(m_mode)) {
        return false;
    }

    return true;
}

bool AscLogWritter::rollOver()
{
    closeFile();
    m_fileSize = 0;
    m_isFirstWrite = true;
    if (m_curFileIndex >= m_maxBackupFiles) {
        m_curFileIndex = 0;
        return false;
    } else {
        ++m_curFileIndex;
        return true;
    }
}

void AscLogWritter::writeCanFrame(const std::shared_ptr<BusDataFrame> &frame, int chnIdx)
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
    QString trs_ts = QString("%1.%2").arg((frame->currentTime - m_firstTime)/1000000).arg((frame->currentTime - m_firstTime)%1000000,6,10,QChar('0'));
//    QString msgId = QString::number(frame->getIdStr().toUInt(nullptr, 16), 16);
    QString msgId;
    m_stream->setFieldAlignment(QTextStream::AlignRight);
    writeSpace();
    writeWithFieldWidth(m_timeStampFieldWidth, trs_ts);
    writeSpace();

    QByteArray byteArray = QByteArray::fromRawData(reinterpret_cast<const char*>(frame->rxMsg->data.normalLenData), frame->rxMsg->dataLeng);
//    QString msgData = formatByteArray(&byteArray);
    QString msgData;
    if (frame->rxMsg->option.CanOption.option & 0x80) {
        //QString msgId;
        msgId = QString::number(frame->getIdStr().toUInt(nullptr, 16), 16);
        QString SymbolicName = "1";  //暂时没明白什么意思
        QString BRS = (frame->rxMsg->option.CanOption.option & 0x40) ? "1" : "0";
        QString ESI = "0";
        QString DLC = DLCMap.value(frame->rxMsg->dataLeng);
        QString DateLength = QString::number(frame->rxMsg->dataLeng);

        m_stream->setFieldAlignment(QTextStream::AlignLeft);
        writeWithFieldWidth(m_canFdBusFieldWidth, m_canFdBusFormat);
        writeSpace();

        writeWithFieldWidth(m_channelFieldWidth, QString::number(chnIdx));
        writeSpace();

        QString TxoRx = frame->rxMsg->isTx ? "Tx" : "Rx";
        writeWithFieldWidth(m_dirFieldWidth, TxoRx);
        writeSpace();

        m_stream->setFieldAlignment(QTextStream::AlignRight);

        writeWithFieldWidth(m_canFdMsgIdFieldWidth, msgId);
        writeSpace();
        writeSpace();

//        m_stream->setFieldAlignment(QTextStream::AlignLeft);
//        writeWithFieldWidth(m_symbolicNameFieldWidth, SymbolicName);
//        writeSpace();

        writeWithFieldWidth(m_canFdBRSFieldWidth, BRS);
        writeSpace();

        writeWithFieldWidth(m_canFdESIFieldWidth, ESI);
        writeSpace();

        writeWithFieldWidth(m_canFdDLCFieldWidth, DLC);
        writeSpace();

        m_stream->setFieldAlignment(QTextStream::AlignRight);
        writeWithFieldWidth(m_canFdDataLenFieldWidth, DateLength);

        msgData = formatByteArray(&byteArray);
    } else {
        msgId = QString::number(frame->getId());
        //f.chn "CAN 1" or "CAN 2"
        // CAN 1 -> 1
        // CAN 2 -> 2
        m_stream->setFieldAlignment(QTextStream::AlignLeft);
        writeWithFieldWidth(m_channelFieldWidth, QString::number(chnIdx));
        writeSpace();
        writeSpace();

        m_stream->setFieldAlignment(QTextStream::AlignLeft);
        writeWithFieldWidth(m_stdMsgIdFieldWidth, msgId);
        writeSpace();

        QString TxoRx = frame->rxMsg->isTx ? "Tx" : "Rx";
        writeWithFieldWidth(m_dirFieldWidth, TxoRx);
        writeSpace();
        writeSpace();
        writeSpace();
        writeWithFieldWidth(m_stdDFieldWidth, "D");
        writeSpace();
        QString DateLength = QString::number(dataSize2Dlc(frame->rxMsg->dataLeng), 16);
        writeWithFieldWidth(m_stdDataLenFieldWidth, DateLength);

        msgData = formatArray(&byteArray);
    }
    writeSpace();

    m_stream->setFieldAlignment(QTextStream::AlignLeft);
    writeWithFieldWidth(msgData.size(), msgData);
    if(frame->rxMsg->option.CanOption.option & 0x80) {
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

void AscLogWritter::writeLinFrame(const std::shared_ptr<BusDataFrame> &, int)
{
    //lin的asc格式暂未做，网上来看暂未找到lin的asc格式资料
    return;
}

void AscLogWritter::writeFxrFrame(const std::shared_ptr<BusDataFrame> &frame, int chnIdx)
{
    QString space = " ";

    QString timeStamp = QString("%1.%2").arg((frame->currentTime - m_firstTime)/1000000).arg((frame->currentTime - m_firstTime)%1000000,6,10,QChar('0'));
    qInfo() << "timestamp : "<< timeStamp;
    QString eventType = "RMSG";
    QString busType = "Fr";
    quint32 channelMask = chnIdx;

//    //in xbusframe 1 means channelB, 2 means channelA.....
//    if (channelMask == 2) {
//        channelMask = 1;
//    } else if (channelMask == 1) {
//        channelMask = 2;
//    }

    quint32 channelNr = 1;
    quint32 clusterNr = 0;
    quint32 clientID = 0;
    QString slotID = QString::number(frame->rxMsg->m_Id.flexrayId.slotId,16);
    QString cycle = QString::number(frame->rxMsg->option.FrOption.cycleCount);
    QString dir = frame->rxMsg->isTx ? "Tx" : "Rx";
    quint32 reserved = 0;
    quint32 flags = 0;
    flags |= FLAG_DATA_VALID;
    flags |= FLAG_SEPARATE_LOGGING;
    QString strFlags = QString::number(flags, 16);
    quint32 CC_Type = 0;
    quint32 CC_Data = 0;
    quint32 headerCRC = 0;
    QString name = "x";
    QString payloadLength = QString::number(frame->rxMsg->dataLeng,16);
    QString bufLength = payloadLength;
    QByteArray data = QByteArray::fromRawData(reinterpret_cast<const char*>(frame->rxMsg->data.normalLenData), frame->rxMsg->dataLeng);
    QString msgData = formatByteArray(&data);

    quint32 frameCRC = 0;
    quint32 spyFlag = 0;
    quint32 frameLengthNS = 0;

    //11 means all temporarily fixed fileds size(because we don't need them now, maybe change in the future)
    //22 means 22 blanks size
    quint32 oneLineSize = timeStamp.size() + busType.size() + eventType.size() + 11 + slotID.size()
                + cycle.size() + dir.size() + strFlags.size() + payloadLength.size() + bufLength.size()
                + msgData.size() + 22;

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
                    << payloadLength << space << bufLength << space << msgData << space << frameCRC << space
                    << spyFlag << space << frameLengthNS << space << "0" << endl;

        m_fileSize += oneLineSize;

    }

    (*m_stream) << timeStamp << space << busType << space << eventType << space << clusterNr << space
                << clientID << space << channelNr << space << channelMask << space << slotID << space
                << cycle << space << dir << space << reserved << space << strFlags << space
                << CC_Type << space << CC_Data << space << headerCRC << space << name << space
                << payloadLength << space << bufLength << space << msgData << space << frameCRC << space
                << spyFlag << space << frameLengthNS << endl;
}

QString AscLogWritter::formatHexNumber(uint64_t input)
{
    if (input < 256)
        return QString::number(input, 16).toUpper().rightJustified(2,'0');
    if (input < 65536)
        return QString::number(input, 16).toUpper().rightJustified(4,'0');
    if (input < 4294967296)
        return QString::number(input, 16).toUpper().rightJustified(8,'0');
    return QString::number(input, 16).toUpper().rightJustified(16,'0');
}

QString AscLogWritter::formatByteArray(const QByteArray *pba)
{
    QString tempStr;

    for (int i = 0; i < pba->count(); i++)
    {
        tempStr.append(formatHexNumber(pba->at(i)&0xFF));
        if (i < pba->count()-1)
            tempStr.append(" ");
    }
    return tempStr;
}

QString AscLogWritter::formatArray(const QByteArray *pba)
{
    QString tempStr;

    for (int i = 0; i < pba->count(); i++)
    {
        tempStr.append(QString::number(pba->at(i)&0xFF));
        if (i < pba->count()-1)
            tempStr.append(" ");
    }
    return tempStr;
}

void AscLogWritter::writeHead(int type)
{
    //write the head lines
//    QDateTime date = QDateTime::currentDateTime();
    QDateTime data = QDateTime::fromMSecsSinceEpoch(m_firstTime/1000);
    QLocale local = QLocale::English;
    QString strFormat = "ddd MMM d hh:mm:ss.zzz ap yyyy";
    QString strDatatime = local.toString(data, strFormat);
    QString log_head;
    log_head += "date";
    log_head += " ";
    log_head += strDatatime;
    log_head += "\n";
    log_head += "base";
    log_head += " ";

    if(type == 0)
        log_head += "dec  timestamps absolute";
    else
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

void AscLogWritter::writeTail()
{
    //write log tail to be compatible with CANOE log
    QString tail("End TriggerBlock");
    writeWithFieldWidth(tail.size(), tail);
}

void AscLogWritter::writeWithFieldWidth(int width, QString content)
{
    m_fileSize += width;
    (*m_stream) << qSetFieldWidth(width) << content;
}

void AscLogWritter::writeSpace()
{
    writeWithFieldWidth(m_singleCharFieldWidth, m_space);
}

void AscLogWritter::writeNewLine()
{
    writeWithFieldWidth(m_singleCharFieldWidth, m_newLine);
}
