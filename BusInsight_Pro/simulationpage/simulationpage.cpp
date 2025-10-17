#include "simulationpage.h"
#include "netwrokdisplaytree.h"
#include "simulationarea.h"
#include "projectobject.h"

#include <QSplitter>
#include <QStackedWidget>
#include <QVBoxLayout>

SimulationPage::SimulationPage(Channel::ChannelType type,QWidget *parent)
    : QWidget(parent)
    , m_chnType(type)
{
    QSplitter *splitter = new QSplitter(this);
    splitter->setOrientation(Qt::Horizontal);
    splitter->setHandleWidth(2);

    NetWrokDisplayTree *displayTree = new NetWrokDisplayTree(m_chnType,this);
    displayTree->setMinimumWidth(100);
    splitter->addWidget(displayTree);
    splitter->setCollapsible(0,false);
    m_stackedWidget = new QStackedWidget(this);
    splitter->addWidget(m_stackedWidget);

    QVBoxLayout *vLayout = new QVBoxLayout(this);
    vLayout->setSpacing(0);
    vLayout->setContentsMargins(0,0,0,0);
    vLayout->addWidget(splitter);

    connect(displayTree,&NetWrokDisplayTree::customItemClicked,this,&SimulationPage::onCustomItemClicked);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    if(m_chnType == Channel::CanChannel)
    {
        connect(&obj,&ProjectObject::canNumChange,this,&SimulationPage::onChannelNumChange);
    }
    else if(m_chnType == Channel::LinChannel)
    {
        connect(&obj,&ProjectObject::linNumChange,this,&SimulationPage::onChannelNumChange);
    }
    else if(m_chnType == Channel::FxrChannel)
    {
        connect(&obj,&ProjectObject::fxrNumChange,this,&SimulationPage::onChannelNumChange);
    }
    else
    {
        Q_ASSERT(false);
    }
    onChannelNumChange(obj.getChannelNum(m_chnType));
}

void SimulationPage::onCustomItemClicked(int row)
{
    m_stackedWidget->setCurrentIndex(row);
}

void SimulationPage::onChannelNumChange(int num)
{
    int count = m_simulationPages.size();
    if(count<=num)
    {
        for(int i =count;i<num;++i)
        {
            Channel chn(m_chnType,QString("%1-%2").arg(Channel::getStrByType(m_chnType)).arg(i+1));
            SimulationArea *area = new SimulationArea(chn);
            m_simulationPages.push_back(area);
            m_stackedWidget->addWidget(area);
        }
    }
    else
    {
        while(m_simulationPages.size() != num)
        {
            SimulationArea *area = m_simulationPages.last();
            m_simulationPages.removeLast();
            m_stackedWidget->removeWidget(area);
            area->deleteLater();
        }
    }
}

QString SimulationPage::addNewNodeFromDb(const QString &channelName, const QString &nodeNameInDb,const QString &linNodeType)
{
    for(auto simulationArea:m_simulationPages)
    {
        if(simulationArea->getChannelName()==channelName)
        {
            return simulationArea->addNodeFromDb(nodeNameInDb,linNodeType);
        }
    }
    return QString{"There no channel named %1 in %2."}.arg(channelName).arg(this->windowTitle());
}
