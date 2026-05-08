#include "projectsavehelper.h"
#include "projectmanager.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "graphicwidget.h"
#include "datawindow.h"
#include "sendcanmsgwidget.h"
#include "sendlinmsgwidget.h"
#include "sendfxrmsgwidget.h"
#include "simulationpage.h"
#include "simulationarea.h"
#include "canpredefinednode.h"
#include "fxrpredefinednode.h"
#include "linpredefinednode.h"
#include "lincustomnode.h"
#include "linschedulenode.h"

#include "projectobject.h"
#include "devicelinkmanager.h"
#include "databasemanager.h"
#include "appmessagebox.h"
#include "PanelView.h"
#include "tracepage.h"
#include "appsingleton.h"
#include "bscore.h"
#include "PanelWindow.h"
#include "etharxmlserviceinfo.h"
#include "someipserverclientsettingwindow.h"
#include "pythonhandlercontrol.h"
#include "mainwindow.h"
#include "projectmanager.h"
#include "diagnosewindow.h"
#include "signaldisplaydialog.h"
#include "someiphelp.h"

QString ProjectSaveHelper::savePath="";
using namespace WizbusPorject;
extern bool isChinese;
static void saveModelItem(PAttriArray array, ModelItem *item);
//先保存好所有的数据
//暂时不使用这个函数
//static void setWindowAttribut(const PAttriArray &windowArray,const QRect &geometry,bool isShow)
//{
//    windowArray->setAttribute("X",geometry.x());
//    windowArray->setAttribute("Y",geometry.y());
//    windowArray->setAttribute("Width",geometry.width());
//    windowArray->setAttribute("Height",geometry.height());
//    windowArray->setAttribute("Show",isShow);
//}

//ProjectSaveHelper::ProjectSaveHelper(MainWindow &mainWindow)
//    : m_mainWindow(mainWindow)
//{
//}

//将程序初始化为刚打开时的状态
bool ProjectSaveHelper::checkSaveProject()
{
    //提示保存
    if(ProjectManager::instance()->getProjectChanged())
        if(!confirmCloseProject()) return false;
    auto ui = m_mainWindow->ui;
    //停止项目
    if(AppSingleton<ProjectObject>::instance().isRunning())
    {
        AppSingleton<ProjectObject>::instance().setRunning(false);
        emit pMsgReciever->stopRecv(5000);
        BsCore &bscore = AppSingleton<BsCore>::instance();
        if(PythonQt::self())
            emit bscore.eventTrigger(BsCore::eStop, QVariant("default"));
        // ui->projectStartBtn->setText(isChinese ? "开始" : "START");
        ui->projectStartBtn->setChecked(false);
    }

    //删除所有按钮上的action
    clearToolBtnAction(m_mainWindow->m_diagMenu);
    clearToolBtnAction(m_mainWindow->m_traceMenu);
    clearToolBtnAction(m_mainWindow->m_graphicMenu);
    clearToolBtnAction(m_mainWindow->m_dataMenu);
    clearToolBtnAction(m_mainWindow->m_panelMenu);
    clearToolBtnAction(m_mainWindow->m_statisticsMenu);
    clearToolBtnAction(m_mainWindow->m_logViewMenu);
    clearToolBtnAction(m_mainWindow->m_ecuMenu);
    clearToolBtnAction(m_mainWindow->m_sendMsgMenu);
    clearToolBtnAction(m_mainWindow->m_replayMenu);
    m_mainWindow->initbutton();

    //删除所有的sub窗口
    deleteAllWorkWidget();
    for(int i =ui->tabWidget->count()-1;i>=0;--i)
    {
        QWidget *w = ui->tabWidget->currentWidget();
        ui->tabWidget->removeTab(i);
        delete w;
    }
    m_mainWindow->m_curMdiArea = nullptr;
    m_mainWindow->addPage(0,"Workspace 0");
    m_mainWindow->initAllWinNum();

    //关闭dialog
    closeDialog(m_mainWindow->mappingpage);
    closeDialog(m_mainWindow->databasepage);
    closeDialog(m_mainWindow->m_devConfig);
    DataBaseManager &dbObj = AppSingleton<DataBaseManager>::instance();
    dbObj.unLoadAllDatabases();

    m_mainWindow->databasepage->clearAllPathDisp();

    //清空channel、mapping和database的设置
    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    proObj.resetChannelNum(CAN,2);
    proObj.resetChannelNum(LIN,0);
    proObj.resetChannelNum(FLEXRAY,0);
    proObj.resetChannelNum(ETHERNET,0);


    DeviceLinkManager &dlManager = AppSingleton<DeviceLinkManager>::instance();
    QMap<QString,QString> vrMap =  dlManager.getDevConnMap();
    for(auto it = vrMap.cbegin();it!=vrMap.cend();++it)
    {
        dlManager.unbindChannel(it.key());
    }

    auto &pythonHandler = AppSingleton<PythonHandlerControl>::instance();
    pythonHandler.clearPythonHandler();
    auto someIpManager{SomeIpManager::Instance()};
    someIpManager->removeAllServiceInstance();
    AppSingleton<ArxmlServiceInfo>::instance().uoloadAllArxmlFile();

    //清空保存的指针
    m_traceList.clear();
    m_graphicList.clear();
    m_dataList.clear();
    m_canStatisticsList.clear();
    m_linStatisticsList.clear();
    m_loggingList.clear();
    m_ecuList.clear();
    m_sendCanMsgList.clear();
    m_sendLinMsgList.clear();
    m_replayList.clear();
    m_diagnoseList.clear();

    return true;
}

//读取各个模块内容，最后保存到文件
void ProjectSaveHelper::saveProject(const QString &path,bool isExport,const bool &isSaveAs)
{ 
    savePath=path;

    initWorkAreaList();
    saveWorkArea();
    saveChannlWindow();
    saveMappingWindow();
    saveDatabaseWindow(path,isExport);
    saveHardwareWindow();
    saveTraceWinow();
    saveGraphicWindow(path,isExport);
    saveDataWindow(path,isExport);
    saveStatisticsWindow();
    saveLoggingWindow();
    saveEcuWindow();
    saveMessagesWindow();
    // saveCanPanelWindow();
    // saveFxrPanelWindow();
    saveReplayWindow();
    saveDiagnoseWindow();
    savePanelWindow(path,isExport);
    saveSysVar();
    saveSomeIpSimulationWindow(path,isExport);

    ProjectManager *manager = ProjectManager::instance();
    manager->saveConfgiToFile(path);
    manager->clearAllModule();
    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    if((!isSaveAs)&&proObj.getProjectPath().isEmpty())
        proObj.setProjectPath(path);
    if(!isSaveAs)
    {
        proObj.addHistoryPath(path);
    }
    m_mainWindow->setRecentProjectAction();
}

void ProjectSaveHelper::setMainwindow(MainWindow &mainWindow)
{
    m_mainWindow = &mainWindow;

}

MainWindow *ProjectSaveHelper::getMainwindow()
{
    return m_mainWindow;
}

void ProjectSaveHelper::switchTabPage(QMdiArea *curArea,QMdiArea *gotoArea)
{
    if(curArea)
    {
        m_workWindowManager.keep(curArea);
        curArea->closeAllSubWindows();
    }

    if(gotoArea)
    {
        gotoArea->closeAllSubWindows();
        m_workWindowManager.load(gotoArea);
    }
}

void ProjectSaveHelper::removeWorkArea(QMdiArea *area)
{
    m_workWindowManager.removeWorkArea(area);
}

/// @date: 2024.05.08 change by whm
/// @brief: 手动关闭所有subwindow,不然显示的subwindow会让其中的widget析构
/// 我们希望自己来处理其中的widget
void ProjectSaveHelper::deleteAllWorkWidget()
{
    QMdiArea *curArea = static_cast<QMdiArea*>(m_mainWindow->ui->tabWidget->currentWidget());
    curArea->closeAllSubWindows();
    m_workWindowManager.deleteAllWorkWidget();
}

void ProjectSaveHelper::addWorkWindowInfo(int idx, QWidget *w, bool isMax, const QRect &rect)
{
    QMdiArea *area = static_cast<QMdiArea*>(m_mainWindow->ui->tabWidget->widget(idx));
    m_workWindowManager.addWorkWindowInfo(area,w,isMax,rect);
}

QList<GraphicWidget *> ProjectSaveHelper::getGraphicList()
{
    return m_graphicList;
}

QList<DataWindow *> ProjectSaveHelper::getDataWindowList()
{
    return m_dataList;
}

QList<SendCanMsgWidget *> ProjectSaveHelper::getCanMsgWidgetList()
{
    return m_sendCanMsgList;
}

QList<SendLinMsgWidget *> ProjectSaveHelper::getLinMsgWidgetList()
{
    return m_sendLinMsgList;
}

QList<SendFxrMsgWidget *> ProjectSaveHelper::getFxrMsgWidgetList()
{
    return m_sendFxrMsgList;
}

QList<SimulationPage *> ProjectSaveHelper::getSimulationPageList()
{
    return m_ecuList;
}

QList<TracePage *> ProjectSaveHelper::getTracePageList()
{
    return m_traceList;
}

QList<SomeipServerClientSettingWindow *> ProjectSaveHelper::getSomeipSimulationList()
{
    return m_someipList;
}

QString ProjectSaveHelper::getCurSavePath()
{
    return savePath;
}

void ProjectSaveHelper::addSignalToGraphic(QWidget *src, const QString &winName, const QString &frameName, const QString &signalName, const QString &chnname)
{
    if(winName == ""){
        m_mainWindow->quickCreateGraphic();
        GraphicWidget *latestPage = m_graphicList.last();
        SigInfo sigInfo;
        sigInfo.m_sigName=signalName;
        sigInfo.m_fileName=frameName;
        latestPage->addSignal(chnname,sigInfo);
        latestPage->show();

    }else {
        for (GraphicWidget* page : m_graphicList)
        {
            if (page->windowTitle() == winName)
            {
                SigInfo sigInfo;
                sigInfo.m_sigName=signalName;
                sigInfo.m_fileName=frameName;
                if(!page->addSignal(chnname,sigInfo))
                {
                    AppMessageBox::information(src,"Tip","There are added signals that have been ignored.");
                }
                break;
            }
        }
    }
}

void ProjectSaveHelper::addSignalToDataWin(QWidget *src, const QString &winName, const QString &frameName, const QString &signalName, const QString &chnname)
{
    Q_UNUSED(src);
    if(winName == ""){
        m_mainWindow->quickCreateData();
        DataWindow *latestPage = m_dataList.last();
        latestPage->addselectSignal(chnname,frameName,signalName);
        latestPage->show();

    }else {
        for (DataWindow *page : std::as_const(m_dataList))
        {
            if (page->windowTitle() == winName)
            {
                page->addselectSignal(chnname,frameName,signalName);
                break;
            }
        }
    }
}

void ProjectSaveHelper::addWidget(TracePage *w)
{
    m_traceList.push_back(w);
}

void ProjectSaveHelper::addWidget(GraphicWidget *w)
{
    m_graphicList.push_back(w);
}

void ProjectSaveHelper::addWidget(DataWindow *w)
{
    m_dataList.push_back(w);
}

void ProjectSaveHelper::addWidget(CanStatisticsWidget *w)
{
    m_canStatisticsList.push_back(w);
}

void ProjectSaveHelper::addWidget(LinStatisticsWidget *w)
{
    m_linStatisticsList.push_back(w);
}

void ProjectSaveHelper::addWidget(EthStatisticsWidget *w)
{
    m_ethStatisticsList.push_back(w);
}

void ProjectSaveHelper::addWidget(LogViewWidget *w)
{
    m_loggingList.push_back(w);
}

void ProjectSaveHelper::addWidget(SimulationPage *w)
{
    m_ecuList.push_back(w);
}

void ProjectSaveHelper::addWidget(SendCanMsgWidget *w)
{
    m_sendCanMsgList.push_back(w);
}

void ProjectSaveHelper::addWidget(SendLinMsgWidget *w)
{
    m_sendLinMsgList.push_back(w);
}

void ProjectSaveHelper::addWidget(SendFxrMsgWidget *w)
{
    m_sendFxrMsgList.push_back(w);
}

void ProjectSaveHelper::addWidget(SendEthernetMsgWidget *w)
{
    m_sendEthMsgList.push_back(w);
}

void ProjectSaveHelper::addWidget(ReplayCanWidget *w)
{
    m_replayList.push_back(w);
}


void ProjectSaveHelper::addWidget(DiagnoseWindow *w)
{
    m_diagnoseList.push_back(w);
}

void ProjectSaveHelper::addWidget(PanelWindow *w)
{
    m_panelList.push_back(w);

}

void ProjectSaveHelper::addWidget(SomeipServerClientSettingWindow *w)
{
    m_someipList.push_back(w);
}

void ProjectSaveHelper::removeWidget(TracePage *w)
{
    m_traceList.removeOne(w);
}

void ProjectSaveHelper::removeWidget(GraphicWidget *w)
{
    m_graphicList.removeOne(w);
}

void ProjectSaveHelper::removeWidget(DataWindow *w)
{
    m_dataList.removeOne(w);
}

void ProjectSaveHelper::removeWidget(CanStatisticsWidget *w)
{
    m_canStatisticsList.removeOne(w);
}

void ProjectSaveHelper::removeWidget(LinStatisticsWidget *w)
{
    m_linStatisticsList.removeOne(w);
}

void ProjectSaveHelper::removeWidget(EthStatisticsWidget *w)
{
    m_ethStatisticsList.removeOne(w);
}

void ProjectSaveHelper::removeWidget(LogViewWidget *w)
{
    m_loggingList.removeOne(w);
}

void ProjectSaveHelper::removeWidget(SimulationPage *w)
{
    m_ecuList.removeOne(w);
}

void ProjectSaveHelper::removeWidget(SendCanMsgWidget *w)
{
    m_sendCanMsgList.removeOne(w);
}

void ProjectSaveHelper::removeWidget(SendLinMsgWidget *w)
{
    m_sendLinMsgList.removeOne(w);
}

void ProjectSaveHelper::removeWidget(SendFxrMsgWidget *w)
{
    m_sendFxrMsgList.removeOne(w);
}

void ProjectSaveHelper::removeWidget(SendEthernetMsgWidget *w)
{
    m_sendEthMsgList.removeOne(w);
}


void ProjectSaveHelper::removeWidget(ReplayCanWidget *w)
{
    m_replayList.removeOne(w);
}

void ProjectSaveHelper::removeWidget(DiagnoseWindow *w)
{
    m_diagnoseList.removeOne(w);
}

void ProjectSaveHelper::removeWidget(PanelWindow *w)
{
    m_panelList.removeOne(w);
}

void ProjectSaveHelper::removeWidget(SomeipServerClientSettingWindow *w)
{
    m_someipList.removeOne(w);
}

//存一份方便查询每个widget在area的位置
//顺便记录当前页面（如果不计入的话会导致：没有从A页跳转到别的页，那么A页数据丢失）
void ProjectSaveHelper::initWorkAreaList()
{
    m_workAreaList.clear();
    QTabWidget *tabWidget = m_mainWindow->ui->tabWidget;
    for(int i =0;i<tabWidget->count();++i)
    {
        QMdiArea *area = static_cast<QMdiArea*>(tabWidget->widget(i));
        m_workAreaList.push_back(area);
    }

    //记录
    m_workWindowManager.keep(static_cast<QMdiArea*>(tabWidget->currentWidget()));
}

//保存工作区域
void ProjectSaveHelper::saveWorkArea()
{
    PModule module = ProjectManager::instance()->creatModule("WorkArea",NoTypeModule);

    PAttriArray pnArray = module->creatAttribudeArray("PageName");
    QTabWidget *tabWidget = m_mainWindow->ui->tabWidget;
    for(int i =0;i<tabWidget->count();++i)
    {
        pnArray->setAttribute(QString("Page%1").arg(i),tabWidget->tabText(i));
    }
}

void ProjectSaveHelper::saveChannlWindow()
{
    PModule module = ProjectManager::instance()->creatModule("Channel",NoTypeModule);

    PAttriArray countArray = module->creatAttribudeArray("Count");
    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    countArray->setAttribute("CAN",proObj.getChannelNum(CAN));
    countArray->setAttribute("LIN",proObj.getChannelNum(LIN));
    countArray->setAttribute("FlexRay",proObj.getChannelNum(FLEXRAY));
    countArray->setAttribute("Ethernet",proObj.getChannelNum(ETHERNET));
}

void ProjectSaveHelper::saveMappingWindow()
{
    PModule module = ProjectManager::instance()->creatModule("Mapping",NoTypeModule);

    PAttriArray chnArray = module->creatAttribudeArray("vTor");
    QMap<QString,QString> vToRMap = AppSingleton<DeviceLinkManager>::instance().getDevConnMap();
    for(auto it = vToRMap.cbegin();it!=vToRMap.cend();++it)
    {
        chnArray->setAttribute(it.key(),it.value());
    }
}

void ProjectSaveHelper::saveDatabaseWindow(const QString &path,bool isExport)
{
    QString proPath=QFileInfo(path).absolutePath();
    PModule module = ProjectManager::instance()->creatModule("DataBase",NoTypeModule);

    PAttriArray pathArray = module->creatAttribudeArray("Path");
    QMap<QString,QString> pathMap = AppSingleton<DataBaseManager>::instance().getDbFilePathMap();
    for(auto it = pathMap.cbegin();it!=pathMap.cend();++it)
    {
        if(isExport){
            QFileInfo info(it.value());
            QString name=info.fileName();
            pathArray->setAttribute(it.key(),proPath+"/"+name);
        }
        else
            pathArray->setAttribute(it.key(),it.value());
    }
    QMap<QString,QString> pathMapArxml=AppSingleton<DataBaseManager>::instance().getArxmlFilePathMap();
    for(auto it=pathMapArxml.cbegin();it!=pathMapArxml.cend();++it)
    {
        if(isExport)
        {
            QFileInfo info(it.value());
            QString name=info.fileName();
            pathArray->setAttribute(it.key(),proPath+"/"+name);
        }
        else
            pathArray->setAttribute(it.key(),it.value());
    }
    PAttriArray pathArraysp = module->creatAttribudeArray("SomeIpPath");
    QStringList pathList = AppSingleton<ArxmlServiceInfo>::instance().getFileListLoaded();
    int index = 0;
    for(auto &arxmlPath : pathList)
    {
        if(isExport)
        {
            QFileInfo info(arxmlPath);
            QString name=info.fileName();
            pathArraysp->setAttribute(QString("file%1").arg(index++),proPath+"/"+name);
        }
        else
        {
            pathArraysp->setAttribute(QString("file%1").arg(index++),arxmlPath);
        }
    }
}

void ProjectSaveHelper::saveHardwareWindow()
{
}

void ProjectSaveHelper::saveTraceWinow()
{
    PModule module = ProjectManager::instance()->creatModule("Trace",NoTypeModule);

    for(int i =0;i<m_traceList.size();++i)
    {
        PAttriArray pageArray = module->creatAttribudeArray(QString("Page%1").arg(i));
        auto traceWindow{m_traceList[i]};
        pageArray->setAttribute("Title",traceWindow->windowTitle());
        saveWorkWindowGeometry(pageArray,traceWindow);
        traceWindow->saveConfig(pageArray);
    }
}

void ProjectSaveHelper::saveGraphicWindow(const QString &path, bool isExport)
{
    QString proPath=QFileInfo(path).absolutePath();
    PModule module = ProjectManager::instance()->creatModule("Graphic",NoTypeModule);

    for(int i =0;i<m_graphicList.size();++i)
    {
        QList<QPair<QString,QString>> list = m_graphicList[i]->getChannelAndSignals();
        PAttriArray pageArray = module->creatAttribudeArray(QString("Page%1").arg(i));
        pageArray->setAttribute("Title",m_graphicList[i]->windowTitle());
        saveWorkWindowGeometry(pageArray,m_graphicList[i]);
        for(int j =0;j<list.size();++j)
        {
            auto chnName{list[j].first};
            auto sigPath{list[j].second};
            // sigPath对于CAN、LIN、FLXEXRAY信号形式frame-signame
            // 对于SOMEIP形式servicename-itempath
            QString restoreContent;
            if (chnName.contains("Eth"))
            {
                // sigpath: arxmlfilePath
                QStringList tmpPath{sigPath.split(":")};
                if (tmpPath.size() < 2)
                    continue;
                QString sigPath{tmpPath[0]};
                tmpPath.removeAt(0);
                QString arxmlPath{tmpPath.join(":")};
                if (isExport)
                {
                    arxmlPath = proPath+"/"+QFileInfo(arxmlPath).fileName();
                }
                restoreContent = chnName + ":" + sigPath + ":" + arxmlPath;
            }
            else
            {
                // sigpath: frame-signame
                restoreContent = chnName + ":" + sigPath;
            }
            const QString rowName = QString("Row%1").arg(j);
            pageArray->setAttribute(rowName, restoreContent);
        }
        pageArray->setAttribute("DotStyle",m_graphicList[i]->getDotStyleButtonIcon());
        pageArray->setAttribute("LineStyle",m_graphicList[i]->getLineStyleButtonIcon());
        //存geometry
        //        QStringList geometryList = m_workWindowManager.getWindowInfoToStringList(m_workAreaList,m_graphicList[i]);
        //        for(int j =0;j<geometryList.size();++j)
        //        {
        //            const QString geometryName = QString("Geometry%1").arg(j);
        //            pageArray->setAttribute(geometryName,geometryList[j]);
        //        }
    }
}

void ProjectSaveHelper::saveDataWindow(const QString &path, bool isExport)
{
    QString proPath=QFileInfo(path).absolutePath();
    PModule module = ProjectManager::instance()->creatModule("Data",NoTypeModule);

    for(int i =0;i<m_dataList.size();++i)
    {
        PAttriArray pageArray = module->creatAttribudeArray(QString("Page%1").arg(i));
        QList<QPair<QString,QString>> list = m_dataList[i]->getChannelAndSignals();
        pageArray->setAttribute("Title",m_dataList[i]->windowTitle());
        saveWorkWindowGeometry(pageArray,m_dataList[i]);
        for(int j =0;j<list.size();++j)
        {
            auto chnName{list[j].first};
            auto sigPath{list[j].second};
            // sigPath对于CAN、LIN、FLXEXRAY信号形式frame-signame
            // 对于SOMEIP形式servicename-itempath
            QString restoreContent;
            if (chnName.contains("Eth"))
            {
                // sigpath: arxmlfilePath
                QStringList tmpPath{sigPath.split(":")};
                if (tmpPath.size() < 2)
                    continue;
                QString sigPath{tmpPath[0]};
                QString fieldName{tmpPath.last()};
                tmpPath.removeAt(0);
                tmpPath.pop_back();
                QString arxmlPath{tmpPath.join(":")};
                if (isExport)
                {
                    arxmlPath = proPath+"/"+QFileInfo(arxmlPath).fileName();
                }
                restoreContent = chnName + ":" + sigPath + ":" + arxmlPath + ":" + fieldName;
            }
            else
            {
                // sigpath: frame-signame
                restoreContent = chnName+":"+sigPath;
            }
            const QString rowName = QString("Row%1").arg(j);
            pageArray->setAttribute(rowName, restoreContent);
        }
    }
}

void ProjectSaveHelper::saveStatisticsWindow()
{
}

void ProjectSaveHelper::saveLoggingWindow()
{
}

void ProjectSaveHelper::saveEcuWindow()
{
    PModule module = ProjectManager::instance()->creatModule("Ecu",NoTypeModule);

    for(int i =0;i<m_ecuList.size();++i)
    {
        PAttriArray pageArray = module->creatAttribudeArray(QString("Page%1").arg(i));
        pageArray->setAttribute("Title",m_ecuList[i]->windowTitle());
        saveWorkWindowGeometry(pageArray,m_ecuList[i]);
        ChannelType type = m_ecuList[i]->getChannelType();
        if(type==CAN)
        {
            pageArray->setAttribute("ChannelType","CAN");
            QList<SimulationArea*> canAreaList = m_ecuList[i]->getAllSimulationPages();
            for(int j=0;j<canAreaList.size();++j)
            {
                PAttriArray indexArray = pageArray->addChild(QString("Index%1").arg(j));
                indexArray->setAttribute("Channel", canAreaList[j]->getChannelName());
                QList<BusNode*> canNodeList = canAreaList[j]->getVirtualNode();
                for(int k =0;k<canNodeList.size();++k)
                {
                    PAttriArray posArray = indexArray->addChild(QString("Pos%1").arg(k));
                    CanPredefinedNode *node = static_cast<CanPredefinedNode*>(canNodeList[k]);
                    QList<QString> msgList = node->getMessageData();
                    posArray->setAttribute("Name",node->getName());
                    posArray->setAttribute("Enable",node->getIsEnable());
                    for(int l=0;l<msgList.size();++l)
                    {
                        posArray->setAttribute(QString("Row%1").arg(l),msgList[l]);
                    }
                }
            }
        }
        else if(type == LIN)
        {
            pageArray->setAttribute("ChannelType","LIN");
            QList<SimulationArea*> linAreaList = m_ecuList[i]->getAllSimulationPages();
            for(int j=0;j<linAreaList.size();++j)
            {
                PAttriArray indexArray = pageArray->addChild(QString("Index%1").arg(j));
                indexArray->setAttribute("Channel", linAreaList[j]->getChannelName());
                QList<BusNode*> linNodeList = linAreaList[j]->getVirtualNode();
                for(int k =0;k<linNodeList.size();++k)
                {
                    PAttriArray posArray = indexArray->addChild(QString("Pos%1").arg(k));
                    QString className(linNodeList[k]->metaObject()->className());
                    if(className=="LinPredefinedNode")
                    {
                        posArray->setAttribute("Type","Ecu");
                        LinPredefinedNode *node = static_cast<LinPredefinedNode*>(linNodeList[k]);
                        QStringList msgList = node->getMessageData();
                        posArray->setAttribute("Name",node->getName());
                        posArray->setAttribute("Enable",node->getIsEnable());
                        for(int l=0;l<msgList.size();++l)
                        {
                            posArray->setAttribute(QString("Row%1").arg(l),msgList[l]);
                        }
                    }
                    else if(className=="LinCustomNode")
                    {
                        posArray->setAttribute("Type","Custom");
                        LinCustomNode *node = static_cast<LinCustomNode*>(linNodeList[k]);
                        QStringList msgList = node->getMessageData();
                        posArray->setAttribute("Name",node->getName());
                        posArray->setAttribute("Enable",node->getIsEnable());
                        for(int l=0;l<msgList.size();++l)
                        {
                            posArray->setAttribute(QString("Row%1").arg(l),msgList[l]);
                        }
                    }
                    else if(className=="LinScheduleNode")
                    {
                        posArray->setAttribute("Type","Schedule");
                        LinScheduleNode *node = static_cast<LinScheduleNode*>(linNodeList[k]);
                        posArray->setAttribute("Enable",node->getIsEnable());
                    }
                }
            }
        }
        else if(type==FLEXRAY)
        {
            pageArray->setAttribute("ChannelType","FlexRay");
            QList<SimulationArea*> fxrAreaList = m_ecuList[i]->getAllSimulationPages();
            for(int j=0;j<fxrAreaList.size();++j)
            {
                PAttriArray indexArray = pageArray->addChild(QString("Index%1").arg(j));
                indexArray->setAttribute("Channel", fxrAreaList[j]->getChannelName());
                QList<BusNode*> canNodeList = fxrAreaList[j]->getVirtualNode();
                for(int k =0;k<canNodeList.size();++k)
                {
                    PAttriArray posArray = indexArray->addChild(QString("Pos%1").arg(k));
                    FxrPredefinedNode *node = static_cast<FxrPredefinedNode*>(canNodeList[k]);
                    QList<QString> msgList = node->getMessageData();
                    posArray->setAttribute("Name",node->getName());
                    posArray->setAttribute("Enable",node->getIsEnable());
                    for(int l=0;l<msgList.size();++l)
                    {
                        posArray->setAttribute(QString("Row%1").arg(l),msgList[l]);
                    }
                }
            }
        }
    }
}

void ProjectSaveHelper::saveMessagesWindow()
{
    PModule module = nullptr;
    module = ProjectManager::instance()->creatModule("CanMessages",NoTypeModule);
    for(int i =0;i<m_sendCanMsgList.size();++i)
    {
        PAttriArray pageArray = module->creatAttribudeArray(QString("Page%1").arg(i));
        QList<QString> msgList = m_sendCanMsgList[i]->getMessageData();
        pageArray->setAttribute("Title",m_sendCanMsgList[i]->windowTitle());
        saveWorkWindowGeometry(pageArray,m_sendCanMsgList[i]);
        for(int j=0;j<msgList.size();++j)
        {
            pageArray->setAttribute(QString("Row%1").arg(j),msgList[j]);
        }
    }

    module = ProjectManager::instance()->creatModule("LinMessages",NoTypeModule);
    for(int i =0;i<m_sendLinMsgList.size();++i)
    {
        PAttriArray pageArray = module->creatAttribudeArray(QString("Page%1").arg(i));
        QList<QString> msgList = m_sendLinMsgList[i]->getMessageData();
        pageArray->setAttribute("Title",m_sendLinMsgList[i]->windowTitle());
        saveWorkWindowGeometry(pageArray,m_sendLinMsgList[i]);
        for(int j=0;j<msgList.size();++j)
        {
            pageArray->setAttribute(QString("Row%1").arg(j),msgList[j]);
        }
    }

    module = ProjectManager::instance()->creatModule("FlexRayMessages",NoTypeModule);
    for(int i =0;i<m_sendFxrMsgList.size();++i)
    {
        PAttriArray pageArray = module->creatAttribudeArray(QString("Page%1").arg(i));
        QList<QString> msgList = m_sendFxrMsgList[i]->getMessageData();
        pageArray->setAttribute("Title",m_sendFxrMsgList[i]->windowTitle());
        saveWorkWindowGeometry(pageArray,m_sendFxrMsgList[i]);
        for(int j=0;j<msgList.size();++j)
        {
            pageArray->setAttribute(QString("Row%1").arg(j),msgList[j]);
        }
    }
}

/*
void ProjectSaveHelper::saveCanPanelWindow()
{
    PModule module = ProjectManager::instance()->creatModule("CanPanel",NoTypeModule);
    for(int i =0;i<m_canPanelList.size();++i)
    {
        const QString pageName=m_canPanelList[i]->windowTitle();
        PAttriArray pageArray = module->creatAttribudeArray(pageName);
        saveWorkWindowGeometry(pageArray,m_canPanelList[i]);
        auto list = m_canPanelList[i]->getChannelAndSignals();

        for(int j =0;j<list.size();++j)
        {
            auto &&sig=list.at(j);
            auto child=pageArray->addChild(sig->sigName());
            child->setAttribute("msgid",sig->msgId());
            child->setAttribute("chnName",sig->vName());
            child->setAttribute("customName",sig->customName());
            child->setAttribute("msgValue",sig->value());
        }
    }
}

void ProjectSaveHelper::saveFxrPanelWindow()
{
    PModule module = ProjectManager::instance()->creatModule("FlexRayPanel",NoTypeModule);
    for(int i =0;i<m_fxrPanelList.size();++i)
    {
        const QString pageName=m_fxrPanelList[i]->windowTitle();
        PAttriArray pageArray = module->creatAttribudeArray(pageName);
        saveWorkWindowGeometry(pageArray,m_fxrPanelList[i]);
        auto list = m_fxrPanelList[i]->getChannelAndSignals();
        for(int j =0;j<list.size();++j)
        {
            auto &&sig=list.at(j);
            auto child=pageArray->addChild(sig->sigName());
            child->setAttribute("msgid",sig->msgId());
            child->setAttribute("chnName",sig->vName());
            child->setAttribute("customName",sig->customName());
            child->setAttribute("msgValue",sig->value());
        }
    }
}
*/

void ProjectSaveHelper::saveReplayWindow()
{

}

void ProjectSaveHelper::saveDiagnoseWindow()
{
    PModule module = ProjectManager::instance()->creatModule("Diagnostic",NoTypeModule);
    for (auto& wind:m_diagnoseList)
    {
        const QString pageName = wind->windowName;
        PAttriArray countArray = module->creatAttribudeArray(pageName);
        saveWorkWindowGeometry(countArray,wind);
        auto child=countArray->addChild("BaiscSetting");
        child->setAttribute("protocol",wind->basicSetting.protocol);
        child->setAttribute("chanel",wind->basicSetting.chanel);
        child->setAttribute("udsprotocol",wind->basicSetting.udsprotocol);

        child=countArray->addChild("DocanSetting");
        child->setAttribute("requestId",wind->docanSetting.requestId);
        child->setAttribute("responseId",wind->docanSetting.responseId);
        child->setAttribute("canFdEnable",wind->docanSetting.canFdEnable);
        child->setAttribute("canfdDlc",wind->docanSetting.canfdDlc);
        child->setAttribute("brsEnable",wind->docanSetting.brsEnable);
        child->setAttribute("enableReqExtId",wind->docanSetting.enableReqExtId);
        child->setAttribute("reqExtId",wind->docanSetting.reqExtId);
        child->setAttribute("enableFramePading",wind->docanSetting.enableFramePading);
        child->setAttribute("framePading",wind->docanSetting.framePading);
        child->setAttribute("enableRespExtId",wind->docanSetting.enableRespExtId);
        child->setAttribute("respExtId",wind->docanSetting.respExtId);
        child->setAttribute("enableFCPading",wind->docanSetting.enableFCPading);
        child->setAttribute("FCPading",wind->docanSetting.FCPading);
        child->setAttribute("blockSize",wind->docanSetting.blockSize);
        child->setAttribute("stMin",wind->docanSetting.stMin);

        child=countArray->addChild("DolinSetting");
        child->setAttribute("P2Time",wind->dolinSetting.P2Time);
        child->setAttribute("enablePading",wind->dolinSetting.enablePading);
        child->setAttribute("pading",wind->dolinSetting.pading);
        child->setAttribute("stMin",wind->dolinSetting.stMin);
        child->setAttribute("nad",wind->dolinSetting.nad);
        child->setAttribute("ismaster",wind->dolinSetting.ismaster);

        child=countArray->addChild("DoipSetting");
        child->setAttribute("isIpv4",wind->dydoipSetting.isIpv4);
        child->setAttribute("unicastIp",wind->dydoipSetting.unicastIp);
        child->setAttribute("directIpv4",wind->dydoipSetting.directIpv4);
        child->setAttribute("directIpv6",wind->dydoipSetting.directIpv6);
        child->setAttribute("directPort",wind->dydoipSetting.directPort);
        child->setAttribute("ecuAddrType",wind->dydoipSetting.ecuAddrType);
        child->setAttribute("unicastPort",wind->dydoipSetting.unicastPort);
        child->setAttribute("sourceAddress",wind->dydoipSetting.sourceAddress);
        child->setAttribute("targetAddress",wind->dydoipSetting.targetAddress);
        child->setAttribute("isDirectConnect",wind->dydoipSetting.isDirectConnect);

        child->setAttribute("multiIp",wind->dydoipSetting.multiIp);
        child->setAttribute("broadcastIp",wind->dydoipSetting.broadcastIp);
        child->setAttribute("unicastIpv6",wind->dydoipSetting.unicastIpv6);
        if(wind->dydoipSetting.muliIpv6.size() == 2)
        {
            child->setAttribute("muliIpv6_1",wind->dydoipSetting.muliIpv6[0]);
            child->setAttribute("muliIpv6_2",wind->dydoipSetting.muliIpv6[1]);
        }

        child->setAttribute("isfindVecIpv4",wind->dydoipSetting.isfindVecIpv4);
        child->setAttribute("activeType",wind->dydoipSetting.activeType);
        child->setAttribute("enaVecInfo",wind->dydoipSetting.enaVecInfo);

        child=countArray->addChild("TesterPresentSetting");
        child->setAttribute("testPresentEnable",wind->presentSetting.testPresentEnable);
        child->setAttribute("isFunctionAddr",wind->presentSetting.isFunctionAddr);
        child->setAttribute("interval",wind->presentSetting.interval);
        child->setAttribute("subFunction",wind->presentSetting.subFunction);
        child->setAttribute("isPositive",wind->presentSetting.isPositive);
        //service
        child=countArray->addChild("ServiceTree");
        auto root=wind->getRootItem();
        saveModelItem(child,root);
    }
}

void ProjectSaveHelper::savePanelWindow(const QString &path, bool isExport)
{
    QString arxmlPath=QFileInfo(path).absolutePath();
    PModule module = ProjectManager::instance()->creatModule("PanelWindow",NoTypeModule);
    for(int i =0;i<m_panelList.size();++i)
    {
        auto designerName=m_panelList[i]->windowTitle();
        PAttriArray panelDeisgnerAttri = module->creatAttribudeArray(designerName);//Panel Designer节点
        panelDeisgnerAttri->setAttribute("isMultiWorkspace",true);
        panelDeisgnerAttri->setAttribute("m_tabSeriaNumber",m_panelList[i]->getTabSeriaNumber());

        saveWorkWindowGeometry(panelDeisgnerAttri,m_panelList[i]);
        //一个panel中所有view模块
        auto viewInfoList = m_panelList[i]->getPanelViewInfoList();
        if(viewInfoList.isEmpty())
            return;
        PanelWidgetBase::setProjectSaveStatus(isExport,arxmlPath);
        for(auto const &viewInfo:viewInfoList)
        {
            auto viewAttri{panelDeisgnerAttri->addChild(viewInfo.m_viewName)};//PanelView节点
            auto moduleList{viewInfo.mp_panelView->getAllModule()};
            std::sort(moduleList.begin(),moduleList.end(),PanelWidgetBase::zValueLessThan);
            for(auto const &module:moduleList)
            {
                auto moduleAttri=viewAttri->addChild(module->getModuleName());
                module->saveCfg(moduleAttri);
            }
        }
    }
}

void ProjectSaveHelper::saveSysVar()
{
    PModule module = ProjectManager::instance()->creatModule("sysVar",NoTypeModule);
    const auto &varList{AppSingleton<BsCore>::instance().m_sysVarList};
    for(auto &sysVar:varList)
    {
        const auto &sysVarName{sysVar.m_name};
        PAttriArray sysVarNode = module->creatAttribudeArray(sysVarName);//Panel Designer节点
        sysVarNode->setAttribute("type",(int)sysVar.value().type());
        sysVarNode->setAttribute("initialValue",sysVar.initialValue());
        sysVarNode->setAttribute("value",sysVar.value());
        sysVarNode->setAttribute("min",sysVar.m_min);
        sysVarNode->setAttribute("max",sysVar.m_max);
        sysVarNode->setAttribute("location",sysVar.m_location);
        QStringList componentNameList;
        for(const auto component:sysVar.m_displayComponentList)
        {
            componentNameList.append(component->windowTitle());
        }
        sysVarNode->setAttribute("componentNameList",componentNameList.join(','));
        QStringList nameList;
        QStringList valueList;
        for(const auto &pair:sysVar.m_discreteMapping)
        {
            nameList.append(pair.first);
            valueList.append(QString::number(pair.second));
        }
        sysVarNode->setAttribute("mappingNameList",nameList.join(','));
        sysVarNode->setAttribute("mappingValueList",valueList.join(','));
    }
}

void ProjectSaveHelper::saveSomeIpSimulationWindow(const QString &path, bool isExport)
{
    QString arxmlPath=QFileInfo(path).absolutePath();
    PModule module{ProjectManager::instance()->creatModule("SOMEIP_SIMULATIONPAGE", NoTypeModule)};
    for (auto &simlutionWindow: m_someipList) // 遍历SOMEIP仿真窗口，获取配置的Offer与Required信息
    {
        auto windowTitle{simlutionWindow->windowTitle()};
        PAttriArray windowTitileArray{module->creatAttribudeArray(windowTitle)};
        saveWorkWindowGeometry(windowTitileArray, simlutionWindow);
        PAttriArray clientInfoArray{windowTitileArray->addChild("ClientInstance")};
        auto clientInfoList{simlutionWindow->getRequiredInstanceParamit()};

        for (auto clientInfo: clientInfoList)
        {
            QStringList EventGroupList;
            QString dataInfoFirst{clientInfo.first};
            for (auto eventid: clientInfo.second)
            {
                EventGroupList.push_back(QString::number(eventid));
            }
            if (isExport)
            {
                auto tmpList{clientInfo.first.split(".")};
                if (tmpList.size() < 2)
                    continue;
                QString instanceName{tmpList[0]};
                tmpList.erase(tmpList.begin(), tmpList.begin() + 1);
                QString srvFileName{tmpList.join('.')};
                QString objFileName{arxmlPath + "/" + QFileInfo(srvFileName).fileName()};
                dataInfoFirst = (QStringList()<<instanceName<<objFileName).join(".");
            }
            auto instanceArray{clientInfoArray->addChild(dataInfoFirst)};
            instanceArray->setAttribute("EventGroupId", EventGroupList.join("."));
        }

        // 存储Offer相关信息（Offer数据信息，Offer绑定的Python脚本信息）
        PAttriArray serverInfoArray{windowTitileArray->addChild("ServiceInstance")};
        PAttriArray dataInfoArray{serverInfoArray->addChild("DataInfo")};
        PAttriArray scriptArray{serverInfoArray->addChild("ScriptInfo")};
        auto dataInfoList{simlutionWindow->getOfferInstanceDataParamit()};
        auto scriptInfoList{simlutionWindow->getOfferInstancePythonParamit()};
        for (auto dataInfo: dataInfoList)
        {
            QString dataInfoFirst{dataInfo.first};
            if (isExport)
            {
                auto tmpList{dataInfo.first.split(".")};
                if (tmpList.size() < 2)
                    continue;
                QString instanceName{tmpList[0]};
                tmpList.erase(tmpList.begin(), tmpList.begin() + 1);
                QString srvFileName{tmpList.join('.')};
                QString objFileName{arxmlPath + "/" + QFileInfo(srvFileName).fileName()};
                dataInfoFirst=(QStringList()<<instanceName<<objFileName).join(".");
            }
            auto instanceArray{dataInfoArray->addChild(dataInfoFirst)};
            QList<QPair<QString, QByteArray>> dataArray{dataInfo.second};
            for (const auto &dataPair: dataArray)
            {
                QString dataHexstr{dataPair.second.toHex().toUpper()};
                instanceArray->setAttribute(dataPair.first, dataHexstr);
            }
        }
        for (auto scriptInfo: scriptInfoList)
        {
            QString dataInfoFirst{scriptInfo.first};
            if (isExport)
            {
                auto tmpList{scriptInfo.first.split(".")};
                if (tmpList.size() < 2)
                    continue;
                QString instanceName{tmpList[0]};
                tmpList.erase(tmpList.begin(), tmpList.begin() + 1);
                QString srvFileName{tmpList.join('.')};
                QString objFileName{arxmlPath + "/" + QFileInfo(srvFileName).fileName()};
                dataInfoFirst=(QStringList()<<instanceName<<objFileName).join(".");
            }
            auto instanceArray{scriptArray->addChild(dataInfoFirst)};
            instanceArray->setAttribute("scriptPath", scriptInfo.second);
        }
    }
}

void ProjectSaveHelper::saveWorkWindowGeometry(PAttriArray &array,QWidget *w)
{
    QStringList geometryList = m_workWindowManager.getWindowInfoToStringList(m_workAreaList,w);
    for(int j =0;j<geometryList.size();++j)
    {
        const QString geometryName = QString("Geometry%1").arg(j);
        array->setAttribute(geometryName,geometryList[j]);
    }
}

void ProjectSaveHelper::clearToolBtnAction(QMenu *menu)
{
    if(menu) menu->clear();
}

void ProjectSaveHelper::closeDialog(QDialog *d)
{
    if(d) d->close();
}

bool ProjectSaveHelper::confirmCloseProject()
{
    QString saveStr = isChinese? "保存" : "Save";
    QString noSaveStr = isChinese? "不保存" : "No save";
    QString cancelStr = isChinese? "取消" : "Cancel";
    QString title = isChinese? "您想要保存这个项目吗？" : "Do you want to save the project?";
    QString title1 = isChinese? "当前项目即将关闭。你需要保存吗?" : "The current project is about to close. Do you need to save it.";
    ButtonNames btnNames;
    btnNames<<qMakePair(saveStr,ButtonValue::Yes)<<qMakePair(noSaveStr,ButtonValue::NoSave)<<qMakePair(cancelStr,ButtonValue::Cacel);

    auto ret = AppMessageBox::information(m_mainWindow,title,title1,btnNames);
    if(ret == ButtonValue::Save)
    {
        return m_mainWindow->saveAsProject();;
    }
    else if(ret == ButtonValue::NoSave)
    {
        return true;
    }
    return false;
}

static void saveModelItem(PAttriArray array, ModelItem *item)
{
    auto root=array->addChild(item->Name);
    root->setAttribute("kind",item->kind);
    root->setAttribute("serviceId",item->serviceId);
    root->setAttribute("isFunctionalRequest",item->isFunctionalRequest);
    root->setAttribute("internalRequestId",item->internalRequestId);
    root->setAttribute("intermalResponseId",item->intermalResponseId);
    root->setAttribute("serviceData",QString(item->serviceData.toHex()));
    root->setAttribute("userDefineData",QString(item->userDefineData.toHex()));
    root->setAttribute("userDefineData2",QString(item->userDefineData2.toHex()));
    root->setAttribute("comboxIndex",item->comboxIndex);
    root->setAttribute("isEnable",item->isEnable);
    root->setAttribute("noResponse",item->noResponse);
    root->setAttribute("useServiceId",item->useServiceId);
    root->setAttribute("useDataKind",item->useDataKind);
    root->setAttribute("otherBool1",item->otherBool1);
    root->setAttribute("otherBool2",item->otherBool2);
    root->setAttribute("DllPath",item->DllPath);
    root->setAttribute("enableNad7f",item->enableNad7f);

    for(int i=0;i<item->child.size();i++)
    {
        auto tm=item->child.at(i);
        saveModelItem(root,tm);
    }
}
