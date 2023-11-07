#include "simulationpage.h"
#include "ui_simulationpage.h"
#include "netwrokdisplaytree.h"
#include "simulationarea.h"
#include "projectobject.h"

SimulationPage::SimulationPage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SimulationPage)
{
    ui->setupUi(this);

    m_netWorkDisplayTree = new NetWrokDisplayTree(this);
    ui->horizontalLayout->addWidget(m_netWorkDisplayTree);

    connect(m_netWorkDisplayTree,&NetWrokDisplayTree::customItemClicked,this,&SimulationPage::onCustomItemClicked);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&SimulationPage::onCanNumChange);

    //初始化数量
    onCanNumChange(obj.getChannelNum(Channel::CanChannel));
}

SimulationPage::~SimulationPage()
{
    delete ui;
}

void SimulationPage::onCustomItemClicked(Channel::ChannelType type, int row)
{
    if(type==Channel::CanChannel)
    {
        ui->stackedWidget->setCurrentWidget(m_canSimulationPages.at(row));
    }
}

void SimulationPage::onCanNumChange(int num)
{
    int count = m_canSimulationPages.size();
    if(count<=num)
    {
        for(int i =count;i<num;++i)
        {
            Channel chn(Channel::CanChannel,QString("CAN-%1").arg(i+1));
            SimulationArea *area = new SimulationArea(chn);
            m_canSimulationPages.push_back(area);
            ui->stackedWidget->addWidget(area);
        }
    }
    else
    {
        while(m_canSimulationPages.size() != num)
        {
            SimulationArea *area = m_canSimulationPages.last();
            m_canSimulationPages.removeLast();
            ui->stackedWidget->removeWidget(area);
            area->deleteLater();
        }
    }
}

void SimulationPage::on_showOrHideBtn_clicked()
{
    if(ui->showOrHideBtn->text()=="隐藏列表")
    {
        m_netWorkDisplayTree->setFixedWidth(0);
        ui->showOrHideBtn->setText("显示列表");
    }
    else
    {
        m_netWorkDisplayTree->setFixedWidth(200);
        ui->showOrHideBtn->setText("隐藏列表");
    }
}

void SimulationPage::on_startBtn_clicked()
{
    AppSingleton<ProjectObject>::instance().setRunning(true);
}

void SimulationPage::on_stopBtn_clicked()
{
    AppSingleton<ProjectObject>::instance().setRunning(false);
}
