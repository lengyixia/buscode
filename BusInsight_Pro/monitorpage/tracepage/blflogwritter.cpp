#include "blflogwritter.h"
#include <QDebug>
#include <QTextCodec>
#include <QFile>
#include "connobject.h"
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
    qDebug() << __func__;
    closeFile();
}

bool BlfLogWritter::appendNewFrame(const std::shared_ptr<BusDataFrame> &frame)
{
    static qint64 firstTime;
    if(!m_bSuccess)
    {
        closeFile();
        return false;
    }

    if(m_blfFile == INVALID_HANDLE_VALUE)
    {
        if(!openFile()) return false;
        firstTime = frame->absolutTime;
    }

    QStringList list = frame->vChnName.split("-");
    if(list.size()!=2) return false;
    int chnnum = list[1].toInt();

    if(frame->rxMsg->protocol == BusCAN)
    {
        if(frame->rxMsg->option.CanOption.option & 0x80)//canfd
        {
            m_canFdFrm.mHeader.mObjectTimeStamp = (frame->absolutTime - firstTime) * 1000000;
            m_canFdFrm.mChannel = chnnum;
            m_canFdFrm.mDLC = dataSize2Dlc(frame->rxMsg->dataLeng);
            m_canFdFrm.mID = frame->getId();
            m_canFdFrm.mFlags = 0x1000;  //indicate the frame is CANFD
            memcpy(m_canFdFrm.mData, frame->rxMsg->data, m_canFrm.mDLC);
            m_canFdFrm.mDir = frame->rxMsg->isTx ? 1 : 0;
            m_canFdFrm.mBtrCfgArb = (frame->rxMsg->option.CanOption.option & 0x40) ? 1 : 0;//是否启用brs
            m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_canFdFrm.mHeader.mBase);
        }
        else//canstd
        {
            m_canFrm.mHeader.mObjectTimeStamp = (frame->absolutTime - firstTime) * 1000000;
            m_canFrm.mChannel = chnnum;
            m_canFrm.mDLC = frame->rxMsg->dataLeng;
            memcpy(m_canFrm.mData, frame->rxMsg->data, m_canFrm.mDLC);
            m_canFrm.mID = frame->getId();
            quint8 dir = frame->rxMsg->isTx ? 1 : 0;
            m_canFrm.mFlags = CAN_MSG_FLAGS(dir, 0);
            m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_canFrm.mHeader.mBase);
        }
    }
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

    return true;
}

bool BlfLogWritter::setCurrentTime()
{
    /// @date: 2024.02.29 change by jyq
    /// @brief:blf设定绝对时间
    // 获取当前系统时间
    QDateTime currentDateTime = QDateTime::currentDateTime();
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

    if(!setCurrentTime())
    {
        closeFile();
        return false;
    }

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

//static bool isFirst1 = true;
//static quint64 firstTime1 = 0;
//void BlfLogWritter::onCanMsgReadyRead(const std::vector<std::shared_ptr<wizbus::RxDataMessage> > &msgs)
//{
//    if(!m_bSuccess)
//    {
//        stopLog();
//        return;
//    }

//    for(int i =0;i<msgs.size();++i)
//    {
//        quint64 sec = msgs[i]->m_timestamp.stamp.time_t;
//        quint64 ms = msgs[i]->m_timestamp.stamp.millisecond;
//        quint64 us = msgs[i]->m_timestamp.stamp.microsecond;
//        quint64 timestamp =  sec * 1000000000 + ms * 1000000 + us * 1000;
//        if(isFirst1)
//        {
//            firstTime1 = timestamp;
//            isFirst1 = false;
//        }
//        timestamp -= firstTime1;

//        ConnObject &obj = AppSingleton<ConnObject>::instance();
//        QString vname = obj.getVirualName(QString(msgs[i]->PortName));
//        QStringList vnamesplit = vname.split("-");
//        quint16 chnnum = vnamesplit.size() >= 2 ? vnamesplit[1].toUShort() : 1;

//        if(msgs[i]->option.CanOption.option & 0x80) //CAN FD
//        {
//            m_canFdFrm.mHeader.mObjectTimeStamp = timestamp;
//            m_canFdFrm.mChannel = chnnum;
//            m_canFdFrm.mDLC = dataSize2Dlc(msgs[i]->dataLeng);
//            m_canFdFrm.mID = msgs[i]->m_Id.canId;
//            m_canFdFrm.mFlags = 0x1000;  //indicate the frame is CANFD
//            memcpy(m_canFdFrm.mData, msgs[i]->data, m_canFrm.mDLC);
//            m_canFdFrm.mDir = msgs[i]->isTx ? 1 : 0;
//            m_canFdFrm.mBtrCfgArb = msgs[i]->option.CanOption.option & 0x40 ? 1 : 0;//是否启用brs
//            m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_canFdFrm.mHeader.mBase);
//        }
//        else //CAN STD
//        {
//            m_canFrm.mHeader.mObjectTimeStamp = timestamp;
//            m_canFrm.mChannel = chnnum;
//            m_canFrm.mDLC = msgs[i]->dataLeng;
//            memcpy(m_canFrm.mData, msgs[i]->data, m_canFrm.mDLC);
//            m_canFrm.mID = msgs[i]->m_Id.canId;
//            quint8 dir = msgs[i]->isTx ? 1 : 0;
//            m_canFrm.mFlags = CAN_MSG_FLAGS(dir, 0);
//            m_bSuccess = m_bSuccess && BLWriteObject(m_blfFile, &m_canFrm.mHeader.mBase);
//        }
//        m_bSuccess = m_bSuccess && BLGetFileStatisticsEx(m_blfFile, &fileStatistics);
//        //未对回滚做处理
////        if ((MaxFileSize > 0) && (fileStatistics.mFileSize > MaxFileSize))
////        {
////            if (!rollOver())
////            {
////                return;
////            }
////        }
//    }
//}
