#include "logviewthread.h"
#include <QDebug>
#include "utils.h"
#include "conversion.h"
#include <QElapsedTimer>

const int CountPerPage = 10000;

LogViewThread::LogViewThread(const QString &logpath, QObject *parent)
    : QThread(parent)
{
    resetLogPath(logpath);
}

void LogViewThread::setRunning(bool running)
{
    m_running = running;
}

void LogViewThread::setStartPageIdx(int pageIdx)
{
    m_startIdx = pageIdx * CountPerPage;
}

void LogViewThread::resetLogPath(const QString &logpath)
{
    m_logCount = -1;
    m_logPath = logpath;
}

void LogViewThread::run()
{
    if((m_logCount = getLogCount()) == -1)
    {
        emit stopParse(QList<QVariant>(),false,"解析失败");
        return;
    }

    Q_ASSERT(m_startIdx < m_logCount);
    emit getLogPage((m_logCount/CountPerPage)+1);

    HANDLE blfFile = INVALID_HANDLE_VALUE;
    VBLObjectHeaderBase base;
    blfFile = BLCreateFile(m_logPath.toLatin1().data(),GENERIC_READ);
    if(blfFile==INVALID_HANDLE_VALUE)
    {
        emit stopParse(QList<QVariant>(),false,"读数据时打开文件失败");
        return;
    }

    for(int i = 0;i<m_startIdx;++i)
    {
        BLPeekObject(blfFile,&base);
        BLSkipObject(blfFile,&base);
    }

    //只读10000条
    QList<QVariant> datas;  //这里的variant是QList<QVariant>,即QList<QList<QVariant>> datas,后面这种写法不能使用信号
    bool bSuccess = true;
    VBLCANMessage2 canFrm;
    VBLCANFDMessage64 canFdFrm;

    for(int i =0;i<CountPerPage;++i)
    {
        if(!(bSuccess && BLPeekObject(blfFile,&base)))
        {
            m_running = false;
            qDebug() << "读完";
            break;
        }

        QList<QVariant> data;
        switch (base.mObjectType)
        {
            case BL_OBJ_TYPE_CAN_MESSAGE:
            {
                canFrm.mHeader.mBase = base;
                bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFrm.mHeader.mBase, sizeof(canFrm));
                if(!parseObjectToCanData(canFrm,data)) continue;
                bSuccess = bSuccess && BLFreeObject(blfFile, &canFrm.mHeader.mBase);
                break;
            }
            case BL_OBJ_TYPE_CAN_FD_MESSAGE_64:
            {
                canFdFrm.mHeader.mBase = base;
                bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFdFrm.mHeader.mBase, sizeof(canFdFrm));
                if(!parseObjectToCanFdData(canFdFrm,data)) continue;
                bSuccess = bSuccess && BLFreeObject(blfFile, &canFdFrm.mHeader.mBase);
                break;
            }
            default:
            {
                continue;
            }
        }
        datas.push_back(data);
    }
    BLCloseHandle(blfFile);
    emit stopParse(datas,true,"解析完成");
}

int LogViewThread::getLogCount()
{
    if(m_logCount != -1) return m_logCount;

    int count = 0;
    HANDLE blfFile = INVALID_HANDLE_VALUE;
    VBLObjectHeaderBase base;
    blfFile = BLCreateFile(m_logPath.toLatin1().data(),GENERIC_READ);
    if(blfFile==INVALID_HANDLE_VALUE) return -1;
    while(BLPeekObject(blfFile,&base) && BLSkipObject(blfFile,&base))
    {
        ++count;
    }
    BLCloseHandle(blfFile);
    return count;
}

bool LogViewThread::parseObjectToCanData(const VBLCANMessage2 &canMsg, QList<QVariant> &data)
{
    if(canMsg.mDLC>8) return false;
    quint64 time = canMsg.mHeader.mObjectTimeStamp;
    QString signame;
    QString chnName = QString("CAN-%1").arg(static_cast<int>(canMsg.mChannel));
    QString id = Utils::Base::formatHexNum(canMsg.mID);
    QString frametype = "CAN STD";
    QString isBrs = "No";
    QString dir = (CAN_MSG_DIR(canMsg.mFlags) ? "Tx" : "Rx");
    int datalen = dlc2DataSize(canMsg.mDLC);
    QString info = "success";
    QByteArray raw = QByteArray((char*)canMsg.mData,datalen).toHex(' ');

    data << time << signame << chnName << id << frametype
         << isBrs << dir << datalen << info << raw;
    return true;
}

bool LogViewThread::parseObjectToCanFdData(const VBLCANFDMessage64 &canFdMsg, QList<QVariant> &data)
{
    if(canFdMsg.mDLC>15) return false;
    quint64 time = canFdMsg.mHeader.mObjectTimeStamp;
    QString signame;
    QString chnName = QString("CAN-%1").arg(static_cast<int>(canFdMsg.mChannel));
    QString id = Utils::Base::formatHexNum(canFdMsg.mID);
    QString frametype = "CAN FD";
    QString isBrs = (canFdMsg.mBtrCfgArb == canFdMsg.mBtrCfgData ? "Yes" : "No");
    QString dir = (canFdMsg.mDir ? "Tx" : "Rx");
    int datalen = dlc2DataSize(canFdMsg.mDLC);
    QString info = "success";
    QByteArray raw = QByteArray((char*)canFdMsg.mData,datalen).toHex(' ');

    data << time << signame << chnName << id << frametype
         << isBrs << dir << datalen << info << raw;
    return true;
    return true;
}
