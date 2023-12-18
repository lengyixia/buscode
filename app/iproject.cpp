//#include "utils.h"
//#include "libqtfibex/inc/FibexFile.h"
//#include "mainwindow.h"
//#include "framedata.h"
//#include "datawindow.h"
//#include "graphicwindow.h"
//#include "deviceconfig.h"
//#include "connectdialog.h"
//#include "xdialogobjselect.h"
//#include "msgsenderdialog.h"
//#include "upgradedialog.h"
//#include "xbusframe.h"
//#include "sscreenconfigdialog.h"
//#include "devtracedialog.h"
//#include "logtocsvdialog.h"
//#include "fr_commander.h"
//#include "logviewindow.h"
//#include "xframedispatcher.h"
//#include "carconfigwindow.h"
//#include "diagnosticwindow.h"
//#include "scheduletabledialog.h"
//#include "PythonQt.h"
//#include "update/updatedialog.h"
//#include "script/pythonIDE.h"
//#include "script/bscore.h"
//#include "pythonConsoleWindow.h"
//#include "Python.h"
//#include "QProcessEnvironment"
//#include <QMessageBox>
//#include "channelseldialog.h"
//#include "connobject.h"
//#include "statisticsdialog.h"
#include "iproject.h"

//#ifdef Q_OS_LINUX
//#include "inputname.h"
//#endif
///// @date: 2023.08.30 change by name
///// @brief:
//extern bool isChinese;
//void IProject::tabChanged(int ni)
//{
//    m_currentTab = ni;
//}

//int IProject::renameWinName(QString winPre, QString src, QString dst)
//{
//    IniNode &blockWindow(getConf(winPre + "s"));
//    QString oldName = winPre + "_" + src, newName = winPre + "_" + dst;
//    QStringList attr;

//    blockWindow.getChildName(attr);

//    if(attr.contains(oldName) == false)
//        return -1;

//    if(attr.contains(newName) == true)
//        return -1;

//    blockWindow.reName(oldName, newName);

//    emit modifyWinName(src, dst);

//    return 0;
//}

//int IProject::renameWinName(QString src, QString dst)
//{
//    QString winType;

//    if(findWinType(src,winType) == 0)
//        return renameWinName(winType, src, dst);

//    return -1;
//}

//int IProject::findWinType(QString win, QString &type)
//{
//    IniNode &blockDatawindow(getConf(QString(DataWindow::dataWindow) + "s"));
//    IniNode &blockGraphicwindow(getConf(QString(GraphicWindow::graphicWindow) + "s"));
//    QStringList attr;

//    blockDatawindow.getChildName(attr);
//    if(attr.contains(QString(DataWindow::dataWindow) + "_" + win)) {
//        type = QString("DataWindow");
//        return 0;
//    }
//    else {
//        blockGraphicwindow.getChildName(attr);
//        if(attr.contains(QString(GraphicWindow::graphicWindow) + "_" + win)) {
//            type = QString("GraphicWindow");
//            return 0;
//        }
//    }
//    return -1;
//}
////int IProject::getMaxWinIdx(QString winPre, QString rName)
////{
////    IniNode &blockWindow(getConf(winPre + "s"));
////    QStringList attr;
////    QString i;
////    int max = 0;

////    if(winPre == GraphicWindow::graphicWindow)
////        max = 100;

////    blockWindow.getChildName(attr);

////    foreach(i, attr) {
////        QStringList n = i.split("_");
////        if(n.size() == 3) {
////            if(n[1] == rName && Utils::Base::isDigitStr(n[2]) == 0) {
////                if(max < n[2].toInt())
////                    max = n[2].toInt();
////            }
////        }
////    }

////    return max + 1;
////}

//void IProject::notifyFrameToRoot(int bus, FrameDataWrapper &fdWrapper, bool rx)
//{
//#ifdef DIAGNOSTIC_SUPPORT
//    if(rx == true && dag && dag->getEn() == true)
//        dag->rxFromCan(fd);
//#endif
////    getMw()->getSmWindow().at(bus)->getView()->getRoot()->newFrame(fdWrapper, rx ? XBlock::Rx : XBlock::Tx);
//}

//void IProject::testF(int op)
//{
//#if 0
//    if(bus == 0)
//        renameWinName("ICITS1_100", "ICITS1_a");
//    else if(bus == 1)
//        deleteWin("ICITS1_100");
//#elif 0
//    int idx = 0;

//    if(bus == 0)
//        idx = getMaxWinIdx(DataWindow::dataWindow, "ICITS1");
//    else if(bus == 1)
//        idx = getMaxWinIdx(GraphicWindow::graphicWindow, "ICITS1");
//    qDebug()<<"maxwin is " << idx;
//#elif 0
//    if(op== 0) {

//        //QString file = "d:\\ictui\\icds.hex";
//        QString file = "d:\\ictui\\output";
//        upgradePrepare(file);
//    }
//    else if(op== 1) {

//        QString file = "d:\\ictui\\icds.hex", fwTag = "ICITS2";

//        genUpgradeFile(file, fwTag);
//    }
//#endif
//}

//void IProject::notifyFrameToScheduleBlock(int bus, FrameDataWrapper &fdWrapper, bool rx)
//{
//    //lin rx tx has some problem in wizbus
////    if (!rx) {
////        return;
////    }

////    QList<XBlock*> xbs = getMw()->getSmWindow().at(bus)->getView()->getXbs();
////    XBlock *block = nullptr;
////    for (auto xblock : xbs) {
////        if (xblock->type() == XBlock::BlockType::ScheduleTable) {
////            block = xblock;
////            break;
////        }
////    }

////    if (block == nullptr) {
////        return;
////    }

////    ScheduleTableDialog *scheduleDialog = dynamic_cast<SimulationScheduleFrame*>(block->getFrame())->scheduleTableDialog();

////    if (scheduleDialog == nullptr) {
////        return;
////    }

////    scheduleDialog->receiveFrame(fdWrapper);
//}

//void IProject::showConf()
//{
//    m_projectConfigDialog->show();
//}


//void IProject::showConnectDialog()
//{
//    m_connectDialog->show();
//}

//void IProject::showLogViewWindow()
//{
//    if (m_logView == nullptr) {
//        m_logView = new LogViewWindow(this, 0, this->mw);
//    }
//    m_logView->showNormal();
//}

//void IProject::createUpdateWindow(MainWindow* w)
//{
//    m_updateDialog = new UpdateDialog(this, w);
////    connect(m_updateDialog, &UpdateDialog::newVersionNotify, w, &MainWindow::setNewActionStyle);
////    connect(w, &MainWindow::writeCurVer, m_updateDialog, &UpdateDialog::writeCurVer);
//    m_updateDialog->hide();
//    m_updateDialog->checkForUpdates();
//}

//void IProject::createSapyIDE(MainWindow *w)
//{
//    sapyIDE = new pythonIDE(w);
//    sapyIDE->hide();
//}

//void IProject::createConsoleWindow(MainWindow *w)
//{
//    BsCore &bscore = AppSingleton<BsCore>::instance();
//    PythonQtScriptingConsole *console = bscore.container()->createNewConsole(w, Qt::WindowMinMaxButtonsHint);
//    m_consoleWindow = new pythonConsoleWindow(console, w);//wj
//    m_consoleWindow->setHidden(true);
//}

//void IProject::showCarConfigWindow()
//{
//    if (m_carConfigWindow == nullptr) {
//        m_carConfigWindow = new CarConfigWindow(this, this->mw);
//    }
//    m_carConfigWindow->showNormal();
//}

//void IProject::showCanStatisticsDialog()
//{
//    m_canStatisticsDialog->showNormal();
//}

//void IProject::execChannelSelDialog(int page,QString &chnName)
//{
////    int type = Channel::CHANNEL_CAN + page;
////    if(type<=Channel::CHANNEL_BEGIN || type>=Channel::CHANNEL_END) return;
////    m_channelSelDialog->setNeedValue(&chnName,Channel::CHANNEL_TYPE(type));
////    m_channelSelDialog->exec();
//}

//void IProject::showDiagnosticWindow()
//{

//    m_diagnosticWindow->showNormal();
//}


//void IProject::showLogConvertDialog()
//{
//    LogToCsvDialog dialog(this);
//    if (dialog.exec() == QDialog::Accepted) {
//#ifndef F_NO_DEBUG
//        qDebug() << "convert bin to csv finished";
//#endif
//    }
//}

//void IProject::showUpdateDialog()
//{
//    m_updateDialog->show();
//}


//int IProject::saveConf(bool isLocationTobeIndicated)
//{
//    QString fn;

//    if(isLocationTobeIndicated || iconf->isNull()) {

//        IniNode &node = getConf(ProjectConfigDialog::project);

//        fn = QFileDialog::getSaveFileName(NULL, tr("Save File"), node[ProjectConfigDialog::name]() + ".pici", tr("icits (*.pici)"));

//        if(fn == "")
//            return -1;
//        QFile file(fn);
//        if(file.exists())
//        {
//            //ask if cover the file
//            QMessageBox::StandardButton bt = QMessageBox::question(NULL,
//                                                                   tr("Overwrite?"),
//                                                                   tr("The project file already exists. Do you confirm to overwrite it?"));

//           if(QMessageBox::Yes!=bt)
//           {
//             return -1;
//           }
//        }

//        QFileInfo fi(fn);

//        node[ProjectConfigDialog::name] = fi.baseName();
//    }

//#ifndef F_NO_DEBUG
//    qDebug()<<"fetch the data from non-save button gui";
//#endif

//    if (m_diagnosticWindow != nullptr) {
//        m_diagnosticWindow->feedbackConfig(0, 0);
//    }
//    iconf->savePreDefinedConfig(fn);

//    return 0;
//}

//void IProject::exportProject(const QString &dirName)
//{
//    if (dirName.isEmpty()) {
//        return;
//    }

//    QDir exportDir(dirName);
//    if (!exportDir.exists()) {
//        return;
//    }

//    QString confFileName = dirName + "/" + exportDir.dirName() + ".pici";
////    QFile file(confFileName);
////    file.open(QIODevice::ReadOnly);
////    file.close();

//    IniNode &node = getConf(ProjectConfigDialog::project);
//    node[ProjectConfigDialog::name] = exportDir.dirName() + ".pici";

//    if (m_diagnosticWindow != nullptr) {
//        m_diagnosticWindow->feedbackConfig(0, 0);
//    }
//    iconf->savePreDefinedConfig(confFileName, true);
//}

//void IProject::showDeviceConfigDialog()
//{
//    if (!m_deviceConfigDialog) {
////        m_deviceConfigDialog = new DeviceConfig(this, mw);
////        m_deviceConfigDialog->setModal(false);
////        QString curDevName="";
////        wbSetRecvDevRawDataCallBack((const wb_uint8_t *)curDevName.toUtf8().constData(),std::bind(&DeviceConfig::handleCmdResponse5,m_deviceConfigDialog,std::placeholders::_1,std::placeholders::_2));
//    }

////    m_deviceConfigDialog->initAndShow();
//}

//void IProject::showDialogSScreen()
//{
//    if (!m_sscreenConfigDialog) {
//        m_sscreenConfigDialog = new SScreenConfigDialog(this, mw);
//        m_sscreenConfigDialog->setModal(false);
//    }

//    m_sscreenConfigDialog->initAndShow();
//}

//void IProject::showDevTraceDialog()
//{
//    //if (!m_devTraceDialog) {
//    m_devTraceDialog = new DevTraceDialog(this, mw);
//    m_devTraceDialog->setModal(false);
//    //}

//    m_devTraceDialog->show(); //initAndShow();
//}


//int IProject::showSaveBox()
//{
//    QMessageBox warn(QMessageBox::Warning,
//                                   tr("Warning"),
//                                   tr("Do you want to save this project?"));

//    warn.setStandardButtons (QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
//    if (isChinese)
//    {
//        warn.button(QMessageBox::Yes)->setText(tr("是"));
//        warn.button(QMessageBox::No)->setText(tr("否"));
//        warn.button(QMessageBox::Cancel)->setText(tr("取消"));

//    }
//    auto ret = warn.exec();
//    switch(ret) {
//        case(QMessageBox::Yes):
//            saveConf();
//            break;
//        case(QMessageBox::No):
//            break;

//        default:
//            return -1;
//    }
//    return 0;
//}

//void IProject::closeProject()
//{
//    FRCommander::deleteAllFrMsg2Device(this);
//    disconnect(DataBaseManager::Instance(), &DataBaseManager::networkDbUpdated, sapyIDE, &pythonIDE::handleDatabaseUpdated);
//    Sleep(300);
//    closeDevice();

//    /// @date: 2023.06.09 change by mahg
//    /// @brief:解决在新建和加载项目时内存泄漏问题
//    qInfo()<<"start stop!!!!!!!!!!!!";
//    m_dispatcher->stopWork();
//    m_dispatcherThread->quit();
//    m_dispatcherThread->wait();
//    m_dispatcher->deleteLater();
//    m_dispatcherThread->deleteLater();
//    if(m_diagnosticWindow)
//            m_diagnosticWindow->deleteLater();
//    m_dialogMsgSender->deleteLater();
//    m_dialogUpgrade->deleteLater();
//    m_allSignalSelectDialog->deleteLater();
//    m_ldfSignalSelectDialog->deleteLater();
//    m_ldfMsgSelectDialog->deleteLater();
//    m_ldfNodeSelectDialog->deleteLater();
//    m_fibexSignalSelectDialog->deleteLater();
//    m_fibexMsgSelectDialog->deleteLater();
//    m_fibexNodeSelectDialog->deleteLater();
//    m_dbcsignalSelectDialog->deleteLater();
//    m_dbcmsgSelectDialog->deleteLater();
//    m_dbcnodeSelectDialog->deleteLater();
//    m_connectDialog->deleteLater();
//    m_projectConfigDialog->deleteLater();
//    m_channelSelDialog->deleteLater();
//    m_canStatisticsDialog->deleteLater();

//    qInfo()<<"end stop!!!!!!!!!!!!!";

//}

////void IProject::closeProjectnew()
////{
////    FRCommander::deleteAllFrMsg2Device(this);
////    disconnect(DataBaseManager::Instance(), &DataBaseManager::networkDbUpdated, sapyIDE, &pythonIDE::handleDatabaseUpdated);
////    Sleep(300);
////    closeDevice();

////    /// @date: 2023.06.09 change by mahg
////    /// @brief:解决在新建和加载项目时内存泄漏问题
////    qInfo()<<"start stop!!!!!!!!!!!!";
////    m_dispatcher->stopWork();
////    m_dispatcherThread->quit();
////    m_dispatcherThread->wait();
////    m_dispatcher->deleteLater();
////    m_dispatcherThread->deleteLater();
////    if(m_diagnosticWindow)
////            m_diagnosticWindow->deleteLater();
////    m_dialogMsgSender->deleteLater();
////    m_dialogUpgrade->deleteLater();
////    m_allSignalSelectDialog->deleteLater();
////    m_ldfSignalSelectDialog->deleteLater();
////    m_ldfMsgSelectDialog->deleteLater();
////    m_ldfNodeSelectDialog->deleteLater();
////    m_fibexSignalSelectDialog->deleteLater();
////    m_fibexMsgSelectDialog->deleteLater();
////    m_fibexNodeSelectDialog->deleteLater();
////    m_dbcsignalSelectDialog->deleteLater();
////    m_dbcmsgSelectDialog->deleteLater();
////    m_dbcnodeSelectDialog->deleteLater();
////    m_connectDialog->deleteLater();
////    m_projectConfigDialog->deleteLater();

////    qInfo()<<"end stop!!!!!!!!!!!!!";

////}

IProject::IProject(QWidget *m, const QString &f)
    : Project(m)
//    , iconf(new Iconfig(f))
{
    if (!f.isNull() && !f.isEmpty()) {
        m_fileName = f;
    }

//    PythonQt::self()->init(/*PythonQt::IgnoreSiteModule|*/PythonQt::RedirectStdOut);
}

//void IProject::startDispatcherWorker()
//{
//    m_dispatcherThread = new QThread();
//    m_dispatcher = new XFrameDispatcher(this);
//    m_dispatcher->moveToThread(m_dispatcherThread);
//    QObject::connect(m_dispatcherThread, &QThread::started, m_dispatcher, &XFrameDispatcher::run);
////    QObject::connect(m_dispatcherThread, &QThread::finished, m_dispatcher, &XFrameDispatcher::deleteLater);
////    QObject::connect(m_dispatcherThread, &QThread::finished, m_dispatcherThread, &QThread::deleteLater);

//    m_dispatcherThread->start(QThread::HighPriority);
//}

//void IProject::stopDispatcherWorker()
//{
//    /// @date: 2023.06.09 change by mahg
//    /// @brief:  在closeporject 函数中实现
////    m_dispatcher->stopWork();

////    if(m_dispatcherThread && (!m_dispatcherThread->isFinished())) {
////        m_dispatcherThread->quit();
////        if(!m_dispatcherThread->wait()) {
////            qWarning() << "can't stop thread";
////        }
//    //    }
//}

//void IProject::connectSignalAboutChannel()
//{
////    ConnObject &connObj =  AppSingleton<ConnObject>::instance();
////    connect(&connObj,&ConnObject::updateChnList,m_projectConfigDialog,&ProjectConfigDialog::onUpdateChnList,Qt::QueuedConnection);
////    connect(&connObj,&ConnObject::updateChnStat,m_projectConfigDialog,&ProjectConfigDialog::onUpdateChnStat,Qt::QueuedConnection);

////    connect(&connObj,&ConnObject::updateChnList,m_channelSelDialog,&ChannelSelDialog::onUpdateChnList,Qt::QueuedConnection);
////    connect(&connObj,&ConnObject::updateChnStat,m_channelSelDialog,&ChannelSelDialog::onUpdateChnStat,Qt::QueuedConnection);

////    connect(&connObj,&ConnObject::updateChnList,this,&IProject::updateChnTypeConnState,Qt::QueuedConnection);

////    connect(&connObj,&ConnObject::updateChnList,m_canStatisticsDialog,&StatisticsDialog::onUpdateChnList,Qt::QueuedConnection);
////    connect(&connObj,&ConnObject::updateChnStat,m_canStatisticsDialog,&StatisticsDialog::onUpdateChnStat,Qt::QueuedConnection);

////    /// @date: 2023.07.27 change by whm
////    /// @brief:信号连接完成才能设置回调
////    m_connectDialog->setSpxCallBack();
//}

//void IProject::startProject()
//{
//    startDispatcherWorker();
//    m_projectConfigDialog = new ProjectConfigDialog(this, mw);
//    m_channelSelDialog = new ChannelSelDialog(mw);
//    m_connectDialog = new ConnectDialog(mw);
//    m_dbcnodeSelectDialog = new XDialogDbcNodeSelect(this, mw);
//    m_dbcmsgSelectDialog = new XDialogDbcMsgSelect(this, mw);
//    m_dbcsignalSelectDialog = new XDialogDbcSignalSelect(this, mw);
//    m_fibexNodeSelectDialog = new XDialogFibexNodeSelect(this, mw);
//    m_fibexMsgSelectDialog = new XDialogFibexMsgSelect(this, mw);
//    m_fibexSignalSelectDialog = new XDialogFibexSignalSelect(this, mw);
//    m_ldfNodeSelectDialog = new XDialogLdfNodeSelect(this, mw);
//    m_ldfMsgSelectDialog = new XDialogLdfMsgSelect(this, mw);
//    m_ldfSignalSelectDialog = new XDialogLdfSignalSelect(this, mw);
//    m_allSignalSelectDialog = new XDialogAllSignalSelect(this, mw);
//    m_dialogUpgrade = new UpgradeDialog(this, mw);
//    m_dialogMsgSender = new MsgSenderDialog(this, mw);
////    m_canStatisticsDialog = new StatisticsDialog(Channel::CHANNEL_CAN,mw);

//    QString diagnosticName = "DiagnosticWindow";
//    IniNode &node = getConf(diagnosticName);
////    if (m_diagnosticWindow == nullptr) {
////        m_diagnosticWindow = new DiagnosticWindow(diagnosticName, node, this, -1, this->mw, UDSTPType::UDSOverCan);
////    }
//}

IProject::~IProject()
{
    /// @date: 2023.06.09 change by mahg
    /// @brief: 之前close过了
//    closeProject();


    // move to simulation view
//    for (const auto xb : xbs) {
//        xb->getView()->del(xb);
//    }

//    stopDispatcherWorker();

////    if (m_diagnosticDialogDoIP) {
////        delete m_diagnosticDialogDoIP;
////    }
////    delete m_updateDialog;
//    delete iconf;
}

//QString IProject::getFileName() const
//{
//    return m_fileName;
//}

//const QString &IProject::devVersion() const
//{
//    return m_devVersion;
//}

//pythonIDE *IProject::getSapyIDE() const
//{
//    return sapyIDE;
//}

//pythonConsoleWindow *IProject::consoleWindow() const
//{
//    return m_consoleWindow;
//}

//void IProject::setLight(int s)
//{
//    // replace with mainwindow.setLight();
//    //getMw()->setLight(s);
//    //m_connectDialog->setHighlight(s);
//    hwReady = 1 - s;
//}

////void IProject::updateDeviceConnState(const QString &devName, bool isConnected)
////{
////    m_connectDialog->updateDeviceConnState(devName, isConnected);

////    if(isConnected) {
////        m_dialogUpgrade->recordDeviceVersion();
////        emit showMessage(QString("%1 has been connected").arg(devName));
////        setLight(0);

////        // trigger all flexray nodes/igbs onConnected actions
////        FRCommander::deleteAllFrMsg2Device(this);

////        for (int i = BUS_PHY_START_INDEX; i < BUS_PHY_END_INDEX; i++) {
////            SimulationWindow* sm = getMw()->getSmWindow().at(i);
////            QList<XBlock*> xbs =  sm->getView()->getXbs();
////            for (auto xb : xbs) {
////                xb->onDevConnectedInternal();
////            }
////        }
////    } else {
////        emit showMessage(QString("%1 has been closed").arg(devName));
////        setLight(1);
////    }

////    emit devConnectStateChanged(isConnected);
////}

//void IProject::updateChnTypeConnState(const QList<Channel> &chnList)
//{
//    bool canStatus = false; //false表示未连接
//    bool linStatus = false;
//    bool allStatus = false;

//    //i<chnList.size() && !canStatus && !linStatus
////    for(int i =0;i<chnList.size();++i)
////    {
////        if(chnList.at(i).type == Channel::CHANNEL_CAN)
////        {
////            canStatus = true;
////        }
////        else if(chnList.at(i).type == Channel::CHANNEL_LIN)
////        {
////            linStatus = true;
////        }
////    }
//    allStatus = (canStatus || linStatus);

////    getMw()->setLight(Channel::CHANNEL_CAN,canStatus);
////    getMw()->setLight(Channel::CHANNEL_LIN,linStatus);
////    getMw()->setLight(Channel::CHANNEL_ALL,allStatus);

//    m_connectDialog->setStatusLabel(allStatus);

//    hwReady = allStatus ? 1 : 0;
//}


////void IProject::verifyHW(int s, int type)
////{
////    if(s == 0) {
////        emit showMessage("ICITIS Open Success");
////        setLight(0);
////        if(nextAuto == 1)
////            setAction(1);
////    }
////    else {
////        emit showMessage("ICITIS Verified Error");
////        setLight(1);
////    }

////    hwMode = s + type;
////    dumpHwMode();
////    nextAuto = 0;
////}

//void IProject::dumpHwMode()
//{
//    switch(hwMode) {
//        case(OLD_HW_VER):
//#ifndef F_NO_DEBUG
//            qDebug()<<"OLD_HW_VER";
//#endif
//            break;
//        case(NEW_HW_LOW):
//#ifndef F_NO_DEBUG
//            qDebug()<<"NEW_HW_LOW";
//#endif
//            break;

//        case(NEW_HW_HIGH_OK):
//#ifndef F_NO_DEBUG
//            qDebug()<<"NEW_HW_HIGH_OK";
//#endif
//            break;
//        case(NEW_HW_HIGH_FA):
//#ifndef F_NO_DEBUG
//            qDebug()<<"NEW_HW_HIGH_FA";
//#endif
//            break;
//    }
//}

//void IProject::notifyTxFrameToXblock(QStringList &txNodes, QStringList &rxNodes, FrameDataWrapper &fdWrapper)
//{
////    for (int i = BUS_PHY_START_INDEX; i < BUS_PHY_END_INDEX; i++) {
////        SimulationWindow* window = getMw()->getSmWindow().at(i);
////        QList<XBlock*> xbs = window->getView()->getXbs();
////        for (int j = 0; j < xbs.size(); j++) {
////            SimulationFrame *frame = xbs[j]->getFrame();
////            QString name = xbs[j]->getName();

////            if(frame->getType() == ItemType::REAL && rxNodes.contains(name))
////                xbs[j]->newFrame(fdWrapper, XBlock::Rx); //notify read node, mark Frame as Rx

////            if(frame->getType() >= ItemType::NODE_START && txNodes.contains(name))
////                xbs[j]->newFrame(fdWrapper, XBlock::Tx); //notify simlation node, mark Frame as Tx
////        }
////    }
//}

//void IProject::notifyRxFrameToXblock(QStringList &txNodes, QStringList &rxNodes, FrameDataWrapper &fdWrapper)
//{
////    qInfo()<<"info Rx node";
////    QList<SimulationWindow*> smlist = getMw()->getSmWindow();
////    for (int i = 0; i < smlist.size(); i++) {
////        SimulationWindow* window = smlist.at(i);
////        if (window == nullptr) continue;
////        QList<XBlock*> xbs = window->getView()->getXbs();
////        for(int j = 0; j < xbs.size(); j++) {
////            if (xbs[j] == nullptr) continue;
////            SimulationFrame *frame = xbs[j]->getFrame();
////            if (frame == nullptr) continue;
////            QString name = xbs[j]->getName();

////            if(frame->getType() >= ItemType::NODE_START && rxNodes.contains(name))
////                xbs[j]->newFrame(fdWrapper, XBlock::Rx); //notify simlation node, mark Frame as Rx

////            if(frame->getType() == ItemType::REAL && txNodes.contains(name) && xbs[j]->isPaused() == false)
////                xbs[j]->newFrame(fdWrapper, XBlock::Tx); //notify read node, mark Frame as Tx
////        }
////    }
//}

//unsigned char IProject::allocXbId()
//{
//    unsigned char i;

//    for(unsigned char id = 1; id < 255; id++) {

//        i = id % 8;

//        if(((1 << i) & ids[id / 8]) == 0) {
//            ids[id / 8] |= (1 << i);
//            return id;
//        }
//    }
//    return 0;
//}

void IProject::handleFrame(const QByteArray &raw)
{
    if(m_action && m_dispatcher)
    {
//        m_dispatcher->recvFrame(raw);
    }
}

//void IProject::initDialogUpgrade()
//{
//    m_dialogUpgrade->init();
//    m_dialogUpgrade->show();
//}

//void IProject::setUpgradeFilePath(QString filePath)
//{
//    m_dialogUpgrade->loadFileFromUpdateDialog(filePath);
//}

//void IProject::initDialogMsgSender()
//{
//    m_dialogMsgSender->show();
//}

//void IProject::sendFrame(const XBusFrame *frame)
//{
//    if(m_action)
//        Project::sendFrame(frame);
//}

//void IProject::initRemote()
//{

//}

//void IProject::initDiagnostics()
//{

//}

void IProject::setAction(int s, int type)
{
    int old = getAction();

    Project::setAction(s);
//    getMw()->setActionUI(s);
    if(s == 1) {
//        m_dispatcher->rxTimeBaseReset();
        emit sigActionStart();
    }
//    if (sapyIDE != nullptr)
//        emit sapyIDE->setAction(s);
    if(type == 1 && s == 0 && old == 1)
        nextAuto = 1;
}

////void IProject::updateCurrentDevice(const QString &arg1)
////{
////    QMetaObject::invokeMethod(current, "updateCurrentDevice",
////                              Qt::QueuedConnection,
////                              Q_ARG(const QString &, arg1));
////}

//void IProject::updateDevVersion(QString devVersion)
//{
//    m_devVersion = devVersion;
//    if (m_updateDialog != nullptr)
//        m_updateDialog->updateDevVersion(m_devVersion);
//}

//void IProject::updateCurrentSN(QString SN)
//{
//    m_currentSN = SN;
//    if (m_updateDialog != nullptr)
//        m_updateDialog->updateCurSNAndDevIdx(SN);
//}

//UDSClient* IProject::getUDSClient()
//{
//    if (m_diagnosticWindow == nullptr) {
//        return nullptr;
//    }

//    return m_diagnosticWindow->getUdsClient();
//}

//UdsServiceObject* IProject::getServiceObjectByName(const QString& serviceName)
//{
//    if (m_diagnosticWindow == nullptr) {
//        return nullptr;
//    }

//    return m_diagnosticWindow->getServiceObjectByName(serviceName);
//}

//void IProject::updateDiagWidget(ServiceObject* service)
//{
//    if (m_diagnosticWindow == nullptr) {
//        return;
//    }

//    m_diagnosticWindow->fillServiceData(service);
//}

//void IProject::diagSettingIsotp()
//{
//    if (m_diagnosticWindow == nullptr) {
//        return;
//    }

//    m_diagnosticWindow->diagSettingIsotp();
//}
