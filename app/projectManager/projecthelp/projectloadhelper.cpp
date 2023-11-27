#include "projectloadhelper.h"
#include "projectmanager.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QVariantMap>
#include <QMessageBox>
#include <QFileInfo>

#include "graphicpage.h"
#include "datawindow.h"
#include "sendcanmsgwidget.h"
#include "simulationpage.h"
#include "simulationarea.h"
#include "canpredefinednode.h"

#include "projectobject.h"
#include "connobject.h"
#include "databasemanager.h"
#include "diagnosticwindow.h"
#include "cdddata.h"

using namespace WizbusPorject;

ProjectLoadHelper::ProjectLoadHelper(MainWindow &mainWindow)
    : m_mainWindow(mainWindow)
{

}

void ProjectLoadHelper::loadProject(const QString &path)
{
    ProjectManager *manager = ProjectManager::instance();
    manager->clearAllModule();
    manager->loadConfigFromFile(path);

    loadWorkArea();
    loadChannlWindow();
    loadMappingWindow();
    loadDatabaseWindow(path);
    loadHardwareWindow();
    loadTraceWinow();
    loadGraphicWindow();
    loadDataWindow();
    loadStatisticsWindow();
    loadLoggingWindow();
    loadEcuWindow();
    loadMessagesWindow();
    loadPanelWindow();
    loadReplayWindow();
    loadNewTaskWindow();

    manager->clearAllModule();

    //设置项目名称
    AppSingleton<ProjectObject>::instance().setProjectPath(path);
    QString projectName = filePathToProjectName(path);
    m_mainWindow.setWindowTitle(QString("BusInsight: %1").arg(projectName));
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
    return proName;
}

void ProjectLoadHelper::loadWorkArea()
{
//    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"WorkArea");

//    PAttriArray pnArray = module->getAttribudeArray("PageName");
//    const QVariantMap &content = pnArray->getAttriMap();
//    for(auto it = content.cbegin();it!=content.cend();++it)
//    {
//        int page = it.key().mid(4).toInt();
//        QString name = it.value().toString();
//        if(name !="default")
//        {
//            m_mainWindow.addPage(page,name);
//        }
//    }
}

void ProjectLoadHelper::loadChannlWindow()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Channel");

    PAttriArray countArray = module->getAttribudeArray("Count");
    const QVariantMap &content = countArray->getAttriMap();
    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    proObj.resetChannelNum(Channel::CanChannel,content["CAN"].toInt());
    proObj.resetChannelNum(Channel::LinChannel,content["LIN"].toInt());
    proObj.resetChannelNum(Channel::FxrChannel,content["FlexRay"].toInt());
    proObj.resetChannelNum(Channel::EthChannel,content["Ethernet"].toInt());
}

void ProjectLoadHelper::loadMappingWindow()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Mapping");

    PAttriArray chnArray = module->getAttribudeArray("vTor");
    const QVariantMap &content = chnArray->getAttriMap();
    QList<Channel> avilChnList = AppSingleton<ConnObject>::instance().getAvilChnList();
    QList<QPair<QString,QString>> pairList;
    for(auto it = content.cbegin();it!=content.cend();++it)
    {
        pairList.push_back(qMakePair(it.key(),it.value().toString()));
    }

    bool flag = AppSingleton<ConnObject>::instance().bindChannels(pairList);
    if(!flag)
    {
        QMessageBox::critical(nullptr,"Critical","Could not find some saved ports");
    }
}

void ProjectLoadHelper::loadDatabaseWindow(const QString &proPath)
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"DataBase");

    PAttriArray pathArray = module->getAttribudeArray("Path");
    const QVariantMap &content = pathArray->getAttriMap();
    DataBaseManager &obj = AppSingleton<DataBaseManager>::instance();
    bool flag = true;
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

        if(dbName.isEmpty())
        {
            flag = false;
            continue;
        }
        if(chnName.contains("CAN"))
        {
            flag = flag && obj.loadDatabase(Channel(Channel::CanChannel,chnName),dbName);
        }
    }

    if(!flag)
    {
        QMessageBox::critical(nullptr,"Critical","Error loading database");
    }
}

void ProjectLoadHelper::loadHardwareWindow()
{

}

void ProjectLoadHelper::loadTraceWinow()
{

}

void ProjectLoadHelper::loadGraphicWindow()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Graphic");
    for(int i =0;;++i)
    {
        const QString pageName = QString("Page%1").arg(i);
        PAttriArray pageArray = module->getAttribudeArray(pageName);
        if(!pageArray) return;
        const QVariantMap &rowMap = pageArray->getAttriMap();
        QList<std::pair<QString,QString>> vrList;//<vname,signame>
        for(int j=0;;++j)
        {
            const QString rowName = QString("Row%1").arg(j);
            if(!rowMap.contains(rowName)) break;
            const QStringList list = rowMap[rowName].toString().split(":");
            vrList.push_back(std::make_pair(list[0],list[1]));
        }

        QMdiSubWindow *sub = m_mainWindow.createWorkWidnow<GraphicPage>(&m_mainWindow,
                                                   m_mainWindow.m_mdiArea,
                                                   m_mainWindow.m_graphicMenu,
                                                   m_mainWindow.ui->graphicWBtn,
                                                   QString("Graphic Window %1").arg(i),
                                                   "Graphic",
                                                   false);
        sub->hide();
        GraphicPage *graphicPage = static_cast<GraphicPage*>(sub->widget());
        graphicPage->addNewSignals(vrList);
    }
}

void ProjectLoadHelper::loadDataWindow()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Data");
    for(int i =0;;++i)
    {
        const QString pageName = QString("Page%1").arg(i);
        PAttriArray pageArray = module->getAttribudeArray(pageName);
        if(!pageArray) return;
        const QVariantMap &rowMap = pageArray->getAttriMap();
        QList<std::pair<QString,QString>> vrList;//<vname,signame>
        for(int j=0;;++j)
        {
            const QString rowName = QString("Row%1").arg(j);
            if(!rowMap.contains(rowName)) break;
            const QStringList list = rowMap[rowName].toString().split(":");
            vrList.push_back(std::make_pair(list[0],list[1]));
        }

        QMdiSubWindow *sub = m_mainWindow.createWorkWidnow<DataWindow>(&m_mainWindow,
                                                   m_mainWindow.m_mdiArea,
                                                   m_mainWindow.m_dataMenu,
                                                   m_mainWindow.ui->dataWBtn,
                                                   QString("Data Window %1").arg(i),
                                                   "Data",
                                                   false);
        sub->hide();
        DataWindow *dataWindow = static_cast<DataWindow*>(sub->widget());
        dataWindow->addNewSignals(vrList);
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
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Ecu");
    for(int i =0;;++i)
    {
        const QString pageName = QString("Page%1").arg(i);
        PAttriArray pageArray = module->getAttribudeArray(pageName);
        if(!pageArray) return;

        //创建Ecu页面
        QMdiSubWindow *sub = m_mainWindow.createWorkWidnow<SimulationPage>(&m_mainWindow,
                                                   m_mainWindow.m_mdiArea,
                                                   m_mainWindow.m_ecuMenu,
                                                   m_mainWindow.ui->ecuWBtn,
                                                   QString("Ecu Window %1").arg(i),
                                                   "Ecu",
                                                   false);
        sub->hide();

        SimulationPage *simulationPage = static_cast<SimulationPage*>(sub->widget());
        QList<SimulationArea*> areaList = simulationPage->getAllCanSimulationPages();
        for(int j=0;;++j)
        {
            const QString indexName = QString("Index%1").arg(j);
            PAttriArray indexArray = pageArray->getChild(indexName);
            if(!indexArray) break;

            SimulationArea *curArea = areaList[j];
            for(int k=0;;++k)
            {
                const QString posName = QString("Pos%1").arg(k);
                PAttriArray posArray = indexArray->getChild(posName);
                if(!posArray) break;
                const QVariantMap &posMap = posArray->getAttriMap();
                CanPredefinedNode *canNode = curArea->addEmptyCanEcuNode(posMap["Name"].toString());

                QList<QString> dataStrList;
                for(int l=0;;++l)
                {
                    const QString rowName = QString("Row%1").arg(l);
                    if(!posMap.contains(rowName)) break;
                    dataStrList.append(posMap[rowName].toString());
                }
                canNode->setMessageDatas(dataStrList);
            }
        }
    }
}

void ProjectLoadHelper::loadMessagesWindow()
{
    //加载can
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Messages");
    for(int i =0;;++i)
    {
        const QString pageName = QString("Page%1").arg(i);
        PAttriArray pageArray = module->getAttribudeArray(pageName);
        if(!pageArray) return;
        const QVariantMap &rowMap = pageArray->getAttriMap();
        QList<QString> dataList;
        for(int j=0;;++j)
        {
            const QString rowName = QString("Row%1").arg(j);
            if(!rowMap.contains(rowName)) break;
            dataList.push_back(rowMap[rowName].toString());
        }
        if(dataList.size()==0) continue;

        QMdiSubWindow *sub = m_mainWindow.createWorkWidnow<SendCanMsgWidget>(&m_mainWindow,
                                                                             m_mainWindow.m_mdiArea,
                                                                             m_mainWindow.m_sendMsgMenu,
                                                                             m_mainWindow.ui->sendMsgWBtn,
                                                                             QString("Send Can Message %1").arg(i),
                                                                             "Send Can Message",
                                                                             false);
        sub->hide();
        SendCanMsgWidget *sendWidget = static_cast<SendCanMsgWidget*>(sub->widget());
        sendWidget->addNewPeriodicMessage(dataList);
    }
}

void ProjectLoadHelper::loadPanelWindow()
{

}

void ProjectLoadHelper::loadReplayWindow()
{

}

void ProjectLoadHelper::loadNewTaskWindow()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Diagnostic");
    for(int i =1;;++i)
    {
        const QString pageName = QString("Diagnostic Window %1").arg(i);
        PAttriArray pageArray = module->getAttribudeArray(pageName);
        if(!pageArray) return;

        //创建Diagnostic页面
        QMdiSubWindow *sub = m_mainWindow.newDiagsession(false);

        DiagnosticWindow * m_diag = static_cast<DiagnosticWindow*>(sub->widget());

        for(int j=0;;j++)
        {
            const QString indexName = QString("Diagnostic Task000%1").arg(j);
            PAttriArray indexArray = pageArray->getChild(indexName);
            if(!indexArray) break;
//                m_diag->addNewServiceGroupItem(indexName.mid(0,15), j);
            m_diag->insertNewServiceGroupItem(indexName.mid(0,15), j);
            emit m_diag->intervalChanged(j);
//            SimulationArea *curArea = areaList[j];
            for(int k=0;;++k)
            {
                const QString posName = QString("Service_000%1").arg(k+1);
                PAttriArray posArray = indexArray->getChild(posName);
                if(!posArray) break;

                const QVariantMap &posMap = posArray->getAttriMap();

//                const QString rowName = QString("Row%1").arg(l);
//                if(!posMap.contains(rowName)) break;
//                dataStrList.append(posMap[rowName].toString());


                bool ok = true;
                m_diag->pid = posMap["RESPONSE_ID"].toString();
                m_diag->qid = posMap["REQUEST_ID"].toString();
                quint8 id = posMap["SERVICE_ID"].toString().toUInt(&ok, 10);
                quint32 requestId = posMap["REQUEST_ID"].toString().toUInt(&ok, 10);
                quint32 responseId = posMap["RESPONSE_ID"].toString().toUInt(&ok, 10);
                QString rawData = posMap["RAWDATA"].toString();

                QString name = posMap["SERVICE_NAME"].toString();
                bool enabled = posMap["ENABLED"].toString().toUInt(&ok, 10);
                bool phyRequest = posMap["PHYSCIAL_REQUEST"].toString().toUInt(&ok, 10);
                bool suppressPostiveResponse = posMap["SUPPRESS_POSTIVE_RESPONSE"].toString().toUInt(&ok, 10);
                QByteArray serviceRawData=rawData.toLatin1();


                ServiceData serviceData(id, serviceRawData, name, requestId, responseId, enabled, phyRequest, suppressPostiveResponse);


                m_diag->addServiceToGroup(serviceData, m_diag->m_curGroupItem->childCount() - 1);

            }
        }
    }
    //    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Mapping");

    //    PAttriArray chnArray = module->getAttribudeArray("Channel");
    //    const QVariantMap &content = chnArray->getAttriMap();


    //    IniNode &oldIsotpSection = m_pro->getConf("Simulations");
    //    IniNode &section = oldIsotpSection["Simulation1"];  //Simulation1
    //    QStringList childNames;
    //    section.getChildName(childNames); // Simulation1's children
    //    for (int i = 0; i < childNames.size(); i++)
    //    {
    //        if (attr.at(i).contains("GROUPS"))
        //    {
        //        IniNode &groupTitleSection = m_sectionConfig[attr.at(i)];
        //        for (auto &groupSection : groupTitleSection.subSection())
        //        {
        //            IniNode &tempSection = *groupSection;
        //            QString groupName = tempSection["GROUP_NAME"].data();
        //            quint32 interval = tempSection["INTERVALS"].data().toUInt();
        //            addNewServiceGroupItem(groupName, interval);
        //            emit intervalChanged(interval);
        //            for(auto servicesSection : groupSection->subSection())
        //            {
        //                bool ok = false;
        //                if (servicesSection->name().contains("SERVICE"))
        //                {
        //                    IniNode &section = *servicesSection;
        //                    quint8 id = section["SERVICE_ID"].data().toUInt(&ok, 16);
        //                    quint32 requestId = section["REQUEST_ID"].data().toUInt(&ok, 16);
        //                    quint32 responseId = section["RESPONSE_ID"].data().toUInt(&ok, 16);
        //                    QString rawData = section["RAWDATA"].data();

        //                    QString name = section["SERVICE_NAME"].data();
        //                    bool enabled = section["ENABLED"].data().toUInt(&ok, 10);
        //                    bool phyRequest = section["PHYSCIAL_REQUEST"].data().toUInt(&ok, 10);
        //                    bool suppressPostiveResponse = section["SUPPRESS_POSTIVE_RESPONSE"].data().toUInt(&ok, 10);
        //                    QByteArray serviceRawData=rawData.toLatin1();


        //                    ServiceData serviceData(id, serviceRawData, name, requestId, responseId, enabled, phyRequest, suppressPostiveResponse);
        //                    addServiceToGroup(serviceData, m_curGroupItem->childCount() - 1);
        //                }
        //            }
        //        }
}
