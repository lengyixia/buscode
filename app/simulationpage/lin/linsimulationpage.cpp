#include "linsimulationpage.h"
#include "netwrokdisplaytree.h"
#include "simulationarea.h"
#include "projectobject.h"

#include <QSplitter>
#include <QStackedWidget>
#include <QVBoxLayout>

LinSimulationPage::LinSimulationPage(QWidget *parent)
    : QWidget(parent)
{
    QSplitter *splitter = new QSplitter(this);
    splitter->setOrientation(Qt::Horizontal);
    splitter->setHandleWidth(2);

    NetWrokDisplayTree *displayTree = new NetWrokDisplayTree(Channel::LinChannel,this);
    displayTree->setMinimumWidth(100);
    splitter->addWidget(displayTree);
    splitter->setCollapsible(0,false);
    m_stackedWidget = new QStackedWidget(this);
    splitter->addWidget(m_stackedWidget);

    QVBoxLayout *vLayout = new QVBoxLayout(this);
    vLayout->setSpacing(0);
    vLayout->setContentsMargins(0,0,0,0);
    vLayout->addWidget(splitter);

    connect(displayTree,&NetWrokDisplayTree::customItemClicked,this,&LinSimulationPage::onCustomItemClicked);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::linNumChange,this,&LinSimulationPage::onLinNumChange);

    onLinNumChange(obj.getChannelNum(Channel::LinChannel));
}

void LinSimulationPage::onCustomItemClicked(int row)
{
    m_stackedWidget->setCurrentIndex(row);
}

void LinSimulationPage::onLinNumChange(int num)
{
    int count = m_linSimulationPages.size();
    if(count<=num)
    {
        for(int i =count;i<num;++i)
        {
            Channel chn(Channel::LinChannel,QString("LIN-%1").arg(i+1));
            SimulationArea *area = new SimulationArea(chn);
            m_linSimulationPages.push_back(area);
            m_stackedWidget->addWidget(area);
        }
    }
    else
    {
        while(m_linSimulationPages.size() != num)
        {
            SimulationArea *area = m_linSimulationPages.last();
            m_linSimulationPages.removeLast();
            m_stackedWidget->removeWidget(area);
            area->deleteLater();
        }
    }
}
