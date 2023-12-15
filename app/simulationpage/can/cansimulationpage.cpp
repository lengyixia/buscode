#include "cansimulationpage.h"
#include "netwrokdisplaytree.h"
#include "simulationarea.h"
#include "projectobject.h"

#include <QSplitter>
#include <QStackedWidget>
#include <QVBoxLayout>

CanSimulationPage::CanSimulationPage(QWidget *parent)
    : QWidget(parent)
{
    QSplitter *splitter = new QSplitter(this);
    splitter->setOrientation(Qt::Horizontal);
    splitter->setHandleWidth(2);

    NetWrokDisplayTree *displayTree = new NetWrokDisplayTree(Channel::CanChannel,this);
    displayTree->setMinimumWidth(100);
    splitter->addWidget(displayTree);
    splitter->setCollapsible(0,false);
    m_stackedWidget = new QStackedWidget(this);
    splitter->addWidget(m_stackedWidget);

    QVBoxLayout *vLayout = new QVBoxLayout(this);
    vLayout->setSpacing(0);
    vLayout->setContentsMargins(0,0,0,0);
    vLayout->addWidget(splitter);

    connect(displayTree,&NetWrokDisplayTree::customItemClicked,this,&CanSimulationPage::onCustomItemClicked);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&CanSimulationPage::onCanNumChange);

    onCanNumChange(obj.getChannelNum(Channel::CanChannel));
}

void CanSimulationPage::onCustomItemClicked(int row)
{
    m_stackedWidget->setCurrentIndex(row);
}

void CanSimulationPage::onCanNumChange(int num)
{
    int count = m_canSimulationPages.size();
    if(count<=num)
    {
        for(int i =count;i<num;++i)
        {
            Channel chn(Channel::CanChannel,QString("CAN-%1").arg(i+1));
            SimulationArea *area = new SimulationArea(chn);
            m_canSimulationPages.push_back(area);
            m_stackedWidget->addWidget(area);
        }
    }
    else
    {
        while(m_canSimulationPages.size() != num)
        {
            SimulationArea *area = m_canSimulationPages.last();
            m_canSimulationPages.removeLast();
            m_stackedWidget->removeWidget(area);
            area->deleteLater();
        }
    }
}
