#include "projectsavehelper.h"
#include "projectmanager.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "projectobject.h"
#include "connobject.h"

using namespace WizbusPorject;

ProjectSaveHelper::ProjectSaveHelper(MainWindow &mainWindow)
    : m_mainWindow(mainWindow)
{
}

//读取各个模块内容，最后保存到文件
void ProjectSaveHelper::saveProject(const QString &path)
{
    saveWorkWindow();
    saveProjectInterface();
    saveChannelMapping();
    saveDbcPath();

    ProjectManager *manager = ProjectManager::instance();
    manager->saveConfgiToFile(path);
    manager->clearAllModule();
}

//保存工作页面数量
void ProjectSaveHelper::saveWorkWindow()
{
    PModule module = ProjectManager::instance()->creatModule("WorkWindow",NoTypeModule);
    PAttriArray cpArray = module->creatAttribudeArray("ChildPage");

    QTabWidget *tabWidget = m_mainWindow.ui->tabWidget;
    for(int i =0;i<tabWidget->count();++i)
    {
        cpArray->setAttribute(QString("Page%1").arg(i),tabWidget->tabText(i));
    }
}

//保存各个接口的数量
void ProjectSaveHelper::saveProjectInterface()
{
    PModule module = ProjectManager::instance()->creatModule("Interface",NoTypeModule);
    PAttriArray cpArray = module->creatAttribudeArray("Count");

    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    cpArray->setAttribute("CAN",proObj.getChannelNum(Channel::CanChannel));
    cpArray->setAttribute("LIN",proObj.getChannelNum(Channel::LinChannel));
    cpArray->setAttribute("FlexRay",proObj.getChannelNum(Channel::FryChannel));
    cpArray->setAttribute("Ethernet",proObj.getChannelNum(Channel::EthChannel));
}

//保存Channel的映射
void ProjectSaveHelper::saveChannelMapping()
{
    PModule module = ProjectManager::instance()->creatModule("Mapping",NoTypeModule);
    PAttriArray cpArray = module->creatAttribudeArray("Channel");

    QMap<QString,QString> rToVMap = AppSingleton<ConnObject>::instance().getRToVMap();
    for(auto it = rToVMap.cbegin();it!=rToVMap.cend();++it)
    {
        cpArray->setAttribute(it.key(),it.value());
    }
}

//保存数据库的路径
void ProjectSaveHelper::saveDbcPath()
{

}
