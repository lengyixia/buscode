#include "projectloadhelper.h"
#include "projectmanager.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QVariantMap>

//#include "projectobject.h"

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

    loadWorkWindow();
    loadProjectInterface();
    loadChannelMapping();
    loadDbcPath();

    manager->clearAllModule();
}

//加载工作页面数量
void ProjectLoadHelper::loadWorkWindow()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"WorkWindow");
    PAttriArray cpArray = module->getAttribudeArray("ChildPage");
    const QVariantMap &content = cpArray->getAttriMap();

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

//加载各个接口的数量
void ProjectLoadHelper::loadProjectInterface()
{
    PModule module = ProjectManager::instance()->getModule(NoTypeModule,"Interface");
    PAttriArray cpArray = module->getAttribudeArray("count");
    const QVariantMap &content = cpArray->getAttriMap();

    m_mainWindow.interfacepage->setChannelNum(Channel::CanChannel,content["CAN"].toInt());
    m_mainWindow.interfacepage->setChannelNum(Channel::LinChannel,content["LIN"].toInt());
    m_mainWindow.interfacepage->setChannelNum(Channel::FryChannel,content["FlexRay"].toInt());
    m_mainWindow.interfacepage->setChannelNum(Channel::EthChannel,content["Ethernet"].toInt());
}

//加载Channel的映射
void ProjectLoadHelper::loadChannelMapping()
{

}

//加载数据库的路径
void ProjectLoadHelper::loadDbcPath()
{

}
