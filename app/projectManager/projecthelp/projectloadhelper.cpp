#include "projectloadhelper.h"
#include "projectmanager.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QVariantMap>
#include <QMessageBox>
#include <QFileInfo>

#include "projectobject.h"
#include "connobject.h"
#include "databasemanager.h"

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
    loadProjectInterface();
    loadChannelMapping();
    loadDbcPath();

    manager->clearAllModule();
}

//加载工作区域
void ProjectLoadHelper::loadWorkArea()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"WorkArea");

    PAttriArray pnArray = module->getAttribudeArray("PageName");
    const QVariantMap &content = pnArray->getAttriMap();
    for(auto it = content.cbegin();it!=content.cend();++it)
    {
        int page = it.key().mid(4).toInt();
        QString name = it.value().toString();
        if(name !="default")
        {
            m_mainWindow.addPage(page,name);
        }
    }
}

//加载Interface窗口
void ProjectLoadHelper::loadProjectInterface()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Interface");

    PAttriArray countArray = module->getAttribudeArray("Count");
    const QVariantMap &content = countArray->getAttriMap();
    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    proObj.resetChannelNum(Channel::CanChannel,content["CAN"].toInt());
    proObj.resetChannelNum(Channel::LinChannel,content["LIN"].toInt());
    proObj.resetChannelNum(Channel::FxrChannel,content["FlexRay"].toInt());
    proObj.resetChannelNum(Channel::EthChannel,content["Ethernet"].toInt());
}

//加载Channel的映射
void ProjectLoadHelper::loadChannelMapping()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Mapping");

    PAttriArray chnArray = module->getAttribudeArray("Channel");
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

//加载数据库的路径
void ProjectLoadHelper::loadDbcPath()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"DataBase");

    PAttriArray pathArray = module->getAttribudeArray("Path");
    const QVariantMap &content = pathArray->getAttriMap();
    DataBaseManager &obj = AppSingleton<DataBaseManager>::instance();
    bool flag = true;
    for(auto it = content.cbegin();it!=content.cend();++it)
    {
        const QString chnName = it.key();
        const QString path = it.value().toString();
        QFileInfo info(path);
        if(!info.isFile())
        {
            flag = false;
            continue;
        }

        if(chnName.contains("CAN"))
        {
            flag = flag && obj.loadDatabase(Channel(Channel::CanChannel,chnName),path);
        }
    }

    if(!flag)
    {
        QMessageBox::critical(nullptr,"Critical","Error loading database");
    }
}


void ProjectLoadHelper::loadnewtask()
{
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
//    }
}
