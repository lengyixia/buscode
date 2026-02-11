#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QButtonGroup>
#include <QScopedPointer>
#include <QTabBar>
#include <QMap>
#include <QAction>
#include <QFileDialog>
#include <QDir>
#include <QInputDialog>
#include <QMessageBox>
#include <QMdiArea>
#include <QSettings>
#include <QTime>
#include <QToolButton>

#include "projectobject.h"
#include "tracepage.h"
#include "datawindow.h"
#include "sendcanmsgwidget.h"
#include "sendlinmsgwidget.h"
#include "sendfxrmsgwidget.h"
#include "replaycanwidget.h"
#include "canstatisticswidget.h"
#include "linstatisticswidget.h"
#include "logviewwidget.h"
#include "simulationpage.h"
#include "sendcanmsgtask.h"
#include "periodicmsgreceiver.h"
#include "devicelinkmanager.h"
#include "languagesetdialog.h"


#include "aboutdialog.h"
#include "databasemanager.h"
#include "diagnosewindow.h"


#include "appmessagebox.h"
#include "appinputdialog.h"
#include "workmdisubwindow.h"

#include "projectsavehelper.h"
#include "projectloadhelper.h"

#include "settingsmanager.h"
#include "bscore.h"
#include "appmessagebox.h"
#include "customaction.h"
#include "busyindicator.h"
#include <qtconcurrentrun.h>

#include "Debus_LIN.h"
#include "Debus_FLEXRAY.h"
#include "Debus_CAN.h"
#include "Debus_ETHERNET.h"
//python
#include "pythonIDE.h"
#include "pythonConsoleWindow.h"
//panel
#include"PanelWindow.h"
#include"globalconstants.h"
#include "someipinterfacesettingdialog.h"
#include "pythonhandlercontrol.h"
#include "Log2CsvConvertor/log2csv.h"
#include "someipserverclientsettingwindow.h"
#include "graphicwidget.h"
#include "EthStatisticsWidget.h"
#include "shortcutconfigdialog.h"

extern bool isChinese;
int MainWindow::cannums=0;
int MainWindow::linnums=0;
int MainWindow::frnums=0;

enum{
    WORKPAGE = 0,
    STARTPAGE = 1,
};

QString MainWindow::getProtocolName(const QStringList &protocolList)
{
    bool ok = false;
    QString name = isChinese ? "选择总线类型" : "Select Type";
    QString info = isChinese ? "请选择将要创建的总线类型。" : "Please select the protocol type you want to create.";
    QString pn = AppInputDialog::getItem(this,name,info,protocolList,&ok);
    if(!ok) return QString();
    return pn;
}

WorkMdiSubWindow *MainWindow::createWorkWidnow(QMenu *menu,QWidget *widget,const QString &windowName,int &curWindowCount,const QSize &size)
{
    ++curWindowCount;
    CustomAction *customAction = new CustomAction(windowName,true);
    menu->addAction(customAction);
    connect(widget,&QWidget::windowTitleChanged,[customAction](const QString &title){
        customAction->setLabelText(title);
    });

    widget->setWindowTitle(windowName);  //为了保存时后可以保存窗口名字
    widget->setStyle(new QProxyStyle()); //防止被subwindow设置的prox干扰
    QMdiArea *area = static_cast<QMdiArea*>(ui->tabWidget->currentWidget());
    QRect geos{{0,0},size};
    WorkMdiSubWindow *workSub = WorkMdiSubWindow::createSubWindow(area,widget,geos);
    connect(workSub,&WorkMdiSubWindow::sigSubWindowMoved,[&](){ui->tabWidget->currentWidget()->update();});
    //workSub->setStyleSheet("QMdiSubWindow{border:0px solid rgb(0,0,0);}");

    //连接lab点击的信号
    connect(customAction,&CustomAction::labelClick,[widget,size,this](){
        QMdiArea *curArea = static_cast<QMdiArea*>(ui->tabWidget->currentWidget());
        //在WorkMdiSubWindow的构造函数中设定了关闭即删除属性，导致对于已经关闭的窗口，不会在subWindowList列表中找到
        //删除了关闭自动删除功能
        for(auto msw : curArea->subWindowList())
        {
            if(msw->widget() == widget) //存在
            {
                msw->showNormal();
                //                msw->setWindowState(Qt::WindowActive); //使得该窗口置于最前（jyq）
                curArea->setActiveSubWindow(msw);
                return;
            }
        }
        //执行到此，说明不存在，创建subwindow
        auto geo=WorkMdiSubWindow::getGeometry(curArea,widget);
        //qDebug()<<"geo:"<<geo;
        if(!geo.isValid())
            geo=QRect({0,0},size);
        WorkMdiSubWindow::createSubWindow(curArea,widget,geo);
    });

    //连接‘×’按钮点击的信号
    connect(customAction,&CustomAction::delClick,[menu,widget,customAction,this]()
    {
        ButtonNames btnNames;
        btnNames<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("Cancel"),ButtonValue::Cacel);
        auto ret = AppMessageBox::information(this,tr("Confirmation"),tr("Are you sure you want to delete?"),btnNames);
        // 弹出对话框询问用户是否确定删除
        if (ret != ButtonValue::Yes) return;

        menu->close();
        menu->removeAction(customAction);
        QMdiArea *curArea = static_cast<QMdiArea*>(ui->tabWidget->currentWidget());
        WorkMdiSubWindow::closeSubWindow(curArea,widget);
        WorkMdiSubWindow::rmRect(widget);
        delete widget;
    });
    return workSub;
}

bool isBigString(const QString& str1,const QString& str2)
{
    /// @date: 2024.06.12 change by mahg
    /// @brief:这样写有时会导致程序崩溃，不满足 sort自定义函数的3个条件：
    /// 对于任意元素a，需满足 comp(a, a) == false
    /// 对于任意两个元素a和b，若 comp(a, b)==true 则要满足 comp(b, a)==false
    /// 对于任意三个元素a、b和c，若 comp(a, b)==true 且 comp(b, c)==true 则需要满足 comp(a, c)==true
    //    if(str1.length()<str2.length())  //如：LIN55和LIN100比较返回真，反过来 LIN100和LIN55比较，也返回真，不满足第二条
    //        return true;
    //    return str1<str2;
    //    改为
    if(str1.length()!=str2.length())
        return str1.length()< str2.length();
    return str1<str2;
}

int m_udsResult;
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowIcon(QIcon(":/resource/mainwindow/carToy_48x48.png"));
    ui->stackedWidget_main->setCurrentIndex(WORKPAGE);
    QFont font;
    font.setFamily("等线");

    initbutton();
    ui->projectBt->setChecked(true);
    ui->stackedWidget->setCurrentWidget(ui->projectPage);
    ui->projectStartBtn->installEventFilter(this);
    // ui->tabWidget->setStyleSheet("QTabWidget::pane#tabWidget{border: 1px solid #D2DEE7;background:#F2F2F2;}");
    ui->tabWidget->tabBar()->setContextMenuPolicy(Qt::CustomContextMenu);
    m_tabMenu = new QMenu(this);
    QAction *m_actionRename = m_tabMenu->addAction(tr("Rename"));
    QAction *m_actionDel = m_tabMenu->addAction(tr("Delete"));
    connect(m_actionRename,&QAction::triggered,this,&MainWindow::reName);
    connect(m_actionDel,&QAction::triggered,this,&MainWindow::slotDel);
    connect(ui->tabWidget->tabBar(),&QTabBar::customContextMenuRequested,this,&MainWindow::slotPopMenu);

    auto addTabButton{new QToolButton{ui->tabWidget->tabBar()}};
    addTabButton->setIcon(QIcon{":/resource/images/mainwindow/newWorkSpace_.svg"});
    addTabButton->setStyleSheet("border:none;");
    addTabButton->setToolTip(tr("Add New Workspace"));

    ui->tabWidget->setCornerWidget(addTabButton,Qt::TopLeftCorner);
    connect(addTabButton,SIGNAL(clicked()),this,SLOT(onAddPagebtnClicked()));
    connect(ui->tabWidget, &QTabWidget::currentChanged,[=](int index){
        if(index<0) return;
        QMdiArea *gotoMdiArea = static_cast<QMdiArea*>(ui->tabWidget->widget(index));
        /// @date: 2024.07.25 change by mahg
        /// @brief:注释，解决删掉一个TAB时，切换到新页面，不显示建立的窗口问题
        //        if(m_curMdiArea==nullptr) m_curMdiArea = gotoMdiArea;
        if(m_curMdiArea == gotoMdiArea) return;

        AppSingleton<ProjectSaveHelper>::instance().switchTabPage(m_curMdiArea,gotoMdiArea);
        m_curMdiArea = gotoMdiArea;
    });

    addPage(0,"Workspace 0");

    ui->tabWidget->tabBar()->setMovable(true);

    connect(ui->menuGroup,QOverload<QAbstractButton*>::of(&QButtonGroup::buttonClicked),this,[this](QAbstractButton* bt){
        auto button=qobject_cast<QToolButton*>(bt);
        hideToolBar(false);
        if(button==ui->projectBt)
            ui->stackedWidget->setCurrentWidget(ui->projectPage);
        if(button==ui->simulationBt)
            ui->stackedWidget->setCurrentWidget(ui->simulationPage);
        if(button==ui->analysisBt)
            ui->stackedWidget->setCurrentWidget(ui->analysisPage);
        if(button==ui->hardwareBt)
            ui->stackedWidget->setCurrentWidget(ui->hardwarePage);
        if(button==ui->diagnosticBt)
            ui->stackedWidget->setCurrentWidget(ui->diagnosePage);
        if(button==ui->pythonBt)
            ui->stackedWidget->setCurrentWidget(ui->pythonPage);
        if(button==ui->toolsBt)
            ui->stackedWidget->setCurrentWidget(ui->toolsPage);
        if(button==ui->aboutBt)
            ui->stackedWidget->setCurrentWidget(ui->aboutPage);
    });

    //读取历史使用的项目
    loadRecentOpenProject();

    //初始化默认接口数量
    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    connect(&proObj,&ProjectObject::canNumChange,this,&MainWindow::setCANnum);
    connect(&proObj,&ProjectObject::linNumChange,this,&MainWindow::setLINnum);
    connect(&proObj,&ProjectObject::fxrNumChange,this,&MainWindow::setFRnum);

    //初始化发送线程
    m_canSendThread = new QThread(this);
    SendCanMsgTask *sendCanMsgTask = new SendCanMsgTask;
    sendCanMsgTask->moveToThread(m_canSendThread);
    connect(m_canSendThread,&QThread::started,sendCanMsgTask,&SendCanMsgTask::run);
    connect(m_canSendThread,&QThread::finished,sendCanMsgTask,&QObject::deleteLater);
    connect(&proObj,&ProjectObject::proStatusChange,sendCanMsgTask,&SendCanMsgTask::onProStatusChange,Qt::QueuedConnection);
    m_canSendThread->start();

    //初始化DeviceLinkManager,为了监听端口的连接
    AppSingleton<DeviceLinkManager>::instance().init();

    /// @date: 2024.08.26 change by jyq
    /// @brief:项目启动时，由于先创建的mappingpage，后创建的databasepage，
    /// 导致单例类ProjectObject信号会先触发绑定到mappingpage中的槽函数，将虚拟和真实端口的容器清空，
    /// 而后database析构时，无法找到真实端口调用sdk，将sdk中的数据库清除，所以第二次加载项目时，sdk报错，导致程序崩溃,
    /// 方案：在初始化项目时，先创建databasepage，后创建mappingpage。
    //=================================================
    initProjectHelper();
    ui->stackedWidget->setCurrentIndex(0);
    //创建数据库加载窗口(项目加载要用)
    databasepage = new DatabasePage(this);
    databasepage->setModal(false);
    databasepage->resize(630,395);
    //=================================================

    //创建端口映射界面
    mappingpage = new MappingPage(this);
    mappingpage->setModal(false);
    mappingpage->resize(590,400);

    /// @date: 2024.05.18 change by MAHG
    /// @brief:添加端口自动绑定功能
    char ch[4096];
    int ret=GetCanChns(ch,4096);
    QStringList CanList,LinList,FrList,EthList;
    if(ret==SUCCESS)
    {
        CanList=QString(ch).split(",");
        std::sort(CanList.begin(),CanList.end(),isBigString);
        AppSingleton<ProjectObject>::instance().resetChannelNum(CAN,CanList.size());
        mappingpage->setBindChannelWhenOpen(CAN,CanList);
    }
    else{
        AppSingleton<ProjectObject>::instance().resetChannelNum(CAN,2);
    }

    ret=GetLinChns(ch,4096);
    if(ret==SUCCESS)
    {
        LinList=QString(ch).split(",");
        std::sort(LinList.begin(),LinList.end(),isBigString);
        AppSingleton<ProjectObject>::instance().resetChannelNum(LIN,LinList.size());
        mappingpage->setBindChannelWhenOpen(LIN,LinList);
    }
    else
    {
        AppSingleton<ProjectObject>::instance().resetChannelNum(LIN,2);
    }

    ret=GetFrChns(ch,4096);
    if(ret==SUCCESS)
    {
        FrList=QString(ch).split(",");
        if(FrList.size()>1)
            std::sort(FrList.begin(),FrList.end(),isBigString);
        AppSingleton<ProjectObject>::instance().resetChannelNum(FLEXRAY,FrList.size());
        mappingpage->setBindChannelWhenOpen(FLEXRAY,FrList);
    }
    else
    {
        AppSingleton<ProjectObject>::instance().resetChannelNum(FLEXRAY,0);

    }


    /// @date: 2024.06.04 change by jyq
    /// @brief:增加ethernet端口
    ret=GetEthChns(ch,2048);
    if(ret==SUCCESS)
    {
        EthList=QString(ch).split(",");
        std::sort(EthList.begin(),EthList.end(),isBigString);
        AppSingleton<ProjectObject>::instance().resetChannelNum(ETHERNET,EthList.size());
        mappingpage->setBindChannelWhenOpen(ETHERNET,EthList);
    }
    else
    {
        AppSingleton<ProjectObject>::instance().resetChannelNum(ETHERNET,0);

    }

    mappingpage->autoBind();

    PythonQt::init(PythonQt::IgnoreSiteModule|PythonQt::RedirectStdOut);
    //设定导入的python库的搜索路径
    QString pythonlibpath=qApp->applicationDirPath()+"/Lib/site-packages";
    QString pythonlibpath2=qApp->applicationDirPath()+"/Lib";
    PythonQt::self()->addSysPath(pythonlibpath);
    PythonQt::self()->addSysPath(pythonlibpath2);

    /// @date: 2024.07.25 change by
    /// @brief:解决当TAB1有窗口显示时，新建TAB2，切换到TAB2再切换回TAB1时，窗口不显示问题
    m_curMdiArea = static_cast<QMdiArea*>(ui->tabWidget->currentWidget());
    //=======

    // 初始化SOME/IP
    SomeIpManager::Instance()->someIpInit();
    connect(&AppSingleton<BsCore>::instance(),&BsCore::sigAddEcuNodeByScript,this,&MainWindow::onAddEcuNodeByScript);
    connect(&AppSingleton<BsCore>::instance(),&BsCore::sigNewEcuWindowByScript,this,&MainWindow::newEcuWindowByScript);
    connect(&AppSingleton<BsCore>::instance(),&BsCore::sigNewMessageWindowByScript,this,&MainWindow::newMessageWindowByScript);
    connect(&AppSingleton<BsCore>::instance(),&BsCore::sigAddSendMessageByScript,this,&MainWindow::onAddSendMessageByScript);

    // 初始化快捷键
    initShortCuts();
    // 将lastPath初始化为当前执行exe程序所在目录
    lastPath = QCoreApplication::applicationDirPath();
}

/// @date: 2023-12-15  13:52 change by ly
/// @brief:初始化所有按键的触发创建窗口
void MainWindow::initbutton()
{
    CustomAction *pAct = nullptr;

    //diag
    if(!m_diagMenu) m_diagMenu = new QMenu(this);
    pAct = new CustomAction(tr("New Diagnostic Window"));
    connect(pAct,&CustomAction::labelClick,this,[=](){newDefaultDiagsession();});
    m_diagMenu->addAction(pAct);

    //trace
    if(!m_traceMenu) m_traceMenu = new QMenu(this);
    pAct = new CustomAction(tr("New Trace Window"));
    connect(pAct,&CustomAction::labelClick,this,[=](){newTraceWindow();});
    m_traceMenu->addAction(pAct);

    //graphic
    if(!m_graphicMenu) m_graphicMenu = new QMenu(this);
    pAct = new CustomAction(tr("New Graphic Window"));
    connect(pAct,&CustomAction::labelClick,this,[=](){newGraphicWindow();});
    m_graphicMenu->addAction(pAct);

    //data
    if(!m_dataMenu) m_dataMenu = new QMenu(this);
    pAct = new CustomAction(tr("New Data Window"));
    connect(pAct,&CustomAction::labelClick,this,[=](){newDataWindow();});
    m_dataMenu->addAction(pAct);

    //statistics
    if(!m_statisticsMenu) m_statisticsMenu = new QMenu(this);
    pAct = new CustomAction(tr("New CAN Statistics Window"));
    connect(pAct,&CustomAction::labelClick,this,&MainWindow::newCanStatisticWindow);
    m_statisticsMenu->addAction(pAct);
    pAct = new CustomAction(tr("New LIN Statistics Window"));
    connect(pAct,&CustomAction::labelClick,this,&MainWindow::newLinStatisticWindow);
    m_statisticsMenu->addAction(pAct);
    pAct = new CustomAction(tr("New Ethernet Statistics Window"));
    connect(pAct,&CustomAction::labelClick,this,&MainWindow::newEthStatisticWindow);
    m_statisticsMenu->addAction(pAct);

    //logging
    if(!m_logViewMenu) m_logViewMenu = new QMenu(this);
    pAct = new CustomAction(tr("New Logging Window"));
    connect(pAct,&CustomAction::labelClick,this,[=](){newLogViewWindow();});
    m_logViewMenu->addAction(pAct);

    //ecu nodes [can,lin,flexRay]
    if(!m_ecuMenu) m_ecuMenu = new QMenu(this);
    pAct = new CustomAction(tr("New CAN ECU Window"));
    connect(pAct,&CustomAction::labelClick,this,&MainWindow::newCanEcuWindow);
    m_ecuMenu->addAction(pAct);
    pAct = new CustomAction(tr("New LIN ECU Window"));
    connect(pAct,&CustomAction::labelClick,this,&MainWindow::newLinEcuWindow);
    m_ecuMenu->addAction(pAct);
    pAct = new CustomAction(tr("New FlexRay ECU Window"));
    connect(pAct,&CustomAction::labelClick,this,&MainWindow::newFlexRayEcuWindow);
    m_ecuMenu->addAction(pAct);
    pAct = new CustomAction(tr("New SOME/IP Simulation Window"));
    connect(pAct,&CustomAction::labelClick,this,&MainWindow::newEthernetWindow);
    m_ecuMenu->addAction(pAct);

    //sendmessage   [can,lin,flexRay]
    if(!m_sendMsgMenu) m_sendMsgMenu = new QMenu(this);
    pAct = new CustomAction(tr("New CAN Message Window"));
    connect(pAct,&CustomAction::labelClick,this,&MainWindow::newCanMsgWindow);
    m_sendMsgMenu->addAction(pAct);
    pAct = new CustomAction(tr("New LIN Message Window"));
    connect(pAct,&CustomAction::labelClick,this,&MainWindow::newLinMsgWindow);
    m_sendMsgMenu->addAction(pAct);
    pAct = new CustomAction(tr("New FlexRay Message Window"));
    connect(pAct,&CustomAction::labelClick,this,&MainWindow::newFxrMsgWindow);
    m_sendMsgMenu->addAction(pAct);

    //panel [can,flexRay]
    if(!m_panelMenu) m_panelMenu = new QMenu(this);
    pAct = new CustomAction(tr("New Panel Designer"));
    connect(pAct,&CustomAction::labelClick,this,&MainWindow::newPanelDesigner);
    m_panelMenu->addAction(pAct);

    //replay
    if(!m_replayMenu) m_replayMenu = new QMenu(this);
    pAct = new CustomAction(tr("New Replay Window"));
    connect(pAct,&CustomAction::labelClick,this,[=](){newReplayWindow();});
    m_replayMenu->addAction(pAct);

    // openProject
    if(!m_openProjectMenu)
    {
        m_openProjectMenu = new QMenu(this);
        m_openRecent = new QMenu(m_openProjectMenu);
        m_openRecent->setTitle("Open Recent Projects");
        m_openRecent->setIcon(QIcon(":/resource/images/mainwindow/Open Recent.svg"));
        m_openProjectMenu->addMenu(m_openRecent);
        setRecentProjectAction();
        QAction *pact = new QAction(tr("Open Project In Other Path"));
        pact->setIcon(QIcon(":/resource/images/mainwindow/openproject.png"));
        connect(pact, &QAction::triggered, this, &MainWindow::openProject);
        m_openProjectMenu->addAction(pact);
    }

    if(!m_saveMenu)
    {
        m_saveMenu = new QMenu(this);
        QAction *pact = new QAction(tr("Save"));
        pact->setIcon(QIcon(":/resource/images/mainwindow/save.svg"));
        connect(pact, &QAction::triggered, this, &MainWindow::saveProject);
        m_saveMenu->addAction(pact);
        pact = new QAction(tr("Save As"));
        pact->setIcon(QIcon(":/resource/images/python/save-as_.svg"));
        connect(pact, &QAction::triggered, this, [=](){
            if(windowTitle() == "BusInsight Pro:New Project")
                saveAsProject(false);
            else
                saveAsProject(true);
        });
        m_saveMenu->addAction(pact);
        pact = new QAction(tr("Export"));
        pact->setIcon(QIcon(":/resource/images/mainwindow/export_.svg"));
        connect(pact, &QAction::triggered, this, [=](){exportProject();});
        m_saveMenu->addAction(pact);
    }

}

/// @date: 2023-12-15  13:52 change by ly
/// @brief:主界面按钮显示menu
void MainWindow::on_diagnoseTask_clicked()
{
    m_diagMenu->move(ui->diagnoseTask->mapToGlobal(QPoint(0,ui->diagnoseTask->height())));
    m_diagMenu->exec();
}

void MainWindow::diagnoseTask_shortCut_clicked()
{
    QToolButton *button = m_shortCutMap["Diagnostics"];
    if(!button)
        return;
    button->clearFocus(); // 点击后清除焦点
    m_diagMenu->move(button->mapToGlobal(QPoint(0,button->height())));
    m_diagMenu->exec();
}

void MainWindow::on_traceWBtn_clicked()
{
    m_traceMenu->move(ui->traceWBtn->mapToGlobal(QPoint(0,ui->traceWBtn->height())));
    m_traceMenu->exec();
}

void MainWindow::traceWBtn_shortCut_clicked()
{
    QToolButton *button = m_shortCutMap["Trace"];
    if(!button)
        return;
    button->clearFocus(); // 点击后清除焦点
    m_traceMenu->move(button->mapToGlobal(QPoint(0,button->height())));
    m_traceMenu->exec();
}

void MainWindow::on_graphicWBtn_clicked()
{
    m_graphicMenu->move(ui->graphicWBtn->mapToGlobal(QPoint(0,ui->graphicWBtn->height())));
    m_graphicMenu->exec();
}

void MainWindow::graphicWBtn_shortCut_clicked()
{
    QToolButton *button = m_shortCutMap["Graphics"];
    if(!button)
        return;
    button->clearFocus(); // 点击后清除焦点
    m_graphicMenu->move(button->mapToGlobal(QPoint(0,button->height())));
    m_graphicMenu->exec();
}

void MainWindow::on_dataWBtn_clicked()
{
    m_dataMenu->move(ui->dataWBtn->mapToGlobal(QPoint(0,ui->dataWBtn->height())));
    m_dataMenu->exec();
}

void MainWindow::on_busloadWBtn_clicked()
{
    m_statisticsMenu->move(ui->busloadWBtn->mapToGlobal(QPoint(0,ui->busloadWBtn->height())));
    m_statisticsMenu->exec();
}

void MainWindow::busloadWBtn_shortCut_clicked()
{
    QToolButton *button = m_shortCutMap["Statistics"];
    if(!button)
        return;
    button->clearFocus(); // 点击后清除焦点
    m_statisticsMenu->move(button->mapToGlobal(QPoint(0,button->height())));
    m_statisticsMenu->exec();
}

void MainWindow::on_logviewWBtn_clicked()
{
    m_logViewMenu->move(ui->logviewWBtn->mapToGlobal(QPoint(0,ui->logviewWBtn->height())));
    m_logViewMenu->exec();
}

void MainWindow::logviewWBtn_shortCut_clicked()
{
    QToolButton *button = m_shortCutMap["Logging"];
    if(!button)
        return;
    button->clearFocus(); // 点击后清除焦点
    m_logViewMenu->move(button->mapToGlobal(QPoint(0,button->height())));
    m_logViewMenu->exec();
}

void MainWindow::on_ecuWBtn_clicked()
{
    m_ecuMenu->move(ui->ecuWBtn->mapToGlobal(QPoint(0,ui->ecuWBtn->height())));
    m_ecuMenu->exec();
}

void MainWindow::ecuWBtn_shortCut_clicked()
{
    QToolButton *button = m_shortCutMap["ECU Node"];
    if(!button)
        return;
    button->clearFocus(); // 点击后清除焦点
    m_ecuMenu->move(button->mapToGlobal(QPoint(0,button->height())));
    m_ecuMenu->exec();
}

void MainWindow::on_sendMsgWBtn_clicked()
{
    m_sendMsgMenu->move(ui->sendMsgWBtn->mapToGlobal(QPoint(0,ui->sendMsgWBtn->height())));
    m_sendMsgMenu->exec();
}

void MainWindow::sendMsgWBtn_shortCut_clicked()
{
    QToolButton *button = m_shortCutMap["Send Message"];
    if(!button)
        return;
    button->clearFocus(); // 点击后清除焦点
    m_sendMsgMenu->move(button->mapToGlobal(QPoint(0,button->height())));
    m_sendMsgMenu->exec();
}

void MainWindow::on_replayWBtn_clicked()
{
    m_replayMenu->move(ui->replayWBtn->mapToGlobal(QPoint(0,ui->replayWBtn->height())));
    m_replayMenu->exec();
}

void MainWindow::replayWBtn_shortCut_clicked()
{
    QToolButton *button = m_shortCutMap["Replay"];
    if(!button)
        return;
    button->clearFocus(); // 点击后清除焦点
    m_replayMenu->move(button->mapToGlobal(QPoint(0,button->height())));
    m_replayMenu->exec();
}

void MainWindow::on_panelWBtn_clicked()
{
    m_panelMenu->move(ui->panelWBtn->mapToGlobal(QPoint(0,ui->panelWBtn->height())));
    m_panelMenu->exec();
}

void MainWindow::panelWBtn_shortCut_clicked()
{
    QToolButton *button = m_shortCutMap["Panel"];
    if(!button)
        return;
    button->clearFocus(); // 点击后清除焦点
    m_panelMenu->move(button->mapToGlobal(QPoint(0,button->height())));
    m_panelMenu->exec();
}

void MainWindow::showCustomMenu()
{
    //Q_UNUSED(pos);
    QWidget *pWindow = this->window();
    int x=pWindow->geometry().x()+this->geometry().x();
    int y=pWindow->geometry().y()+this->height()+3;
    QPoint pos(x,y);
    m_pMyMenu->exec(pos);
}


void MainWindow::slotDel()
{
    if(ui->tabWidget->count() == 1)
    {
        AppMessageBox::information(this,tr("Delete Failed"),tr("Unable to delete last page."));
        return;
    }
    if(m_clickedTabIdx == ui->tabWidget->currentIndex())
    {
        m_curMdiArea = nullptr;
    }
    QMdiArea *delArea = static_cast<QMdiArea*>(ui->tabWidget->widget(m_clickedTabIdx));
    delArea->closeAllSubWindows();
    AppSingleton<ProjectSaveHelper>::instance().removeWorkArea(delArea);
    ui->tabWidget->removeTab(m_clickedTabIdx);
}

void MainWindow::reName()
{
    bool ok = false;
    QString name = AppInputDialog::getText(this,
                                           tr("Rename Work Page"),
                                           tr("Please enter the new name of the work window."),
                                           ui->tabWidget->tabText(ui->tabWidget->currentIndex()),
                                           &ok);
    if(!ok) return;
    ui->tabWidget->setTabText(m_clickedTabIdx,name);
}

void MainWindow::slotPopMenu(const QPoint &pos)
{
    m_clickedTabIdx = ui->tabWidget->tabBar()->tabAt(pos);
    m_tabMenu->exec(QCursor::pos());
}

void MainWindow::closeTab(const int& index)
{
    if (index == -1 || index == 0) {
        return;
    }
    // Removes the tab at position index from this stack of widgets.
    // The page widget itself is not deleted.
    ui->tabWidget->removeTab(index);//会内存泄露 删除页面   移除subwindow
}

MainWindow::~MainWindow()
{
    m_canSendThread->quit();
    m_canSendThread->wait();
    emit pMsgReciever->stopRecv(0);
    saveRecentOpenProject();

    if(nullptr!=m_sysVarTableDialog)
    {
        delete m_sysVarTableDialog;
        m_sysVarTableDialog=nullptr;
    }

    if(nullptr!=m_udsEcuSimulationProcess)
    {
        if(m_udsEcuSimulationProcess->state()==QProcess::Running)
        {
            m_udsEcuSimulationProcess->terminate();
            if(!m_udsEcuSimulationProcess->waitForFinished(3000))
            {
                m_udsEcuSimulationProcess->kill();
            }
        }
        delete m_udsEcuSimulationProcess;
    }

    delete ui;
}

void MainWindow::onAddPagebtnClicked()
{
    bool ok = false;
    QString windowName;
    QString info;
    if (isChinese)
    {
        windowName = "创建工作区";
        info = "请输入工作区的名称";
    }
    else
    {
        windowName = "Create Work Page";
        info = "Please enter the name of the work window you want to create.";
    }

    QString tempName = AppInputDialog::getText(this,
                                               windowName,
                                               info,
                                               tr("Workspace %1").arg(m_tabNum),
                                               &ok);
    if (!ok) return;
    addPage(ui->tabWidget->count(),tempName);
    m_tabNum += 1;
}


void MainWindow::onLeftBtnsClicked(int idx)
{
    ui->stackedWidget->setCurrentIndex(idx);
}

void MainWindow::openRecentProject(QAction *action)
{
    if(!AppSingleton<ProjectSaveHelper>::instance().checkSaveProject()) return;
    QString path = action->text();
    QFileInfo info(path);
    if(!info.isFile())
    {
        QString windowName;
        QString info;
        ButtonNames list;
        if (isChinese)
        {
            windowName = "加载错误";
            info = "历史项目已被移除";
            list<<qMakePair(QString("确定"),ButtonValue::Ok);
        }
        else
        {
            windowName = "Load Error";
            info = "The historical project you selected has been removed.";
            list<<qMakePair(QString("Ok"),ButtonValue::Ok);
        }
        AppMessageBox::critical(this,windowName,info,list);
        AppSingleton<ProjectObject>::instance().removeHistoryPath(path);
        setRecentProjectAction();
        return;
    }
    if(!m_projectLoadHelper->loadProject(path))
    {
        AppMessageBox::information(this,tr("Load Failed"),tr("Load project file fail!"
                                                             " Please make sure the file is saved by DeBus Explorer!"));
        return;
    }

    QScopedPointer<BusyIndicator> indicator(new BusyIndicator("Loading...",this));
    // 计算居中位置
    int xPos = (this->width() - indicator->width()) / 2;
    int yPos = (this->height() - indicator->height()) / 2;

    // 移动Widget到居中位置
    indicator->move(xPos, yPos);
    indicator->show();
    m_projectLoadHelper->makeModuleFromConfig(path);
    lastPath = QFileInfo(path).absolutePath();
}

void MainWindow::newTraceWindow()
{
    QString windowName = tr("Trace Window %1").arg(m_traceNum);
    TracePage *t = new TracePage;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(t);
    createWorkWidnow(m_traceMenu,t,windowName,m_traceNum);
}

void MainWindow::newGraphicWindow()
{
    QString windowName = tr("Graphic Window %1").arg(m_graphicNum);
    GraphicWidget *g = new GraphicWidget;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(g);
    createWorkWidnow(m_graphicMenu,g,windowName,m_graphicNum,QSize(1200,700));
}

void MainWindow::newDataWindow()
{
    QString windowName = tr("Data Window %1").arg(m_dataNum);
    DataWindow *d = new DataWindow;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(d);
    createWorkWidnow(m_dataMenu,d,windowName,m_dataNum);
}

void MainWindow::newCanStatisticWindow()
{
    ProjectSaveHelper &proSaveHelper = AppSingleton<ProjectSaveHelper>::instance();
    if(proSaveHelper.getCanStatWindowNum()!=0)
    {
        AppMessageBox::information(this,tr("Create Failed"),tr("Cannot create multiple can statistic window."));
        return;
    }

    CanStatisticsWidget *c = new CanStatisticsWidget;
    proSaveHelper.keepWorkWidget(c);
    int unused = 0;
    createWorkWidnow(m_statisticsMenu,c,tr("CAN Statistics Window"),unused,QSize(1212,700));
}

void MainWindow::newLinStatisticWindow()
{
    ProjectSaveHelper &proSaveHelper = AppSingleton<ProjectSaveHelper>::instance();
    if(proSaveHelper.getLinStatWindowNum()!=0)
    {
        AppMessageBox::information(this,tr("Create Failed"),tr("Cannot create multiple lin statistic window."));
        return;
    }

    LinStatisticsWidget *l = new LinStatisticsWidget;
    proSaveHelper.keepWorkWidget(l);
    int unused = 0;
    createWorkWidnow(m_statisticsMenu,l,tr("LIN Statistics Window"),unused,QSize(1145,700));
}

void MainWindow::newEthStatisticWindow()
{
    ProjectSaveHelper &proSaveHelper = AppSingleton<ProjectSaveHelper>::instance();
    if(proSaveHelper.getEthStatWindowNum()!=0)
    {
        AppMessageBox::information(this,tr("Create Failed"),tr("Cannot create multiple Ethernet Statistics Window."));
        return;
    }
    auto ethStatisticWindow{new EthStatisticsWidget};
    proSaveHelper.keepWorkWidget(ethStatisticWindow);
    int unused = 0;
    createWorkWidnow(m_statisticsMenu,ethStatisticWindow,tr("Ethernet Statistics Window"),unused,QSize(1145,700));
}

void MainWindow::newLogViewWindow()
{
    QString windowName = tr("Logging Window %1").arg(m_logviewNum);
    LogViewWidget *l = new LogViewWidget;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(l);
    createWorkWidnow(m_logViewMenu,l,windowName,m_logviewNum);
}

void MainWindow::newCanEcuWindow()
{
    QString windowName = tr("CAN ECU Window %1").arg(m_ecuNum);
    SimulationPage *s = new SimulationPage(CAN);
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
    createWorkWidnow(m_ecuMenu,s,windowName,m_ecuNum);
}

void MainWindow::newLinEcuWindow()
{
    QString windowName = tr("LIN ECU Window %1").arg(m_ecuNum);
    SimulationPage *s = new SimulationPage(LIN);
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
    createWorkWidnow(m_ecuMenu,s,windowName,m_ecuNum);
}

void MainWindow::newFlexRayEcuWindow()
{
    QString windowName = tr("FlexRay ECU Window %1").arg(m_ecuNum);
    SimulationPage *s = new SimulationPage(FLEXRAY);
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
    createWorkWidnow(m_ecuMenu,s,windowName,m_ecuNum);
}

void MainWindow::newEcuWindowByScript(const QString &windowType,QString &result)
{
    QString windowName;;
    SimulationPage *s{nullptr};
    if(windowType=="CAN")
    {
        windowName=QString{"CAN ECU Window %1"}.arg(m_ecuNum);
        s = new SimulationPage(CAN);
    }

    else if(windowType=="LIN")
    {
        windowName=QString{"LIN ECU Window %1"}.arg(m_ecuNum);
        s = new SimulationPage(LIN);
    }
    else if(windowType=="FR")
    {
        windowName=QString{"FlexRay ECU Window %1"}.arg(m_ecuNum);
        s = new SimulationPage(FLEXRAY);
    }
    if(nullptr==s)
    {
        result= QString{"Failed.Wrong window type %1"}.arg(windowType);
        return;
    }
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
    createWorkWidnow(m_ecuMenu,s,windowName,m_ecuNum);
    result=windowName;
}

void MainWindow::newMessageWindowByScript(const QString &windowType, QString &result)
{
    if("CAN"==windowType)
    {
        QString windowName=QString{"Send CAN Message Window %1"}.arg(m_sendMsgNum);
        auto s = new SendCanMsgWidget;
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
        createWorkWidnow(m_sendMsgMenu,s,windowName,m_sendMsgNum);
        result=windowName;
    }
    else if("LIN"==windowType)
    {
        QString windowName = QString{"Send LIN Message Window %1"}.arg(m_sendMsgNum);
        auto s = new SendLinMsgWidget;
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
        createWorkWidnow(m_sendMsgMenu,s,windowName,m_sendMsgNum);
        result=windowName;
    }
    else if("FR"==windowType)
    {
        QString windowName = QString{"Send FlexRay Message Window %1"}.arg(m_sendMsgNum);
        auto s = new SendFxrMsgWidget;
        AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
        createWorkWidnow(m_sendMsgMenu,s,windowName,m_sendMsgNum,QSize(1100,700));
        result=windowName;
    }
    else
    {
        result=QString{"Wrong window type:%1"}.arg(windowType);
    }
}

void MainWindow::onAddEcuNodeByScript(const QString &simulationWindowName,
                                      const QString &channelName,
                                      const QString &nodeName,
                                      const QString &linNodeType,
                                      QString &result)
{
    auto &&pageList{AppSingleton<ProjectSaveHelper>::instance().getSimulationPageList()};
    for(auto simulationPage:pageList)
    {
        if(simulationPage->windowTitle()==simulationWindowName)
        {
            result= simulationPage->addNewNodeFromDb(channelName,nodeName,linNodeType);
            return;
        }
    }
    result=QString{"There no window named %1"}.arg(simulationWindowName);
}

void MainWindow::onAddSendMessageByScript(const QString &messgeWindowName, const QString &channelName, const QString &messageName, QString &result)
{
    auto &&canWindowList{AppSingleton<ProjectSaveHelper>::instance().getCanMsgWidgetList()};
    for(auto canMessageWindow:canWindowList)
    {
        if(canMessageWindow->windowTitle()==messgeWindowName)
        {
            result= canMessageWindow->addPeriodicMessageByScript(channelName,messageName);
            return;
        }
    }
    auto &&linWindowList{AppSingleton<ProjectSaveHelper>::instance().getLinMsgWidgetList()};
    for(auto linMessageWindow:linWindowList)
    {
        if(linMessageWindow->windowTitle()==messgeWindowName)
        {
            result= linMessageWindow->addPeriodicMessageByScript(channelName,messageName);
            return;
        }
    }
    //    auto &&windowList{AppSingleton<ProjectSaveHelper>::instance().getCanMsgWidgetList()};
    //    for(auto canMessageWindow:windowList)
    //    {
    //        if(canMessageWindow->windowTitle()==messgeWindowName)
    //        {
    //            result= canMessageWindow->addPeriodicMessageByScript(channelName,messageName);
    //            return;
    //        }
    //    }
    result=QString{"There is no window named %1"}.arg(messgeWindowName);
}

void MainWindow::newEthernetWindow()
{
    QString windowName = tr("SOME/IP Simulation Window %1").arg(m_ecuNum);
    SomeipServerClientSettingWindow *f = new SomeipServerClientSettingWindow;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(f);
    createWorkWidnow(m_ecuMenu, f, windowName, m_ecuNum);
}
void MainWindow::newCanMsgWindow()
{
    QString windowName = tr("Send CAN Message Window %1").arg(m_sendMsgNum);
    SendCanMsgWidget *s = new SendCanMsgWidget;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
    createWorkWidnow(m_sendMsgMenu,s,windowName,m_sendMsgNum);
}

void MainWindow::newLinMsgWindow()
{
    QString windowName = tr("Send LIN Message Window %1").arg(m_sendMsgNum);
    SendLinMsgWidget *s = new SendLinMsgWidget;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
    createWorkWidnow(m_sendMsgMenu,s,windowName,m_sendMsgNum);
}

void MainWindow::newFxrMsgWindow()
{
    QString windowName = tr("Send FlexRay Message Window %1").arg(m_sendMsgNum);
    SendFxrMsgWidget *s = new SendFxrMsgWidget;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
    createWorkWidnow(m_sendMsgMenu,s,windowName,m_sendMsgNum,QSize(1100,700));
}

void MainWindow::newReplayWindow()
{
    QString windowName = tr("Replay Window %1").arg(m_replyNum);
    ReplayCanWidget *r = new ReplayCanWidget;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(r);
    createWorkWidnow(m_replayMenu,r,windowName,m_replyNum,QSize(700,500));
    r->init();
}

void MainWindow::newPanelDesigner()
{
    QString windowName = tr("Panel Designer %1").arg(m_panelNum);
    //auto c = new CanPanelWidget;
    auto c=new PanelWindow;
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(c);
    auto subWindow=createWorkWidnow(m_panelMenu,c,windowName,m_panelNum);
    //subWindow->setStyleSheet("background-color:rgb(0,0,0);");
}


//新建诊断会话
void MainWindow::newDefaultDiagsession()
{
    QString windowName = tr("Diagnostic Window %1").arg(m_diagNum);
    DiagnoseWindow *d = new DiagnoseWindow(windowName,cannums,linnums);
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(d);
    createWorkWidnow(m_diagMenu,d,windowName,m_diagNum,QSize(798,720));

}

void MainWindow::getLineNumbers(int &m_cannum, int &m_linnum)
{
    m_cannum=cannums;
    m_linnum=linnums;
}

void MainWindow::initShortCuts()
{
    QSettings *settings = SettingsManager::instance()->getSettings();
    settings->beginGroup("ShortCutToolButton");
    QStringList shortCutList = settings->value("short cut list").toString().split(";");
    qDebug() << "shortCutList" << shortCutList;
    settings->endGroup();
    addShortCut(shortCutList);
}

void MainWindow::quickCreateGraphic()
{
    newGraphicWindow();
}

void MainWindow::quickCreateData()
{
    newDataWindow();
}

void MainWindow::quickCrateTrace()
{
    newTraceWindow();
}

void MainWindow::quickShowDbWindow()
{
    on_loadDatabaseBtn_clicked();
}

void MainWindow::initAllWinNum()
{
    m_diagNum = 1;
    m_tabNum = 1;
    m_traceNum = 1;
    m_graphicNum = 1;
    m_dataNum = 1;
    m_busloadNum = 1;
    m_logviewNum = 1;
    m_ecuNum = 1;
    m_sendMsgNum = 1;
    m_replyNum = 1;
    m_panelNum = 1;
}

void MainWindow::initProjectHelper()
{
    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    obj.setMainwindow(*this);

    //m_projectSaveHelper = new ProjectSaveHelper(*this); //改成单例类
    m_projectLoadHelper = new ProjectLoadHelper(*this);
}

void MainWindow::addPage(int idx, const QString &name)
{
    QMdiArea *area = new QMdiArea(ui->tabWidget);
    connect(area,&QMdiArea::destroyed,[=](){
        qDebug() << area;
    });
    ui->tabWidget->insertTab(idx,area,name);
}

void MainWindow::setRecentProjectAction()
{
    QStringList historyProjects = AppSingleton<ProjectObject>::instance().getHistoryPath();
    m_openRecent->clear();
    for(const auto &historyProject : std::as_const(historyProjects))
    {
        QAction *historyAction = new QAction(historyProject);
        connect(historyAction, &QAction::triggered, this, [=](){
            emit openRecentProject(historyAction);
        });
        m_openRecent->addAction(historyAction);
    }
    /// @date: 2025.04.29 change by mahg
    /// @brief:要重做
    /*
    QStringList hp = AppSingleton<ProjectObject>::instance().getHistoryPath();
    if(ui->actionOpen_Recent->menu())
    {
        ui->actionOpen_Recent->menu()->deleteLater();
    }

    //如果没有历史项目，就不要显示Open_Recent
    if(hp.size()==0)
    {
        ui->actionOpen_Recent->setVisible(false);
        return;
    }
    else
    {
        ui->actionOpen_Recent->setVisible(true);
    }

    QMenu *menu = new QMenu(this);
    for(int i =0;i<hp.size();++i)
    {
        QString projectName = m_projectLoadHelper->filePathToProjectName(hp[i]);
        menu->addAction(projectName);
    }
    ui->actionOpen_Recent->setMenu(menu);
    connect(menu,&QMenu::triggered,this,&MainWindow::openRecentProject);
*/
}


void MainWindow::loadRecentOpenProject()
{
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    QStringList pathList{settings.value("historyProject","").toStringList()};
    std::reverse(pathList.begin(), pathList.end());
    const int size = pathList.size();
    for(int i =0;i<size;++i)
    {
        QFileInfo info(pathList[i]);
        if(info.exists()&&info.isFile())
        {
            AppSingleton<ProjectObject>::instance().addHistoryPath(pathList[i]);
        }
    }
    setRecentProjectAction();
}

void MainWindow::saveRecentOpenProject()
{
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    QStringList list = AppSingleton<ProjectObject>::instance().getHistoryPath();
    settings.setValue("historyProject",list);
}

/// @date: 2023.08.30 change by ly
/// @brief:
/// 初始化页面时，获取默认的通道配置数
void MainWindow::setCANnum(int num)
{
    cannums = num;
}

void MainWindow::setLINnum(int num)
{
    linnums = num;
}

void MainWindow::setFRnum(int num)
{
    frnums = num;
}

void MainWindow::on_mappingBtn_clicked()
{
    mappingpage->show();
}

void MainWindow::on_loadDatabaseBtn_clicked()
{
    databasepage->show();
}

void MainWindow::on_hardwareBtn_clicked()
{
    if (m_devConfig == nullptr)
    {
        m_devConfig = new DeviceConfig(this);
        m_devConfig->setModal(false);
    }
    m_devConfig->show();
    //m_devConfig->resize(920,620);
}

void MainWindow::on_DeviceDataView_clicked()
{
    if(!m_msgsend)
    {
        m_msgsend = new MsgSenderDialog(this);
    }
    m_msgsend->show();
}

void MainWindow::on_logToCsvBt_clicked()
{
    if (m_Log2Csv == nullptr) {
        m_Log2Csv = new Log2Csv(this);
    }

    QString logCHN = isChinese ? "CSV日志转换窗口" : "LogToCsv Convertor";
    m_Log2Csv->setWindowTitle(logCHN);
    Qt::WindowFlags flags = m_Log2Csv->windowFlags();
    m_Log2Csv->setWindowFlags(flags & ~Qt::WindowContextHelpButtonHint);
    m_Log2Csv->setWindowFlags(Qt::Drawer);
    if (m_Log2Csv->exec() == QDialog::Rejected) {
        m_Log2Csv = nullptr;
    }
}


void MainWindow::on_newProject_clicked()
{
    if(!AppSingleton<ProjectSaveHelper>::instance().checkSaveProject()) return;

    /// @date: 2024.05.18 change by mahg
    /// @brief:添加端口自动绑定功能
    char ch[2048];
    int ret=GetCanChns(ch,2048);
    QStringList CanList,LinList,FrList,EthList;
    if(ret==SUCCESS)
    {
        CanList=QString(ch).split(",");
        std::sort(CanList.begin(),CanList.end(),isBigString);
        AppSingleton<ProjectObject>::instance().resetChannelNum(CAN,CanList.size());
        mappingpage->setBindChannelWhenOpen(CAN,CanList);
    }
    else{
        AppSingleton<ProjectObject>::instance().resetChannelNum(CAN,2);
    }

    ret=GetLinChns(ch,2048);
    if(ret==SUCCESS)
    {
        LinList=QString(ch).split(",");
        std::sort(LinList.begin(),LinList.end(),isBigString);
        AppSingleton<ProjectObject>::instance().resetChannelNum(LIN,LinList.size());
        mappingpage->setBindChannelWhenOpen(LIN,LinList);
    }
    else
    {
        AppSingleton<ProjectObject>::instance().resetChannelNum(LIN,2);
    }

    ret=GetFrChns(ch,2048);
    if(ret==SUCCESS)
    {
        FrList=QString(ch).split(",");
        std::sort(FrList.begin(),FrList.end(),isBigString);
        AppSingleton<ProjectObject>::instance().resetChannelNum(FLEXRAY,FrList.size());
        mappingpage->setBindChannelWhenOpen(FLEXRAY,FrList);
    }
    else
    {
        AppSingleton<ProjectObject>::instance().resetChannelNum(FLEXRAY,1);

    }

    /// @date: 2024.06.04 change by jyq
    /// @brief:增加ethnernet 端口获取
    ret=GetEthChns(ch,2048);
    if(ret==SUCCESS)
    {
        EthList=QString(ch).split(",");
        std::sort(EthList.begin(),EthList.end(),isBigString);
        AppSingleton<ProjectObject>::instance().resetChannelNum(ETHERNET,EthList.size());
        mappingpage->setBindChannelWhenOpen(ETHERNET,EthList);
    }
    else
    {
        AppSingleton<ProjectObject>::instance().resetChannelNum(ETHERNET,1);
    }

    mappingpage->autoBind();
    //----------------------------------
    setWindowTitle("DeBus Explorer: New Project");

    /// @date: 2024.03.26 change by jyq
    /// @brief:save一个项目以后，再new project
    /// 再save不会弹出保存路径对话框问题
    curProPath.clear();
    AppSingleton<ProjectObject>::instance().setProjectPath(curProPath);
    ui->stackedWidget_main->setCurrentIndex(WORKPAGE);
}

void MainWindow::on_openProject_clicked()
{
    m_openProjectMenu->move(ui->openProject->mapToGlobal(QPoint(0,ui->openProject->height())));
    m_openProjectMenu->exec();
}

void MainWindow::openProject()
{
    if(!AppSingleton<ProjectSaveHelper>::instance().checkSaveProject()) return;
    isOpenPro = true;
    QString fileName = QFileDialog::getOpenFileName(this,tr("Open Project"),lastPath,tr("Project File(*.xml *.bip)"));
    openPorject(fileName);
    ui->stackedWidget_main->setCurrentIndex(WORKPAGE);
}



void MainWindow::exportProject()
{
    QString exeDir = QCoreApplication::applicationDirPath();
    QString name = isChinese ? "导出项目" : "Export Project";
    QString dir = QFileDialog::getExistingDirectory(this,name,lastPath);
    QString projectName;
    bool shouldContinue = true;
    if(dir.isEmpty()) return;
    while (shouldContinue)
    {
        bool ok;
        projectName = QInputDialog::getText(this,isChinese ? "项目名称" : "Project Name",isChinese ? "请输入项目名称:" : "Please enter project name:",
                                            QLineEdit::Normal, QDir(dir).dirName(), &ok);

        if (!ok) {
            // 用户点击了取消或关闭了对话框
            QMessageBox::warning(this,isChinese ? "错误" : "Error",isChinese ? "项目名称不能为空！" : "The project name cannot be empty!");
            // 这里询问用户是否要重新输入或退出
            QMessageBox::StandardButton button = QMessageBox::question(this,
                                                                       isChinese ? "重新输入" : "Retry Input",
                                                                       isChinese ? "您是否希望重新输入项目名称？" : "Do you want to re-enter the project name?",
                                                                       QMessageBox::Yes | QMessageBox::No,
                                                                       QMessageBox::Yes);
            if (button == QMessageBox::Yes) {
                continue; // 继续循环，让用户重新输入
            } else {
                shouldContinue = false; // 退出循环，不再要求输入
            }
        } else {
            // 用户输入了项目名称，退出循环
            break;
        }
    }


    QString savePath = QString("%1/%2.bip").arg(dir, projectName);
    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    obj.saveProject(savePath,true);
    //使用到的数据库也都移动过去
    //    QString dataBaseDir=dir+"/database";
    //    QDir().mkpath(dataBaseDir);

    auto pathMap = AppSingleton<DataBaseManager>::instance().getDbFilePathMap();
    for(auto it = pathMap.begin();it!=pathMap.end();++it)
    {
        QFileInfo info(it.value());
        const QString newName = QString("%1/%2").arg(dir,info.fileName());
        QFile::copy(it.value(),newName);
    }
    auto arxmlMap=AppSingleton<DataBaseManager>::instance().getArxmlFilePathMap();
    for(auto it=arxmlMap.begin();it!=arxmlMap.end();++it)
    {
        QFileInfo info(it.value());
        const QString newName=QString("%1/%2").arg(dir,info.fileName());
        QFile::copy(it.value(),newName);
    }
    // 移动Arxml文件
    auto arxmlFiles=AppSingleton<ArxmlServiceInfo>::instance().getFileListLoaded();
    for(auto &filePath:arxmlFiles)
    {
        QFileInfo info(filePath);
        const QString newName = QString("%1/%2").arg(dir,info.fileName());
        QFile::copy(filePath,newName);
    }
    // 移动python脚本文件
    auto pythonSet=AppSingleton<PythonHandlerControl>::instance().getBindPythonFiles();
    for(auto &pythonPath:pythonSet)
    {
        QFileInfo info(pythonPath);
        const QString newName = QString("%1/%2").arg(dir,info.fileName());
        QFile::copy(pythonPath,newName);
    }

    // 获取并移动图片文件
    QString imageDir = dir + "/images";
    QDir().mkpath(imageDir); // 创建 images 子文件夹

    auto imagePath = AppSingleton<ProjectObject>::instance().getPanelPicturePath();
    for (auto it = imagePath.begin(); it != imagePath.end(); ++it)
    {
        QFileInfo imageInfo(*it);
        QString newImagePath = QString("%1/%2").arg(imageDir, imageInfo.fileName());
        if (!QFile::copy(*it, newImagePath))
        {
            qWarning() << "Failed to copy image file:" << *it;
        }
    }
    lastPath = dir;
}



void MainWindow::on_AboutInfoBt_clicked()
{
    AboutDialog dialog(this);
    dialog.setWindowFlags(Qt::Drawer);
    dialog.exec();
}


void MainWindow::on_linDbBrowserBt_clicked()
{
    QStringList paraList;
    QString name = isChinese ? "选择LDF文件" : "select LDF file";
    auto str=QFileDialog::getOpenFileName(this,name);
    if(str.isEmpty())
        return;
    paraList<<str;
    QProcess process(this);
    process.startDetached("LDF_Browser.exe", paraList );
}


void MainWindow::on_canDbBrowserBt_clicked()
{
    QStringList paraList;
    QString name = isChinese ? "选择DBC文件" : "select DBC file";
    QString str=QFileDialog::getOpenFileName(this,name);
    if(str.isEmpty())
        return;
    paraList<<str;
    QProcess process(this); //启动外部程序
    process.startDetached("dbc_browser.exe", paraList);
}

void MainWindow::creatUpgradeWindow()
{
    upgrade = new UpdateDialog(this);
    connect(upgrade, &UpdateDialog::newVersionNotify, this, &MainWindow::noticefyNewVersion);
    upgrade->hide();
    upgrade->checkForUpdates();
}

void MainWindow::noticefyNewVersion()
{

}

void MainWindow::setLangToChinese()
{
    if(!isChinese)
    {
        QSettings *settings = SettingsManager::instance()->getSettings();
        settings->setValue("languagesetting", QVariant(true));

        AppMessageBox::information(this,"Attention","New language will be applied after reboot!",{{"Ok",ButtonValue::Ok}});
    }

}

void MainWindow::setLangToEnglish()
{
    if(isChinese)
    {
        QSettings *settings = SettingsManager::instance()->getSettings();
        settings->setValue("languagesetting", QVariant(false));

        AppMessageBox::information(this,"注意","新语言将在软件重启后生效！",{{"确定",ButtonValue::Ok}});
    }
}

void MainWindow::hideToolBar(const bool &hide)
{
    if(hide&&ui->stackedWidget->isVisible())
    {
        ui->stackedWidget->hide();
        ui->toolButtonHideToolBar->setIcon(QIcon{":/resource/images/mainwindow/ShowToolBar_.svg"});
        ui->toolButtonHideToolBar->setToolTip(tr("Show Toolbar"));
    }
    else if(ui->stackedWidget->isHidden())
    {
        ui->stackedWidget->show();
        ui->toolButtonHideToolBar->setIcon(QIcon{":/resource/images/mainwindow/HideToolBar.svg"});
        ui->toolButtonHideToolBar->setToolTip(tr("Hide Toolbar"));
    }
}

void MainWindow::on_checkVersionBt_clicked()
{
    upgrade=new UpdateDialog(this);
    connect(upgrade,&QDialog::finished,upgrade,&QObject::deleteLater);
    upgrade->setWindowFlags(Qt::Drawer);
    upgrade->exec();
}

void MainWindow::on_sapyide_clicked()
{
    if (msapyIDE == nullptr)
    {
        msapyIDE = new pythonIDE(this,cannums,linnums,frnums);
        ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
        //通道数改变时更新IDE界面
        connect(&proObj,&ProjectObject::canNumChange,msapyIDE,&pythonIDE::updateCAN);
        connect(&proObj,&ProjectObject::linNumChange,msapyIDE,&pythonIDE::updateLIN);
        connect(&proObj,&ProjectObject::fxrNumChange,msapyIDE,&pythonIDE::updateFr);
        //BsCore信息打印到IDE Console上
        connect(&AppSingleton<BsCore>::instance(),&BsCore::sigShowInfoOnConsole,msapyIDE,&pythonIDE::showInfoOnConsole);
        connect(&AppSingleton<BsCore>::instance(),&BsCore::sigShowWarningOnConsole,msapyIDE,&pythonIDE::showWarningOnConsole);
        connect(&AppSingleton<BsCore>::instance(),&BsCore::sigShowErrorOnConsole,msapyIDE,&pythonIDE::showErrorOnConsole);
        msapyIDE->setWindowFlags(Qt::Window);
        msapyIDE->show();
    }
    else
    {
        msapyIDE->show();
    }
}

void MainWindow::on_pythonWBtn_clicked()
{

    if (consoleWindow == nullptr)
    {
        BsCore &bscore = AppSingleton<BsCore>::instance();
        PythonQtScriptingConsole *console = bscore.container()->createNewConsole(this, Qt::WindowMinMaxButtonsHint);
        consoleWindow = new pythonConsoleWindow(console, this);
        consoleWindow->setWindowFlags(Qt::Drawer);
        consoleWindow->show();
    }
    else
    {
        consoleWindow->show();
    }
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    BsCore &bscore = AppSingleton<BsCore>::instance();
    emit bscore.eventTrigger(BsCore::eKey, QString::number(event->key(),16));
}

bool MainWindow::saveProject()
{
    curProPath = AppSingleton<ProjectObject>::instance().getProjectPath();

    if(curProPath.isEmpty())
        return saveAsProject(false);
    AppSingleton<ProjectSaveHelper>::instance().saveProject(curProPath,false,false);
    return true;
}

bool MainWindow::saveAsProject(const bool &isSaveAs)
{
    auto &&projectNameBeforeSave{AppSingleton<ProjectObject>::instance().getProjectPath()};
    QString dir = AppSingleton<ProjectObject>::instance().getProjectPath();
    if(dir.right(4)==".xml")
    {
        dir.chop(4);
    }
    if(dir.isEmpty()) dir = QString("%1/New Project.bip").arg(QCoreApplication::applicationDirPath());

    QString fileName = QFileDialog::getSaveFileName(this,"Save Project",lastPath,"(*.bip)");
    if(fileName.isEmpty()) return false;
    lastPath = QFileInfo(fileName).absolutePath();
    AppSingleton<ProjectSaveHelper>::instance().saveProject(fileName,false,isSaveAs);
    if((!isSaveAs)&&projectNameBeforeSave.isEmpty())
    {
        QFileInfo info(fileName);
        QString proName = info.fileName();
        if(proName.right(4)==".bip")
        {
            proName = proName.left(proName.size()-4);
        }
        this->setWindowTitle("DeBus Explorer: "+proName);
    }
    return true;
}

void MainWindow::openPorject(const QString &projectFileFullName)
{
    if(projectFileFullName.isEmpty()) return;
    if(!m_projectLoadHelper->loadProject(projectFileFullName))
    {
        AppMessageBox::information(this,tr("Load Failed"),tr("Load project file fail!"
                                                             " Please make sure the file is saved by DeBus Explorer!"));
        return;
    }

    QScopedPointer<BusyIndicator> indicator(new BusyIndicator("Loading...",this));
    // 计算居中位置
    int xPos = (this->width() - indicator->width()) / 2;
    int yPos = (this->height() - indicator->height()) / 2;

    // 移动Widget到居中位置
    indicator->move(xPos, yPos);
    indicator->show();
    m_projectLoadHelper->makeModuleFromConfig(projectFileFullName);
    isOpenPro = false;
    lastPath = QFileInfo(projectFileFullName).absolutePath();
}

QTabWidget *MainWindow::getTabWidget() const
{
    return ui->tabWidget;
}

pythonIDE *MainWindow::mgetSapyIDE() const
{
    return msapyIDE;
}

pythonConsoleWindow *MainWindow::mconsoleWindow() const
{
    return consoleWindow;
}


void MainWindow::closeEvent(QCloseEvent *event)
{
    if(ProjectManager::instance()->getProjectChanged())
    {
        ButtonNames btnNames;
        btnNames<<qMakePair(tr("Save"),ButtonValue::Save)<<qMakePair(tr("Discard"),ButtonValue::NoSave)<<qMakePair(tr("Cancel"),ButtonValue::Cacel);
        auto ret = AppMessageBox::question(this,
                                           tr("Quit"),
                                           tr("The project is going to be closed.Do you want to save the project?"),
                                           btnNames);
        bool isAccept = false;
        if(ret == ButtonValue::Save)
        {
            if(!saveProject()) isAccept = false;
            else isAccept = true;
        }
        else if(ret == ButtonValue::NoSave)
        {
            isAccept = true;
        }
        else
        {
            isAccept = false;
        }

        if(isAccept)
        {
            AppSingleton<ProjectSaveHelper>::instance().deleteAllWorkWidget();
            event->accept();
        }
        else
        {
            event->ignore();
        }
    }
    else
    {
        AppSingleton<ProjectSaveHelper>::instance().deleteAllWorkWidget();
        event->accept();
    }
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);

    QMdiArea *area = static_cast<QMdiArea*>(ui->tabWidget->currentWidget());
    if(area)
        area->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    if (area)
    {
        if(ui->tileorcas->isChecked())
            area->tileSubWindows();
    }
}

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if(obj==ui->projectStartBtn){
        if(event->type()==QEvent::MouseButtonRelease){
            ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
            if(proObj.isRunning()) //停止项目
            {
                proObj.setRunning(false);
                emit pMsgReciever->stopRecv(5000);
                BsCore &bscore = AppSingleton<BsCore>::instance();
                if(PythonQt::self())
                    emit bscore.eventTrigger(BsCore::eStop, QVariant("default"));
                SomeIpManager::Instance()->WillStopSomeIP();
                return obj->event(event);
            }
            else //开始项目
            {
                /// @date: 2024.06.24 change by mahg
                /// @brief:添加一个端口都没绑定和只绑定部分端口提示
                if(AppSingleton<DeviceLinkManager>::instance().getValidChnNum()==0)
                {
                    QString title = "Confirm";
                    QString content = "No real interface mapped in the project. Do you want to continue?";
                    ButtonNames list;
                    if(isChinese)
                    {
                        title = "确认";
                        content = "没有映射到任何真实端口,您要继续启动该项目吗？";
                        list<<qMakePair(QString("是"),ButtonValue::Yes)<<qMakePair(QString("否"),ButtonValue::No);

                    }
                    else
                        list<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("No"),ButtonValue::No);

                    auto ret = AppMessageBox::question(this,title,content,list);
                    if(ret != ButtonValue::Yes)
                        return true;
                }else
                    //如果绑定的channel数量不等于项目的channel数量，需要提示
                    if(proObj.getAllProjectChnNum() != AppSingleton<DeviceLinkManager>::instance().getValidChnNum())
                    {
                        QString title = "Confirm";
                        QString content = "Some channels did not map to real port. Do you want to continue??";
                        ButtonNames list;
                        if(isChinese)
                        {
                            title = "确认";
                            content = "有些通道没映射到真实端口,您要继续启动该项目吗？";
                            list<<qMakePair(QString("是"),ButtonValue::Yes)<<qMakePair(QString("否"),ButtonValue::No);

                        }
                        else
                            list<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("No"),ButtonValue::No);

                        auto ret = AppMessageBox::question(this,title,content,list);
                        if(ret != ButtonValue::Yes)
                            return true;
                    }
                proObj.setRunning(true);
                emit pMsgReciever->startRecv();

                /// @date: 2024.03.06 change by jyq
                /// @brief:保存项目开始时间
                QDateTime currentDateTime = QDateTime::currentDateTime();
                qint64 timeStart = currentDateTime.toMSecsSinceEpoch();
                AppSingleton<ProjectObject>::instance().setTimeStart(timeStart);
                if(SomeIpManager::Instance()->isUsingSomeip())
                {
                    if(!SomeIpManager::Instance()->WillStartSomeIP())
                    {
                        QMessageBox::warning(nullptr,tr("Warning"),tr("SOME/IP parameter configuration is incorrect. Please check the SOME/IP configuration."));
                        SomeIpInterfaceSettingDialog dialog;
                        dialog.activateWindow();
                        dialog.exec();
                    }
                }
                if(PythonQt::self())
                    emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eStart, QVariant("default"));
                return QMainWindow::eventFilter(obj,event);
            }
        }
    }

    return QMainWindow::eventFilter(obj,event);
}

QToolButton *MainWindow::getShortCutToolButton(const QString &iconPath, const QString &text)
{
    QToolButton *toolBth = new QToolButton;
    toolBth->setToolTip(text);
    m_shortCutMap.insert(text, toolBth);
    toolBth->setIcon(QIcon(iconPath));
    toolBth->setIconSize(QSize(35, 35));
    toolBth->setText(text);
    toolBth->setMinimumSize(QSize(45, 45));
    return toolBth;
}

void MainWindow::addShortCut(const QStringList shortCutList)
{
    QMap<QString, int> shortCutMap = {{"Channel Mapping", 1}, {"Load DataBase", 2}, {"ECU Node", 3},
                                               {"Send Message", 4}, {"Panel", 5}, {"Replay", 6}, {"Trace", 7},
                                               {"Graphics", 8}, {"Statistics", 9}, {"Logging", 10}, {"Hardware Setting", 11},
                                               {"Diagnostics", 12}, {"Log To CSV Convertor", 13}, {"UDS ECU Simulation", 14}
                                               };
    // 所有支持快捷键的按键
    QSet<QString> shortCutSet = {"Channel Mapping", "Load DataBase", "ECU Node", "Send Message", "Panel", "Replay", "Trace", "Graphics", "Statistics", "Logging", "Hardware Setting",
                                "Diagnostics", "Log To CSV Convertor", "UDS ECU Simulation"};

    for(const auto &result : shortCutList)
    {
        shortCutSet.remove(result);
        // 函数执行成功后shortCutSet留下的是没有被添加的Button， 根据这个set去删除layout中的toolbutton
        if(m_shortCutMap.contains(result))
            continue;
        int count = ui->leftToolBarFrame->layout()->count();
        int key = shortCutMap.value(result);
        switch (key) {
        case 1:
        {
            QToolButton *toolButton = getShortCutToolButton(":/resource/images/mainwindow/chnmapping.png", "Channel Mapping");
            connect(toolButton, &QToolButton::clicked, this, &MainWindow::on_mappingBtn_clicked);
            qobject_cast<QVBoxLayout*>(ui->leftToolBarFrame->layout())->insertWidget(count - 2, toolButton);
        }
        break;
        case 2:
        {
            QToolButton *toolButton = getShortCutToolButton(":/resource/images/mainwindow/database.png", "Load DataBase");
            connect(toolButton, &QToolButton::clicked, this, &MainWindow::on_loadDatabaseBtn_clicked);
            qobject_cast<QVBoxLayout*>(ui->leftToolBarFrame->layout())->insertWidget(count - 2, toolButton);
        }
        break;
        case 3:
        {
            QToolButton *toolButton = getShortCutToolButton(":/resource/images/mainwindow/ecuNodeWin.png", "ECU Node");
            connect(toolButton, &QToolButton::clicked, this, &MainWindow::ecuWBtn_shortCut_clicked);
            qobject_cast<QVBoxLayout*>(ui->leftToolBarFrame->layout())->insertWidget(count - 2, toolButton);
        }
        break;
        case 4:
        {
            QToolButton *toolButton = getShortCutToolButton(":/resource/images/mainwindow/sendMsgWin.png", "Send Message");
            connect(toolButton, &QToolButton::clicked, this, &MainWindow::sendMsgWBtn_shortCut_clicked);
            qobject_cast<QVBoxLayout*>(ui->leftToolBarFrame->layout())->insertWidget(count - 2, toolButton);
        }
        break;
        case 5:
        {
            QToolButton *toolButton = getShortCutToolButton(":/resource/images/mainwindow/panelWin.png", "Panel");
            connect(toolButton, &QToolButton::clicked, this, &MainWindow::panelWBtn_shortCut_clicked);
            qobject_cast<QVBoxLayout*>(ui->leftToolBarFrame->layout())->insertWidget(count - 2, toolButton);
        }
        break;
        case 6:
        {
            QToolButton *toolButton = getShortCutToolButton(":/resource/images/mainwindow/replayWin.png", "Replay");
            connect(toolButton, &QToolButton::clicked, this, &MainWindow::replayWBtn_shortCut_clicked);
            qobject_cast<QVBoxLayout*>(ui->leftToolBarFrame->layout())->insertWidget(count - 2, toolButton);
        }
        break;
        case 7:
        {
            QToolButton *toolButton = getShortCutToolButton(":/resource/images/mainwindow/traceWin.png", "Trace");
            connect(toolButton, &QToolButton::clicked, this, &MainWindow::traceWBtn_shortCut_clicked);
            qobject_cast<QVBoxLayout*>(ui->leftToolBarFrame->layout())->insertWidget(count - 2, toolButton);
        }
        break;
        case 8:
        {
            QToolButton *toolButton = getShortCutToolButton(":/resource/images/mainwindow/graphicWin.png", "Graphics");
            connect(toolButton, &QToolButton::clicked, this, &MainWindow::graphicWBtn_shortCut_clicked);
            qobject_cast<QVBoxLayout*>(ui->leftToolBarFrame->layout())->insertWidget(count - 2, toolButton);
        }
        break;
        case 9:
        {
            QToolButton *toolButton = getShortCutToolButton(":/resource/images/mainwindow/statisticWin.png", "Statistics");
            connect(toolButton, &QToolButton::clicked, this, &MainWindow::busloadWBtn_shortCut_clicked);
            qobject_cast<QVBoxLayout*>(ui->leftToolBarFrame->layout())->insertWidget(count - 2, toolButton);
        }
        break;
        case 10:
        {
            QToolButton *toolButton = getShortCutToolButton(":/resource/images/mainwindow/logWin.png", "Logging");
            connect(toolButton, &QToolButton::clicked, this, &MainWindow::logviewWBtn_shortCut_clicked);
            qobject_cast<QVBoxLayout*>(ui->leftToolBarFrame->layout())->insertWidget(count - 2, toolButton);
        }
        break;
        case 11:
        {
            QToolButton *toolButton = getShortCutToolButton(":/resource/images/mainwindow/hwsetting.png", "Hardware Setting");
            connect(toolButton, &QToolButton::clicked, this, &MainWindow::on_hardwareBtn_clicked);
            qobject_cast<QVBoxLayout*>(ui->leftToolBarFrame->layout())->insertWidget(count - 2, toolButton);
        }
        break;
        case 12:
        {
            QToolButton *toolButton = getShortCutToolButton(":/resource/images/mainwindow/diagnose.svg", "Diagnostics");
            connect(toolButton, &QToolButton::clicked, this, &MainWindow::diagnoseTask_shortCut_clicked);
            qobject_cast<QVBoxLayout*>(ui->leftToolBarFrame->layout())->insertWidget(count - 2, toolButton);
        }
        break;
        case 13:
        {
            QToolButton *toolButton = getShortCutToolButton(":/resource/images/mainwindow/convert.png", "Log To CSV Convertor");
            connect(toolButton, &QToolButton::clicked, this, &MainWindow::on_logToCsvBt_clicked);
            qobject_cast<QVBoxLayout*>(ui->leftToolBarFrame->layout())->insertWidget(count - 2, toolButton);
        }
        break;
        case 14:
        {
            QToolButton *toolButton = getShortCutToolButton(":/resource/images/mainwindow/ecu.png", "UDS ECU Simulation");
            connect(toolButton, &QToolButton::clicked, this, &MainWindow::on_toolButtonUdsEcuSimulation_clicked);
            qobject_cast<QVBoxLayout*>(ui->leftToolBarFrame->layout())->insertWidget(count - 2, toolButton);
        }
        break;
        default:
            break;
        }
    }
    for(const auto &shortCutButton : shortCutSet)
    {
        if(m_shortCutMap.contains(shortCutButton))
        {
            auto toolButton = m_shortCutMap[shortCutButton];
            qobject_cast<QVBoxLayout*>(ui->leftToolBarFrame->layout())->removeWidget(toolButton);
            toolButton->setParent(nullptr); // 避免部件仍显示在原容器中
            delete toolButton;
            m_shortCutMap.remove(shortCutButton);
        }
    }
}

void MainWindow::on_tileorcas_clicked(bool checked)
{
    QMdiArea *area = static_cast<QMdiArea*>(ui->tabWidget->currentWidget());
    if(area)
    {
        area->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
        if(checked)
        {
            area->setMaximumSize(area->size());
            //        qDebug() << "area size : " << area->size();
            area->tileSubWindows();
        }
        else
        {
            foreach (auto m_mdi,area->subWindowList())
            {
                m_mdi->resize(700,500);
            }
            area->cascadeSubWindows();
        }
    }
}

//显示car configure窗口
void MainWindow::on_carConfigBt_clicked()
{
    if (m_carconfig == nullptr)
    {
        m_carconfig = new CarConfigWindow(this);
    }
    m_carconfig->showNormal();
}

void MainWindow::on_IOController_clicked()
{
    if (iocontrol == nullptr)
    {
        iocontrol = new IOPWM(this);
        iocontrol->setWindowTitle(tr("IO Controller"));
    }

    iocontrol->showNormal();

}


void MainWindow::on_saveproject_clicked()
{
    m_saveMenu->move(ui->saveproject->mapToGlobal(QPoint(0,ui->saveproject->height())));
    m_saveMenu->exec();
}

void MainWindow::on_languageBt_clicked()
{
    LanguageSetDialog dialog(isChinese,this);
    auto ret=dialog.exec();
    if(ret==QDialog::Rejected)
        return;
    auto lng=dialog.getSelectedLanguage();
    if(lng==LANGUAGE::Eng)
        setLangToEnglish();
    if(lng==LANGUAGE::Ch)
        setLangToChinese();
}



void MainWindow::on_toolButtonHideToolBar_clicked()
{
    if(ui->stackedWidget->isVisible())
    {
        hideToolBar(true);
    }
    else
    {
        hideToolBar(false);
    }
}

HWND findWindowHandleByPid(DWORD pid)
{
    struct HandleData
    {
        DWORD pid;
        HWND hwnd;
    };
    HandleData data{pid, nullptr};

    //遍历所有顶层窗口，获取对应的pid与UDS ECU Simulation pid对比，从而获取到UDS ECU Simulation的HWND
    auto enumWindowsCallback = [](HWND hwnd, LPARAM lParam) -> BOOL
    {
        HandleData* data = reinterpret_cast<HandleData*>(lParam);//我要查找的顶层窗口pid
        DWORD windowPid = 0;
        GetWindowThreadProcessId(hwnd, &windowPid);
        if (windowPid == data->pid && GetWindow(hwnd, GW_OWNER) == nullptr && IsWindowVisible(hwnd))
        {
            data->hwnd = hwnd;
            return FALSE;
        }
        return TRUE;
    };

    EnumWindows(enumWindowsCallback, reinterpret_cast<LPARAM>(&data));//遍历所有顶层窗口
    return data.hwnd;
}

void MainWindow::on_toolButtonUdsEcuSimulation_clicked()
{
    auto udsEcuSimulationPath{QApplication::applicationDirPath()+"/EcuSimulation.exe"};
    if(nullptr==m_udsEcuSimulationProcess)
    {
        m_udsEcuSimulationProcess=new QProcess{this};
    }
    else if(QProcess::Running==m_udsEcuSimulationProcess->state())
    {
        DWORD pid = m_udsEcuSimulationProcess->processId();
        if (pid == 0)
            return;

        HWND hwnd =findWindowHandleByPid(pid);
        if (hwnd)
        {
            SetForegroundWindow(hwnd);
            ShowWindow(hwnd, SW_RESTORE);
        }
        return;
    }
    /// @date: 2025.12.22 change by mahg
    /// @brief:加上空的参数列表，解决程序路径有空格的问题
    m_udsEcuSimulationProcess->start(udsEcuSimulationPath,QStringList());
    if(!m_udsEcuSimulationProcess->waitForStarted(5000))
    {
        QMessageBox::information(this,tr("Information"),tr("Start ECU Simulation Failed.\n%1").arg(m_udsEcuSimulationProcess->errorString()));
    }
}

void MainWindow::on_openDemoBt_clicked()
{
    auto &&demoDir{QCoreApplication::applicationDirPath()+"/Demos/"};
    isOpenPro = true;
    QString fileName = QFileDialog::getOpenFileName(this,tr("Open Project"),demoDir,tr("Project File(*.xml *.bip)"));
    if(fileName.isEmpty())
    {
        return;
    }
    openPorject(fileName);
}

void MainWindow::on_systemVariablesBt_clicked()
{
    if(nullptr==m_sysVarTableDialog)
    {
        m_sysVarTableDialog=new SysVarTableDialog{this};
        connect(m_sysVarTableDialog,&SysVarTableDialog::destroyed,this,[&](){m_sysVarTableDialog=nullptr;});
    }
    m_sysVarTableDialog->exec();
}


void MainWindow::on_addShortCut_clicked()
{
    ShortCutConfigDialog dialog(m_shortCutMap);
    bool isAccept = false;
    QStringList results = dialog.getSelectResults(isAccept);
    if(!isAccept)
        return;
    addShortCut(results);
    // 保存到系统配置目录
    QSettings *settings = SettingsManager::instance()->getSettings();
    settings->beginGroup("ShortCutToolButton");
    QStringList shortCutList;
    for(const auto &key : m_shortCutMap.keys())
    {
        shortCutList.append(key);
    }
    qDebug() << shortCutList;
    settings->setValue("short cut list", shortCutList.join(";"));
    settings->endGroup();
}

void MainWindow::on_openIengine_clicked()
{
    QString path=qApp->applicationDirPath()+"/"+"iEngine_Pro";
#ifdef _WIN32
    path.append(".exe");
#endif

    DebusLibInitExt(path.toUtf8().data(),false);
}


void MainWindow::on_udsDownloader_clicked()
{
    auto DyUdsDownloaderPath{QApplication::applicationDirPath()+"/DyUdsDownloader.exe"};
    QProcess DyUdsDownloaderProcess;
    /// @date: 2025.12.22 change by mahg
    /// @brief:加上空的参数列表，解决程序路径有空格的问题
    int ret=DyUdsDownloaderProcess.startDetached(DyUdsDownloaderPath,QStringList());
    if(!ret)
    {
        QMessageBox::information(this,tr("Information"),tr("Start DyUdsDownloader Failed.\n%1").arg(DyUdsDownloaderProcess.errorString()));
    }
}

