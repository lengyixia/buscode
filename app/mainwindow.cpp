#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QButtonGroup>

#include "projectobject.h"
#include "canreceivethread.h"
#include "configurepage.h"
#include "monitorpage.h"
#include "simulationpage.h"
#include "diagnosispage.h"
#include "datapage.h"
#include "tracepage.h"
#include "datawindow.h"
#include "simulationpage.h"
#include "busloadpage.h"
#include "graphicpage.h"
#include "canobject.h"

#include "wizbus_docan.h"
#include "wizbus_basic.h"
#include "wizbus_basic_c++.h"

#include <QInputDialog>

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
void createWorkWidnow(QWidget *parent,QMdiArea *area,QMenu *menu,QToolButton *btn)
{
    QString name = QInputDialog::getText(parent,"Input Dialog","Please input Window name");
    if(name.isEmpty()) return;

    QMdiSubWindow *sub = new QMdiSubWindow;
    sub->setWindowTitle(name);
    sub->setWidget(new T);
    area->addSubWindow(sub);

    menu->addAction(name,[=](){
        sub->show();
        sub->widget()->show();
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
    ui->stackedWidget->addWidget(new DataPage);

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
    m_topBtnGroup->addButton(ui->projectBtn,0);
    m_topBtnGroup->addButton(ui->databaseBtn,1);
    m_topBtnGroup->addButton(ui->toolBtn,2);
    m_topBtnGroup->addButton(ui->languageBtn,3);
    m_topBtnGroup->addButton(ui->helpBtn,4);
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

    m_mdiArea = ui->mdiArea;
    QWidget *tempw = new QWidget;
    QMdiSubWindow *tempsub = m_mdiArea->addSubWindow(tempw);
    tempsub->show();
    tempsub->hide();

    /*InterfacePage **/interfacepage = new InterfacePage;
    /*MappingPage **/mappingpage = new MappingPage;
    /*DatabasePage **/databasepage = new DatabasePage;

    ui->stackedWidget->setCurrentIndex(0);

    //开启接收数据的线程
    m_canRecvThread = new CanReceiveThread(this);
    m_canRecvThread->start(QThread::HighPriority);
    connect(m_canRecvThread,&CanReceiveThread::recvNewMsg,&AppSingleton<CanObject>::instance(),&CanObject::onRecvNewMsg,Qt::QueuedConnection);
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
    createWorkWidnow<TracePage>(this,ui->mdiArea,m_traceMenu,ui->traceWBtn);
}

void MainWindow::newGraphicWindow()
{
    createWorkWidnow<GraphicPage>(this,ui->mdiArea,m_graphicMenu,ui->graphicWBtn);
}

void MainWindow::newDataWindow()
{
    createWorkWidnow<DataWindow>(this,ui->mdiArea,m_dataMenu,ui->dataWBtn);
}

void MainWindow::newBusLoadWindow()
{
    createWorkWidnow<BusLoadPage>(this,ui->mdiArea,m_busLoadMenu,ui->busloadWBtn);
}

void MainWindow::newLogViewWindow()
{
    createWorkWidnow<DataPage>(this,ui->mdiArea,m_logViewMenu,ui->logviewWBtn);
}

void MainWindow::newCanSimWindow()
{
    createWorkWidnow<SimulationPage>(this,ui->mdiArea,m_canSimMenu,ui->canWBtn);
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
//    QString tempName = "CAN3" ;
    m_diagNameNum +=1;

    auto m_mdiwindow = new QMdiSubWindow(m_mdiArea);

    auto m_diag = new DiagnosticWindow(tempName);

    QString nname = "CAN3" ;
    wb_uint16_t m_len =1000;
    wbOpenChannel((wb_int8_t*)nname.toLatin1().data(),m_len);
//    connect(m_diag,&DiagnosticWindow::updaterecdata,m_diag,&DiagnosticWindow::updateline,Qt::QueuedConnection);
    m_udsResult = wbSetDoCanRecvDataCallBackObj((const wb_int8_t *)nname.toLatin1().data(),std::bind(&DiagnosticWindow::updatedata,m_diag,std::placeholders::_1,std::placeholders::_2));

    m_mdiwindow->setWidget(m_diag);
    m_mdiwindow->resize(1000,700);

    m_mdiwindow->show();

    m_diagMenu->addAction(tempName,[=](){
        m_mdiwindow->show();
        m_mdiwindow->widget()->show();
    });

    ui->m_diagbtn->setMenu(m_diagMenu); //设置下拉菜单
}


void MainWindow::on_m_devbtn_clicked()
{
    if (m_devConfig == nullptr)
    {

        m_devConfig = new DeviceConfig(0,cannums);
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
//        InterfacePage *interfacepage = new InterfacePage;
        interfacepage->show();
    }
    else
    {
        interfacepage->show();
    }



}

void MainWindow::on_mapping_clicked()
{
    if (mappingpage == nullptr)
    {
//        MappingPage *mappingpage = new MappingPage;
        mappingpage->show();
    }
    else
    {
        mappingpage->show();
    }

}

void MainWindow::on_loaddatabase_clicked()
{
    if (databasepage == nullptr)
    {
//        DatabasePage *databasepage = new DatabasePage;
        databasepage->show();
    }
    else
    {
        databasepage->show();
    }

}
