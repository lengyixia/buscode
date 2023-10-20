#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QButtonGroup>

#include "configurepage.h"
#include "monitorpage.h"
#include "simulationpage.h"
#include "diagnosispage.h"
#include "projectobject.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //初始化各个界面
    ConfigurePage *configurepage = new ConfigurePage;
    MonitorPage *monitorpage = new MonitorPage;
    SimulationPage *simulationpage = new SimulationPage;
    DiagnosisPage *diagnosisPage = new DiagnosisPage;

    ui->stackedWidget->addWidget(configurepage);
    ui->stackedWidget->addWidget(monitorpage);
    ui->stackedWidget->addWidget(simulationpage);
    ui->stackedWidget->addWidget(diagnosisPage);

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

