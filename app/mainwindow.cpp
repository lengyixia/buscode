#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QButtonGroup>

#include "projectobject.h"
#include "configurepage.h"
#include "monitorpage.h"
#include "simulationpage.h"
#include "diagnosispage.h"
#include "datapage.h"

#include "wizbus_basic.h"
#include "wizbus_basic_c++.h"

#include <QInputDialog>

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

    m_mdiArea = ui->mdiArea;

    //增加默认页，否则界面有拖影
    QWidget *tempw = new QWidget;
    QMdiSubWindow *tempsub = m_mdiArea->addSubWindow(tempw);
    tempsub->show();
    tempsub->hide();

    ui->stackedWidget->setCurrentIndex(0);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&MainWindow::getCANnum);
}

MainWindow::~MainWindow()
{
    delete ui;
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

    auto m_mdiwindow = new QMdiSubWindow(m_mdiArea);

    auto m_diag = new DiagnosticWindow(tempName,cannums);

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
        interfacepage = new InterfacePage;
        m_interfacemdiwindow = new QMdiSubWindow(m_mdiArea);
        m_interfacemdiwindow->setWidget(interfacepage);
        m_interfacemdiwindow->resize(400,300);

        m_interfacemdiwindow->show();
    }
    else
    {
        m_interfacemdiwindow->show();
        m_interfacemdiwindow->widget()->show();
    }



}

void MainWindow::on_mapping_clicked()
{
    if (mappingpage == nullptr)
    {
        mappingpage = new MappingPage;

        m_mappingmdiwindow = new QMdiSubWindow(m_mdiArea);
        m_mappingmdiwindow->setWidget(mappingpage);
        m_mappingmdiwindow->resize(600,300);

        m_mappingmdiwindow->show();
    }
    else
    {
        m_mappingmdiwindow->show();
        m_mappingmdiwindow->widget()->show();
    }

}

void MainWindow::on_loaddatabase_clicked()
{
    if (databasepage == nullptr)
    {
        databasepage = new DatabasePage;
        m_loaddatamdiwindow= new QMdiSubWindow(m_mdiArea);
        m_loaddatamdiwindow->setWidget(databasepage);
        m_loaddatamdiwindow->resize(600,300);

        m_loaddatamdiwindow->show();
    }
    else
    {
        m_loaddatamdiwindow->show();
        m_loaddatamdiwindow->widget()->show();
    }

}
