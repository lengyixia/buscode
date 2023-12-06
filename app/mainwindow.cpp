#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QButtonGroup>

#include "projectobject.h"
#include "simulationpage.h"
#include "logviewwidget.h"
#include "tracepage.h"
#include "graphicpage.h"
#include "datawindow.h"
#include "sendcanmsgwidget.h"
#include "replaycanwidget.h"
#include "canpanelwidget.h"
#include "simulationpage.h"
#include "busloadpage.h"
#include "canobject.h"
#include "linobject.h"
#include "canreceivethread.h"
#include "linreceivethread.h"
#include "connobject.h"
#include <QMdiArea>
#include "aboutdialog.h"
#include "databasemanager.h"

#include <QInputDialog>
#include <QTabBar>
#include <QMap>
#include <QAction>
#include "qtmaterialflatbutton.h"

#include "projectsavehelper.h"
#include "projectloadhelper.h"
#include <QSettings>
#include "SettingsManager.h"


extern bool isChinese;
Myproxystyle::Myproxystyle(const QString &titleName)
    : QProxyStyle(QStyleFactory::create("Fusion"))
    , m_titleName(titleName)
{
}

void Myproxystyle::drawComplexControl(QStyle::ComplexControl cc,const QStyleOptionComplex *opt,QPainter *p, const QWidget *w) const
{
    if(cc == QStyle::CC_TitleBar)
    {
        const QStyleOptionTitleBar* styleOpt = qstyleoption_cast<const QStyleOptionTitleBar*>(opt);
        QStyleOptionTitleBar editOpt = *styleOpt;
        QPixmap ico = QPixmap(3,3);
        ico.fill(QColor("transparent"));
        editOpt.icon = QIcon(ico);
        //取出自定义属性值
        //QColor newColor = QColor(w->property("_titleBackColor").toString());
        //窗口激活中
        editOpt.palette.setBrush(QPalette::Active,QPalette::Highlight,QBrush(QColor("#FFCC66")));//newColor


        //按钮背景颜色
        editOpt.palette.setBrush(QPalette::Active,QPalette::Button,QBrush(QColor("#FFFFFF")));

        editOpt.palette.setBrush(QPalette::Active,QPalette::Base,QBrush(QColor("transparent")));

        editOpt.titleBarFlags.setFlag(Qt::FramelessWindowHint,true);
        editOpt.text = m_titleName;


        return QProxyStyle::drawComplexControl(cc,&editOpt,p,w);
    }
    return QProxyStyle::drawComplexControl(cc,opt,p,w);
}

void initToolBtn(QToolButton *btn,QMenu **menu,QWidget *w, const char *member)
{
    *menu = new QMenu(w);
    QAction *act = new QAction(btn->text(),*menu);
    btn->setDefaultAction(act);

    QObject::connect(act,SIGNAL(triggered(bool)),w,member);
}

template <typename T>
QMdiSubWindow *MainWindow::createWorkWidnow(QWidget *parent,MyMdiArea *area,QMenu *menu,QToolButton *btn,QString defaultText,QString text,bool needInput)
{
    QString name;
    if(needInput)
    {
        name = QInputDialog::getText(parent,tr("%1 Window").arg(text),tr("Create a new %1 window").arg(text.toLower()),QLineEdit::Normal,defaultText,nullptr,Qt::Dialog|Qt::WindowTitleHint|Qt::WindowCloseButtonHint|Qt::Drawer);
        if(name.isEmpty()) return nullptr;
    }
    else
    {
        name = defaultText;
    }

    QMdiSubWindow *sub = new QMdiSubWindow(dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget()));
    sub->setStyle(new Myproxystyle(name));

    T *subwidget = new T;


    subwidget->setWindowTitle(name);
    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    obj.addWidget(subwidget);
    connect(subwidget,&QObject::destroyed,[subwidget](){
        ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
        obj.removeWidget(subwidget);

    });

    sub->setWidget(subwidget);
    sub->resize(1000,700);
    sub->show();
    sub->widget()->show();

    auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());

    if(!mdi->subWidgetList.contains(sub))
    {
        mdi->subWidgetList.append(sub);
        mdi->m_funcitonsession.append(subwidget);
    }


    QMenu *m_actmenu=new QMenu(name);
    QAction *option = new QAction(name,menu);
    menu->addAction(option);
    option->setMenu(m_actmenu);

    m_actmenu->addAction(name,[=]()
    {
        auto temp_mdi = dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());
        if (dynamic_cast<MyMdiArea *>(sub->mdiArea()) != temp_mdi)
        {
            temp_mdi->addSubWindow(sub);
            temp_mdi->activeSubWindow();
            sub->show();
            sub->widget()->show();
        }
        else
        {
            sub->show();
            sub->widget()->show();
        }
        if(!temp_mdi->subWidgetList.contains(sub))
        {
            temp_mdi->subWidgetList.append(sub);
            temp_mdi->m_funcitonsession.append(subwidget);
        }
    });
    m_actmenu->addAction("delete",[=]()
    {
        for (int i = 0;i<ui->tabWidget->count();i++)
        {
            auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->widget(i));
            if(mdi->m_funcitonsession.contains(subwidget))
            {
                mdi->removeSubWindow(sub);
                mdi->subWidgetList.removeOne(sub);
                mdi->m_funcitonsession.removeOne(subwidget);
            }
        }
        delete subwidget;
        delete sub;
        menu->removeAction(option);
    });

    btn->setMenu(menu);

    sub->move(0,0);
    sub->show();
    return sub;
}

int m_udsResult;
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //初始化左部按钮组
    m_leftBtnGroup = new QButtonGroup(this);
    m_leftBtnGroup->addButton(ui->configureBtn,0);
    m_leftBtnGroup->addButton(ui->monitorBtn,1);
    m_leftBtnGroup->addButton(ui->simulationBtn,2);
    m_leftBtnGroup->addButton(ui->diagnosisBtn,3);
    m_leftBtnGroup->addButton(ui->dataBtn,4);
    connect(m_leftBtnGroup,QOverload<int>::of(&QButtonGroup::buttonClicked),this,&MainWindow::onLeftBtnsClicked);

    m_windowgroup = new QButtonGroup(this);
    m_windowgroup->addButton(ui->cascadeSubWindow,0);
    m_windowgroup->addButton(ui->tileSubWindow,1);

    ui->projectStartBtn->setStyleSheet("QPushButton{border: 0px solid #ffffff;border-width:0px;}");
    ui->projectStartBtn->setIcon(QIcon(":/resource/mainwindow/start.png"));
    ui->projectStopBtn->setStyleSheet("QPushButton{border: 0px solid #ffffff;border-width:0px;}");
    ui->projectStopBtn->setIcon(QIcon(":/resource/mainwindow/stop.png"));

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
    ui->actionCAN_Db_Browser->setIcon(QIcon(":/resource/mainwindow/canlin.png"));
    ui->actionLIN_LDF_Browser->setIcon(QIcon(":/resource/mainwindow/canlin.png"));

    ui->configureBtn->setForegroundColor(QColor(28,28,28));
    ui->configureBtn->setOverlayColor(QColor(238,180,34));
    ui->configureBtn->setBackgroundColor(QColor(238,180,34));
    ui->monitorBtn->setForegroundColor(QColor(28,28,28));
    ui->monitorBtn->setOverlayColor(QColor(238,180,34));
    ui->monitorBtn->setBackgroundColor(QColor(238,180,34));
    ui->simulationBtn->setForegroundColor(QColor(28,28,28));
    ui->simulationBtn->setOverlayColor(QColor(238,180,34));
    ui->simulationBtn->setBackgroundColor(QColor(238,180,34));
    ui->diagnosisBtn->setForegroundColor(QColor(28,28,28));
    ui->diagnosisBtn->setOverlayColor(QColor(238,180,34));
    ui->diagnosisBtn->setBackgroundColor(QColor(238,180,34));
    ui->dataBtn->setForegroundColor(QColor(28,28,28));
    ui->dataBtn->setOverlayColor(QColor(238,180,34));
    ui->dataBtn->setBackgroundColor(QColor(238,180,34));

    ui->configureBtn->setTextAlignment(Qt::AlignLeft);
    ui->monitorBtn->setTextAlignment(Qt::AlignLeft);
    ui->simulationBtn->setTextAlignment(Qt::AlignLeft);
    ui->diagnosisBtn->setTextAlignment(Qt::AlignLeft);
    ui->dataBtn->setTextAlignment(Qt::AlignLeft);

    ui->cascadeSubWindow->setForegroundColor(QColor(28,28,28));
    ui->cascadeSubWindow->setOverlayColor(QColor(238,180,34));
    ui->cascadeSubWindow->setBackgroundColor(QColor(238,180,34));
    ui->tileSubWindow->setForegroundColor(QColor(28,28,28));
    ui->tileSubWindow->setOverlayColor(QColor(238,180,34));
    ui->tileSubWindow->setBackgroundColor(QColor(238,180,34));
    ui->hardwareBtn->setForegroundColor(QColor(28,28,28));
    ui->hardwareBtn->setOverlayColor(QColor(238,180,34));
    ui->hardwareBtn->setBackgroundColor(QColor(238,180,34));
    ui->mappingBtn->setForegroundColor(QColor(28,28,28));
    ui->mappingBtn->setOverlayColor(QColor(238,180,34));
    ui->mappingBtn->setBackgroundColor(QColor(238,180,34));
    ui->loadDatabaseBtn->setForegroundColor(QColor(28,28,28));
    ui->loadDatabaseBtn->setOverlayColor(QColor(238,180,34));
    ui->loadDatabaseBtn->setBackgroundColor(QColor(238,180,34));
    ui->interfaceBtn->setForegroundColor(QColor(28,28,28));
    ui->interfaceBtn->setOverlayColor(QColor(238,180,34));
    ui->interfaceBtn->setBackgroundColor(QColor(238,180,34));

    ui->cascadeSubWindow->setIcon(QIcon(":/resource/mainwindow/cascades.png"));
    ui->tileSubWindow->setIcon(QIcon(":/resource/mainwindow/tiled.png"));
    ui->hardwareBtn->setIcon(QIcon(":/resource/mainwindow/setting.png"));
    ui->mappingBtn->setIcon(QIcon(":/resource/mainwindow/mapping.png"));
    ui->loadDatabaseBtn->setIcon(QIcon(":/resource/mainwindow/database.png"));
    ui->interfaceBtn->setIcon(QIcon(":/resource/mainwindow/interface.png"));

    ui->cascadeSubWindow->setTextAlignment(Qt::AlignLeft);
    ui->tileSubWindow->setTextAlignment(Qt::AlignLeft);
    ui->hardwareBtn->setTextAlignment(Qt::AlignLeft);
    ui->mappingBtn->setTextAlignment(Qt::AlignLeft);
    ui->loadDatabaseBtn->setTextAlignment(Qt::AlignLeft);
    ui->interfaceBtn->setTextAlignment(Qt::AlignLeft);

    ui->frame->setStyleSheet(".QFrame{border-width: 1px;border-style:solid;background:#FFFFFF;}");
    ui->frame_2->setStyleSheet(".QFrame{border-width: 1px;border-style:solid;background:#FFFFFF;}");

    //新建诊断按钮
    m_diagMenu=new QMenu(this); //创建弹出式菜单
    QAction *m_diagSetting = new QAction(tr("NewTask"),m_diagMenu);
    ui->newTaskWBtn->setPopupMode(QToolButton::MenuButtonPopup);
    ui->newTaskWBtn->setDefaultAction(m_diagSetting);//关联Action

    connect(m_diagSetting,&QAction::triggered,this,&MainWindow::newDiagsession);

    initToolBtn(ui->traceWBtn,&m_traceMenu,this,SLOT(newTraceWindow()));
    initToolBtn(ui->graphicWBtn,&m_graphicMenu,this,SLOT(newGraphicWindow()));
    initToolBtn(ui->dataWBtn,&m_dataMenu,this,SLOT(newDataWindow()));
    initToolBtn(ui->busloadWBtn,&m_busLoadMenu,this,SLOT(newBusLoadWindow()));
    initToolBtn(ui->logviewWBtn,&m_logViewMenu,this,SLOT(newLogViewWindow()));
    initToolBtn(ui->ecuWBtn,&m_ecuMenu,this,SLOT(newEcuWindow()));
    initToolBtn(ui->sendMsgWBtn,&m_sendMsgMenu,this,SLOT(newSendMsgWindow()));
    initToolBtn(ui->replayWBtn,&m_replayMenu,this,SLOT(newReplayWindow()));
    initToolBtn(ui->panelWBtn,&m_panelMenu,this,SLOT(newPanelWindow()));

    ui->traceWBtn->setIcon(QIcon(":/resource/mainwindow/List.png"));
    ui->graphicWBtn->setIcon(QIcon(":/resource/mainwindow/graphic.png"));
    ui->dataWBtn->setIcon(QIcon(":/resource/mainwindow/datafill.png"));
    ui->busloadWBtn->setIcon(QIcon(":/resource/mainwindow/bus.png"));
    ui->logviewWBtn->setIcon(QIcon(":/resource/mainwindow/log.png"));
    ui->newTaskWBtn->setIcon(QIcon(":/resource/mainwindow/diagsession.png"));
    ui->pythonWBtn->setIcon(QIcon(":/resource/mainwindow/Python2.png"));
    ui->ecuWBtn->setIcon(QIcon(":/resource/mainwindow/ecu.png"));
    ui->sendMsgWBtn->setIcon(QIcon(":/resource/mainwindow/SMS.png"));
    ui->replayWBtn->setIcon(QIcon(":/resource/mainwindow/replay.png"));
    ui->panelWBtn->setIcon(QIcon(":/resource/mainwindow/panel.png"));

    m_mdiArea = new MyMdiArea();
    m_mdiArea->setBackground(Qt::NoBrush);
    QString tabCHN = isChinese ? "页 1" : "Page 1";
    ui->tabWidget->addTab(m_mdiArea,tabCHN);
    ui->tabWidget->setStyleSheet("QTabWidget::pane#tabWidget{border: 1px solid black;background:#587AA5;}");
    ui->leftWidget->setStyleSheet(".QWidget{background:#FFFFFF;}");
    ui->stackedWidget->setStyleSheet(".QStackWidget{background:#FFFFFF;}");
//    ui->tabWidget->currentWidget()->setStyleSheet(".QTabWidget{background-color:#FFFAFA;}");

    ui->tabWidget->tabBar()->setContextMenuPolicy(Qt::CustomContextMenu);

    m_menu = new QMenu(this);

    QString actionCHN = isChinese ? "删除":"Delete";
    QAction *m_actionDel = new QAction(actionCHN,m_menu);
    connect(m_actionDel,&QAction::triggered,this,&MainWindow::slotDel);

    m_menu->addAction(m_actionDel);
    connect(ui->tabWidget->tabBar(),&QTabBar::customContextMenuRequested,this,&MainWindow::slotPopMenu);

    QString addpageCHN = isChinese ? "+ 新建页":"+ NewPage";
    m_addPagebtn = new QtMaterialFlatButton(addpageCHN, this);
    m_addPagebtn->setFixedSize(90,28);
    QFont font;
    font.setFamily("等线");
    font.setPointSize(8);
    m_addPagebtn->setFont(font);

    m_addPagebtn->setStyleSheet("background-color:#efcdd0");
    ui->tabWidget->setCornerWidget(m_addPagebtn,Qt::BottomLeftCorner);
    connect(m_addPagebtn,SIGNAL(clicked()),this,SLOT(onAddPagebtnClicked()));
    connect(ui->tabWidget, &QTabWidget::tabBarClicked, this, [=](int index)
        {
            ui->tabWidget->setCurrentIndex(index);
        });

    connect(ui->tabWidget, &QTabWidget::currentChanged, this, [=](int index)
        {
            if(index<0) return;
            auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());

            int i = 0;
            mdi->closeAllSubWindows();
            foreach (auto m_mdiwindow, mdi->subWidgetList)
            {
                mdi->addSubWindow(dynamic_cast<QMdiSubWindow*>(m_mdiwindow));
                dynamic_cast<QMdiSubWindow*>(m_mdiwindow)->setWidget(mdi->m_funcitonsession[i]);
                i +=1;
                m_mdiwindow->show();
                dynamic_cast<QMdiSubWindow*>(m_mdiwindow)->widget()->show();
                mdi->activeSubWindow();
            }
        });

    //样式表，设置tab宽度间
    ui->tabWidget->tabBar()->setStyleSheet(
                                           "QTabBar::tab { color: black; "
                                           "font-family:等线;"
                                           "font-size:8pt;"
                                           "background-color: #EEE5DE;"
                                           "height: 28px; width: 90px; "
                                           "border:1px solid #333333;"
                                           "border-radius:5px;"
                                           " margin-right: 1px; }");
    ui->tabWidget->tabBar()->setMovable(true);
    ui->tabWidget->setTabShape(QTabWidget::Triangular);

    //增加默认页，否则界面有拖影
    QWidget *tempw = new QWidget;
    QMdiSubWindow *tempsub = m_mdiArea->addSubWindow(tempw);
    tempsub->show();// 可删除
    tempsub->hide();

    //读取历史使用的项目
    loadRectOpenProject();

    //开启接收数据的线程
    m_canRecvThread = new CanReceiveThread(this);
    m_canRecvThread->start(QThread::HighPriority);
    connect(m_canRecvThread,&CanReceiveThread::recvNewMsg,&AppSingleton<CanObject>::instance(),&CanObject::onRecvNewMsg,Qt::QueuedConnection);
    m_linRecvThread = new LinReceiveThread(this);
    m_linRecvThread->start(QThread::HighPriority);
    connect(m_linRecvThread,&LinReceiveThread::recvNewMsg,&AppSingleton<LinObject>::instance(),&LinObject::onRecvNewMsg,Qt::QueuedConnection);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&MainWindow::getCANnum);
    connect(&obj,&ProjectObject::linNumChange,this,&MainWindow::getLINnum);

    //实例化ConnObject
    AppSingleton<ConnObject>::instance();

    //设置默认接口数量
    interfacepage = new InterfacePage(this);
    interfacepage->setModal(false);
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::CanChannel,2);
    initProjectHelper();

    ui->stackedWidget->setCurrentIndex(0);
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
    if (ui->tabWidget->currentIndex() != 0)
    {
        ui->tabWidget->removeTab(ui->tabWidget->currentIndex());
    }
}

void MainWindow::slotPopMenu(const QPoint &pos)
{
    m_menu->exec(mapFromGlobal(QCursor::pos()));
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
    delete ui;
    if(m_canRecvThread)
    {
        m_canRecvThread->stopReceive();
        m_canRecvThread->wait();
    }
    if(m_linRecvThread)
    {
        m_linRecvThread->stopReceive();
        m_linRecvThread->wait();
    }
    saveRectOpenProject();
}

void MainWindow::onAddPagebtnClicked()
{
    bool ok = false;
    QString newpageCHN = isChinese ? tr("页 %1").arg(m_tabNum) :tr("Page %1").arg(m_tabNum);
    QString tempName = QInputDialog::getText(NULL, "Input Dialog",
                                                "Create a new working page",
                                                QLineEdit::Normal,
                                                newpageCHN,
                                                &ok,
                                                Qt::WindowFlags(Qt::Drawer),
                                                Qt::ImhHiddenText);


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
    QMenu *menu = static_cast<QMenu*>(sender());
    int idx = menu->actions().indexOf(action);
    QString path = AppSingleton<ProjectObject>::instance().getHistoryPath()[idx];
    QFileInfo info(path);
    if(!info.isFile())
    {
        QMessageBox::warning(this,"Load error","The historical project you selected has been removed");
        AppSingleton<ProjectObject>::instance().removeHistoryPath(path);
        setRecentProjectAction();
        return;
    }
    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    obj.newProject();
    m_projectLoadHelper->loadProject(path);
    QMessageBox::information(this,"Tip","Open project completion.");
}

void MainWindow::newTraceWindow()
{
    createWorkWidnow<TracePage>(this,m_mdiArea,m_traceMenu,ui->traceWBtn,tr("Trace Window %1").arg(m_traceNum),"Analysis");
    m_traceNum += 1;
}

void MainWindow::newGraphicWindow()
{
    createWorkWidnow<GraphicPage>(this,m_mdiArea,m_graphicMenu,ui->graphicWBtn,tr("Graphic Window %1").arg(m_graphicNum),"Graphic");
    m_graphicNum +=1;
}

void MainWindow::newDataWindow()
{
    createWorkWidnow<DataWindow>(this,m_mdiArea,m_dataMenu,ui->dataWBtn,tr("Data Window %1").arg(m_dataNum),"Data");
    m_dataNum += 1;
}

void MainWindow::newBusLoadWindow()
{
    createWorkWidnow<BusLoadPage>(this,m_mdiArea,m_busLoadMenu,ui->busloadWBtn,tr("Statistics Window %1").arg(m_busloadNum),"Statistics");
    m_busloadNum +=1 ;
}

void MainWindow::newLogViewWindow()
{
    createWorkWidnow<LogViewWidget>(this,m_mdiArea,m_logViewMenu,ui->logviewWBtn,tr("Logging Window %1").arg(m_logviewNum),"Logging");
    m_logviewNum +=1 ;
}

void MainWindow::newEcuWindow()
{
    bool ok = false;
    QString type = QInputDialog::getItem(this,"Bus Type","Please select message protocal type",QStringList()<<"CAN",0,false,&ok,Qt::WindowFlags(Qt::Drawer));
    if(!ok) return;

    if(type == "CAN")
    {
        createWorkWidnow<SimulationPage>(this,m_mdiArea,m_ecuMenu,ui->ecuWBtn,tr("ECU %1").arg(m_ecuNum),"ECU");
    }
    m_ecuNum +=1;
}

void MainWindow::newSendMsgWindow()
{
    bool ok = false;
    QString type = QInputDialog::getItem(this,"Bus Type","Select transmit message protocal bus type.",QStringList()<<"CAN",0,false,&ok,Qt::Dialog|Qt::WindowTitleHint|Qt::WindowCloseButtonHint|Qt::Drawer);
    if(!ok) return;

    if(type == "CAN")
    {
        createWorkWidnow<SendCanMsgWidget>(this,m_mdiArea,m_sendMsgMenu,ui->sendMsgWBtn,tr("Send CAN Message %1").arg(m_sendmsgNum));
    }
    m_sendmsgNum +=1;
}

void MainWindow::newReplayWindow()
{
    bool ok = false;
    QString type = QInputDialog::getItem(this,"Bus Type","Select transmit message protocal bus type.",QStringList()<<"CAN",0,false,&ok,Qt::Dialog|Qt::WindowTitleHint|Qt::WindowCloseButtonHint|Qt::Drawer);
    if(!ok) return;

    QMdiSubWindow *sub = nullptr;
    if(type == "CAN")
    {
        sub = createWorkWidnow<ReplayCanWidget>(this,m_mdiArea,m_replayMenu,ui->replayWBtn,tr("Replay Window %1").arg(m_replyNum),"Replay");
        m_replyNum +=1;
    }
    if(!sub) return;

    sub->setWindowFlags(sub->windowFlags() & ~Qt::WindowMaximizeButtonHint);
    sub->setFixedSize(634,423);
}

void MainWindow::newPanelWindow()
{
    bool ok = false;
    QString type = QInputDialog::getItem(this,"Bus Type","Select transmit message protocal bus type.",QStringList()<<"CAN",0,false,&ok,Qt::Dialog|Qt::WindowTitleHint|Qt::WindowCloseButtonHint|Qt::Drawer);
    if(!ok) return;

    if(type == "CAN")
    {
        createWorkWidnow<CanPanelWidget>(this,m_mdiArea,m_panelMenu,ui->panelWBtn,tr("Panel Window %1").arg(m_panelNum),"Panel");
        m_panelNum +=1;
    }
}

//新建诊断会话
QMdiSubWindow * MainWindow::newDiagsession()
{

    QString tempName = "Diagnostic Window";

    if(!isOpenPro)
    {
        bool isOK;
        QString udsCHN = isChinese ? tr("诊断窗口 %1").arg(m_diagNameNum) : tr("Diagnostic Window %1").arg(m_diagNameNum);
        tempName  = QInputDialog::getText(NULL, "Diagnostic Window",
                                                    "Create a new diagnostic window",
                                                    QLineEdit::Normal,
                                                    udsCHN,
                                                    &isOK,
                                                    Qt::WindowFlags(Qt::Drawer),
                                                    Qt::ImhHiddenText);

        if (!isOK)
        {
            return nullptr;
        }
        if(tempName.isEmpty()) return nullptr;
    }
    else
    {
        tempName = isChinese ? tr("诊断窗口 %1").arg(m_diagNameNum) : tr("Diagnostic Window %1").arg(m_diagNameNum);
    }

    m_diagNameNum +=1;

    QMdiSubWindow *m_mdiwindow = new QMdiSubWindow(dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget()));

    m_mdiwindow->setStyle(new Myproxystyle(tempName));
    auto m_diag = new DiagnosticWindow(tempName,cannums);

    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    obj.addWidget(m_diag);
    //m_projectSaveHelper->addWidget(m_diag);

    m_mdiwindow->setWidget(m_diag);
    m_mdiwindow->setGeometry(0,0,1000,800);
    m_mdiwindow->show();
    m_mdiwindow->widget()->show();

    auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());
    if(!mdi->subWidgetList.contains(m_mdiwindow))
    {
        mdi->subWidgetList.append(m_mdiwindow);
        mdi->m_funcitonsession.append(m_diag);
    }

    QMenu *m_actmenu=new QMenu(tempName);
    QAction *option = new QAction(tempName,m_diagMenu);
    m_diagMenu->addAction(option);
    option->setMenu(m_actmenu);

    m_actmenu->addAction(tempName,[=]()
    {
        auto temp_mdi = dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget());

        if (dynamic_cast<MyMdiArea *>(m_mdiwindow->mdiArea()) != temp_mdi)
        {
            temp_mdi->addSubWindow(m_mdiwindow);
            m_mdiwindow->show();
            m_mdiwindow->widget()->show();
            temp_mdi->activeSubWindow();

        }
        else
        {
            m_mdiwindow->show();
            m_mdiwindow->widget()->show();

        }
        if(!temp_mdi->m_funcitonsession.contains(m_diag))
        {
            temp_mdi->subWidgetList.append(m_mdiwindow);
            temp_mdi->m_funcitonsession.append(m_diag);
        }

    });
    QString  actCHN = isChinese ? "删除" : "delete";
    m_actmenu->addAction(actCHN,[=]()
    {
        for (int i = 0;i<ui->tabWidget->count();i++)
        {
            auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->widget(i));
            if(mdi->m_funcitonsession.contains(m_diag))
            {
                mdi->removeSubWindow(m_mdiwindow);
                mdi->subWidgetList.removeOne(m_mdiwindow);
                mdi->m_funcitonsession.removeOne(m_diag);

            }
        }
        delete m_mdiwindow;
        m_diagMenu->removeAction(option);
    });

    ui->newTaskWBtn->setMenu(m_diagMenu); //设置下拉菜单

    return m_mdiwindow;
}

void MainWindow::quickCreateGraphic()
{
    newGraphicWindow();
}

void MainWindow::quickCreateData()
{
    newDataWindow();
}

void MainWindow::initAllWinNum()
{
    m_diagNameNum = 1;
    m_tabNum = 2;
    m_traceNum = 1;
    m_graphicNum = 1;
    m_dataNum = 1;
    m_busloadNum = 1;
    m_logviewNum = 1;
    m_ecuNum = 1;
    m_sendmsgNum = 1;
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
    QWidget *w = new QWidget;
    MyMdiArea *area = new MyMdiArea();
    QMdiSubWindow *sub = area->addSubWindow(w);
    //去掉拖影
    sub->show();
    sub->hide();

    area->setBackground(Qt::NoBrush);
    ui->tabWidget->insertTab(idx,area,name);
    //    ui->tabWidget->currentWidget()->setStyleSheet("background-color:#FFFAFA;");
}

void MainWindow::setRecentProjectAction()
{
    QStringList hp = AppSingleton<ProjectObject>::instance().getHistoryPath();
    if(ui->actionOpen_Recent->menu())
    {
        delete ui->actionOpen_Recent->menu();
    }
    if(hp.size()==0) return;
    QMenu *menu = new QMenu(this);
    for(int i =0;i<hp.size();++i)
    {
        QString projectName = m_projectLoadHelper->filePathToProjectName(hp[i]);
        menu->addAction(projectName);
    }
    ui->actionOpen_Recent->setMenu(menu);
    connect(menu,&QMenu::triggered,this,&MainWindow::openRecentProject);
}

void MainWindow::loadRectOpenProject()
{
    const QString fileName = QString("%1/HistoryProject").arg(QCoreApplication::applicationDirPath());
    QFile file(fileName);
    QStringList pathList;
    if(file.open(QIODevice::ReadOnly))
    {
        for(int i =0;i<5;++i)
        {
            QString path = file.readLine().trimmed();
            if(path.isEmpty()) break;
            pathList.push_front(path);//
        }
        file.close();
    }
    const int size = pathList.size();
    if(size == 0) return;

    for(int i =0;i<size;++i)
    {
        QFileInfo info(pathList[i]);
        qDebug() << pathList;
        if(info.isFile()) AppSingleton<ProjectObject>::instance().addHistoryPath(pathList[i]);
    }
    setRecentProjectAction();
}

void MainWindow::saveRectOpenProject()
{
    const QString fileName = QString("%1/HistoryProject").arg(QCoreApplication::applicationDirPath());
    QFile file(fileName);
    if(file.open(QIODevice::WriteOnly | QIODevice::Truncate))
    {
        QStringList list = AppSingleton<ProjectObject>::instance().getHistoryPath();
        for(int i =0;i<list.size();++i)
        {
            file.write(list[i].toUtf8() + "\n");
        }
        file.close();
    }
}

//获取通道数
void MainWindow::getCANnum(int num)
{
    cannums = num;
}

void MainWindow::getLINnum(int num)
{
    linnums = num;
}

void MainWindow::on_interfaceBtn_clicked()
{
    interfacepage->show();
}

void MainWindow::on_mappingBtn_clicked()
{
    if (mappingpage == nullptr)
    {
        mappingpage = new MappingPage(this);
        mappingpage->setModal(false);
        mappingpage->resize(590,400);
    }
    mappingpage->show();
}

void MainWindow::on_loadDatabaseBtn_clicked()
{
    if (databasepage == nullptr)
    {
        databasepage = new DatabasePage(this);
        databasepage->setModal(false);
        databasepage->resize(630,395);
    }
    databasepage->show();
}

void MainWindow::on_hardwareBtn_clicked()
{
    if (m_devConfig == nullptr)
    {

        m_devConfig = new DeviceConfig(this,cannums,linnums);
        m_devConfig->setModal(false);
        ProjectObject &obj = AppSingleton<ProjectObject>::instance();
        connect(&obj,&ProjectObject::canNumChange,m_devConfig,&DeviceConfig::onUpdatecanChnList);
        connect(&obj,&ProjectObject::linNumChange,m_devConfig,&DeviceConfig::onUpdateChnList);
        m_devConfig->initAndShow();
    }
    else
    {
        m_devConfig->initAndShow();
    }
    m_devConfig->resize(920,620);
}

MyMdiArea::MyMdiArea(QWidget *parent):QMdiArea(parent)
{

}

void MainWindow::on_cascadeSubWindow_clicked()
{
    MyMdiArea *mdi = dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());
    mdi->cascadeSubWindows();
    foreach (auto m_mdi,mdi->subWidgetList)
    {
        dynamic_cast<QMdiSubWindow*>(m_mdi)->resize(500,500);
    }
}

void MainWindow::on_tileSubWindow_clicked()
{
    MyMdiArea *mdi = dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());
    dynamic_cast<QAbstractScrollArea *>(mdi)->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    mdi->tileSubWindows();
    this->showFullScreen();
    this->showMaximized();
}

void MainWindow::on_actionMessage_Sender_triggered()
{
    m_msgsend = new MsgSenderDialog(this);
    m_msgsend->show();
}


/// @date: 2023.08.30 change by ly
/// @brief:temporarily blocked in mainwindow
///
void MainWindow::on_actionCar_Config_Window_triggered()
{
    if (m_carconfig == nullptr) {
        m_carconfig = new CarConfigWindow(this);
    }
    m_carconfig->showNormal();
}

void MainWindow::on_actionOn_board_Application_triggered()
{
    if (!m_sscreenConfigDialog) {
        m_sscreenConfigDialog = new SScreenConfigDialog(this);
        m_sscreenConfigDialog->setModal(false);
    }

    m_sscreenConfigDialog->initAndShow();
}

void MainWindow::on_actionLog2Csv_triggered()
{
    if (m_Log2Csv == nullptr) {
        m_Log2Csv = new Log2Csv(this);
    }

    QString logCHN = isChinese ? "CSV日志转换窗口" : "LogToCsv Convertor";
    m_Log2Csv->setWindowTitle(logCHN);

    if (m_Log2Csv->exec() == QDialog::Rejected) {
        m_Log2Csv = nullptr;
    }
}



void MainWindow::on_projectStartBtn_clicked()
{
    //如果绑定的channel数量不等于项目的channel数量，需要提示
    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    if(proObj.getAllProjectChnNum() != AppSingleton<ConnObject>::instance().getUsedRealChnNum())
    {
        auto ret = QMessageBox::warning(this,
                                        "warn",
                                        "The current project has an unbound interface.\nDo you want to continue running it?",
                                        QMessageBox::Yes | QMessageBox::Cancel,
                                        QMessageBox::Cancel);
        if(ret != QMessageBox::Yes) return;
    }

    ui->projectStartBtn->setEnabled(false);
    ui->projectStopBtn->setEnabled(true);
    proObj.setRunning(true);
}

void MainWindow::on_projectStopBtn_clicked()
{
    ui->projectStartBtn->setEnabled(true);
    ui->projectStopBtn->setEnabled(false);
    AppSingleton<ProjectObject>::instance().setRunning(false);
}

void MainWindow::on_actionNew_Project_triggered()
{

    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    obj.newProject();

    setWindowTitle("BusInsight: New Project");
    QMessageBox::information(this,"Tip","Create new project completion.");

}

void MainWindow::on_actionOpen_Project_triggered()
{
    isOpenPro = true;
    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    obj.newProject();

    QString fileName = QFileDialog::getOpenFileName(this,"Open Project","./","(*.xml)");
    if(fileName.isEmpty()) return;
    m_projectLoadHelper->loadProject(fileName);
    QMessageBox::information(this,"Tip","Open project completion.");
    isOpenPro = false;
}

void MainWindow::on_actionSave_triggered()
{
    const QString curProPath = AppSingleton<ProjectObject>::instance().getProjectPath();
    if(curProPath.isEmpty())
    {
        on_actionSave_As_triggered();
    }
    else
    {
        AppSingleton<ProjectSaveHelper>::instance().saveProject(curProPath);
        QMessageBox::information(this,"Tip","Save project completion.");
    }
}

void MainWindow::on_actionabout_triggered()
{
    AboutDialog dialog(this);
    dialog.exec();
}


void MainWindow::on_actionLIN_LDF_Browser_triggered()
{
    QStringList paraList;
    auto str=QFileDialog::getOpenFileName(this,"select LDF file");
    if(str.isEmpty())
        return;
    paraList<<str;
    QProcess process(this);
    process.startDetached("LDF_Browser.exe", paraList );
}


void MainWindow::on_actionCAN_Db_Browser_triggered()
{
    QStringList paraList;
    auto str=QFileDialog::getOpenFileName(this,"select LDF file");
    if(str.isEmpty())
        return;
    paraList<<str;
    QProcess process(this); //启动外部程序
    qInfo()<<process.startDetached("dbc_browser.exe", paraList);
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

void MainWindow::on_actionSave_As_triggered()
{
    QString dir = AppSingleton<ProjectObject>::instance().getProjectPath();
    if(dir.isEmpty()) dir = QString("%1/New Project.xml").arg(QCoreApplication::applicationDirPath());
    QString fileName = QFileDialog::getSaveFileName(this,"Save Project",dir,"(*.xml)");
    if(fileName.isEmpty()) return;
    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    obj.saveProject(fileName);
    QMessageBox::information(this,"Tip","Save project completion.");
}

void MainWindow::on_actionExport_Project_triggered()
{
    QString exeDir = QCoreApplication::applicationDirPath();
    QString dir = QFileDialog::getExistingDirectory(this,"Export Project",exeDir);
    if(dir.isEmpty()) return;

    QString projectName = QDir(dir).dirName();
    QString savePath = QString("%1/%2.xml").arg(dir,projectName);
    ProjectSaveHelper &obj = AppSingleton<ProjectSaveHelper>::instance();
    obj.saveProject(savePath);
    //使用到的数据库也都移动过去
    auto pathMap = AppSingleton<DataBaseManager>::instance().getDbFilePathMap();
    for(auto it = pathMap.begin();it!=pathMap.end();++it)
    {
        QFileInfo info(it.value());
        const QString newName = QString("%1/%2").arg(dir,info.fileName());
        QFile::copy(it.value(),newName);
    }
    QMessageBox::information(this,"Tip","Exprot project completion.");
}

void MainWindow::on_actionImport_Project_triggered()
{
    QString exeDir = QCoreApplication::applicationDirPath();
    QString dir = QFileDialog::getExistingDirectory(this,"Export Project",exeDir);
    if(dir.isEmpty()) return;

    QString projectName = QDir(dir).dirName();
    QString loadPath = QString("%1/%2.xml").arg(dir,projectName);
    if(!QFileInfo(loadPath).isFile())
    {
        QMessageBox::critical(this,"Error","There are no project files in this path.");
        return;
    }
    m_projectLoadHelper->loadProject(loadPath);
    QMessageBox::information(this,"Tip","Import project completion.");
}

void MainWindow::on_actionExit_triggered()
{
    close();
}


void MainWindow::on_actionchinese_triggered()
{
    if(!isChinese)
    {
    QSettings *settings = SettingsManager::settings();
    settings->setValue("languagesetting", QVariant(true));
    QMessageBox info(QMessageBox::Information,"tips","new language will be used after reboot!");
    info.setStandardButtons (QMessageBox::Ok );
    info.button(QMessageBox::Ok)->setText(tr("Ok"));
    info.exec();
    }

}

void MainWindow::on_actionEnglish_triggered()
{
    if(isChinese)
    {
        QSettings *settings = SettingsManager::settings();
        settings->setValue("languagesetting", QVariant(false));

        QMessageBox info(QMessageBox::Information,"提示","新语言将在软件重启后生效！");
        info.setStandardButtons (QMessageBox::Ok );
        info.button(QMessageBox::Ok)->setText(tr("确定"));
        info.exec();
    }
}

void MainWindow::on_actionNew_Version_triggered()
{
    upgrade=new UpdateDialog(this);
    upgrade->exec();
}

