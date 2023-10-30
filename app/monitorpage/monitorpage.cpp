#include "monitorpage.h"
#include "ui_monitorpage.h"
#include <QButtonGroup>
#include "tracepage.h"
#include "busloadpage.h"

MonitorPage::MonitorPage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MonitorPage)
{
    ui->setupUi(this);

    //初始化按钮组
    m_topBtnGroup = new QButtonGroup(this);
    m_topBtnGroup->addButton(ui->traceBtn,0);
    m_topBtnGroup->addButton(ui->graphicBtn,1);
    m_topBtnGroup->addButton(ui->dataBtn,2);
    m_topBtnGroup->addButton(ui->loadBtn,3);
    connect(m_topBtnGroup,QOverload<int>::of(&QButtonGroup::buttonClicked),this,&MonitorPage::onTopBtnsClicked);

    //初始化子页面
    ui->stackedWidget->insertWidget(0,new TracePage);
    ui->stackedWidget->insertWidget(1,new QWidget);
    ui->stackedWidget->insertWidget(2,new QWidget);
    ui->stackedWidget->insertWidget(3,new BusLoadPage);
    ui->stackedWidget->setCurrentIndex(0);
}

MonitorPage::~MonitorPage()
{
    delete ui;
}

void MonitorPage::onTopBtnsClicked(int idx)
{
    ui->stackedWidget->setCurrentIndex(idx);
}
