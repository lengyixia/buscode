#include "xblock.h"
#include "framedata.h"
#include "iproject.h"
#include "simulationview.h"
#include "datawindow.h"
//#include "graphicwindow.h"
//#include "xigblockconfig.h"
#include "utils.h"
//#include "simulationview.h"
#include "xframelogger.h"
#include "bscore.h"
//#include "pythonIDE.h"
#include "utils/misc.h"
#include "databasemanager.h"
//#include "fr_commander.h"
//#include "logparser.h"
#ifdef DEBUG_MONITOR
#include "dbgcounter.h"
#endif

#include <QDebug>


XBlock::XBlock(/*SimulationView *v,*/ QString n/*, SimulationFrame *s, BlockType type*/, int interval, QObject *parent) :
	QObject(parent),
    m_name(n)
//    m_type(type)
//	m_bus(v->getIdx()),
//	m_view(v),
//    m_sf(s)
//    m_pro(v->getProject())
    //m_sectionConfig((v->getProject()->getConf(SimulationView::prefix + QString("s")))[SimulationView::prefix + QString::number(v->getIdx() + 1)][n])
{
	Q_UNUSED(interval);

#ifdef Q_PLATFORM_WIN
	//timeBeginPeriod(1);
#endif
//	m_workerThread = new QThread;
//    m_worker = new XSendWorker(&m_sendingDataCyclic, m_pro, this);
//	m_worker->moveToThread(m_workerThread);
//	connect(m_workerThread, &QThread::started, m_worker, &XSendWorker::run);
//	connect(m_worker, &XSendWorker::finished, m_workerThread, &QThread::quit);
//	connect(m_worker, &XSendWorker::finished, m_worker, &XSendWorker::deleteLater);
//	connect(m_workerThread, &QThread::finished, m_workerThread, &QThread::deleteLater);
//	connect(this, &XBlock::stopWorker, m_worker, &XSendWorker::stopThread);
//	connect(this, &XBlock::sigSetTimerState, m_worker, &XSendWorker::setTimerState);
    //connect(this, &XBlock::sigCycleTypeGet, m_worker, &XSendWorker::CycleTypeGet);

	if (!(m_type == BlockType::Root || m_type == BlockType::Real))
		m_workerThread->start();

//	if(s->isSimulator() == true)
//        m_id = v->getProject()->allocXbId();

//    if (IS_BUS_FLEXRAY(m_bus)) {
//        m_pLogger = new XFlexRayFrameLogger(m_pro);
//    } else if (IS_BUS_CAN(m_bus)) {
//        m_pLogger = new XCANFrameLogger;
//    } else if (IS_BUS_LIN(m_bus)) {
//        m_pLogger = new XLINFrameLogger;
//    } else if (IS_BUS_ALL(m_bus)) {
//        m_pLogger = new XBLFFrameLogger;
//    }
}

void XVirBlock::readConfig()
{
	QStringList attr;

//    m_sectionConfig.getChildName(attr);
//	m_initCount = attr.size();
//    QString filePath = m_sectionConfig["PyScript"].data();
//    if (!filePath.isEmpty()) {
//        if (!QFileInfo(filePath).exists()) {
//            QString newFileName;
//            if (appsk::utils::getSameFileInDiffDir(QFileInfo(filePath).fileName(), QFileInfo(m_pro->getFileName()).absolutePath(), newFileName)) {
//                m_sectionConfig["PyScript"] = newFileName;
//                filePath = newFileName;
//            }
//        }

//        this->setSapyPath(filePath);
//        BsCore &bsCore = AppSingleton<BsCore>::instance();
//        appsk::utils::convertSapyDependentFilesToLogPath(filePath);
//        QString pyPath = appsk::utils::convertSapyToPy(filePath, appsk::utils::execPyDir);
//        bsCore.addNodeFile(pyPath, QVariant::fromValue(this));
//    }

//	for(int i = 0; i < m_initCount; i++) {
//        if (attr[i] == "PyScript") {
//            continue;
//        }
//		bool ok;
//        IniNode &blockMsg = m_sectionConfig[attr[i]];
//		int bus = blockMsg["channel"].data().toInt();
//		int dlen = blockMsg["dlen"].data().toInt();
//		bool en = blockMsg["en"].data() == "true" ? true : false;
//		int cycletime = blockMsg["cycletime"].data().toInt();
//		int delay = blockMsg["delay"].data().toInt();
//        if(delay < 0) {
//			delay = 0;
//        }
//		quint32 id = quint32(blockMsg["id"].data().toLong(&ok, 16));
//        QByteArray data = QByteArray::fromHex(blockMsg["data"].data().toLatin1());
//        qInfo()<<"bus:"<<bus<<"read config data:"<<data;
//        QString comment = blockMsg["comment"].data();
//        bool isDbAttached = blockMsg["isDb"].data() == "true" ? true : false;

//        if (IS_BUS_FLEXRAY(bus))
//        {

//        } else {
//            qInfo()<<"VIRTUAL block read can config!";
//            Vector::DBC::Network *pNetwork = NULL;
//            if (isDbAttached) {
//                pNetwork = DataBaseManager::Instance()->getDbcNetwork(this->bus());
//            }
//            XFrameData fd(bus, dlen, id, data, cycletime, delay, en, pNetwork);

//            if (!comment.isEmpty()) {
//                fd.setComment(comment);
//            }

//            if (fd.isCanFrame()){
//                bool isFD = blockMsg["fd"].data() == "true" ? true : false;
//                fd.setFlexibleDataRateFormat(isFD);
//            }
//            std::sort(fd.m_modifiers.begin(), fd.m_modifiers.end());
//            /// @date: 2022.12.29 change by mahg
//            /// @brief:读取完配置要更新SIGNAL中的信号值
//            QList<Modifier> &modifiers = fd.m_modifiers;
//            for(int i=0;i<modifiers.size();i++)
//            {
//                const Vector::DBC::Signal *sg=modifiers.at(i).m_xDbSignal.getDbcSignalPtr();
//                uint64_t raw=sg->decode((const uint8_t*)fd.data().data());
//                modifiers[i].m_rawValue=raw;
//                modifiers[i].m_phyValue=sg->rawToPhysicalValue(raw);
//                qInfo()<<modifiers.at(i).m_xDbSignal.name()<<"raw:"<<raw<<"m_phyValue:"<<modifiers[i].m_phyValue;
//            }
//            appendSendDataCyclic(fd,true);
//        }
//	}
}

void XVirBlock::saveConfig()
{
//    m_sectionConfig.clearBlock();

//    m_sectionConfig["PyScript"] = sapyPath;

//	int rows = m_sendingDataCyclic.size();

//	for(int i = 0; i < rows; i++) {
//		XFrameData &xd = m_sendingDataCyclic[i];
//        QString nodeNamePrefix = "IGB";
//        if (xd.isFlexRayFrame()) {
//            nodeNamePrefix = "IGBFR";
//        }
//        QString blockName = QString("%1_msg%2").\
//                arg(this->getName()).\
//                arg(i+1, 4, 10, QChar('0'));
//        IniNode &blockMsg = m_sectionConfig[blockName];
//		blockMsg["id"] = QString::number(xd.id(), 16);
//        blockMsg["channel"] = QString::number(xd.bus());
//        blockMsg["dlen"] = QString::number(xd.dataLen());
//        blockMsg["en"] = (xd.isEnable() == true) ? "true" : "false";
//        blockMsg["cycletime"] = QString::number(xd.cycleTime());
//        blockMsg["delay"] = QString::number(xd.delayTime());
//        blockMsg["data"] = QString(xd.data().toHex().data());
//        blockMsg["fd"] = (xd.hasFlexibleDataRateFormat()) ? "true" : "false";
//        blockMsg["isDb"] = xd.isDbAttached() ? "true" : "false";
//        blockMsg["comment"] = xd.comment();
//        if (xd.isFlexRayFrame()) {
//            blockMsg["frFlags"] = QString::number(xd.frFlags());
//            blockMsg["frOffset"] = QString::number(xd.frOffset());
//            blockMsg["frRepetition"] = QString::number(xd.frRepetition());
//            blockMsg["frChannel"] = QString::number(xd.frChannel());
//            blockMsg["frTxMode"] =  QString::number(xd.frTxMode());
//        } else if (xd.isCanFrame()){
//            blockMsg["fd"] = (xd.hasFlexibleDataRateFormat()) ? "true" : "false";
//        }
//	}
//    m_initCount = rows;

}

XBlock::~XBlock()
{
	emit stopWorker();
	m_workerThread->quit();
	m_workerThread->wait();

//    delete m_sf;

#ifdef Q_PLATFORM_WIN
	//timeEndPeriod(1);
#endif
}

void XBlock::clearSendDataCyclic()
{
    sendCyclicMutex.lock();
    m_sendingDataCyclic.clear();
    sendCyclicMutex.unlock();
}

void XBlock::appendSendDataCyclic(const XFrameData &frame,bool isFromConfig)
{
    TotalMessage &totalmsgs = AppSingleton<TotalMessage>::instance();
    QSharedPointer<XFrameData> fd = totalmsgs.GetFrame(frame,isFromConfig);
    m_nodeMsgs.insert(frame.name(), totalmsgs.GetExistFrameByName(frame.name()));
    QList<Modifier> &modifiers =fd->m_modifiers;

    QMutexLocker lock(&sendCyclicMutex);
    m_sendingDataCyclic.append(*(fd.data()));

}

void XBlock::removeSendDataCyclic(int position)
{
    sendCyclicMutex.lock();
    Q_ASSERT(m_sendingDataCyclic.count() > position);
    m_sendingDataCyclic.removeAt(position);
    sendCyclicMutex.unlock();
}

void XBlock::enableSendDataCyclic(bool enable, bool isEventInclude)
{
    sendCyclicMutex.lock();
    for (int i = 0; i < m_sendingDataCyclic.count(); i++) {
        if ((!isEventInclude) &&
                (m_sendingDataCyclic[i].cycleTime() == 0)) {
            continue;
        }
        m_sendingDataCyclic[i].setEnable(enable);
    }
    sendCyclicMutex.unlock();
}

int XBlock::getSendDataIndexById(quint32 id)
{
    int i;
    for (i = 0; i < m_sendingDataCyclic.count(); i++) {
        if (m_sendingDataCyclic[i].id() == id)
            return i;
    }
    return -1;
}

int XBlock::getSendDataIndexByName(QString msgName)
{
    for(int i = 0; i< m_sendingDataCyclic.count(); i++) {
        if (m_sendingDataCyclic[i].name() == msgName)
            return i;
    }
    return -1;
}

XFrameData* XBlock::getSendDataFrameById(quint32 id)
{
    for(int i = 0; i< m_sendingDataCyclic.count(); i++) {
        if (m_sendingDataCyclic[i].id() == id)
            return &m_sendingDataCyclic[i];
    }
    return nullptr;
}
XFrameData* XBlock::getSendDataFrameByName(QString msgName)
{
    for(int i = 0; i< m_sendingDataCyclic.count(); i++) {
        if (m_sendingDataCyclic[i].name() == msgName)
            return &m_sendingDataCyclic[i];
    }
    return nullptr;
}

void XBlock::removeSendDataCyclicById(quint32 id)
{
    sendCyclicMutex.lock();
    int i = getSendDataIndexById(id);
    if (i != -1)
        m_sendingDataCyclic.removeAt(i);
    sendCyclicMutex.unlock();
}

void XBlock::removeNodeMessage()
{
//    TotalMessage &totalmsgs = AppSingleton<TotalMessage>::instance();
//    int num = 0;
//    for(auto iter = m_nodeMsgs.cbegin();iter!=m_nodeMsgs.cend();iter++)
//    {
//        if(num==0)
//        {
//            /// @date: 2023.01.12 change by mahg
//            /// @brief:当添加多个节点时，有些节点中的消息index为INVALID，没有配置到WIZBUS，此时不需要删除了
//            quint16 index = iter.value()->frMsgIndex();
//            if (index != XFrameData::FRMSG_INVALID_INDEX)
//            {
//                iter.value().data()->setEnable(false);
//                FRCommander::updateFrMsg2Device(*(iter.value().data()), m_pro);
//                FRCommander::deleteFrMsg2Device(*(iter.value().data()), m_pro);
//            }
//        }

//        totalmsgs.removeTotalMessageByName(iter.key());

//    }
}

void XBlock::enableSendDataCyclicById(quint32 id, bool enable)
{
    sendCyclicMutex.lock();
    int i = getSendDataIndexById(id);
    if (i != -1)
        m_sendingDataCyclic[i].setEnable(enable);
    sendCyclicMutex.unlock();

}

void XBlock::updateSendDataCyclicById(quint32 id, const XFrameData &frame)
{
    sendCyclicMutex.lock();
    int i = getSendDataIndexById(id);
    if (i != -1)
        m_sendingDataCyclic[i] = frame;
    sendCyclicMutex.unlock();
}

void XBlock::updateSendDataCyclicByName(QString msgName, const XFrameData &frame)
{
    sendCyclicMutex.lock();
    int i = getSendDataIndexByName(msgName);
    if (i != -1)
        m_sendingDataCyclic[i] = frame;
    sendCyclicMutex.unlock();
}

void XBlock::active()
{
	setTimerState(XSendWorker::TimerRunning);
}

void XBlock::deActive()
{
    setTimerState(XSendWorker::TimerStop);
}

QMap<QString, QSharedPointer<XFrameData> > *XBlock::getNodeMsgsPointer()
{
    return &m_nodeMsgs;
}

void XBlock::setTimerState(XSendWorker::TimerState s)
{
	emit sigSetTimerState(s);
}


void XBlock::logToFile(const FrameData &fd, const char* mode)
{
	if ((m_type == BlockType::Root) || (m_type == BlockType::Real)) {
		m_pLogger->writeFrame(fd);
    }
}

void XBlock::setSapyPath(const QString &newSapyPath)
{
    sapyPath = newSapyPath;
}

const QString &XBlock::getSapyPath() const
{
    return sapyPath;
}

void XBlock::newFrame(FrameDataWrapper &fdWrapper, frameMode mode)
{
    const char *s[] = {"Rx", "Tx"};

    if(mode != Native) {
        fdWrapper.m_isRx = (mode == frameMode::Rx)?true:false;
    }
    emit recvFrame(fdWrapper);

	if(m_sf->getLogger() != 0)
        logToFile(*fdWrapper.m_fdPtr.data(), s[mode]);

    BsCore &bsCore = AppSingleton<BsCore>::instance();
    if (bsCore.moduleExist(this->m_name)) {
        emit bsCore.eventTriggerByModule(this->m_name, BsCore::eMessage, QVariant::fromValue(fdWrapper));
    }
}

//XRootBlock::XRootBlock(SimulationView *v, QString n)
//    : XBlock(v, n, new SimulationRootFrame(v, this, n), BlockType::Root)
//{
//}

//XRootBlock::~XRootBlock()
//{
//    qDebug()<<"hereessssssssssssssssss";
//}

void XRootBlock::fillWindow(IniNode &ib)
{
//	QStringList attr;
//	ib.getChildName(attr);

//	for(int i = 0; i < attr.size(); i++) {
//        const QString &attrName = attr[i];
//        QStringList ns = attrName.split("_");
//        if(ns[0] == "GraphicWindow" || ns[0] == "DataWindow") {
//            int busOfName = -1;
//            bool ret = Utils::Helper::extractParmFromMdiIniName(attrName, &busOfName, nullptr);
//            if (ret && (busOfName == bus())) {
//                QString name = attrName.mid(0, (attrName.indexOf("_")));
//                MdiWindowType type = eMWT_INVALID;
//                if (name == DataWindow::dataWindow) {
//                    type = eMWT_DATA;
//                } else if (name == GraphicWindow::graphicWindow) {
//                    type = eMWT_GRAPHIC;
//                }
//                if (type == eMWT_INVALID) {
//                    continue;
//                }

//                m_sf->createMdiWindow(type, attrName);
////                m_sf->fillMenu(attrName.mid(0, (attrName.indexOf("_"))),
////                               attrName.mid((attrName.indexOf("_") + 1)));
//            }
//		}
//    }
}

void XRootBlock::saveConfig()
{
//    m_sf->saveConfig();

//    //TODO: all interface use one root node, need to change pyscript save funtion
//    m_sectionConfig["PyScript"] = sapyPath;
}

void XRootBlock::readConfig()
{
//    QString filePath = m_sectionConfig["PyScript"].data();
//    if (!filePath.isEmpty()) {
//        if (!QFileInfo(filePath).exists()) {
//            QString newFileName;
//            if (appsk::utils::getSameFileInDiffDir(QFileInfo(filePath).fileName(), QFileInfo(m_pro->getFileName()).absolutePath(), newFileName)) {
//                m_sectionConfig["PyScript"] = newFileName;
//                filePath = newFileName;
//            }
//        }

//        this->setSapyPath(filePath);
//        BsCore &bsCore = AppSingleton<BsCore>::instance();
//        appsk::utils::convertSapyDependentFilesToLogPath(filePath);
//        QString pyPath = appsk::utils::convertSapyToPy(filePath, appsk::utils::execPyDir);
//        bsCore.addNodeFile(pyPath, QVariant::fromValue(this));
//    }
//	IniNode &dw = m_view->getProject()->getConf(DataWindow::dataWindow + QString("s"));
//	IniNode &gw = m_view->getProject()->getConf(GraphicWindow::graphicWindow + QString("s"));
//    fillWindow(dw);
//	fillWindow(gw);
}


//XRealBlock::XRealBlock(SimulationView *v, QStringList n) : XBlock(v, SimulationFrame::multi_real, new SimulationRealFrame(v, this, n), BlockType::Real)
//{
//	nameList = n;
//    qInfo()<<"build real block1";
//}

//XRealBlock::XRealBlock(SimulationView *v, QString n, int m) : XBlock(v, n, new SimulationRealFrame(v, this, n, m), BlockType::Real)
//{
//    nameList.append(n);
//    qInfo()<<"build real block2";
//}

//XReplayBlock::XReplayBlock(SimulationView *v, QString n)
//    : XVirBlock(v, n, new SimulationReplayFrame(v,this, n), BlockType::Replay)
//{

//    m_replayWorker = new XReplayWorker(m_pro, this);


//    connect(this, &XReplayBlock::stopWorker, m_replayWorker, &XReplayWorker::stopReplay);

//    connect(m_replayWorker, &XReplayWorker::sigReplayAutoStart, static_cast<SimulationReplayFrame *>(m_sf), &SimulationReplayFrame::on_firstButton_clicked);

//    connect(static_cast<SimulationReplayFrame *>(m_sf),
//            &SimulationReplayFrame::setReplayConfig,
//            m_replayWorker,
//            &XReplayWorker::setReplayConfig);
//    connect(m_replayWorker,
//        &XReplayWorker::replayFail,
//        static_cast<SimulationReplayFrame *>(m_sf),
//        &SimulationReplayFrame::replayStartFail);

//    connect(m_replayWorker,
//        &XReplayWorker::setButtonStatus,
//        static_cast<SimulationReplayFrame *>(m_sf),
//        &SimulationReplayFrame::setButtonStatus);


//    connect(m_replayWorker, &XReplayWorker::sigFrameEnabled, m_sf, &SimulationFrame::setEnabled);
//    deActive();
//}

//XReplayBlock::~XReplayBlock()
//{
//    emit this->stopWorker();
//}

//void XReplayBlock::startReplay()
//{


//    if(m_replayWorker->m_replayState==ReplayStop)
//    {
//        m_replayWorker->setReplayTime();
//        m_replayWorker->startReplay();
//    }
//    else
//        m_replayWorker->resumePeplay();

//}

//void XReplayBlock::pauseReplay()
//{
//    m_replayWorker->pauseReplay();
//}

//void XReplayBlock::stopReplay()
//{
//    m_replayWorker->stopReplay();
//}


//XVirBlock::XVirBlock(SimulationView *view, QString n, SimulationFrame *sf, BlockType type) :
//    XBlock(view, n, sf, type)
//{

//}

