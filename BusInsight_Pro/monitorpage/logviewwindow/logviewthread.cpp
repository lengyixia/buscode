#include "logviewthread.h"
#include "utils.h"

#include "blflogparser.h"

#include <QFile>
#include <QDebug>
#include <QElapsedTimer>
#include "conversion.h"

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
    m_logPath = logpath;
}

void LogViewThread::readOneTextPageAscFramesToList()
{
    PDataFrames dataframes(new std::vector<std::shared_ptr<BusDataFrame>>());

    QFile m_file;
    m_file.setFileName(m_logPath);
    if(!m_file.open(QIODevice::ReadOnly))
    {
        qInfo() << "open file failed";
        return;
    }

    // 获取文件行数
    int lineCount = 0;
    QTextStream in(&m_file);
    while (!in.atEnd())
    {
        in.readLine();
        ++lineCount;
    }

    emit getLogPage((lineCount/CountPerPage)+1);

    m_file.seek(0);
    if(m_startIdx >= 0 && m_startIdx <= lineCount)
    {
        char buf[1024] = {0};
        int lineSize = 0;
        int currentLine = 0;
        while (currentLine < m_startIdx && m_file.readLine(buf, sizeof(buf)) != -1) {
            lineSize = qstrlen(buf); // 获取当前行的大小
            currentLine++;
        }

        // 将文件指针定位到第m_startIdx行处
        if (currentLine == m_startIdx) {
            m_file.seek(m_file.pos() - lineSize); // 将文件指针回退到m_startIdx行的起始位置
        }
    }else
    {
        return;
    }

    qint64 linesRead = 0;
    std::shared_ptr<BusDataFrame> dataframe = nullptr;

    AscLogParser asp;
    asp.setTimeStamp(m_orignalAsctime);

    char buf[1024] = {0};
    int CountPerPage1;
    if(m_startIdx == 0)
    {
        CountPerPage1 = 9999;
    }else{
        CountPerPage1 = 10000;
    }
    while (linesRead < CountPerPage1 &&
           m_file.pos() != m_file.size() &&
           m_file.readLine(buf, sizeof(buf)) != -1) {
        QString str = QString::fromLocal8Bit(buf);
        linesRead++;

        dataframe = asp.parseObjectToFrame(str);

        if(dataframe) dataframes->emplace_back(std::move(dataframe));
    }

    if(m_startIdx == 0)
        m_orignalAsctime = asp.getTimeStamp();

    emit stopParse(dataframes,true,"解析完成");
    m_file.close();
}

void LogViewThread::readOneTextPageBlfFramesToList()
{
    PDataFrames dataframes(new std::vector<std::shared_ptr<BusDataFrame>>());
    //尝试打开文件
    HANDLE blfFile = INVALID_HANDLE_VALUE;
    VBLObjectHeaderBase base;
    blfFile = BLCreateFile(m_logPath.toLatin1().data(),GENERIC_READ);
    if(blfFile==INVALID_HANDLE_VALUE)
    {
        emit stopParse(dataframes,false,"读数据时打开文件失败");
        return;
    }

    /// @date: 2024.02.28 change by jyq
    /// @brief:获取blf录制时间
    VBLFileStatisticsEx test = {sizeof (test)};
    BLGetFileStatisticsEx(blfFile,&test);
    QDateTime dateTime(QDate(test.mMeasurementStartTime.wYear, test.mMeasurementStartTime.wMonth
                             , test.mMeasurementStartTime.wDay),
                       QTime(test.mMeasurementStartTime.wHour, test.mMeasurementStartTime.wMinute
                             , test.mMeasurementStartTime.wSecond,test.mMeasurementStartTime.wMilliseconds)); // 设置日期时间
    qint64 startTimeStamp = dateTime.toMSecsSinceEpoch() * 1000; // 获取时间戳（毫秒为单位）
    BlfLogParser blp(startTimeStamp);

    //告诉界面一共有多少页
    Q_ASSERT(m_startIdx <= test.mObjectCount);
    emit getLogPage((test.mObjectCount/CountPerPage)+1);

    //跳过不需要显示的数据
    for(int i =0;i<m_startIdx;++i)
    {
        BLPeekObject(blfFile,&base);
        BLSkipObject(blfFile,&base);
    }

    bool bSuccess = true;
    std::shared_ptr<BusDataFrame> dataframe;

    //开始解析数据
    for(int i =0;i<CountPerPage;++i)
    {
        if(!(bSuccess && BLPeekObject(blfFile,&base)))
        {
            m_running = false;
            break;
        }

        //目前数据不带展开项，等模型补充完全后，自动完成
        switch (base.mObjectType)
        {
            case BL_OBJ_TYPE_CAN_MESSAGE:
        {
            VBLCANMessage1 canFrm1;
            canFrm1.mHeader.mBase = base;
            bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFrm1.mHeader.mBase, sizeof(canFrm1));
            dataframe = blp.parseObjectToCanFrame(canFrm1);
            bSuccess = bSuccess && BLFreeObject(blfFile, &canFrm1.mHeader.mBase);
        }

            break;
            case BL_OBJ_TYPE_CAN_MESSAGE2:
            {
            VBLCANMessage2_t canFrmV2_1;
            canFrmV2_1.mHeader.mBase = base;
            bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFrmV2_1.mHeader.mBase, sizeof(canFrmV2_1));
            dataframe = blp.parseObject2ToCanFrame(canFrmV2_1);
            bSuccess = bSuccess && BLFreeObject(blfFile, &canFrmV2_1.mHeader.mBase);
            }
            break;
            case BL_OBJ_TYPE_CAN_ERROR_EXT:
            {
                VBLCANErrorFrameExt canError;
                canError.mHeader.mBase = base;
                bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canError.mHeader.mBase, sizeof(canError));
                dataframe = blp.parseErrObjectToCanFrame(canError);
                bSuccess = bSuccess && BLFreeObject(blfFile, &canError.mHeader.mBase);
            }
            break;
            case BL_OBJ_TYPE_CAN_FD_MESSAGE:
            {
                VBLCANFDMessage canFdFrm;
                canFdFrm.mHeader.mBase = base;
                bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFdFrm.mHeader.mBase, sizeof(canFdFrm));
                dataframe = blp.parseObjectToCanFdFrame(canFdFrm);
                bSuccess = bSuccess && BLFreeObject(blfFile, &canFdFrm.mHeader.mBase);
                break;
            }
            case BL_OBJ_TYPE_CAN_FD_MESSAGE_64:
            {
                if(base.mHeaderVersion==1)
                {
                    VBLCANFDMessage64_1 canFdFrm64_1;
                    canFdFrm64_1.mHeader.mBase = base;
                    bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFdFrm64_1.mHeader.mBase, sizeof(canFdFrm64_1));
                    dataframe = blp.parseObjectToCanFdFrame(canFdFrm64_1);
                    bSuccess = bSuccess && BLFreeObject(blfFile, &canFdFrm64_1.mHeader.mBase);
                }
                else
                {
                    VBLCANFDMessage64_2 canFdFrm64_2;
                    canFdFrm64_2.mHeader.mBase = base;
                    bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFdFrm64_2.mHeader.mBase, sizeof(canFdFrm64_2));
                    dataframe = blp.parseObjectToCanFdFrame(canFdFrm64_2);
                    bSuccess = bSuccess && BLFreeObject(blfFile, &canFdFrm64_2.mHeader.mBase);
                }
                break;
            }
            case BL_OBJ_TYPE_CAN_FD_ERROR_64:
            {
                VBLCANFDErrorFrame64 canFdErr;
                canFdErr.mHeader.mBase = base;
                bSuccess = bSuccess && BLReadObjectSecure(blfFile, &canFdErr.mHeader.mBase, sizeof(canFdErr));
                dataframe = blp.parseErrObjectToCanFdFrame(canFdErr);
                bSuccess = bSuccess && BLFreeObject(blfFile, &canFdErr.mHeader.mBase);
            }
            break;
            case BL_OBJ_TYPE_LIN_MESSAGE:
            {
                VBLLINMessage  linfrm;
                linfrm.mHeader.mBase = base;
                bSuccess = bSuccess && BLReadObjectSecure(blfFile,&linfrm.mHeader.mBase,sizeof(linfrm));
                dataframe = blp.parseObjectToLinFrame(linfrm);
                bSuccess = bSuccess && BLFreeObject(blfFile,&linfrm.mHeader.mBase);
                break;
            }
            case BL_OBJ_TYPE_LIN_MESSAGE2:
            {
                VBLLINMessage2 linFrm2;
                linFrm2.mHeader.mBase = base;
                bSuccess = bSuccess && BLReadObjectSecure(blfFile,&linFrm2.mHeader.mBase,sizeof(linFrm2));
                dataframe = blp.parseObject2ToLinFrame(linFrm2);
                bSuccess = bSuccess && BLFreeObject(blfFile,&linFrm2.mHeader.mBase);
                break;
            }
            case BL_OBJ_TYPE_FR_RCVMESSAGE:
            {

                VBLFLEXRAYVFrReceiveMsg fxrFrm;
                fxrFrm.mHeader.mBase = base;
                bSuccess = bSuccess && BLReadObjectSecure(blfFile,&fxrFrm.mHeader.mBase,sizeof(fxrFrm));
                dataframe = blp.parseObjectToFxrFrame(fxrFrm);
                bSuccess = bSuccess && BLFreeObject(blfFile,&fxrFrm.mHeader.mBase);
                break;

            }
            case BL_OBJ_TYPE_FR_RCVMESSAGE_EX:
            {
                VBLFLEXRAYVFrReceiveMsgEx fxrFrmEx;
                fxrFrmEx.mHeader.mBase = base;
                bSuccess = bSuccess && BLReadObjectSecure(blfFile,&fxrFrmEx.mHeader.mBase,sizeof(fxrFrmEx));
                dataframe = blp.parseObjectExToFxrFrame(fxrFrmEx);
                bSuccess = bSuccess && BLFreeObject(blfFile,&fxrFrmEx.mHeader.mBase);
                break;
            }
            default: //不认识的帧
            {
                bSuccess = bSuccess && BLSkipObject(blfFile, &base);
                continue;
            }
        }
        if(dataframe) dataframes->emplace_back(std::move(dataframe));
    }
    BLCloseHandle(blfFile);
    emit stopParse(dataframes,true,"解析完成");
}

void LogViewThread::run()
{
    if(m_logPath.endsWith("asc",Qt::CaseInsensitive))
    {
        readOneTextPageAscFramesToList();
    }else if(m_logPath.endsWith("blf",Qt::CaseInsensitive))
    {
        readOneTextPageBlfFramesToList();
    }else if(m_logPath.endsWith("bin",Qt::CaseInsensitive))
    {

    }else
    {
        qInfo() << "log format not supported!";
        return;
    }
}
