#include "projectsavehelper.h"
#include "projectmanager.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "projectobject.h"
#include "connobject.h"
#include "databasemanager.h"

using namespace WizbusPorject;

//先保存好所有的数据
//暂时不使用这个函数
static void setWindowAttribut(const PAttriArray &windowArray,const QRect &geometry,bool isShow)
{
    windowArray->setAttribute("X",geometry.x());
    windowArray->setAttribute("Y",geometry.y());
    windowArray->setAttribute("Width",geometry.width());
    windowArray->setAttribute("Height",geometry.height());
    windowArray->setAttribute("Show",isShow);
}

ProjectSaveHelper::ProjectSaveHelper(MainWindow &mainWindow)
    : m_mainWindow(mainWindow)
{
}

//将程序初始化为刚打开时的状态
void ProjectSaveHelper::newProject()
{
    auto ui = m_mainWindow.ui;
    //停止项目
    ui->projectStopBtn->click();

    //删除所有按钮上的action
    clearToolBtnAction(ui->traceWBtn);
    clearToolBtnAction(ui->graphicWBtn);
    clearToolBtnAction(ui->dataWBtn);
    clearToolBtnAction(ui->busloadWBtn);
    clearToolBtnAction(ui->logviewWBtn);
    clearToolBtnAction(ui->ecuWBtn);
    clearToolBtnAction(ui->sendMsgWBtn);
    clearToolBtnAction(ui->panelWBtn);
    clearToolBtnAction(ui->replayWBtn);
    clearToolBtnAction(ui->newTaskWBtn);
    clearToolBtnAction(ui->pythonWBtn);

    //删除所有的sub窗口
    ui->tabWidget->clear();
    m_mainWindow.addPage(0,"Page 1");
    m_mainWindow.initAllWinNum();

    //关闭dialog
    closeDialog(m_mainWindow.interfacepage);
    closeDialog(m_mainWindow.mappingpage);
    closeDialog(m_mainWindow.databasepage);
    closeDialog(m_mainWindow.m_devConfig);

    //清空channel、mapping和database的设置
    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    proObj.resetChannelNum(Channel::CanChannel,2);
    proObj.resetChannelNum(Channel::LinChannel,0);
    proObj.resetChannelNum(Channel::FxrChannel,0);
    proObj.resetChannelNum(Channel::EthChannel,0);

    ConnObject &connObj = AppSingleton<ConnObject>::instance();
    QMap<QString,QString> vrMap =  connObj.getVToRMap();
    for(auto it = vrMap.cbegin();it!=vrMap.cend();++it)
    {
        connObj.unbindChnName(it.key());
    }

    DataBaseManager &dbObj = AppSingleton<DataBaseManager>::instance();
    dbObj.unLoadAllDatabases();
}

//读取各个模块内容，最后保存到文件
void ProjectSaveHelper::saveProject(const QString &path)
{
    saveWorkArea();
    saveProjectInterface();
    saveChannelMapping();
    saveDbcPath();

    ProjectManager *manager = ProjectManager::instance();
    manager->saveConfgiToFile(path);
    manager->clearAllModule();
}

void ProjectSaveHelper::addWidget(TracePage *w)
{

}

void ProjectSaveHelper::addWidget(GraphicPage *w)
{

}

void ProjectSaveHelper::addWidget(DataWindow *w)
{

}

void ProjectSaveHelper::addWidget(BusLoadPage *w)
{

}

void ProjectSaveHelper::addWidget(LogViewWidget *w)
{

}

void ProjectSaveHelper::addWidget(SimulationPage *w)
{

}

void ProjectSaveHelper::addWidget(SendCanMsgWidget *w)
{

}

void ProjectSaveHelper::addWidget(ReplayCanWidget *w)
{

}

void ProjectSaveHelper::addWidget(PanelDialog *w)
{

}

void ProjectSaveHelper::addWidget(DiagnosticWindow *w)
{

}

//保存主窗口
//void ProjectSaveHelper::saveMainWindow()
//{
//    PModule module = ProjectManager::instance()->creatModule("MainWindow",NoTypeModule);

//    PAttriArray pnArray = module->creatAttribudeArray("Window");

//}

//保存工作区域
void ProjectSaveHelper::saveWorkArea()
{
    PModule module = ProjectManager::instance()->creatModule("WorkArea",NoTypeModule);

    PAttriArray pnArray = module->creatAttribudeArray("PageName");
    QTabWidget *tabWidget = m_mainWindow.ui->tabWidget;
    for(int i =0;i<tabWidget->count();++i)
    {
        pnArray->setAttribute(QString("Page%1").arg(i),tabWidget->tabText(i));
    }
}

//保存Interface窗口
void ProjectSaveHelper::saveProjectInterface()
{
    PModule module = ProjectManager::instance()->creatModule("Interface",NoTypeModule);

//    PAttriArray windowArray = module->creatAttribudeArray("Window");
//    windowArray->setAttribute("X",m_mainWindow.interfacepage->x());
//    windowArray->setAttribute("Y",m_mainWindow.interfacepage->y());
//    windowArray->setAttribute("Show",m_mainWindow.interfacepage->isHidden());

    PAttriArray countArray = module->creatAttribudeArray("Count");
    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    countArray->setAttribute("CAN",proObj.getChannelNum(Channel::CanChannel));
    countArray->setAttribute("LIN",proObj.getChannelNum(Channel::LinChannel));
    countArray->setAttribute("FlexRay",proObj.getChannelNum(Channel::FxrChannel));
    countArray->setAttribute("Ethernet",proObj.getChannelNum(Channel::EthChannel));
}

//保存Channel的映射
void ProjectSaveHelper::saveChannelMapping()
{
    PModule module = ProjectManager::instance()->creatModule("Mapping",NoTypeModule);

    PAttriArray chnArray = module->creatAttribudeArray("Channel");
    QMap<QString,QString> vToRMap = AppSingleton<ConnObject>::instance().getVToRMap();
    for(auto it = vToRMap.cbegin();it!=vToRMap.cend();++it)
    {
        chnArray->setAttribute(it.key(),it.value());
    }
}

//保存数据库的路径
void ProjectSaveHelper::saveDbcPath()
{
    PModule module = ProjectManager::instance()->creatModule("DataBase",NoTypeModule);

    PAttriArray pathArray = module->creatAttribudeArray("Path");
    QMap<QString,QString> pathMap = AppSingleton<DataBaseManager>::instance().getDbFilePathMap();
    for(auto it = pathMap.cbegin();it!=pathMap.cend();++it)
    {
        pathArray->setAttribute(it.key(),it.value());
    }
}

void ProjectSaveHelper::clearToolBtnAction(QToolButton *btn)
{
    if(btn->menu()) btn->menu()->clear();
}

void ProjectSaveHelper::closeDialog(QDialog *d)
{
    if(d) d->close();
}


void ProjectSaveHelper::saveDynamicSession(DiagnosticWindow * m_diag)
{
    m_diagnostic.append(m_diag);
    m_diag->feedbackUdsConfig();
}
