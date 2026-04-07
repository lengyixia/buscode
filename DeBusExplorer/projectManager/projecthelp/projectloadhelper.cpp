#include "projectloadhelper.h"
#include "projectmanager.h"
#include "mainwindow.h"
#include "workmdisubwindow.h"
#include "graphicwidget.h"
#include "datawindow.h"
#include "sendcanmsgwidget.h"
#include "sendlinmsgwidget.h"
#include "sendfxrmsgwidget.h"
#include "simulationpage.h"
#include "simulationarea.h"
#include "canpredefinednode.h"
#include "fxrpredefinednode.h"
#include "projectobject.h"
#include "databasemanager.h"
#include "appmessagebox.h"
#include "projectsavehelper.h"
#include "PanelWindow.h"
#include "PanelView.h"
#include "lasaLog.h"
#include "tracepage.h"
#include <QFileInfo>
#include "controlgroupbox.h"
#include "arxmlfiledialog.h"
#include "someipserverclientsettingwindow.h"
#include "signaldisplaydialog.h"
#include "systemVariables/SysVarTableDialog.h"
#include "etharxmlserviceinfo.h"
#include "someiphelp.h"

using namespace WizbusPorject;
extern bool isChinese;
ProjectLoadHelper::ProjectLoadHelper(MainWindow &mainWindow)
    : m_mainWindow(mainWindow)
{
}

bool ProjectLoadHelper::loadProject(const QString &path)
{
    ProjectManager *manager = ProjectManager::instance();
    return manager->loadConfigFromFile(path);
}

void ProjectLoadHelper::makeModuleFromConfig(const QString& path)
{
    loadWorkArea();
    loadChannlWindow();

    loadMappingWindow();
    loadDatabaseWindow(path);

    loadHardwareWindow();
    loadTraceWinow();
    loadSomeIpSimulationWindow(path);
    loadPanelWindow(path);
    loadGraphicWindow(path);
    loadDataWindow(path);
    loadStatisticsWindow();
    loadLoggingWindow();
    loadEcuWindow();
    loadMessagesWindow();
    // loadCanPanelWindow();
    // loadFxrPanelWindow();
    loadReplayWindow();
    loadDiagnoseWindow();
    loadSysVar();
    //设置项目名称
    AppSingleton<ProjectObject>::instance().setProjectPath(path);
    ProjectManager::instance()->clearAllModule();
    QString projectName = filePathToProjectName(path);
    m_mainWindow.setWindowTitle(QString("DeBus Explorer: %1").arg(projectName));
    AppSingleton<ProjectObject>::instance().addHistoryPath(path);
    m_mainWindow.setRecentProjectAction();
}

QString ProjectLoadHelper::filePathToProjectName(const QString &path)
{
    QFileInfo info(path);
    QString proName = info.fileName();
    if(proName.right(4)==".xml")
    {
        proName = proName.left(proName.size()-4);
    }
    if(proName.endsWith(".bip"))
    {
        proName.chop(4);
    }
    return proName;
}

void ProjectLoadHelper::loadWorkArea()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"WorkArea");

    PAttriArray pnArray = module->getAttribudeArray("PageName");
    const QVariantMap &content = pnArray->getAttriMap();
    QTabWidget *tabWidget = m_mainWindow.getTabWidget();
    bool isFirstPage = true;
    for(int i =0;;++i)
    {
        const QString pageName = QString("Page%1").arg(i);
        if(!content.contains(pageName)) break;

        if(isFirstPage)
        {
            tabWidget->setTabText(0,content[pageName].toString());
            isFirstPage = false;
        }
        else
        {
            m_mainWindow.addPage(tabWidget->count(),content[pageName].toString());
        }
    }
}

void ProjectLoadHelper::loadChannlWindow()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Channel");

    PAttriArray countArray = module->getAttribudeArray("Count");
    const QVariantMap &content = countArray->getAttriMap();
    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    proObj.resetChannelNum(CAN,content["CAN"].toInt());
    proObj.resetChannelNum(LIN,content["LIN"].toInt());
    proObj.resetChannelNum(FLEXRAY,content["FlexRay"].toInt());
    proObj.resetChannelNum(ETHERNET,content["Ethernet"].toInt());
}

void ProjectLoadHelper::loadMappingWindow()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Mapping");

    PAttriArray chnArray = module->getAttribudeArray("vTor");
    const QVariantMap &content = chnArray->getAttriMap();
    QMap<QString,QString> vrMap;
    for(auto it=content.begin();it!=content.end();++it)
    {
        vrMap.insert(it.key(),it.value().toString());
    }
    m_mainWindow.mappingpage->resetMapping(vrMap);
}

void ProjectLoadHelper::loadDatabaseWindow(const QString &proPath)
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"DataBase");

    PAttriArray pathArray = module->getAttribudeArray("Path");
    const QVariantMap &content = pathArray->getAttriMap();
    QMap<QString,QString> pathMap;
    for(auto it = content.cbegin();it!=content.cend();++it)
    {
        const QString chnName = it.key();
        QString path = it.value().toString();
        QString dbName;
        if(QFileInfo(path).isFile()) { dbName = path;}
        if(dbName.isEmpty())//没有找到数据库的话，在项目所在路径再找一次数据库
        {
            path = QString("%1/%2").arg(QFileInfo(proPath).path())
                    .arg(QFileInfo(path).fileName());
            if(QFileInfo(path).isFile()) { dbName = path;}
        }
        pathMap.insert(chnName,dbName);
    }
    m_mainWindow.databasepage->resetDbFilePath(pathMap);

    /// @date: 2025.05.08 change by wtf
    /// @brief: 获取保存的someip数据库
    PAttriArray pathArraysp = module->getAttribudeArray("SomeIpPath");
    if(!pathArraysp)
        return;
    const QVariantMap &pathMapsp = pathArraysp->getAttriMap();
    QStringList fileList;
    for(auto it = pathMapsp.cbegin();it!=pathMapsp.cend();++it)
    {
        QString path = it.value().toString();
        QString dbName;
        if(QFileInfo(path).isFile()) { dbName = path;}
        if(dbName.isEmpty())//没有找到数据库的话，在项目所在路径再找一次数据库
        {
            path = QString("%1/%2").arg(QFileInfo(proPath).path())
                    .arg(QFileInfo(path).fileName());
            if(QFileInfo(path).isFile()) { dbName = path;}
        }
        if(!dbName.isEmpty())
        {
            fileList.append(dbName);
        }
    }
    AppSingleton<ArxmlServiceInfo>::instance().loadArxmlFiles(fileList);
}

void ProjectLoadHelper::loadHardwareWindow()
{

}

void ProjectLoadHelper::loadTraceWinow()
{
    auto module{ProjectManager::instance()->getModule(NoTypeModule,"Trace")};
    if(nullptr==module)
    {
        return;
    }
    for(int i =0;;++i)
    {
        const QString pageName = QString("Page%1").arg(i);
        PAttriArray pageArray = module->getAttribudeArray(pageName);
        if(!pageArray) return;
        const QVariantMap &pageMap = pageArray->getAttriMap();

        auto traceWindow{new TracePage};
        const QString windowTitle = pageMap["Title"].toString();
        traceWindow->setConfig(pageArray);
        WorkMdiSubWindow *workSub = m_mainWindow.createWorkWidnow(m_mainWindow.m_traceMenu,
                                                                  traceWindow,
                                                                  windowTitle,
                                                                  m_mainWindow.m_traceNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(traceWindow);
        loadWorkWindowGeometry(pageMap,workSub);
    }
}

void ProjectLoadHelper::loadGraphicWindow(const QString &proPath)
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Graphic");
    for(int i =0;;++i)
    {
        const QString pageName = QString("Page%1").arg(i);
        PAttriArray pageArray = module->getAttribudeArray(pageName);
        if(!pageArray) return;
        const QVariantMap &pageMap = pageArray->getAttriMap();

        GraphicWidget *g = new GraphicWidget;
        for(int j=0;;++j)
        {
            const QString rowName = QString("Row%1").arg(j);
            if(!pageMap.contains(rowName)) break;
            QStringList list = pageMap[rowName].toString().split(":");
            if (list.size() < 2)
                continue;
            SigInfo signalInfo;
            QString chnName{list[0]};
            if (chnName == "Eth")
            {
                if (list.size() < 3)
                    continue;
                QString fieldPath{list[1]};
                QStringList tmplist{fieldPath.split("-")};
                if (tmplist.size() < 2)
                    continue;
                QString servicename{tmplist[0]};
                signalInfo.m_sigName = tmplist[1];
                QString itempath{fieldPath[1]};
                signalInfo.m_serviceName = servicename;
                signalInfo.m_isField = true;
                list = list.mid(2);
                signalInfo.m_fileName = list.join(":");
                if (!QFileInfo(signalInfo.m_fileName).isFile())
                {
                    signalInfo.m_fileName=QString("%1/%2").arg(QFileInfo(proPath).path())
                                        .arg(QFileInfo(signalInfo.m_fileName).fileName());
                }
                if(signalInfo.m_sigName.contains('['))
                {
                    QStringList stringlist{signalInfo.m_sigName.split(".")};
                    stringlist[0] = signalInfo.m_serviceName;
                    AppSingleton<ArxmlServiceInfo>::instance().setServiceValueVectorSize(signalInfo.m_fileName, stringlist.join('.'));
                }
                std::shared_ptr<Cpp> cpp{AppSingleton<ArxmlServiceInfo>::instance().getCppStructByPath(signalInfo.m_fileName, signalInfo.m_sigName)};
                if(!cpp)
                    continue;
                signalInfo.m_cpp=cpp;
            }
            else
            {
                signalInfo.m_isField = false;
                QStringList tmpList{list[1].split("-")};
                if (tmpList.size() < 2)
                    continue;
                QString framename{tmpList[0]};
                QString signalname{tmpList[1]};
                signalInfo.m_sigName = signalname;
                signalInfo.m_fileName = framename;
            }
            g->addSignal(chnName, signalInfo);
        }
        const QString windowTitle = pageMap["Title"].toString();
        WorkMdiSubWindow *workSub = m_mainWindow.createWorkWidnow(m_mainWindow.m_graphicMenu,
                                                                  g,
                                                                  windowTitle,
                                                                  m_mainWindow.m_graphicNum);
        const int dotStyleEnumValue = pageMap["DotStyle"].toUInt();
        const int lineStyleEnumValue = pageMap["LineStyle"].toUInt();
        g->setDotStyle(dotStyleEnumValue);
        g->setLineStyle(lineStyleEnumValue);
        qDebug() << "dotStyleEnumValue" << dotStyleEnumValue << "lineStyleEnumValue" << lineStyleEnumValue;
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(g);
        loadWorkWindowGeometry(pageMap,workSub);
    }
}

void ProjectLoadHelper::loadDataWindow(const QString &proPath)
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Data");
    for(int i =0;;++i)
    {
        const QString pageName = QString("Page%1").arg(i);
        PAttriArray pageArray = module->getAttribudeArray(pageName);
        if(!pageArray) return;
        const QVariantMap &pageMap = pageArray->getAttriMap();
        QList<std::pair<QString,SigInfo>> vrList;//<vname,signame>
        for(int j=0;;++j)
        {
            const QString rowName = QString("Row%1").arg(j);
            if(!pageMap.contains(rowName)) break;
            // someip channelname: servicename-instancename.field.item : arxmlfile ...
            // channelname: can、lin、flexray framename-signame
            QStringList list = pageMap[rowName].toString().split(":");
            if (list.size() < 2)
                continue;
            SigInfo signalInfo;
            QString chnName{list[0]};
            if (chnName == "Eth")
            {
                if (list.size() < 3)
                    continue;
                QString fieldName{list.last()};
                list.pop_back();
                QString fieldPath{list[1]};
                QStringList tmplist{fieldPath.split("-")};
                if (tmplist.size() < 2)
                    continue;
                QString servicename{tmplist[0]};
                QString itempath{fieldPath[1]};
                signalInfo.m_sigName = tmplist[1];
                signalInfo.m_serviceName = servicename;
                signalInfo.m_isField = true;
                signalInfo.m_fieldName = fieldName;
                list = list.mid(2);
                signalInfo.m_fileName = list.join(":");
                if (!QFileInfo(signalInfo.m_fileName).isFile())
                {
                    signalInfo.m_fileName=QString("%1/%2").arg(QFileInfo(proPath).path())
                                        .arg(QFileInfo(signalInfo.m_fileName).fileName());
                }
                if(signalInfo.m_sigName.contains('['))
                {
                    QStringList stringlist{signalInfo.m_sigName.split(".")};
                    stringlist[0] = signalInfo.m_serviceName;
                    AppSingleton<ArxmlServiceInfo>::instance().setServiceValueVectorSize(signalInfo.m_fileName, stringlist.join('.'));
                }
                std::shared_ptr<Cpp> cpp{AppSingleton<ArxmlServiceInfo>::instance().getCppStructByPath(signalInfo.m_fileName, signalInfo.m_sigName)};
                if(!cpp)
                    continue;
                signalInfo.m_cpp=cpp;
            }
            else
            {
                signalInfo.m_isField = false;
                QStringList tmpList{list[1].split("-")};
                if (tmpList.size() < 2)
                    continue;
                QString framename{tmpList[0]};
                QString signalname{tmpList[1]};
                signalInfo.m_sigName = signalname;
                signalInfo.m_fileName = framename;
            }
            vrList.push_back(std::make_pair(chnName, signalInfo));
        }

        const QString windowTitle = pageMap["Title"].toString();
        DataWindow *d = new DataWindow;
        d->addNewSignals(vrList,true);
        WorkMdiSubWindow *workSub = m_mainWindow.createWorkWidnow(m_mainWindow.m_dataMenu,
                                                                  d,
                                                                  windowTitle,
                                                                  m_mainWindow.m_dataNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(d);
        loadWorkWindowGeometry(pageMap,workSub);
    }
}

void ProjectLoadHelper::loadStatisticsWindow()
{

}

void ProjectLoadHelper::loadLoggingWindow()
{

}

void ProjectLoadHelper::loadEcuWindow()
{
    QElapsedTimer elpsedTimer;
    elpsedTimer.start();
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Ecu");
    for(int i =0;;++i)
    {
        const QString pageName = QString("Page%1").arg(i);
        PAttriArray pageArray = module->getAttribudeArray(pageName);
        if(!pageArray) return;
        const QVariantMap &pageMap = pageArray->getAttriMap();
        const QString windowTitle = pageMap["Title"].toString();
        const ChannelType chnType = Channel::getTypeByStr(pageMap["ChannelType"].toString());

        //创建Ecu页面
        SimulationPage *s = new SimulationPage(chnType);
        QList<SimulationArea*> areaList = s->getAllSimulationPages();

        if(chnType == CAN)
        {
            //添加节点
            for(int j=0;;++j)
            {
                const QString indexName = QString("Index%1").arg(j);
                PAttriArray indexArray = pageArray->getChild(indexName);
                if(!indexArray) break;
                const QString channelName = indexArray->getAttriValue("Channel").toString();
                auto simulationArea = s->addSimulationArea(channelName);
                if (!simulationArea)
                    break;
                for(int k=0;;++k)
                {
                    const QString posName = QString("Pos%1").arg(k);
                    PAttriArray posArray = indexArray->getChild(posName);
                    if(!posArray) break;
                    const QVariantMap &posMap = posArray->getAttriMap();
                    CanPredefinedNode *canNode = simulationArea->addEmptyCanEcuNode(posMap["Name"].toString());

                    QList<QString> dataStrList;
                    for(int l=0;;++l)
                    {
                        const QString rowName = QString("Row%1").arg(l);
                        if(!posMap.contains(rowName)) break;
                        dataStrList.append(posMap[rowName].toString());
                    }
                    canNode->setMessageDatas(dataStrList);
                    bool b=posMap.value("Enable",false).toBool();
                    canNode->setIsEnable(b);
                }
                simulationArea->updatePage();
            }
        }
        else if(chnType == LIN)
        {
            for(int j=0;;++j)
            {
                const QString indexName = QString("Index%1").arg(j);
                PAttriArray indexArray = pageArray->getChild(indexName);
                if(!indexArray)
                    break;
                const QString channelName = indexArray->getAttriValue("Channel").toString();
                auto simulationArea = s->addSimulationArea(channelName);
                if (!simulationArea)
                    break;
                for(int k=0;;++k)
                {
                    const QString posName = QString("Pos%1").arg(k);
                    PAttriArray posArray = indexArray->getChild(posName);
                    if(!posArray) break;
                    const QVariantMap &posMap = posArray->getAttriMap();
                    QStringList dataRows;
                    for(int l=0;;++l)
                    {
                        const QString rowName = QString("Row%1").arg(l);
                        if(!posMap.contains(rowName)) break;
                        dataRows.append(posMap[rowName].toString());
                    }
                    auto node=simulationArea->addLinNode(posMap["Type"].toString(),posMap["Name"].toString(),dataRows);
                    bool b=posMap.value("Enable",false).toBool();
                    node->setIsEnable(b);
                }
                simulationArea->updatePage();
            }
        }
        else if(chnType == FLEXRAY)
        {
            for(int j=0;;++j)
            {
                const QString indexName = QString("Index%1").arg(j);
                PAttriArray indexArray = pageArray->getChild(indexName);
                if(!indexArray) break;
                const QString channelName = indexArray->getAttriValue("Channel").toString();
                auto simulationArea = s->addSimulationArea(channelName);
                if (!simulationArea)
                    break;
                for(int k=0;;++k)
                {
                    const QString posName = QString("Pos%1").arg(k);
                    PAttriArray posArray = indexArray->getChild(posName);
                    if(!posArray) break;
                    const QVariantMap &posMap = posArray->getAttriMap();
                    QStringList dataRows;
                    for(int l=0;;++l)
                    {
                        const QString rowName = QString("Row%1").arg(l);
                        if(!posMap.contains(rowName)) break;
                        dataRows.append(posMap[rowName].toString());
                    }
                    auto node=simulationArea->addFxrNode(posMap["Name"].toString(),dataRows);
                    bool b=posMap.value("Enable",false).toBool();
                    node->setIsEnable(b);
                }
                simulationArea->updatePage();
            }
        }
        WorkMdiSubWindow *workSub = m_mainWindow.createWorkWidnow(m_mainWindow.m_ecuMenu,
                                                                  s,
                                                                  windowTitle,
                                                                  m_mainWindow.m_ecuNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
        loadWorkWindowGeometry(pageMap,workSub);
    }
}

void ProjectLoadHelper::loadMessagesWindow()
{
    //加载can
    PModule module = nullptr;
    module = ProjectManager::instance()->getModule(NoTypeModule,"CanMessages");
    for(int i =0;;++i)
    {
        const QString pageName = QString("Page%1").arg(i);
        PAttriArray pageArray = module->getAttribudeArray(pageName);
        if(!pageArray) break;
        const QVariantMap &pageMap = pageArray->getAttriMap();
        QList<QString> dataList;
        for(int j=0;;++j)
        {
            const QString rowName = QString("Row%1").arg(j);
            if(!pageMap.contains(rowName)) break;
            dataList.push_back(pageMap[rowName].toString());
        }

        const QString windowTitle = pageMap["Title"].toString();
        SendCanMsgWidget *s = new SendCanMsgWidget;
        s->addNewPeriodicMessage(dataList);
        WorkMdiSubWindow *workSub = m_mainWindow.createWorkWidnow(m_mainWindow.m_sendMsgMenu,
                                                                  s,
                                                                  windowTitle,
                                                                  m_mainWindow.m_sendMsgNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
        loadWorkWindowGeometry(pageMap,workSub);
    }

    //加载lin
    module = ProjectManager::instance()->getModule(NoTypeModule,"LinMessages");
    for(int i =0;;++i)
    {
        const QString pageName = QString("Page%1").arg(i);
        PAttriArray pageArray = module->getAttribudeArray(pageName);
        if(!pageArray) break;
        const QVariantMap &pageMap = pageArray->getAttriMap();
        QList<QString> dataList;
        for(int j=0;;++j)
        {
            const QString rowName = QString("Row%1").arg(j);
            if(!pageMap.contains(rowName)) break;
            dataList.push_back(pageMap[rowName].toString());
        }

        const QString windowTitle = pageMap["Title"].toString();
        SendLinMsgWidget *s = new SendLinMsgWidget;
        s->addNewPeriodicMessage(dataList);
        WorkMdiSubWindow *workSub = m_mainWindow.createWorkWidnow(m_mainWindow.m_sendMsgMenu,
                                                                  s,
                                                                  windowTitle,
                                                                  m_mainWindow.m_sendMsgNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
        loadWorkWindowGeometry(pageMap,workSub);
    }

    //加载flexray
    module = ProjectManager::instance()->getModule(NoTypeModule,"FlexRayMessages");
    for(int i =0;;++i)
    {
        const QString pageName = QString("Page%1").arg(i);
        PAttriArray pageArray = module->getAttribudeArray(pageName);
        if(!pageArray) break;
        const QVariantMap &pageMap = pageArray->getAttriMap();
        QList<QString> dataList;
        for(int j=0;;++j)
        {
            const QString rowName = QString("Row%1").arg(j);
            if(!pageMap.contains(rowName)) break;
            dataList.push_back(pageMap[rowName].toString());
        }

        const QString windowTitle = pageMap["Title"].toString();
        SendFxrMsgWidget *s = new SendFxrMsgWidget;
        s->addNewPeriodicMessage(dataList);
        WorkMdiSubWindow *workSub = m_mainWindow.createWorkWidnow(m_mainWindow.m_sendMsgMenu,
                                                                  s,
                                                                  windowTitle,
                                                                  m_mainWindow.m_sendMsgNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
        loadWorkWindowGeometry(pageMap,workSub);
    }
}

/*
void ProjectLoadHelper::loadCanPanelWindow()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"CanPanel");
    for(auto &item:module->getAttriMap())
    {
        CanPanelWidget *cpanel = new CanPanelWidget;
        QString windowNm=item.first;

        auto children=item.second.get()->getChildren();
        QList<SigInfo> signalList;
        for(auto &child:children)
        {
            SigInfo info;
            info.sigName=child.second->getName();
            auto& atti=child.second.get()->getAttriMap();
            info.customname=atti.value("customName").toString();
            info.msgid=atti.value("msgid").toInt();
            info.vname=atti.value("chnName").toString();
            info.value=atti.value("msgValue").toString();

            signalList<<info;
        }
        cpanel->addNewSignals(signalList);
        WorkMdiSubWindow *workSub = m_mainWindow.createWorkWidnow(m_mainWindow.m_panelMenu,
                                                                  cpanel,
                                                                  windowNm,
                                                                  m_mainWindow.m_panelNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(cpanel);
        auto amp=item.second->getAttriMap();
        loadWorkWindowGeometry(amp,workSub);
    }
}

void ProjectLoadHelper::loadFxrPanelWindow()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"FlexRayPanel");
    for(auto &item:module->getAttriMap())
    {
        FxrPanelWidget *fpanel = new FxrPanelWidget;
        QString windowNm=item.first;

        auto children=item.second.get()->getChildren();
        QList<SigInfo> signalList;
        for(auto &child:children)
        {
            SigInfo info;
            info.sigName=child.second->getName();
            auto& atti=child.second.get()->getAttriMap();
            info.customname=atti.value("customName").toString();
            info.msgid=atti.value("msgid").toInt();
            info.vname=atti.value("chnName").toString();
            info.value=atti.value("msgValue").toString();

            signalList<<info;
        }
        fpanel->addNewSignals(signalList);
        WorkMdiSubWindow *workSub = m_mainWindow.createWorkWidnow(m_mainWindow.m_panelMenu,
                                                                  fpanel,
                                                                  windowNm,
                                                                  m_mainWindow.m_panelNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(fpanel);
        auto amp=item.second->getAttriMap();
        loadWorkWindowGeometry(amp,workSub);
    }

}
*/
void ProjectLoadHelper::loadReplayWindow()
{

}

void ProjectLoadHelper::loadDiagnoseWindow()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Diagnostic");
    for(auto &items:module->getAttriMap())
    {
        DiagnoseWindow* window=new DiagnoseWindow(items.second,nullptr);
        WorkMdiSubWindow *workSub = m_mainWindow.createWorkWidnow(m_mainWindow.m_diagMenu,
                                                                  window,
                                                                  items.second->getName(),
                                                                  m_mainWindow.m_diagNum,window->size());
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(window);
        auto amp=items.second->getAttriMap();
        loadWorkWindowGeometry(amp,workSub);
    }
}

void ProjectLoadHelper::loadPanelWindow(const QString &proPath)
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"PanelWindow");
    if(!module)
        return;
    for(auto &panelDesigner:module->getAttriMap())//Panel designer
    {
        QString windowNm=panelDesigner.first;
        PanelWindow * panel{nullptr};
        panel = new PanelWindow;
        WorkMdiSubWindow *workSub = m_mainWindow.createWorkWidnow(m_mainWindow.m_panelMenu,
                                                                  panel,
                                                                  windowNm,
                                                                  m_mainWindow.m_panelNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(panel);
        auto amp=panelDesigner.second->getAttriMap();
        loadWorkWindowGeometry(amp,workSub);

        if(amp.contains("isMultiWorkspace"))
        {
            panel->cleanContent();
            /// @date: 2024.07.30 change by lasa
            /// @brief:添加组件放在前面组件里的部件风格会受mdiSbubWindow影响，比如默认外观的QSlider
            auto viewList=panelDesigner.second.get()->getChildren();//PanelView==Panel Page
            for(auto &view:viewList)
            {
                auto viewName{view.first};
                auto viewObject{panel->appendPanelView(viewName)};
                auto moduleList{view.second->getChildren()};
                for(auto &module:moduleList)
                {
                    auto& moduleAttri=module.second.get()->getAttriMap();
                    auto moduleObject=viewObject->addModuleToScene(moduleAttri.value("itemType").toInt());
                    viewObject->setModuleZValue(moduleObject);
                    module.second->setAttribute("ProPath",proPath);
                    moduleObject->loadCfg(module.second);
                }
                auto list = viewObject->getModuleList();
                for(auto panel : list)
                {
                    if(panel->getItemType() == ItemType::ControlGroupBox)
                    {
                        dynamic_cast<ControlGroupBox*>(panel)->initControlGroupBox();
                    }
                }
            }
            if(amp.contains("m_tabSeriaNumber"))
            {
                panel->setTabSerialNumber(amp["m_tabSeriaNumber"].toInt());
            }
//            auto& atti=child.second.get()->getAttriMap();
//            if(atti.isEmpty()) continue;
//            auto module=canPanel->getPanelView()->addModuleToScene(atti.value("itemType").toInt());
//            canPanel->getPanelView()->setModuleZValue(module);
//            module->loadCfg(child.second);
        }
        else
        {
                auto moduleList{panelDesigner.second.get()->getChildren()};
                auto viewObject{panel->getPanelView()};
                for(auto &module:moduleList)
                {
                    auto& moduleAttri=module.second.get()->getAttriMap();
                    auto moduleObject=viewObject->addModuleToScene(moduleAttri.value("itemType").toInt());
                    viewObject->setModuleZValue(moduleObject);
                    moduleObject->loadCfg(module.second);
                }
                auto list = viewObject->getModuleList();
                for(auto panel : list)
                {
                    if(panel->getItemType() == ItemType::ControlGroupBox)
                    {
                        dynamic_cast<ControlGroupBox*>(panel)->initControlGroupBox();
                    }
                }
        }
       panel->setUserModeEnabled(false);
       emit AppSingleton<ArxmlServiceInfo>::instance().arxmlFileUpdate();
    }
}

void ProjectLoadHelper::loadSysVar()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"sysVar");
    if(!module)
        return;
    auto &varList{AppSingleton<BsCore>::instance().m_sysVarList};
    varList.clear();
    for(auto &sysVarNode:module->getAttriMap())//Panel designer
    {
        auto sysVarName{sysVarNode.first};
        auto sysVarNodeAttriMap{sysVarNode.second->getAttriMap()};
        auto &&varType{sysVarNodeAttriMap.value("type").toInt()};
        auto &&initialValue{sysVarNodeAttriMap.value("initialValue")};
        auto &&value{sysVarNodeAttriMap.value("value")};
        auto &&min{sysVarNodeAttriMap.value("min")};
        auto &&max{sysVarNodeAttriMap.value("max")};
        auto &&location{sysVarNodeAttriMap.value("location").toString()};
        auto &&componentNameList{sysVarNodeAttriMap.value("componentNameList").toString().split(',',Qt::SkipEmptyParts)};
        auto &&nameList{sysVarNodeAttriMap.value("mappingNameList").toString().split(',',Qt::SkipEmptyParts)};
        auto &&valueList{sysVarNodeAttriMap.value("mappingValueList").toString().split(',',Qt::SkipEmptyParts)};

        SysVar var{sysVarName};
        var.setInitialValue(SysVar::strVarToVar(initialValue,varType));
        var.setValue(SysVar::strVarToVar(value,varType));
        var.m_min=SysVar::strVarToVar(min,varType);
        var.m_max=SysVar::strVarToVar(max,varType);
        var.m_location=location;
        var.addComponentByName(componentNameList);
        for(int i{0};i!=nameList.length();++i)
        {
            var.m_discreteMapping.append(QPair<QString,double>{nameList[i],valueList[i].toDouble()});
        }
        varList.append(var);

    }
    SysVarsModel::updataPythonSrc();
}

//加载保存的geometry字段
void ProjectLoadHelper::loadWorkWindowGeometry(const QVariantMap &pageMap, WorkMdiSubWindow *sub)
{
    QRect firstGeometry;
    for(int j=0;;++j)
    {
        const QString geometryName = QString("Geometry%1").arg(j);
        if(!pageMap.contains(geometryName)) break;

        const QStringList list = pageMap[geometryName].toString().split(",");
        int tabIdx = list[0].toInt();
        bool isMax = list[1].toInt();
        QRect geometry(list[2].toInt(),list[3].toInt(),list[4].toInt(),list[5].toInt());

        if(tabIdx==0)
        {
            firstGeometry = geometry;
        }
        AppSingleton<ProjectSaveHelper>::instance().addWorkWindowInfo(tabIdx,sub->widget(),isMax,geometry);
    }

    if(firstGeometry.isValid())
    {
        sub->setGeometry(firstGeometry);
    }
    else
    {
        sub->close();
    }
}


void ProjectLoadHelper::loadSomeIpSimulationWindow(const QString &proPath)
{
    PModule module{ProjectManager::instance()->getModule(NoTypeModule, "SOMEIP_SIMULATIONPAGE")};
    if (!module) return;
    auto attriWindowTitleMap{module->getAttriMap()};
    for (auto &windowInfo: attriWindowTitleMap)
    {
        auto windowTitle{windowInfo.first};
        SomeipServerClientSettingWindow *simulationWindow{new SomeipServerClientSettingWindow};
        // 获取client信息
        auto clientInfo{windowInfo.second->getChild("ClientInstance")};
        auto clientAttri{clientInfo->getChildren()};
        QList<RequiredInstanceInfoPair> clientList;

        for (auto instanceinfo: clientAttri)
        {
            auto instanceAndFile{instanceinfo.first};
            auto tmpList{instanceAndFile.split('.')};
            if (tmpList.size() < 2) continue;
            auto instanceName{tmpList[0]};
            tmpList.erase(tmpList.begin(), tmpList.begin() + 1);
            auto arxmlfilePath{tmpList.join(".")};
            if (!QFileInfo(arxmlfilePath).exists())
            {
                arxmlfilePath = QString("%1/%2").arg(QFileInfo(proPath).path())
                        .arg(QFileInfo(arxmlfilePath).fileName());
            }
            QString evnetids{instanceinfo.second->getAttriValue("EventGroupId").toString()};
            QStringList eventStrList{evnetids.split(".")};
            QList<EventId> eventIds;
            for (auto &eventStr: eventStrList)
            {
                eventIds.push_back(eventStr.toUInt());
            }
            clientList.append({QString("%1.%2").arg(instanceName).arg(arxmlfilePath), eventIds});
        }

        // 获取Server信息
        auto serverInfo{windowInfo.second->getChild("ServiceInstance")};

        auto dataArray{serverInfo->getChild("DataInfo")};
        auto scriptArray{serverInfo->getChild("ScriptInfo")};
        auto dataMap{dataArray->getChildren()};
        auto scriptMap{scriptArray->getChildren()};
        QList<ServiceInstanceInfoPair> serviceDataList;
        for (auto servicedataInfo: dataMap)
        {
            QList<FieldDataPair> fieldDataList;
            auto instanceArray{dataArray->getChild(servicedataInfo.first)};
            auto fieldDataMap{instanceArray->getAttriMap().toStdMap()};
            for (auto &fieldData: fieldDataMap)
            {
                QByteArray dataArray{QByteArray::fromHex(fieldData.second.toString().toUtf8())};
                QString fieldName{fieldData.first};
                fieldDataList.append({fieldName, dataArray});
            }
            QString firstData{servicedataInfo.first};
            auto tmpList{firstData.split('.')};
            if (tmpList.size() < 2) continue;
            auto instanceName{tmpList[0]};
            tmpList.erase(tmpList.begin(), tmpList.begin() + 1);
            auto arxmlfilePath{tmpList.join(".")};
            if (!QFileInfo(arxmlfilePath).exists())
            {
                arxmlfilePath = QString("%1/%2").arg(QFileInfo(proPath).path())
                        .arg(QFileInfo(arxmlfilePath).fileName());
            }
            serviceDataList.append({QString("%1.%2").arg(instanceName).arg(arxmlfilePath), fieldDataList});
        }
        QList<ServiceInstancePythonInfoPait> serviceScriptList;
        for (auto servicescriptInfo: scriptMap)
        {
            auto instanceArray{scriptArray->getChild(servicescriptInfo.first)};
            QString scriptPath{instanceArray->getAttriValue("scriptPath").toString()};
            QString firstData{servicescriptInfo.first};
            auto tmpList{firstData.split('.')};
            if (tmpList.size() < 2) continue;
            auto instanceName{tmpList[0]};
            tmpList.erase(tmpList.begin(), tmpList.begin() + 1);
            auto arxmlfilePath{tmpList.join(".")};
            if (!QFileInfo(arxmlfilePath).exists())
            {
                arxmlfilePath = QString("%1/%2").arg(QFileInfo(proPath).path())
                        .arg(QFileInfo(arxmlfilePath).fileName());
            }

            if (!QFileInfo(scriptPath).exists())
            {
                scriptPath = QString("%1/%2").arg(QFileInfo(proPath).path())
                        .arg(QFileInfo(scriptPath).fileName());
            }
            serviceScriptList.append({QString("%1.%2").arg(instanceName).arg(arxmlfilePath), scriptPath});
        }
        simulationWindow->configRequiredInstanceParamit(clientList);
        simulationWindow->configOfferInstanceDataParamit(serviceDataList);
        simulationWindow->configOfferInstancePythonParamit(serviceScriptList);

//        csWindow->loadConfigInstance(mpList,proPath);
        WorkMdiSubWindow *workSub = m_mainWindow.createWorkWidnow(m_mainWindow.m_ecuMenu,
                                                                  simulationWindow,
                                                                  windowTitle,
                                                                  m_mainWindow.m_ecuNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(simulationWindow);
        auto amp=windowInfo.second->getAttriMap();
        loadWorkWindowGeometry(amp,workSub);
        emit AppSingleton<ArxmlServiceInfo>::instance().arxmlFileUpdate();
    }
}
