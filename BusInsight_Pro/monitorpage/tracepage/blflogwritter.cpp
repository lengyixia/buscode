#include "blflogwritter.h"
#include "conversion.h"
#include "logformat.h"


#include <QDebug>
#include <QTextCodec>
#include <QFile>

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
    qDebug() << __func__;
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

    //lin
    memset(&m_linFrm,0,sizeof(VBLLINMessage2));
    m_linFrm.mHeader.mBase.mSignature = BL_OBJ_SIGNATURE;
    m_linFrm.mHeader.mBase.mHeaderSize = sizeof(m_linFrm.mHeader);
    m_linFrm.mHeader.mBase.mHeaderVersion = 1;
    m_linFrm.mHeader.mBase.mObjectType = BL_OBJ_TYPE_LIN_MESSAGE2;
    m_linFrm.mHeader.mObjectFlags = BL_OBJ_FLAG_TIME_ONE_NANS;
    m_linFrm.mHeader.mBase.mObjectSize = sizeof(VBLLINMessage2);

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
    qDebug() << currentDateTime;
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
    if(frame->rxMsg->option.CanOption.option & 0x80)//canfd
    {
        //如果该帧的时间小于第一帧的时间，说明当前是多个设备再收发数据，直接记为0即可
        //写入blf日志进行存储的时间单位为纳秒，BusDataFrame中存储的项目时间为微秒，需要转换
        m_canFdFrm.mHeader.mObjectTimeStamp = (frame->absolutTime >= m_firstTime) ? (frame->absolutTime - m_firstTime) * 1000 : 0;
        m_canFdFrm.mChannel = chnIdx;
        m_canFdFrm.mDLC = dataSize2Dlc(frame->rxMsg->dataLeng);
        m_canFdFrm.mID = frame->getId();
        m_canFdFrm.mFlags = 0x1000;  //indicate the frame is CANFD
        memcpy(m_canFdFrm.mData, frame->rxMsg->data, frame->rxMsg->dataLeng);
        m_canFdFrm.mDir = frame->rxMsg->isTx ? 1 : 0;
        m_canFdFrm.mBtrCfgArb = (frame->rxMsg->option.CanOption.option & 0x40) ? 1 : 0;//是否启用brs
        m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_canFdFrm.mHeader.mBase);
    }
    else//canstd
    {
        m_canFrm.mHeader.mObjectTimeStamp = (frame->absolutTime >= m_firstTime) ? (frame->absolutTime - m_firstTime) * 1000 : 0;;
        m_canFrm.mChannel = chnIdx;
        m_canFrm.mDLC = frame->rxMsg->dataLeng;
        memcpy(m_canFrm.mData, frame->rxMsg->data, m_canFrm.mDLC);
        m_canFrm.mID = frame->getId();
        quint8 dir = frame->rxMsg->isTx ? 1 : 0;
        m_canFrm.mFlags = CAN_MSG_FLAGS(dir, 0);
        m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_canFrm.mHeader.mBase);
    }
}

void BlfLogWritter::writeLinFrame(const std::shared_ptr<BusDataFrame> &frame, int chnIdx)
{
    m_linFrm.mLinTimestampEvent.mLinMsgDescrEvent.mID = frame->rxMsg->m_Id.linId.linId;
    m_linFrm.mHeader.mObjectTimeStamp = (frame->absolutTime >= m_firstTime) ? (frame->absolutTime - m_firstTime) * 1000 : 0;;
    //qInfo() << "lin time : "<< m_linFrm.mHeader.mObjectTimeStamp;
    m_linFrm.mDir = frame->rxMsg->isTx ? 1 : 0;
    m_linFrm.mLinTimestampEvent.mLinMsgDescrEvent.mDLC = frame->rxMsg->dataLeng;
    memcpy(m_linFrm.mData,frame->rxMsg->data,frame->rxMsg->dataLeng);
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
    memcpy(m_fxrFrm.mDataBytes,frame->rxMsg->data,frame->rxMsg->dataLeng);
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
