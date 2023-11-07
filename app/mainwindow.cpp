#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QButtonGroup>

#include "projectobject.h"
#include "configurepage.h"
#include "monitorpage.h"
#include "simulationpage.h"
#include "diagnosispage.h"
#include "logviewwidget.h"
#include "tracepage.h"
#include "graphicpage.h"
#include "datawindow.h"
#include "simulationpage.h"
#include "busloadpage.h"
#include "canreceivethread.h"
#include "canobject.h"

#include "wizbus_basic.h"
#include "wizbus_basic_c++.h"
#include <QMdiArea>

#include <QInputDialog>
#include <QTabBar>
#include <QMap>

//<<<<<<< HEAD
//=======
void initToolBtn(QToolButton *btn,QMenu **menu,QWidget *w, const char *member)
{
    *menu = new QMenu(w);
    QAction *act = new QAction(btn->text(),*menu);

    btn->setPopupMode(QToolButton::MenuButtonPopup);
    btn->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    btn->setDefaultAction(act);

    QObject::connect(act,SIGNAL(triggered(bool)),w,member);
}

template <typename T>
void MainWindow::createWorkWidnow(QWidget *parent,MyMdiArea *area,QMenu *menu,QToolButton *btn)
{
    QString name = QInputDialog::getText(parent,"Input Dialog","Please input Window name");
    if(name.isEmpty()) return;

    QMdiSubWindow *sub = new QMdiSubWindow(dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget()));
    sub->setWindowTitle(name);
    T *subwidget = new T;
    sub->setWidget(subwidget);
//    area->addSubWindow(sub);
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
}

extern int m_udsResult;
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //初始化各个界面
    ui->stackedWidget->addWidget(new ConfigurePage);
    ui->stackedWidget->addWidget(new MonitorPage);
    ui->stackedWidget->addWidget(new SimulationPage);
    ui->stackedWidget->addWidget(new DiagnosisPage);
    ui->stackedWidget->addWidget(new LogViewWidget);

    //初始化左部按钮组
    m_leftBtnGroup = new QButtonGroup(this);
    m_leftBtnGroup->addButton(ui->configureBtn,0);
    m_leftBtnGroup->addButton(ui->monitorBtn,1);
    m_leftBtnGroup->addButton(ui->simulationBtn,2);
    m_leftBtnGroup->addButton(ui->diagnosisBtn,3);
    m_leftBtnGroup->addButton(ui->dataBtn,4);
    connect(m_leftBtnGroup,QOverload<int>::of(&QButtonGroup::buttonClicked),this,&MainWindow::onLeftBtnsClicked);

    //初始化所有菜单
    for(int i =0;i<5;++i)
    {
        QMenu *menu = new QMenu(this);
        menu->addAction(QString::number(i));
        menu->addAction(QString("%1%2").arg(i).arg(i));
        menu->addAction(QString("%1%2%3").arg(i).arg(i).arg(i));
        m_menuList.push_back(menu);
    }

    //初始化上部按钮组
    m_topBtnGroup = new QButtonGroup(this);
//    m_topBtnGroup->addButton(ui->projectBtn,0);
//    m_topBtnGroup->addButton(ui->databaseBtn,1);
//    m_topBtnGroup->addButton(ui->toolBtn,2);
//    m_topBtnGroup->addButton(ui->languageBtn,3);
//    m_topBtnGroup->addButton(ui->helpBtn,4);
    connect(m_topBtnGroup,QOverload<int>::of(&QButtonGroup::buttonClicked),this,&MainWindow::onTopBtnsClicked);

    //新建诊断按钮
    m_diagMenu=new QMenu(this); //创建弹出式菜单
    QAction *m_diagSetting = new QAction("New Dignostic\nSession",m_diagMenu);

    ui->m_diagbtn->setPopupMode(QToolButton::MenuButtonPopup);
    ui->m_diagbtn->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    ui->m_diagbtn->setDefaultAction(m_diagSetting);//关联Action

    connect(m_diagSetting,&QAction::triggered,this,&MainWindow::newDiagsession);

    initToolBtn(ui->traceWBtn,&m_traceMenu,this,SLOT(newTraceWindow()));
    initToolBtn(ui->graphicWBtn,&m_graphicMenu,this,SLOT(newGraphicWindow()));
    initToolBtn(ui->dataWBtn,&m_dataMenu,this,SLOT(newDataWindow()));
    initToolBtn(ui->busloadWBtn,&m_busLoadMenu,this,SLOT(newBusLoadWindow()));
    initToolBtn(ui->logviewWBtn,&m_logViewMenu,this,SLOT(newLogViewWindow()));
    initToolBtn(ui->canWBtn,&m_canSimMenu,this,SLOT(newCanSimWindow()));
    m_mdiArea = new MyMdiArea();
//    m_mdiArea1 = new MyMdiArea();

    ui->tabWidget->addTab(m_mdiArea,"default");

//    m_windowbtn=new QMenu(tr("windowsetting"),this);
//    QAction *m_cascadeSubWindow = new QAction("cascadeSubWindows",m_windowbtn);
//    QAction *m_tileSubWindows = new QAction("tileSubWindows",m_windowbtn);
//    ui->tabWidget->setCornerWidget(m_windowbtn,Qt::TopRightCorner);

    m_addPagebtn = new QPushButton(tr("+new page"), this);
    m_addPagebtn->setFixedSize(92,34);

    m_addPagebtn->setStyleSheet("background-color:lightblue");
    ui->tabWidget->setCornerWidget(m_addPagebtn,Qt::BottomRightCorner);
    connect(m_addPagebtn,SIGNAL(clicked()),this,SLOT(on_m_addPagebtn_clicked()));
    connect(ui->tabWidget, &QTabWidget::tabBarClicked, this, [=](int index)
        {
            ui->tabWidget->setCurrentIndex(index);
        });

    connect(ui->tabWidget, &QTabWidget::currentChanged, this, [=](int index)
        {
//            ui->tabWidget->setCurrentIndex(index);
//            auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->widget(0));
//            mdi->addSubWindow(dynamic_cast<QMdiSubWindow*>(mdi->subWidgetList[0]));
//                m_mdiwindow->setParent(mdi);
//            dynamic_cast<QMdiSubWindow*>(m_mdiwindow)->setWidget(mdi->m_funcitonsession[0]);
//            i +=1;
//            m_mdiwindow->show();
//            dynamic_cast<QMdiSubWindow*>(m_mdiwindow)->widget()->show();
//            mdi->activeSubWindow();


            auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());

            int i = 0;
            mdi->closeAllSubWindows();


            foreach (auto m_mdiwindow, mdi->subWidgetList)
            {
//                auto newmdiwindow = m_mdiwindow;
//                auto newmdiwindow = new QMdiSubWindow(dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget()));
//                mdi->subWidgetList.replace(i,newmdiwindow);
//                m_mdiwindow->setParent(mdi);
//                m_mdiwindow = mdi->subWidgetList[i];


                mdi->addSubWindow(dynamic_cast<QMdiSubWindow*>(m_mdiwindow));
//                m_mdiwindow->setParent(mdi);
                dynamic_cast<QMdiSubWindow*>(m_mdiwindow)->setWidget(mdi->m_funcitonsession[i]);
                i +=1;
                m_mdiwindow->show();
                dynamic_cast<QMdiSubWindow*>(m_mdiwindow)->widget()->show();
                mdi->activeSubWindow();
//                mdi->removeSubWindow(m_mdiwindow);
//                mdi->m_funcitonsession[i] = newmdiwindow;
//                delete m_mdiwindow;
//                QList<QWidget*> mm = mdi->subWidgetList;
            }

////            ui->tabWidget->setTabEnabled(0,true);
//            ui->tabWidget->setCurrentIndex(0);
////            ui->tabWidget->setTabEnabled(0,false);
//            ui->tabWidget->setCurrentIndex(index);

        });

//    connect(dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget()),&MyMdiArea::subWindowActivated,this,[=](QMdiSubWindow* m_mdiwindow)
//        {
////            auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());
////            auto m_mdiwindow = dynamic_cast<QMdiSubWindow*> (mdi->activeSubWindow());
//            if (!dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget())->subWindowList().isEmpty()&&m_mdiwindow!=nullptr)
//            {
//                Qt::WindowFlags m_flags = windowFlags();
//                m_mdiwindow->setWindowFlags(m_flags | Qt::WindowStaysOnTopHint);
//                m_mdiwindow->show();
//                dynamic_cast<QMdiSubWindow*>(m_mdiwindow)->widget()->show();
//            }

//        });


    //样式表，设置tab宽度间隔
    ui->tabWidget->tabBar()->setStyleSheet("QTabBar::tab { color: black; "
                                           "background-color: grey;"
                                           "height: 30; width: 100; "
                                           "border:2px solid #333333;"
                                           "border-radius:5px;"
                                           " margin-right: 3px; }");

    //增加默认页，否则界面有拖影
    QWidget *tempw = new QWidget;
    QMdiSubWindow *tempsub = m_mdiArea->addSubWindow(tempw);
//    auto mdi=dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());
//    if(!mdi->subWidgetList.contains(tempsub))
//    {
//        mdi->subWidgetList.append(tempsub);
//        mdi->m_funcitonsession.append(tempsub);
//    }
    tempsub->show();
    tempsub->hide();

    ui->stackedWidget->setCurrentIndex(0);

    //开启接收数据的线程
    m_canRecvThread = new CanReceiveThread(this);
    m_canRecvThread->start(QThread::HighPriority);
    connect(m_canRecvThread,&CanReceiveThread::recvNewMsg,&AppSingleton<CanObject>::instance(),&CanObject::onRecvNewMsg,Qt::QueuedConnection);
    ui->stackedWidget->setCurrentIndex(0);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&MainWindow::getCANnum);
    ui->tabWidget->setTabsClosable(true);
    connect(ui->tabWidget, SIGNAL(tabCloseRequested(int)), this, SLOT(closeTab(int)));

//    QObject::connect(dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget()), &MyMdiArea::subWindowActivated, this, &MainWindow::subWindowAct);

}


//void MainWindow::subWindowAct(QMdiSubWindow* subWindow)
//{
//    if (subWindow)
//    {
//        subWindow->activateWindow();
////        dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget())->setActiveSubWindow(subWindow);

////        dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget())->setViewMode(QMdiArea::SubWindowView);

//        subWindow->setWindowFlags(dynamic_cast<QMdiSubWindow *>(subWindow)->windowFlags()| Qt::Dialog);
////        subWindow->showNormal();
//        int a = QMdiArea::ActivationHistoryOrder;
//    }
//}
void MainWindow::closeTab(const int& index)
{
    if (index == -1 || index == 0) {
        return;
    }

    QWidget* tabItem = ui->tabWidget->widget(index);
    // Removes the tab at position index from this stack of widgets.
    // The page widget itself is not deleted.
    ui->tabWidget->removeTab(index);

//    delete(tabItem);
//    tabItem = nullptr;
}

MainWindow::~MainWindow()
{
    delete ui;
    if(m_canRecvThread)
    {
        m_canRecvThread->stopReceive();
        m_canRecvThread->wait();
    }
}

void MainWindow::on_m_addPagebtn_clicked()
{
    QWidget *tempw = new QWidget;
    QMdiSubWindow *tempsub = m_mdiArea->addSubWindow(tempw);
    tempsub->show();
    tempsub->hide();
    curTabIndex += 1;
    MyMdiArea *m_temp= new MyMdiArea();
//    m_mdiArea = m_temp;

    bool isOK;
    QString tempName = QInputDialog::getText(NULL, "Input Dialog",
                                                "Please input your name",
                                                QLineEdit::Normal,
                                                "your comment",
                                                &isOK,
                                                Qt::WindowFlags(0),
                                                Qt::ImhHiddenText);

    if (!isOK)
    {
        return;
    }
    ui->tabWidget->addTab(m_temp,tempName);
    ui->tabWidget->setCurrentIndex(curTabIndex);

}

void MainWindow::onTopBtnsClicked(int idx)
{
    QPushButton *btn = static_cast<QPushButton*>(m_topBtnGroup->button(idx));
    QPoint leftbottom(0,btn->height());
    m_menuList.at(idx)->exec(btn->mapToGlobal(leftbottom));
}

void MainWindow::onLeftBtnsClicked(int idx)
{
    ui->stackedWidget->setCurrentIndex(idx);
}

void MainWindow::newTraceWindow()
{
    createWorkWidnow<TracePage>(this,m_mdiArea,m_traceMenu,ui->traceWBtn);
}

void MainWindow::newGraphicWindow()
{
    createWorkWidnow<GraphicPage>(this,m_mdiArea,m_graphicMenu,ui->graphicWBtn);
}

void MainWindow::newDataWindow()
{
    createWorkWidnow<DataWindow>(this,m_mdiArea,m_dataMenu,ui->dataWBtn);
}

void MainWindow::newBusLoadWindow()
{
    createWorkWidnow<BusLoadPage>(this,m_mdiArea,m_busLoadMenu,ui->busloadWBtn);
}

void MainWindow::newLogViewWindow()
{
    createWorkWidnow<LogViewWidget>(this,m_mdiArea,m_logViewMenu,ui->logviewWBtn);
}

void MainWindow::newCanSimWindow()
{
    createWorkWidnow<SimulationPage>(this,m_mdiArea,m_canSimMenu,ui->canWBtn);
}

//新建诊断会话
void MainWindow::newDiagsession()
{
    bool isOK;
    QString tempName = QInputDialog::getText(NULL, "Input Dialog",
                                                "Please input your name",
                                                QLineEdit::Normal,
                                                "your comment",
                                                &isOK,
                                                Qt::WindowFlags(0),
                                                Qt::ImhHiddenText);

    if (!isOK)
    {
        return;
    }
    m_diagNameNum +=1;

    auto m_mdiwindow = new QMdiSubWindow(dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget()));
    m_mdiwindow->setParent(dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget()));
    auto m_diag = new DiagnosticWindow(tempName,cannums);

    QString nname = "CAN3" ;
    wb_uint16_t m_len =1000;
    wbOpenChannel((wb_int8_t*)nname.toLatin1().data(),m_len);
//    connect(m_diag,&DiagnosticWindow::updaterecdata,m_diag,&DiagnosticWindow::updateline,Qt::QueuedConnection);
    m_udsResult = wbSetDoCanRecvDataCallBackObj((const wb_int8_t *)nname.toLatin1().data(),std::bind(&DiagnosticWindow::updatedata,m_diag,std::placeholders::_1,std::placeholders::_2));

    m_mdiwindow->setWidget(m_diag);

    m_mdiwindow->resize(1000,700);

    m_mdiwindow->show();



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
//            m_mdiwindow->mdiArea()->removeSubWindow(m_mdiwindow);

//            m_mdiwindow->setParent(temp_mdi);
            m_mdiwindow->setWidget(m_diag);
            temp_mdi->addSubWindow(m_mdiwindow);
            m_mdiwindow->show();
            m_mdiwindow->widget()->show();
            temp_mdi->activeSubWindow();

        }
        else
        {

//            m_mdiwindow->setWidget(m_diag);
            m_mdiwindow->show();
            m_mdiwindow->widget()->show();

        }
//        auto mdi=static_cast<MyMdiArea*>(ui->tabWidget->currentWidget());

        if(!temp_mdi->m_funcitonsession.contains(m_diag))
        {
            temp_mdi->subWidgetList.append(m_mdiwindow);
            temp_mdi->m_funcitonsession.append(m_diag);
        }

    });
    m_actmenu->addAction("delete",[=]()
    {
//        m_mdiwindow->setParent(dynamic_cast<MyMdiArea *>(ui->tabWidget->currentWidget()));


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
        delete m_diag;
        delete m_mdiwindow;
        m_diagMenu->removeAction(option);
    });

    ui->m_diagbtn->setMenu(m_diagMenu); //设置下拉菜单
}


//获取通道数
void MainWindow::getCANnum(int num)
{
    cannums = num;
}

void MainWindow::on_m_devbtn_clicked()
{
    if (m_devConfig == nullptr)
    {

        m_devConfig = new DeviceConfig(this,cannums);
        m_devConfig->setModal(false);
        ProjectObject &obj = AppSingleton<ProjectObject>::instance();
        connect(&obj,&ProjectObject::canNumChange,m_devConfig,&DeviceConfig::onUpdatecanChnList);
        m_devConfig->initAndShow();
    }
    else
    {
        m_devConfig->initAndShow();
    }
}

void MainWindow::on_m_interface_clicked()
{
    if (interfacepage == nullptr)
    {
        interfacepage = new InterfacePage(this);
        interfacepage->setModal(false);
//        m_interfacemdiwindow = new QMdiSubWindow(m_mdiArea);
//        m_interfacemdiwindow->setWidget(interfacepage);
        interfacepage->resize(400,300);
        //m_interfacemdiwindow->setParent()
        interfacepage->show();
    }
    else
    {
        interfacepage->show();
//        m_interfacemdiwindow->widget()->show();
    }

}

void MainWindow::on_mapping_clicked()
{
    if (mappingpage == nullptr)
    {
        mappingpage = new MappingPage(this);
        mappingpage->setModal(false);
        mappingpage->resize(600,300);
    }
    mappingpage->show();
}

void MainWindow::on_loaddatabase_clicked()
{
    if (databasepage == nullptr)
    {
        databasepage = new DatabasePage(this);
        databasepage->setModal(false);
        databasepage->resize(600,300);
    }
    databasepage->show();
}

MyMdiArea::MyMdiArea(QWidget *parent):QMdiArea(parent)
{

}

void MainWindow::on_cascadeSubWindow_clicked()
{
    MyMdiArea *mdi = dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());
    mdi->cascadeSubWindows();
}

void MainWindow::on_tileSubWindow_clicked()
{
    MyMdiArea *mdi = dynamic_cast<MyMdiArea*>(ui->tabWidget->currentWidget());
    mdi->tileSubWindows();
}

void MainWindow::on_actionMessage_Sender_triggered()
{
    m_msgsend = new MsgSenderDialog(this);
    m_msgsend->show();
}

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


void MainWindow::on_actionFirmware_Upgrade_triggered()
{
    //待开发
}

void MainWindow::on_actionReboot_Device_triggered()
{
    //下位机已有指令待开发


//	if (!currentProject->getHwReady()) {
//		QMessageBox::warning(NULL,
//				tr("Warning"),
//				tr("The device has not been connected."),
//				QMessageBox::Cancel,
//				QMessageBox::Cancel);
//		return;
//	}

//	int ret = QMessageBox::warning(NULL,
//			tr("Warning"),
//			tr("Reset device will cause all data which has not been saved lost, are you sure?"),
//			QMessageBox::Yes | QMessageBox::No| QMessageBox::Cancel,
//			QMessageBox::Cancel);

//	switch(ret) {
//		case(QMessageBox::Yes):
//			{
//				m_isCmdResponseTimeout = false;
//				m_isCmdGotResponse = false;
//				QByteArray raw = XCmdFrame::buildCfgCmdReset();
//				currentProject->sendMsgRaw(raw);

//				QTimer::singleShot(2000, this, [=](){
//						m_isCmdResponseTimeout = true;
//						if (!m_isCmdGotResponse) {
//						QMessageBox::information(this, "Information",
//								"There is no response from the device, maybe you connect with one which doesn't support reset command.");
//						}
//						});
//				break;
//			}
//		case(QMessageBox::No):
//			break;

//		default:
//			break;
//	}
}
