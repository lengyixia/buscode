#include "logtocsvconvertor.h"
#include <QThread>
#include <QDebug>
#include "utils.h"
#include <QMessageBox>
#include <QFileInfo>
#include "databasemanager.h"
#include <QApplication>

LogToCsvConvertor::LogToCsvConvertor(IProject *pro, QObject *parent)
    : QObject(parent)
{
    m_workThread = new QThread;
    m_convertorWorker = new ConvertorWorker(pro);
    m_convertorWorker->moveToThread(m_workThread);

    connect(m_workThread, &QThread::started, m_convertorWorker, &ConvertorWorker::run);

    connect(this, &LogToCsvConvertor::sigStartConvert, m_convertorWorker, &ConvertorWorker::startConvert);
    connect(this, &LogToCsvConvertor::sigSetInputLogName, m_convertorWorker, &ConvertorWorker::setInputLogName);

    connect(m_convertorWorker, &ConvertorWorker::sigCurrentParseProgress, this, &LogToCsvConvertor::sigCurrentParseProgress);
    connect(m_convertorWorker, &ConvertorWorker::sigCurrentCollectingFrameProgress, this, &LogToCsvConvertor::sigCollectingFrameProgress);
    connect(m_convertorWorker, &ConvertorWorker::sigCurrentWriteProgress, this, &LogToCsvConvertor::sigCurrentWriteProgress);
    connect(m_convertorWorker, &ConvertorWorker::sigWorkerFinished, this, &LogToCsvConvertor::sigConvertFinished);

    connect(this, &LogToCsvConvertor::sigCancelConvert, m_convertorWorker, &ConvertorWorker::cancelConvert);
    connect(m_workThread, &QThread::finished, m_convertorWorker, &ConvertorWorker::deleteLater);

    m_workThread->start();
}

LogToCsvConvertor::~LogToCsvConvertor()
{
    m_workThread->quit();
    m_workThread->wait();
    delete m_workThread;
}

void LogToCsvConvertor::startConvert()
{
    emit sigStartConvert();
}

void LogToCsvConvertor::cancelConvert()
{
    emit sigCancelConvert();
}

void LogToCsvConvertor::setInputLogName(const QString &logName)
{
    emit sigSetInputLogName(logName);
}

ConvertorWorker::ConvertorWorker(IProject *pro, QObject *parent)
    : m_pro(pro)
{
    m_notifier = new QtCSV::Notifier(this);
    connect(m_notifier, &QtCSV::Notifier::progressUpdated, this, &ConvertorWorker::sigCurrentWriteProgress);
}

ConvertorWorker::~ConvertorWorker()
{

}

void ConvertorWorker::startConvert()
{
    // 1. create logParse asc or bin
    if (m_inputLogName.endsWith("asc")) {
        m_logParser = new ASCLogParser(m_pro, m_inputLogName);
    } else if (m_inputLogName.endsWith("bin")) {
        m_logParser = new BINLogParser(m_pro, m_inputLogName);
    }else if(m_inputLogName.endsWith("blf")){
        m_logParser = new BLFLogParser(m_pro,m_inputLogName);
    } else {
        qInfo()<<"?";
        m_frameList.clear();
        return;
    }

    connect(m_logParser, &LogParser::sigCurrentParseProgress, this, &ConvertorWorker::sigCurrentParseProgress);
    connect(this, &ConvertorWorker::sigCancelParsing, m_logParser, &LogParser::cancelParse);

    // 2. parse xbusframe to vector xframe
    m_convertState = ConvertParsing;
    if (!m_logParser->startParse(true)) {
        emit sigWorkerFinished(ConvertStoppedParsing);
        m_frameList.clear();
        delete m_logParser;
        return;
    }

    m_frameList = m_logParser->getQueue();

    // 3. collect data to QtCSV::StringData
    m_convertState = ConvertCollecting;
    QtCSV::StringData strData;
    if (!collectFrameToStringData(strData, &m_frameList)) {
        emit sigWorkerFinished(ConvertStoppedCollecting);
        m_frameList.clear();
        delete m_logParser;
        return;
    }
//    qInfo()<<"step";
    // 4. write frame to csv
    m_convertState = ConvertWriting;
    if (!wirteToCsv(strData)) {
        if (m_convertState == ConvertStopped) {
            emit sigWorkerFinished(ConvertStoppedWriting);
        } else if (m_convertState == ConvertWriting) {
            emit sigWorkerFinished(ConvertWriteFailed);
        }
    } else {
        emit sigWorkerFinished(ConvertSuccess);
    }
    qInfo()<<"step3";
    // 5. free frameList
    m_frameList.clear();
    delete m_logParser;
    m_convertState =  ConvertStopped;
}

void ConvertorWorker::cancelConvert()
{
    switch (m_convertState) {
        case ConvertParsing:
            emit sigCancelParsing();
            break;
        case ConvertWriting:
            m_notifier->setCanceled(true);
            break;
        case ConvertCollecting:
            break;
        case ConvertStopped:
            break;
        default:
            break;
    }
    m_convertState = ConvertStopped;
}

void ConvertorWorker::run()
{

}

void ConvertorWorker::setInputLogName(const QString& logName)
{
    m_inputLogName = logName;
}

bool ConvertorWorker::wirteToCsv(const QtCSV::StringData &strData)
{

    m_notifier->setMaxCount(strData.rowCount());
    qInfo()<<"strData count"<<strData.rowCount();
    QFileInfo fileInfo(m_inputLogName);
    QString outputFilePath = fileInfo.absolutePath() + "/"+ fileInfo.baseName() + SUFFIX_CSV;
    qInfo()<<"outputfilepath"<<outputFilePath;
    return QtCSV::Writer::write(outputFilePath, strData, *m_notifier);
}

void ConvertorWorker::parseFromDBC(QtCSV::StringData &strData, XFrameData &fd)
{
    //1 判断有没有load对应的dbc
//    if(nullptr == DataBaseManager::Instance()->getDbcHandler(fd.bus())) {
//        qInfo()<<"return";
//        return;
//    }
    DataBaseManager &dbobj = AppSingleton<DataBaseManager>::instance();
    if(nullptr == dbobj.getDbcHandle(fd.chnName())) {
        qInfo()<<"return";
        return;
    }

    //2 从dbc中拿出对应channel的network
//    Vector::DBC::Network * net = DataBaseManager::Instance()->getDbcHandler(fd.bus())->network();
//    if(nullptr ==  net) {
//        qInfo()<<"return";
//        return;
//    }
    Vector::DBC::Network * net = dbobj.getDbcHandle(fd.chnName())->network();
    if(nullptr ==  net) {
        qInfo()<<"return";
        return;
    }

    //3 find this msg by id in the dbc
    Vector::DBC::Message *pMsg = nullptr;
    pMsg = net->findMsgByID(fd.id());
    if(nullptr == pMsg) {
        qInfo()<<"return";
        return;
    }

    //4 parse all the signals in one msg
    uint8_t *raw;
    raw = (uint8_t *)fd.data().data();
    for(auto ciSig = pMsg->m_signals.constBegin(); ciSig != pMsg->m_signals.constEnd(); ciSig++) {
        QString sigString;
        Vector::DBC::Signal sig = ciSig.value();
        double rawValue = 0, phyValue = 0;

        rawValue = sig.decode(raw);
        phyValue = sig.rawToPhysicalValue(rawValue);

        sig.processAsText(raw, sigString);

        QString d = sigString.mid(sigString.indexOf(" ") + 1);
        {
            QChar *p = d.data();
            int len = d.size();
            if((!((p[len - 3] >='a' && p[len - 3] <= 'z') || (p[len - 3] >='A' && p[len -3] <= 'Z'))) &&
                    (!((p[len - 2] >='a' && p[len - 2] <= 'z') || (p[len - 2] >='A' && p[len - 2] <= 'Z')))) {

                if(p[len -1] == 'C' || p[len -1] == 'F')
                    d.replace(len - 3, 2, " °");
            }
        }

        sigString = d// string ([phyValue/desciption]unit)
                + ":"
                + Utils::Base::formatNumber(rawValue)
                + ":"
                + Utils::Base::formatNumber(phyValue);
#ifndef F_NO_DEBUG
        //qDebug() << QObject::tr("full sigString = %1").arg(sigString);
#endif

        QStringList sl = sigString.split(":");
        QStringList list;
        list << "" << "" << "" << "" << "" << sig.name << sl.at(0) << QString::number(phyValue);
        qInfo()<<"insert";
        strData.addRow(list);
    }
}

bool ConvertorWorker::collectFrameToStringData(QtCSV::StringData &strData, QList<XFrameData> *pFrameList)
{
    qInfo()<<"here?"<<pFrameList->size();
    if (nullptr == pFrameList || pFrameList->size() == 0) {
        return false;
    }

    // write csv head
    QStringList strLine;
    if (IS_BUS_CAN(m_pro->currentTab())){
        strLine << "Index" << "Time(ms)" << "ID" << "Direction" << "Bus" << "Name" << "DLC" << "Data";

        strData.addRow(strLine);

        quint64 index = 1;
        int preIndex = 0;
        for (int i = 0; i < pFrameList->size() && (m_convertState == ConvertCollecting); i++) {
            XFrameData &item = (*pFrameList)[i];
            strLine.clear();
            strLine << QString::number(index++) \
                    << QString::number(item.timestamp()) \
                    << ("0x" + QString::number(item.id(), 16).toUpper()) \
                    << (item.isReceived() ? "Rx" : "Tx") \
                    << (item.hasFlexibleDataRateFormat() ? ("CANFD "+ QString::number(item.bus() + 1)) : XBusFrame::getBusTypeDescriptionByIndex(item.bus())) \
                    << item.name() \
                    << QString::number(item.dataLen()) \
                    << Utils::Base::formatByteArray(&item.data());
            strData.addRow(strLine);
            parseFromDBC(strData, item);
            if (((i - preIndex) * 1.0 / pFrameList->size()) >= 0.01) {
                preIndex = i;
                emit sigCurrentCollectingFrameProgress(QVariant(i * 1.0 / pFrameList->size() * 100).toInt());
                QApplication::processEvents();
            }
        }
    }else if (IS_BUS_FLEXRAY(m_pro->currentTab())){
        strLine << "Index" << "Time(ms)" << "Bus" << "ID" << "Cycle" << "Direction" << "Name" << "DLen" << "Data";
        strData.addRow(strLine);

        quint64 index = 1;
        int preIndex = 0;

        for (int i = 0; i < pFrameList->size() && (m_convertState == ConvertCollecting); i++){
            XFrameData &item = (*pFrameList)[i];
            strLine.clear();
            qInfo()<<"slot id:"<<"0x" + QString::number(item.id()).toUpper();
            strLine << QString::number(index++) \
                    << QString::number(item.timestamp()) \
                    << (item.frChannel() == 1 ? "channel B" : "channel A" ) \
                    << ("0x" + QString::number(item.id(),16).toUpper()) \
                    << QString::number(item.frCycleCount()) \
                    << (item.isReceived() ? "Rx" : "Tx") \
                    << item.name() \
                    << QString::number(item.dataLen()) \
                    << Utils::Base::formatByteArray(&item.data());
            strData.addRow(strLine);
            //parseFromDBC(strData, item);
            if (((i - preIndex) * 1.0 / pFrameList->size()) >= 0.01) {
                preIndex = i;
                emit sigCurrentCollectingFrameProgress(QVariant(i * 1.0 / pFrameList->size() * 100).toInt());
                QApplication::processEvents();
            }
        }
    }else if(IS_BUS_LIN(m_pro->currentTab())){
        strLine << "Index" << "Time(ms)" << "ID" << "Direction" << "Name" << "DLC" << "Data";

        strData.addRow(strLine);

        quint64 index = 1;
        int preIndex = 0;
        for (int i = 0; i < pFrameList->size() && (m_convertState == ConvertCollecting); i++) {
            XFrameData &item = (*pFrameList)[i];
            strLine.clear();
            strLine << QString::number(index++) \
                    << QString::number(item.timestamp()) \
                    << ("0x" + QString::number(item.id(), 16).toUpper()) \
                    << (item.isReceived() ? "Rx" : "Tx") \
                    << item.name() \
                    << QString::number(item.dataLen()) \
                    << Utils::Base::formatByteArray(&item.data());
            strData.addRow(strLine);
            parseFromDBC(strData, item);
            if (((i - preIndex) * 1.0 / pFrameList->size()) >= 0.01) {
                preIndex = i;
                emit sigCurrentCollectingFrameProgress(QVariant(i * 1.0 / pFrameList->size() * 100).toInt());
                QApplication::processEvents();
            }
        }
    }
    qDebug() << "m_convertState == ConvertCollecting" << (m_convertState == ConvertCollecting);
    if (m_convertState == ConvertStopped) {
        return false;
    }

    return true;
}
