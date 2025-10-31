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

#include "wizbus_lin.h"
#include "wizbus_flexray.h"
#include "wizbus_can.h"
#include "wizbus_error.h"
#include "wizbus_ethernet.h"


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

extern bool isChinese;
int MainWindow::cannums=0;
int MainWindow::linnums=0;
int MainWindow::frnums=0;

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

    QFont menufont;
    menufont.setPixelSize(22);
    menufont.setFamily("等线");
    menufont.setBold(false);
    ui->menubar->setFont(menufont);
    //初始化左部按钮组
    m_leftBtnGroup = new QButtonGroup(this);
    m_leftBtnGroup->addButton(ui->configureBtn,0);
    m_leftBtnGroup->addButton(ui->monitorBtn,1);
    m_leftBtnGroup->addButton(ui->simulationBtn,2);
    m_leftBtnGroup->addButton(ui->diagnosisBtn,3);
    m_leftBtnGroup->addButton(ui->autoTestBt,4);
    connect(m_leftBtnGroup,QOverload<int>::of(&QButtonGroup::buttonClicked),this,&MainWindow::onLeftBtnsClicked);
    m_leftBtnGroup->setExclusive(true);

    QFont font;
    font.setFamily("等线");
    ui->actionExport_Project->setIcon(QIcon(":/resource/mainwindow/export.png"));
    ui->actionImport_Project->setIcon(QIcon(":/resource/mainwindow/import.png"));
    ui->actionNew_Project->setIcon(QIcon(":/resource/mainwindow/newproject.png"));
    ui->actionOpen_Project->setIcon(QIcon(":/resource/mainwindow/openproject.png"));
    ui->actionEnglish->setIcon(QIcon(":/resource/mainwindow/eng.png"));
    ui->actionNew_Version->setIcon(QIcon(":/resource/mainwindow/new.png"));
    ui->actionLog2Csv->setIcon(QIcon(":/resource/mainwindow/convert.png"));
    ui->actionOpen_Recent->setIcon(QIcon(":/resource/mainwindow/recently.png"));
    ui->actionSave->setIcon(QIcon(":/resource/mainwindow/save.png"));
    ui->actionSave_As->setIcon(QIcon(":/resource/mainwindow/saveas.png"));
    ui->actionabout->setIcon(QIcon(":/resource/mainwindow/about.png"));
    ui->actionchinese->setIcon(QIcon(":/resource/mainwindow/chn.png"));
    ui->actionMessage_Sender->setIcon(QIcon(":/resource/mainwindow/messagesender.png"));
    ui->actionExit->setIcon(QIcon(":/resource/mainwindow/exit.png"));
    ui->actionCAN_Db_Browser->setIcon(QIcon(":/resource/mainwindow/dbcbrowser.png"));
    ui->actionLIN_LDF_Browser->setIcon(QIcon(":/resource/mainwindow/ldfbrowser.png"));
    ui->actionCarConfigure->setIcon(QIcon(":/resource/mainwindow/mapping.png"));
    ui->ioController->setIcon(QIcon(":/resource/mainwindow/IOControl.svg"));
    ui->actionUDS_ECU_Simulation->setIcon(QIcon(":/resource/mainwindow/uds ECU.svg"));
    ui->actionSomeIpSetting->setIcon(QIcon(":/resource/mainwindow/SOMEIP.svg"));
    ui->actionCAN_E2E_Settings->setIcon(QIcon(":/resource/mainwindow/canE2E.svg"));
    auto &&fileFullName{QDir::homePath() + "/AppData/Local/SapaProject/python/SysVar.py"};

    if(QFileInfo::exists(fileFullName))
    {
        auto ret{QFile::remove(fileFullName)};
    }

    if(isChinese)
    {

        QFont sft=ui->projectStartBtn->font();
        sft.setPixelSize(18);
        sft.setBold(true);
        ui->projectStartBtn->setBorderRadios(10);
        ui->projectStartBtn->setColor("#D90429","#BEBEBE","#9198a3","#D90429");
        ui->projectStartBtn->setDeWidth(10);
        ui->projectStartBtn->setImagePath(":/resource/mainwindow/bs_start.png");
        ui->projectStartBtn->setImagePosition(30);
        ui->projectStartBtn->setBorderWidth(2);
        ui->projectStartBtn->setFont(sft);

        ui->projectStartBtn->setTextColor("#ffffff");

        //设置窗口

        ui->hardwareBtn->setImagePath(":/resource/mainwindow/hwsetting.png");
        ui->hardwareBtn->setImagePosition(25);

        ui->mappingBtn->setImagePath(":/resource/mainwindow/chnmapping.png");
        ui->mappingBtn->setImagePosition(25);


        ui->loadDatabaseBtn->setImagePath(":/resource/mainwindow/lddatabase.png");
        ui->loadDatabaseBtn->setImagePosition(20);

        ui->interfaceBtn->setImagePath(":/resource/mainwindow/chnsetting.png");
        ui->interfaceBtn->setImagePosition(30);

        //调试窗口

        ui->traceWBtn->setImagePath(":/resource/mainwindow/traceWin.png");
        ui->traceWBtn->setImagePosition(30);

        ui->graphicWBtn->setImagePath(":/resource/mainwindow/graphicWin.png");
        ui->graphicWBtn->setImagePosition(30);

        ui->dataWBtn->setImagePath(":/resource/mainwindow/dataWin.png");
        ui->dataWBtn->setImagePosition(30);

        ui->busloadWBtn->setImagePath(":/resource/mainwindow/statisticWin.png");
        ui->busloadWBtn->setImagePosition(30);

        ui->logviewWBtn->setImagePath(":/resource/mainwindow/logWin.png");
        ui->logviewWBtn->setImagePosition(30);


        //诊断
        //diagsession
        ui->diagnoseTask->setImagePath(":/resource/mainwindow/diagnoseWin.png");
        ui->diagnoseTask->setImagePosition(40);

        //自动测试
        ui->pythonWBtn->setImagePath(":/resource/mainwindow/sapyWin.png");
        ui->pythonWBtn->setImagePosition(5);

        //系统变量
        ui->pushButtonSystemVariables->setImagePath(":/resource/mainwindow/c8f390e133a6ca6859b12339b4aaca0d.png");
        ui->pushButtonSystemVariables->setImagePosition(5);

        ui->sapyide->setImagePath(":/resource/mainwindow/pythonWin.png");
        ui->sapyide->setImagePosition(5);


        //仿真页面
        //ecu
        ui->ecuWBtn->setImagePath(":/resource/mainwindow/ecuNodeWin.png");
        ui->ecuWBtn->setImagePosition(24);

        //SMS
        ui->sendMsgWBtn->setImagePath(":/resource/mainwindow/sendMsgWin.png");
        ui->sendMsgWBtn->setImagePosition(25);

        //replay
        ui->replayWBtn->setImagePath(":/resource/mainwindow/replayWin.png");
        ui->replayWBtn->setImagePosition(29);

        //panel
        ui->panelWBtn->setImagePath(":/resource/mainwindow/panelWin.png");
        ui->panelWBtn->setImagePosition(25);


        auto list=ui->stackedWidget->findChildren<QPushButton*>();
        QFont ft=ui->panelWBtn->font();
        ft.setPixelSize(18);
        ft.setBold(true);
        for(auto bt:list)
        {
            auto mbt=qobject_cast<MyButton*>(bt);
            mbt->setBorderRadios(5);
            mbt->setColor("#008080","#BEBEBE","#F9A726","#008080");
            mbt->setBorderColor("#008080");
            mbt->setDeWidth(5);
            mbt->setBorderWidth(1);
            mbt->setFont(ft);
            mbt->setTextColor(Qt::white);
        }

        //左侧5个按键
        //project
        ui->configureBtn->setImagePath(":/resource/mainwindow/SettingMenu.png");
        //monitor
        ui->monitorBtn->setImagePath(":/resource/mainwindow/AnalyssisMenu.png");
        //simulate
        ui->simulationBtn->setImagePath(":/resource/mainwindow/SimulationMenu.png");
        //diagnoses
        ui->diagnosisBtn->setImagePath(":/resource/mainwindow/DiagnoseMenu.png");
        //auto
        ui->autoTestBt->setImagePath(":/resource/mainwindow/AutotestMenu.png");

        auto llist=ui->leftwidget->findChildren<MyButton*>();
        for(auto bt:llist){
            bt->setBorderRadios(15);
            bt->setColor("#DEDEDE","#BEBEBE","#F9A726","#55ff7f");
            bt->setDeWidth(5);
            bt->setImagePosition(18);
            bt->setBorderWidth(2);
            bt->setFont(ft);
        }

    }
    else
    {
        QFont sft=ui->projectStartBtn->font();
        sft.setPixelSize(18);
        sft.setBold(true);
        ui->projectStartBtn->setBorderRadios(10);
        ui->projectStartBtn->setColor("#D90429","#BEBEBE","#9198a3","#D90429");
        ui->projectStartBtn->setDeWidth(10);
        ui->projectStartBtn->setImagePath(":/resource/mainwindow/bs_start.png");
        ui->projectStartBtn->setImagePosition(30);
        ui->projectStartBtn->setBorderWidth(2);
        ui->projectStartBtn->setFont(sft);

        ui->projectStartBtn->setTextColor("#ffffff");

        //设置窗口

        ui->interfaceBtn->setImagePath(":/resource/mainwindow/chnsetting.png");
        ui->interfaceBtn->setImagePosition(30);


        ui->mappingBtn->setImagePath(":/resource/mainwindow/chnmapping.png");
        ui->mappingBtn->setImagePosition(20);


        ui->loadDatabaseBtn->setImagePath(":/resource/mainwindow/lddatabase.png");
        ui->loadDatabaseBtn->setImagePosition(20);

        ui->hardwareBtn->setImagePath(":/resource/mainwindow/hwsetting.png");
        ui->hardwareBtn->setImagePosition(25);



        //调试窗口

        ui->traceWBtn->setImagePath(":/resource/mainwindow/traceWin.png");
        ui->traceWBtn->setImagePosition(45);

        ui->graphicWBtn->setImagePath(":/resource/mainwindow/graphicWin.png");
        ui->graphicWBtn->setImagePosition(36);

        ui->dataWBtn->setImagePath(":/resource/mainwindow/dataWin.png");
        ui->dataWBtn->setImagePosition(45);

        ui->busloadWBtn->setImagePath(":/resource/mainwindow/statisticWin.png");
        ui->busloadWBtn->setImagePosition(30);

        ui->logviewWBtn->setImagePath(":/resource/mainwindow/logWin.png");
        ui->logviewWBtn->setImagePosition(28);


        //诊断
        //diagsession
        ui->diagnoseTask->setImagePath(":/resource/mainwindow/diagnoseWin.png");
        ui->diagnoseTask->setImagePosition(20);

        //自动测试
        ui->pythonWBtn->setImagePath(":/resource/mainwindow/sapyWin.png");
        ui->pythonWBtn->setImagePosition(30);

        //自动测试
        ui->pushButtonSystemVariables->setImagePath(":/resource/mainwindow/c8f390e133a6ca6859b12339b4aaca0d.png");
        ui->pushButtonSystemVariables->setImagePosition(30);

        ui->sapyide->setImagePath(":/resource/mainwindow/pythonWin.png");
        ui->sapyide->setImagePosition(32);


        //仿真页面
        //ecu
        ui->ecuWBtn->setImagePath(":/resource/mainwindow/ecuNodeWin.png");
        ui->ecuWBtn->setImagePosition(15);

        //SMS
        ui->sendMsgWBtn->setImagePath(":/resource/mainwindow/sendMsgWin.png");
        ui->sendMsgWBtn->setImagePosition(23);

        //replay
        ui->replayWBtn->setImagePath(":/resource/mainwindow/replayWin.png");
        ui->replayWBtn->setImagePosition(34);

        //panel
        ui->panelWBtn->setImagePath(":/resource/mainwindow/panelWin.png");
        ui->panelWBtn->setImagePosition(40);


        auto list=ui->stackedWidget->findChildren<QPushButton*>();
        QFont ft=ui->panelWBtn->font();
        ft.setPixelSize(18);
        ft.setBold(true);
        for(auto bt:list)
        {
            auto mbt=qobject_cast<MyButton*>(bt);
            mbt->setBorderRadios(5);
            mbt->setColor("#008080","#BEBEBE","#F9A726","#008080");
            mbt->setBorderColor("#008080");
            mbt->setDeWidth(5);
            mbt->setBorderWidth(1);
            mbt->setFont(ft);
            mbt->setTextColor(Qt::white);
        }

        //左侧5个按键
        //project
        ui->configureBtn->setImagePath(":/resource/mainwindow/SettingMenu.png");
        //monitor
        ui->monitorBtn->setImagePath(":/resource/mainwindow/AnalyssisMenu.png");
        //simulate
        ui->simulationBtn->setImagePath(":/resource/mainwindow/SimulationMenu.png");
        //diagnoses
        ui->diagnosisBtn->setImagePath(":/resource/mainwindow/DiagnoseMenu.png");
        //auto
        ui->autoTestBt->setImagePath(":/resource/mainwindow/AutotestMenu.png");

        auto llist=ui->leftwidget->findChildren<MyButton*>();
        for(auto bt:llist){
            bt->setBorderRadios(15);
            bt->setColor("#DEDEDE","#BEBEBE","#F9A726","#55ff7f");
            bt->setDeWidth(5);
            bt->setImagePosition(13);
            bt->setBorderWidth(2);
            bt->setFont(ft);
        }

    }


    ui->frame_3->setStyleSheet("QFrame#frame_3{border: 3px solid #8A8D90;border-width:3px;border-color: #8A8D90;background-color:#008080;}");
    //创建阴影//设置偏移//设置模糊 //设置颜色
    QGraphicsDropShadowEffect * effect = new QGraphicsDropShadowEffect(this);
    effect->setOffset(3);
    effect->setBlurRadius(20);
    effect->setColor(QColor("#444440"));
    ui->frame_3->setGraphicsEffect(effect);
    QGraphicsDropShadowEffect * effect1 = new QGraphicsDropShadowEffect(this);
    effect1->setOffset(3);
    effect1->setBlurRadius(20);
    effect1->setColor(QColor("#444440"));
    ui->leftframe->setGraphicsEffect(effect1);
    //新建诊断按钮
    initbutton();

    ui->line_7->setStyleSheet("QFrame#line_7{background-color:#8A8D90;color:#8A8D90}");
    ui->line_8->setStyleSheet("QFrame#line_8{background-color:#8A8D90;color:#8A8D90}");
    ui->line_9->setStyleSheet("QFrame#line_9{background-color:#8A8D90;color:#8A8D90}");
    ui->line_10->setStyleSheet("QFrame#line_10{background-color:#8A8D90;color:#8A8D90}");
    ui->line_11->setStyleSheet("QFrame#line_11{background-color:#8A8D90;color:#8A8D90}");
    ui->line_12->setStyleSheet("QFrame#line_12{background-color:#8A8D90;color:#8A8D90}");
    ui->line_13->setStyleSheet("QFrame#line_13{background-color:#8A8D90;color:#8A8D90}");
    ui->line_14->setStyleSheet("QFrame#line_14{background-color:#8A8D90;color:#8A8D90}");
    ui->line_15->setStyleSheet("QFrame#line_15{background-color:#8A8D90;color:#8A8D90}");
    ui->line_16->setStyleSheet("QFrame#line_16{background-color:#8A8D90;color:#8A8D90}");
    ui->line_17->setStyleSheet("QFrame#line_17{background-color:#8A8D90;color:#8A8D90}");
    ui->line_18->setStyleSheet("QFrame#line_18{background-color:#8A8D90;color:#8A8D90}");
    ui->line_19->setStyleSheet("QFrame#line_19{background-color:#8A8D90;color:#8A8D90}");
    ui->line_20->setStyleSheet("QFrame#line_20{background-color:#8A8D90;color:#8A8D90}");
    ui->line_21->setStyleSheet("QFrame#line_21{background-color:#8A8D90;color:#8A8D90}");
    ui->line_22->setStyleSheet("QFrame#line_22{background-color:#8A8D90;color:#8A8D90}");
    ui->line_39->setStyleSheet("QFrame#line_39{background-color:#8A8D90;color:#8A8D90}");
    ui->tabWidget->setStyleSheet("QTabWidget::pane#tabWidget{border: 1px solid #D2DEE7;background:#F2F2F2;}");
    ui->tabWidget->tabBar()->setContextMenuPolicy(Qt::CustomContextMenu);
    addPage(0,"Page 1");

    m_tabMenu = new QMenu(this);
    QAction *m_actionRename = m_tabMenu->addAction(tr("Rename"));
    QAction *m_actionDel = m_tabMenu->addAction(tr("Delete"));
    connect(m_actionRename,&QAction::triggered,this,&MainWindow::reName);
    connect(m_actionDel,&QAction::triggered,this,&MainWindow::slotDel);
    connect(ui->tabWidget->tabBar(),&QTabBar::customContextMenuRequested,this,&MainWindow::slotPopMenu);

    //    QString addpageCHN = isChinese ? "+ 新建页":"+ NewPage";
    m_addPagebtn = new QPushButton("+ NewPage", this);
    m_addPagebtn->setFixedSize(80,26);

    font.setFamily("等线");
    font.setPointSize(8);
    m_addPagebtn->setFont(font);

    m_addPagebtn->setStyleSheet("QPushButton{background-color:#2F7AFF;}");
    ui->tabWidget->setCornerWidget(m_addPagebtn,Qt::BottomLeftCorner);
    connect(m_addPagebtn,SIGNAL(clicked()),this,SLOT(onAddPagebtnClicked()));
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

    //样式表，设置tab宽度间
    ui->tabWidget->tabBar()->setStyleSheet("QTabBar::tab { color: black; "
                                           "font-family:等线;"
                                           "font-size:8pt;"
                                           "background-color: #EEE5DE;"
                                           "height: 28px; width: 90px; "
                                           "border:1px solid #333333;"
                                           "border-radius:5px;"
                                           " margin-right: 1px; }");
    ui->tabWidget->tabBar()->setMovable(true);
    ui->tabWidget->setTabShape(QTabWidget::Triangular);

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
    ui->configureBtn->setFocus();
    //创建数据库加载窗口(项目加载要用)
    databasepage = new DatabasePage(this);
    databasepage->setModal(false);
    databasepage->resize(630,395);
    //=================================================

    //创建端口映射界面
    mappingpage = new MappingPage(this);
    mappingpage->setModal(false);
    mappingpage->resize(590,400);

    //设置默认接口数量，默认接口数量为刚打开软件时，能监测到的接口数量
    interfacepage = new InterfacePage(this);
    interfacepage->setModal(false);
    interfacepage->resize(410,237);

    /// @date: 2024.05.18 change by MAHG
    /// @brief:添加端口自动绑定功能
    char ch[4096];
    int ret=wbGetAvaliableCanChns(ch,4096);
    QStringList CanList,LinList,FrList,EthList;
    if(ret==SUCCESS)
    {
        CanList=QString(ch).split(",");
        std::sort(CanList.begin(),CanList.end(),isBigString);
        AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::CanChannel,CanList.size());
        mappingpage->setBindChannelWhenOpen(Channel::CanChannel,CanList);
    }
    else{
        AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::CanChannel,2);
    }

    ret=wbGetAvaliableLinChns(ch,4096);
    if(ret==SUCCESS)
    {
        LinList=QString(ch).split(",");
        std::sort(LinList.begin(),LinList.end(),isBigString);
        AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::LinChannel,LinList.size());
        mappingpage->setBindChannelWhenOpen(Channel::LinChannel,LinList);
    }
    else
    {
        AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::LinChannel,2);
    }

    ret=wbGetAvaliableFrChns(ch,4096);
    if(ret==SUCCESS)
    {
        FrList=QString(ch).split(",");
        if(FrList.size()>1)
            std::sort(FrList.begin(),FrList.end(),isBigString);
        AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::FxrChannel,FrList.size());
        mappingpage->setBindChannelWhenOpen(Channel::FxrChannel,FrList);
    }
    else
    {
        AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::FxrChannel,0);

    }


    /// @date: 2024.06.04 change by jyq
    /// @brief:增加ethernet端口
    ret=wbGetAvaliableEthChns(ch,2048);
    if(ret==SUCCESS)
    {
        EthList=QString(ch).split(",");
        std::sort(EthList.begin(),EthList.end(),isBigString);
        AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::EthChannel,EthList.size());
        mappingpage->setBindChannelWhenOpen(Channel::EthChannel,EthList);
    }
    else
    {
        AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::EthChannel,0);

    }

    mappingpage->autoBind();
    //    //=================================================
    //    initProjectHelper();
    //    ui->stackedWidget->setCurrentIndex(0);
    //    ui->configureBtn->setFocus();
    //    //创建数据库加载窗口(项目加载要用)
    //    databasepage = new DatabasePage(this);
    //    databasepage->setModal(false);
    //    databasepage->resize(630,395);

    PythonQt::init(PythonQt::IgnoreSiteModule|PythonQt::RedirectStdOut);
    //设定导入的python库的搜索路径
    QString pythonlibpath=qApp->applicationDirPath()+"/Lib/site-packages";
    QString pythonlibpath2=qApp->applicationDirPath()+"/Lib";
    PythonQt::self()->addSysPath(pythonlibpath);
    PythonQt::self()->addSysPath(pythonlibpath2);

    qDebug()<<"start";
    QTimer *timecustom=new QTimer(this);
    connect(timecustom,&QTimer::timeout,[](){
        //qDebug()<<"aaaaaaaaaasadasdddddddddtimeout";
    });
    timecustom->start(1000);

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
}

/// @date: 2023-12-15  13:52 change by ly
/// @brief:主界面按钮显示menu
void MainWindow::on_diagnoseTask_clicked()
{
    m_diagMenu->move(ui->diagnoseTask->mapToGlobal(QPoint(0,ui->diagnoseTask->height())));
    m_diagMenu->exec();
}

void MainWindow::on_traceWBtn_clicked()
{
    m_traceMenu->move(ui->traceWBtn->mapToGlobal(QPoint(0,ui->traceWBtn->height())));
    m_traceMenu->exec();
}

void MainWindow::on_graphicWBtn_clicked()
{
    m_graphicMenu->move(ui->graphicWBtn->mapToGlobal(QPoint(0,ui->graphicWBtn->height())));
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

void MainWindow::on_logviewWBtn_clicked()
{
    m_logViewMenu->move(ui->logviewWBtn->mapToGlobal(QPoint(0,ui->logviewWBtn->height())));
    m_logViewMenu->exec();
}

void MainWindow::on_ecuWBtn_clicked()
{
    m_ecuMenu->move(ui->ecuWBtn->mapToGlobal(QPoint(0,ui->ecuWBtn->height())));
    m_ecuMenu->exec();
}

void MainWindow::on_sendMsgWBtn_clicked()
{
    m_sendMsgMenu->move(ui->sendMsgWBtn->mapToGlobal(QPoint(0,ui->sendMsgWBtn->height())));
    m_sendMsgMenu->exec();
}

void MainWindow::on_replayWBtn_clicked()
{
    m_replayMenu->move(ui->replayWBtn->mapToGlobal(QPoint(0,ui->replayWBtn->height())));
    m_replayMenu->exec();
}

void MainWindow::on_panelWBtn_clicked()
{
    m_panelMenu->move(ui->panelWBtn->mapToGlobal(QPoint(0,ui->panelWBtn->height())));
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
                                               tr("Page %1").arg(m_tabNum),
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
    QMenu *menu = static_cast<QMenu*>(sender());
    int idx = menu->actions().indexOf(action);
    QString path = AppSingleton<ProjectObject>::instance().getHistoryPath()[idx];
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
                                                             " Please make sure the file is saved by BusInsight_Pro!"));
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
    qDebug()<<"aqaqaqaqaqaqaqaqaq";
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
    SimulationPage *s = new SimulationPage(Channel::CanChannel);
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
    createWorkWidnow(m_ecuMenu,s,windowName,m_ecuNum);
}

void MainWindow::newLinEcuWindow()
{
    QString windowName = tr("LIN ECU Window %1").arg(m_ecuNum);
    SimulationPage *s = new SimulationPage(Channel::LinChannel);
    AppSingleton<ProjectSaveHelper>::instance().keepWorkWidget(s);
    createWorkWidnow(m_ecuMenu,s,windowName,m_ecuNum);
}

void MainWindow::newFlexRayEcuWindow()
{
    QString windowName = tr("FlexRay ECU Window %1").arg(m_ecuNum);
    SimulationPage *s = new SimulationPage(Channel::FxrChannel);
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
        s = new SimulationPage(Channel::CanChannel);
    }

    else if(windowType=="LIN")
    {
        windowName=QString{"LIN ECU Window %1"}.arg(m_ecuNum);
        s = new SimulationPage(Channel::LinChannel);
    }
    else if(windowType=="FR")
    {
        windowName=QString{"FlexRay ECU Window %1"}.arg(m_ecuNum);
        s = new SimulationPage(Channel::FxrChannel);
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
    m_tabNum = 2;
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
    area->setBackground(Qt::NoBrush);
    ui->tabWidget->insertTab(idx,area,name);
}

void MainWindow::setRecentProjectAction()
{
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
}

void MainWindow::loadRecentOpenProject()
{
    const QString fileName = QDir::homePath() + "/AppData/Local/SapaProject/"+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    QStringList pathList{settings.value("historyProject","").toStringList()};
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
    const QString fileName = QDir::homePath() + "/AppData/Local/SapaProject/"+Constants::CONFIG_FILENAME;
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

void MainWindow::on_interfaceBtn_clicked()
{
    interfacepage->show();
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

void MainWindow::on_actionMessage_Sender_triggered()
{
    if(!m_msgsend)
    {
        m_msgsend = new MsgSenderDialog(this);
    }
    m_msgsend->show();
}

void MainWindow::on_actionLog2Csv_triggered()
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

void MainWindow::on_projectStartBtn_clicked()
{
    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    if(proObj.isRunning()) //停止项目
    {
        proObj.setRunning(false);
        emit pMsgReciever->stopRecv(5000);
        BsCore &bscore = AppSingleton<BsCore>::instance();
        if(PythonQt::self())
            emit bscore.eventTrigger(BsCore::eStop, QVariant("default"));
        ui->projectStartBtn->setText(isChinese ? "开始" : "START");
        ui->projectStartBtn->setImagePath(":/resource/mainwindow/bs_start.png");
        SomeIpManager::Instance()->WillStopSomeIP();
    }
    else //开始项目
    {
        /// @date: 2024.06.24 change by mahg
        /// @brief:添加一个端口都没绑定和只绑定部分端口提示
        if(AppSingleton<DeviceLinkManager>::instance().getValidChnNum()==0)
        {
            QString title = "Confirm";
            QString content = "No real port mapped in the project. Do you want to continue??";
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
            if(ret != ButtonValue::Yes) return;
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
                if(ret != ButtonValue::Yes) return;
            }
        proObj.setRunning(true);
        emit pMsgReciever->startRecv();

        /// @date: 2024.03.06 change by jyq
        /// @brief:保存项目开始时间
        QDateTime currentDateTime = QDateTime::currentDateTime();
        qint64 timeStart = currentDateTime.toMSecsSinceEpoch();
        AppSingleton<ProjectObject>::instance().setTimeStart(timeStart);

        if(PythonQt::self())
            emit AppSingleton<BsCore>::instance().eventTrigger(BsCore::eStart, QVariant("default"));
        ui->projectStartBtn->setText(isChinese ? "停止" : "STOP");
        ui->projectStartBtn->setImagePath(":/resource/mainwindow/bs_stop.png");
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
    }
}


void MainWindow::on_actionNew_Project_triggered()
{
    if(!AppSingleton<ProjectSaveHelper>::instance().checkSaveProject()) return;

    /// @date: 2024.05.18 change by mahg
    /// @brief:添加端口自动绑定功能
    char ch[2048];
    int ret=wbGetAvaliableCanChns(ch,2048);
    QStringList CanList,LinList,FrList,EthList;
    if(ret==SUCCESS)
    {
        CanList=QString(ch).split(",");
        std::sort(CanList.begin(),CanList.end(),isBigString);
        AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::CanChannel,CanList.size());
        mappingpage->setBindChannelWhenOpen(Channel::CanChannel,CanList);
    }
    else{
        AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::CanChannel,2);
    }

    ret=wbGetAvaliableLinChns(ch,2048);
    if(ret==SUCCESS)
    {
        LinList=QString(ch).split(",");
        std::sort(LinList.begin(),LinList.end(),isBigString);
        AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::LinChannel,LinList.size());
        mappingpage->setBindChannelWhenOpen(Channel::LinChannel,LinList);
    }
    else
    {
        AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::LinChannel,2);
    }

    ret=wbGetAvaliableFrChns(ch,2048);
    if(ret==SUCCESS)
    {
        FrList=QString(ch).split(",");
        std::sort(FrList.begin(),FrList.end(),isBigString);
        AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::FxrChannel,FrList.size());
        mappingpage->setBindChannelWhenOpen(Channel::FxrChannel,FrList);
    }
    else
    {
        AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::FxrChannel,1);

    }

    /// @date: 2024.06.04 change by jyq
    /// @brief:增加ethnernet 端口获取
    ret=wbGetAvaliableEthChns(ch,2048);
    if(ret==SUCCESS)
    {
        EthList=QString(ch).split(",");
        std::sort(EthList.begin(),EthList.end(),isBigString);
        AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::EthChannel,EthList.size());
        mappingpage->setBindChannelWhenOpen(Channel::EthChannel,EthList);
    }
    else
    {
        AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::EthChannel,1);
    }

    mappingpage->autoBind();
    //----------------------------------
    setWindowTitle("BusInsight_Pro: New Project");

    /// @date: 2024.03.26 change by jyq
    /// @brief:save一个项目以后，再new project
    /// 再save不会弹出保存路径对话框问题
    curProPath.clear();
    AppSingleton<ProjectObject>::instance().setProjectPath(curProPath);
}

void MainWindow::on_actionOpen_Project_triggered()
{
    if(!AppSingleton<ProjectSaveHelper>::instance().checkSaveProject()) return;
    isOpenPro = true;
    auto &&projectPath{AppSingleton<ProjectObject>::instance().getProjectPath()};
    QString fileName = QFileDialog::getOpenFileName(this,tr("Open Project"),"./",tr("Project File(*.xml *.bip)"));
    openPorject(fileName);

}

void MainWindow::on_actionSave_triggered()
{
    saveProject();
}

void MainWindow::on_actionSave_As_triggered()
{
    saveAsProject();
}

void MainWindow::on_actionExport_Project_triggered()
{
    QString exeDir = QCoreApplication::applicationDirPath();
    QString name = isChinese ? "导出项目" : "Export Project";
    QString dir = QFileDialog::getExistingDirectory(this,name,exeDir);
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
}

void MainWindow::on_actionImport_Project_triggered()
{
    on_actionOpen_Project_triggered();
    //    if(!AppSingleton<ProjectSaveHelper>::instance().checkSaveProject()) return;
    //    QString exeDir = QCoreApplication::applicationDirPath();
    //    QString name = isChinese ? "选择项目所在文件夹" : "Select Dir of the project";
    //    QString dir = QFileDialog::getExistingDirectory(this,name,exeDir);
    //    if(dir.isEmpty()) return;

    //    QDir directory(dir);

    //    // 使用过滤器只获取XML文件
    //    directory.setNameFilters({"*.xml"});

    //    // 列出目录下所有的XML文件
    //    QStringList xmlFiles = directory.entryList();

    //    //    QString projectName = QDir(dir).dirName();
    //    //    QString loadPath = QString("%1/%2.xml").arg(dir,projectName);
    //    if(/*!QFileInfo(loadPath).isFile()*/xmlFiles.isEmpty())
    //    {
    //        if (isChinese)
    //        {
    //            AppMessageBox::critical(this,"导入项目失败","未找到当前路径下的项目。",{{"确定",ButtonValue::Yes}});
    //        }
    //        else
    //        {
    //            AppMessageBox::critical(this,"Import project failed","There are no project files in this path.",{{"Yes",ButtonValue::Yes}});
    //        }

    //        return;
    //    }
    //    // 如果有多个XML文件，可以选择让用户选择一个
    //    QString selectedFile;
    //    if (xmlFiles.size() > 1)
    //    {
    //        selectedFile = QFileDialog::getOpenFileName(
    //                    this,(isChinese ? "选择XML文件" : "Select XML File"),dir,"XML Files (*.xml)");
    //    } else
    //    {
    //        // 如果只有一个XML文件，直接使用这个文件
    //        selectedFile = dir + "/" + xmlFiles.first();
    //    }

    //    // 检查用户是否取消了选择
    //    if (selectedFile.isEmpty()) {
    //        return;
    //    }

    //    // 使用选择的XML文件路径
    //    QString loadPath = selectedFile;

    //    if(!m_projectLoadHelper->loadProject(loadPath))
    //    {
    //        AppMessageBox::information(this,tr("Load Failed"),tr("Load project file fail!"
    //                                                             " Please make sure the file is saved by BusInsight_Pro!"));
    //        return;
    //    }

    //    QScopedPointer<BusyIndicator> indicator(new BusyIndicator("Loading...",this));
    //    // 计算居中位置
    //    int xPos = (this->width() - indicator->width()) / 2;
    //    int yPos = (this->height() - indicator->height()) / 2;

    //    // 移动Widget到居中位置
    //    indicator->move(xPos, yPos);
    //    indicator->show();
    //    m_projectLoadHelper->makeModuleFromConfig(loadPath);
}

void MainWindow::on_actionExit_triggered()
{
    close();
}

void MainWindow::on_actionabout_triggered()
{
    AboutDialog dialog(this);
    dialog.setWindowFlags(Qt::Drawer);
    dialog.exec();
}


void MainWindow::on_actionLIN_LDF_Browser_triggered()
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


void MainWindow::on_actionCAN_Db_Browser_triggered()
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

void MainWindow::on_actionchinese_triggered()
{
    if(!isChinese)
    {
        QSettings *settings = SettingsManager::instance()->getSettings();
        settings->setValue("languagesetting", QVariant(true));

        AppMessageBox::information(this,"Attention","New language will be applied after reboot!",{{"Ok",ButtonValue::Ok}});
    }

}

void MainWindow::on_actionEnglish_triggered()
{
    if(isChinese)
    {
        QSettings *settings = SettingsManager::instance()->getSettings();
        settings->setValue("languagesetting", QVariant(false));

        AppMessageBox::information(this,"注意","新语言将在软件重启后生效！",{{"确定",ButtonValue::Ok}});
    }
}

void MainWindow::on_actionNew_Version_triggered()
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
        connect(&proObj,&ProjectObject::canNumChange,msapyIDE,&pythonIDE::updateCAN);
        connect(&proObj,&ProjectObject::linNumChange,msapyIDE,&pythonIDE::updateLIN);
        connect(&proObj,&ProjectObject::fxrNumChange,msapyIDE,&pythonIDE::updateFr);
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

    QString fileName = QFileDialog::getSaveFileName(this,"Save Project",dir,"(*.bip)");
    if(fileName.isEmpty()) return false;
    AppSingleton<ProjectSaveHelper>::instance().saveProject(fileName,false,isSaveAs);
    if((!isSaveAs)&&projectNameBeforeSave.isEmpty())
    {
        QFileInfo info(fileName);
        QString proName = info.fileName();
        if(proName.right(4)==".bip")
        {
            proName = proName.left(proName.size()-4);
        }
        this->setWindowTitle("BusInsight_Pro: "+proName);
    }
    return true;
}

void MainWindow::openPorject(const QString &projectFileFullName)
{
    if(projectFileFullName.isEmpty()) return;
    if(!m_projectLoadHelper->loadProject(projectFileFullName))
    {
        AppMessageBox::information(this,tr("Load Failed"),tr("Load project file fail!"
                                                             " Please make sure the file is saved by BusInsight_Pro!"));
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

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);

    QMdiArea *area = static_cast<QMdiArea*>(ui->tabWidget->currentWidget());
    if(area)
        area->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    if (area)
    {
        if(ui->tileSubWindow->isChecked())
            area->tileSubWindows();
    }
}

void MainWindow::on_tileSubWindow_clicked(bool checked)
{
    QMdiArea *area = static_cast<QMdiArea*>(ui->tabWidget->currentWidget());
    if(area)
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

//显示car configure窗口
void MainWindow::on_actionCarConfigure_triggered()
{
    if (m_carconfig == nullptr)
    {
        m_carconfig = new CarConfigWindow(this);
    }
    m_carconfig->showNormal();
}

void MainWindow::on_actionCAN_E2E_Settings_triggered()
{
    if (m_e2eSetting == nullptr)
    {
        m_e2eSetting = new CanE2e(this);
    }
    m_e2eSetting->showNormal();
}


void MainWindow::on_ioController_triggered()
{
    if (iocontrol == nullptr)
    {
        iocontrol = new IOPWM(this);
    }

    iocontrol->showNormal();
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

void MainWindow::on_actionUDS_ECU_Simulation_triggered()
{
    auto udsEcuSimulationPath{QApplication::applicationDirPath()+"/UdsEcuSimulation.exe"};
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
    m_udsEcuSimulationProcess->start("\""+udsEcuSimulationPath+"\"");
    if(!m_udsEcuSimulationProcess->waitForStarted(5000))
    {
        QMessageBox::information(this,tr("Information"),tr("Start UDS ECU Simulation Failed.\n%1").arg(m_udsEcuSimulationProcess->errorString()));
    }
}

void MainWindow::on_pushButtonSystemVariables_clicked()
{
    if(nullptr==m_sysVarTableDialog)
    {
        m_sysVarTableDialog=new SysVarTableDialog{this};
        connect(m_sysVarTableDialog,&SysVarTableDialog::destroyed,this,[&](){m_sysVarTableDialog=nullptr;});
    }
    m_sysVarTableDialog->exec();
}

void MainWindow::on_actionSomeIpSetting_triggered()
{
    SomeIpInterfaceSettingDialog dialog(this);
    dialog.exec();
}


void MainWindow::on_actionOpenDemo_triggered()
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
