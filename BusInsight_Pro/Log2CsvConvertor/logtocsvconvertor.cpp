#include "logtocsvconvertor.h"
#include <QThread>
#include <QDebug>
#include "utils.h"
#include <QMessageBox>
#include <QFileInfo>
#include "databasemanager.h"
#include <QApplication>
#include <QElapsedTimer>

static const int MaxDataQueSize = 5000;

LogToCsvConvertor::LogToCsvConvertor(const ReplayInfo &info,QObject *parent)
    : QThread(parent)
    ,m_replayInfo(info)
{
      m_notifier = new QtCSV::Notifier(this);
      m_parseThread = new ReplayParseThread(m_dataQueue,m_mutex,m_replayInfo,this);//调用回访解析log线程来解析文件
      qDebug()<<"LogToCsvConvertor";
}

LogToCsvConvertor::~LogToCsvConvertor()
{
    resetReplayInfo(ReplayInfo());
}

void LogToCsvConvertor::startConvert()
{
    m_running = true;
    this->start();
}

void LogToCsvConvertor::cancelConvert()
{
}

void LogToCsvConvertor::setInputLogName(const QString &logName)
{
    m_inputLogName = logName;
    m_replayInfo.filePath = logName;
    qDebug()<<"LogToCsvConvertor::setInputLogName";
    m_parseThread = new ReplayParseThread(m_dataQueue,m_mutex,m_replayInfo,this);
//    connect(m_parseThread, &ReplayParseThread::vnameListUpdated, [&](const QStringList & vnameList){qDebug()<<"lala22"<<vnameList;});
}

bool LogToCsvConvertor::canSend()
{
    if(m_parseThread->getQueueSize()>=MaxDataQueSize || !m_parseThread->isRunning()) return true;
    return false;
}

void LogToCsvConvertor::resetReplayInfo(const ReplayInfo &info)
{
    m_parseThread->stopParse();
    this->stopSend();

    m_parseThread->resetReplayInfo(info);
    m_dataQueue.clear();
    m_replayInfo = info;
}

void LogToCsvConvertor::stopSend()
{
    if(m_parseThread){
        m_parseThread->stopParse();
        m_running = false;
        this->wait();
    }
}

void LogToCsvConvertor::run()
{
    readLinesFromeFile();
    index = 1;
    isFirstWrite = true;
    startParse();

    m_running = false;
    qDebug() << "解析结束" << m_parseThread->getQueueSize();
    bool ispause = false;
    if(m_parseThread->getQueueSize()) ispause = true;
    emit replayOver(ispause);
}

void LogToCsvConvertor::readLinesFromeFile()
{
    if(m_replayInfo.filePath.endsWith("asc",Qt::CaseInsensitive))
    {
        readLineFromeAscFile(); //asc文件解析
    }else if(m_replayInfo.filePath.endsWith("blf",Qt::CaseInsensitive))
    {
        readLineFromeBlfFile(); //blf文件解析
    }else if(m_replayInfo.filePath.endsWith("bin",Qt::CaseInsensitive))
    {

    }else
    {
        qInfo() << "log format not supported!";
        return;
    }
}

void LogToCsvConvertor::readLineFromeAscFile()
{
    TotalLines = 0;
    QFile m_file;
    m_file.setFileName(m_replayInfo.filePath);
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

    m_file.seek(0);
    TotalLines = lineCount;

    m_file.close();
}

void LogToCsvConvertor::readLineFromeBlfFile()
{
    TotalLines = 0;
    HANDLE blfFile = INVALID_HANDLE_VALUE;
    blfFile = BLCreateFile(m_replayInfo.filePath.toLatin1().data(),GENERIC_READ);
    if(blfFile==INVALID_HANDLE_VALUE)
    {
        qDebug() << "读数据时打开文件失败";
        return;
    }

    VBLFileStatisticsEx test = {sizeof (test)};
    BLGetFileStatisticsEx(blfFile,&test);
    TotalLines = test.mObjectCount / 2;
    BLCloseHandle(blfFile);
}

void LogToCsvConvertor::startParse()
{
    m_parseThread->startParse();
    while(!canSend() && m_running)
    {
        QThread::msleep(500);
    }

    {
        QMutexLocker guard(&m_mutex);
        if(m_dataQueue.isEmpty()) m_running = false;
    }

    std::vector<std::shared_ptr<BusDataFrame>> frames;    //一毫秒发送一次这个数组
    qint64 elapse = 0;
    quint64 sendtime = 0;   //每到1000就写入数据
    QElapsedTimer timer;
    timer.start();

    while(m_running)
    {
        //解析线程结束，队列中也没有数据了
        if(!m_parseThread->isRunning() && !m_parseThread->getQueueSize())
        {
            break;
        }

        elapse = timer.nsecsElapsed();
        if(elapse < 100000) continue;//0.1毫秒
        timer.restart();

        sendtime += elapse;

        {
            QMutexLocker guard(&m_mutex);
            while(!m_dataQueue.empty())
            {
                frames.push_back(m_dataQueue.head());
                m_dataQueue.pop_front();
            }
        }

        if(sendtime > 1000000)//1毫秒
        {
            parseLogFrame(frames);
            sendtime = 0;
        }
    }

    //如果frames中还有缓存，需要解析
    if(frames.size()!=0) parseLogFrame(frames);
}

void LogToCsvConvertor::parseLogFrame(std::vector<std::shared_ptr<BusDataFrame> > &dataFrames)
{
    //待处理数据
    if(dataFrames.size() == 0) return;

    collectFrameToStringData(strData, dataFrames);

    if(!wirteToCsv(strData)){
//        qDebug() << "write to csv fail ";
    }

    strData.clear();
    dataFrames.clear();
}

//把解析到的数据写成asc文件格式
void LogToCsvConvertor::collectFrameToStringData(QtCSV::StringData &strData,std::vector<std::shared_ptr<BusDataFrame> > &dataFrames)
{
    if (dataFrames.size() == 0) {
        return;
    }

    auto item1 = dataFrames.front();

    // write csv head
    QStringList strLine;
    if(item1->getFrameTypeStr() == "CAN STD" || item1->getFrameTypeStr() == "CAN FD")
    {
        //表头只写一次
        if(isFirstWrite){
            qDebug()<<"insert";
            strLine << "Index" << "Time(ms)" << "ID" << "Direction" << "Bus" << "DLC" << "Data";
            strData.addRow(strLine);

            isFirstWrite = false;
        }

        for (auto item : dataFrames) {
            strLine.clear();

            QDateTime dateTime1 = QDateTime::fromMSecsSinceEpoch(item->currentTime/1000);
            QString DateTime = dateTime1.toString(Qt::ISODateWithMs);
            qInfo() << "time : " << DateTime;

            strLine << QString::number(index++) \
                    << DateTime \
                    << ("0x" + QString::number(item->getId(), 16).toUpper()) \
                    << ((item->rxMsg->isTx == 0) ? "Rx" : "Tx") \
                    << item->getFrameTypeStr()  \
                    << QString::number(item->rxMsg->dataLeng) \
                    << formatByteArray(item->rxMsg->data,item->rxMsg->dataLeng);
            strData.addRow(strLine);
            if ((index * 1.0 / TotalLines) >= 0.01) {
                emit sigCurrentWriteProgress(QVariant(index * 1.0 / TotalLines * 100).toInt());
                QApplication::processEvents();
            }
        }
    }else if (item1->getFrameTypeStr() == "Raw Frame"){
        if(isFirstWrite){
            strLine << "Index" << "Time(ms)" << "Bus" << "ID" << "Cycle" << "Direction" << "DLen" << "Data";
            strData.addRow(strLine);

            isFirstWrite = false;
        }

        for (auto item : dataFrames){
            strLine.clear();

            QDateTime dateTime1 = QDateTime::fromMSecsSinceEpoch(item->currentTime/1000);
            QString DateTime = dateTime1.toString(Qt::ISODateWithMs);
            //             qInfo() << "time : " << DateTime;
            //             qInfo()<<"slot id:"<<"0x" + QString::number(item.getId()).toUpper();
            strLine << QString::number(index++) \
                    << DateTime \
                    << "FlexRay" \
                    << ("0x" + QString::number(item->getId(),16).toUpper()) \
                    << item->getCycleStr() \
                    << ((item->rxMsg->isTx == 0) ? "Rx" : "Tx") \
                    << QString::number(item->rxMsg->dataLeng) \
                    << formatByteArray(item->rxMsg->data,item->rxMsg->dataLeng);
            strData.addRow(strLine);
            if ((index * 1.0 / TotalLines) >= 0.01) {
                emit sigCurrentWriteProgress(QVariant(index * 1.0 / TotalLines * 100).toInt());
                QApplication::processEvents();
            }
        }
    }else if(item1->getFrameTypeStr() == "LIN STD"){
        if(isFirstWrite){
            strLine << "Index" << "Time(ms)" << "ID" << "Direction" << "DLC" << "Data";
            strData.addRow(strLine);

            isFirstWrite = false;
        }


        for (auto item : dataFrames) {
            strLine.clear();
            QDateTime dateTime1 = QDateTime::fromMSecsSinceEpoch(item->currentTime/1000);
            QString DateTime = dateTime1.toString(Qt::ISODateWithMs);
            strLine << QString::number(index++) \
                    << DateTime \
                    << ("0x" + QString::number(item->getId(), 16).toUpper()) \
                    << ((item->rxMsg->isTx == 0) ? "Rx" : "Tx") \
                    << QString::number(item->rxMsg->dataLeng) \
                    << formatByteArray(item->rxMsg->data,item->rxMsg->dataLeng);
            strData.addRow(strLine);
            if ((index * 1.0 / TotalLines) >= 0.01) {
                emit sigCurrentWriteProgress(QVariant(index * 1.0 / TotalLines * 100).toInt());
                QApplication::processEvents();
            }
        }
    }
    return ;
}

bool LogToCsvConvertor::wirteToCsv(const QtCSV::StringData &strData)
{
    QFileInfo fileInfo(m_inputLogName);
    QString outputFilePath = fileInfo.absolutePath() + "/"+ fileInfo.baseName() + SUFFIX_CSV;
    return QtCSV::Writer::write(outputFilePath, strData,*m_notifier);
}

QString LogToCsvConvertor::formatHexNumber(uint64_t input)
{
    if (input < 256)
        return QString::number(input, 16).toUpper().rightJustified(2,'0');
    if (input < 65536)
        return QString::number(input, 16).toUpper().rightJustified(4,'0');
    if (input < 4294967296)
        return QString::number(input, 16).toUpper().rightJustified(8,'0');
    return QString::number(input, 16).toUpper().rightJustified(16,'0');
}

QString LogToCsvConvertor::formatByteArray(const void *data, int length)
{
    QString tempStr;

    for (int i = 0; i < length; i++)
    {
        tempStr.append(formatHexNumber(reinterpret_cast<const unsigned char*>(data)[i] & 0xFF));
        if (i < length - 1)
            tempStr.append(" ");
    }
    return tempStr;
}
