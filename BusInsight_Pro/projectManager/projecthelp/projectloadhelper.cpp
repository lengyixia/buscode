#include "projectloadhelper.h"
#include "projectmanager.h"
#include "mainwindow.h"
#include <QVariantMap>
#include <QFileInfo>

#include "graphicWidget.h"
#include "datawindow.h"
#include "sendcanmsgwidget.h"
#include "sendlinmsgwidget.h"
#include "sendfxrmsgwidget.h"
#include "simulationpage.h"
#include "simulationarea.h"
#include "canpredefinednode.h"
#include "canpanelwidget.h"
#include "fxrpanelwidget.h"

#include "projectobject.h"
#include "devicelinkmanager.h"
#include "databasemanager.h"
#include "appmessagebox.h"
#include "projectsavehelper.h"

using namespace WizbusPorject;
extern bool isChinese;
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
    loadCanPanelWindow();
    loadFxrPanelWindow();
    loadReplayWindow();
    loadDiagnoseWindow();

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
    DeviceLinkManager &dlManager = AppSingleton<DeviceLinkManager>::instance();
    QList<Channel> avilChnList = dlManager.getValidChnList();
    QList<QPair<QString,QString>> pairList;
    dlManager.unbindAllChannel();
    bool flag = true;
    for(auto it = content.cbegin();it!=content.cend();++it)
    {
        flag = dlManager.bindChannel(it.key(),it.value().toString()) && flag;
    }
    emit dlManager.bindChnChanged();

    if(!flag)
    {
        QString map = isChinese? "Mpping Failed" : "绑定失败";
        QString title = isChinese? "Could not find some saved ports." : "找不到一些保存的端口.";
        AppMessageBox::critical(nullptr,map,title);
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

        flag = obj.loadDatabase(Channel(Channel::getTypeByStr(chnName),chnName),dbName) && flag;
    }

    if(!flag)
    {
        QString map = isChinese? "Database Load Error" : "数据库加载失败";
        QString title = isChinese? "An error occurred while loading database." : "加载数据库时出错.";
        AppMessageBox::critical(nullptr,map,title);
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
        const QVariantMap &pageMap = pageArray->getAttriMap();

        GraphicWidget *g = new GraphicWidget;
        for(int j=0;;++j)
        {
            const QString rowName = QString("Row%1").arg(j);
            if(!pageMap.contains(rowName)) break;
            const QStringList list = pageMap[rowName].toString().split(":");
            g->addSignal(list[0],list[1]);
        }
        const QString windowTitle = pageMap["Title"].toString();
        m_mainWindow.createWorkWidnow(m_mainWindow.m_graphicMenu,
                                      g,
                                      windowTitle,
                                      m_mainWindow.m_graphicNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(g);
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
        const QVariantMap &pageMap = pageArray->getAttriMap();
        QList<std::pair<QString,QString>> vrList;//<vname,signame>
        for(int j=0;;++j)
        {
            const QString rowName = QString("Row%1").arg(j);
            if(!pageMap.contains(rowName)) break;
            const QStringList list = pageMap[rowName].toString().split(":");
            vrList.push_back(std::make_pair(list[0],list[1]));
        }

        const QString windowTitle = pageMap["Title"].toString();
        DataWindow *d = new DataWindow;
        d->addNewSignals(vrList);
        m_mainWindow.createWorkWidnow(m_mainWindow.m_dataMenu,
                                      d,
                                      windowTitle,
                                      m_mainWindow.m_dataNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(d);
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
        const QVariantMap &pageMap = pageArray->getAttriMap();
        const QString windowTitle = pageMap["Title"].toString();
        const Channel::ChannelType chnType = Channel::getTypeByStr(pageMap["ChannelType"].toString());

        //创建Ecu页面
        SimulationPage *s = new SimulationPage(chnType);
        QList<SimulationArea*> areaList = s->getAllSimulationPages();

        if(chnType == Channel::CanChannel)
        {
            //添加节点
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
        else if(chnType == Channel::LinChannel)
        {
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
                    QStringList dataRows;
                    for(int l=0;;++l)
                    {
                        const QString rowName = QString("Row%1").arg(l);
                        if(!posMap.contains(rowName)) break;
                        dataRows.append(posMap[rowName].toString());
                    }
                    curArea->addLinNode(posMap["Type"].toString(),posMap["Name"].toString(),dataRows);
                }
            }
        }
        else if(chnType == Channel::FxrChannel)
        {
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
                    QStringList dataRows;
                    for(int l=0;;++l)
                    {
                        const QString rowName = QString("Row%1").arg(l);
                        if(!posMap.contains(rowName)) break;
                        dataRows.append(posMap[rowName].toString());
                    }
                    curArea->addFxrNode(posMap["Name"].toString(),dataRows);
                }
            }
        }
        m_mainWindow.createWorkWidnow(m_mainWindow.m_ecuMenu,
                                      s,
                                      windowTitle,
                                      m_mainWindow.m_ecuNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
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
        m_mainWindow.createWorkWidnow(m_mainWindow.m_sendMsgMenu,
                                      s,
                                      windowTitle,
                                      m_mainWindow.m_sendMsgNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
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
        m_mainWindow.createWorkWidnow(m_mainWindow.m_sendMsgMenu,
                                      s,
                                      windowTitle,
                                      m_mainWindow.m_sendMsgNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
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
        m_mainWindow.createWorkWidnow(m_mainWindow.m_sendMsgMenu,
                                      s,
                                      windowTitle,
                                      m_mainWindow.m_sendMsgNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
    }
}

void ProjectLoadHelper::loadCanPanelWindow()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"CanPanel");
    for(int i =0;;++i)
    {
        const QString pageName = QString("Page%1").arg(i);
        PAttriArray pageArray = module->getAttribudeArray(pageName);
        if(!pageArray) return;
        const QVariantMap &pageMap = pageArray->getAttriMap();
        QStringList pageData;
        for(int j=0;;++j)
        {
            const QString rowName = QString("Row%1").arg(j);
            if(!pageMap.contains(rowName)) break;
            pageData.push_back(pageMap[rowName].toString());
        }

        const QString windowTitle = pageMap["Title"].toString();
        CanPanelWidget *c = new CanPanelWidget;
        c->addNewSignals(pageData);
        m_mainWindow.createWorkWidnow(m_mainWindow.m_panelMenu,
                                      c,
                                      windowTitle,
                                      m_mainWindow.m_panelNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(c);
    }
}

void ProjectLoadHelper::loadFxrPanelWindow()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"FlexRayPanel");
    for(int i =0;;++i)
    {
        const QString pageName = QString("Page%1").arg(i);
        PAttriArray pageArray = module->getAttribudeArray(pageName);
        if(!pageArray) return;
        const QVariantMap &pageMap = pageArray->getAttriMap();
        QStringList pageData;
        for(int j=0;;++j)
        {
            const QString rowName = QString("Row%1").arg(j);
            if(!pageMap.contains(rowName)) break;
            pageData.push_back(pageMap[rowName].toString());
        }

        const QString windowTitle = pageMap["Title"].toString();
        FxrPanelWidget *f = new FxrPanelWidget;
        f->addNewSignals(pageData);
        m_mainWindow.createWorkWidnow(m_mainWindow.m_panelMenu,
                                      f,
                                      windowTitle,
                                      m_mainWindow.m_panelNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(f);
    }
}

void ProjectLoadHelper::loadReplayWindow()
{

}

void ProjectLoadHelper::loadDiagnoseWindow()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Diagnostic");
    for(auto &items:module->getAttriMap())
    {
        qDebug()<<"make new window!";
        DiagnoseWindow* window=new DiagnoseWindow(items.second,nullptr);
        m_mainWindow.createWorkWidnow(m_mainWindow.m_diagMenu,
                                      window,
                                      items.second->getName(),
                                      m_mainWindow.m_diagNameNum);
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(window);
    }


}
