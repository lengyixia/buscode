#include "simulationpage.h"
#include "netwrokdisplaytree.h"
#include "simulationarea.h"
#include "projectobject.h"

#include <QSplitter>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QToolButton>
#include <QLayoutItem>
#include <QSpacerItem>
#include "addecudialog.h"
#include <QMessageBox>

SimulationPage::SimulationPage(ChannelType type, QWidget *parent)
    : QWidget(parent)
    , m_chnType(type)
{
    QSplitter *splitter = new QSplitter(this);
    splitter->setOrientation(Qt::Horizontal);
    splitter->setHandleWidth(2);

    QWidget *buttonWidget = new QWidget(this);
    QVBoxLayout *vboxLayout = new QVBoxLayout();
    buttonWidget->setLayout(vboxLayout);
    QHBoxLayout *hboxLayout = new QHBoxLayout();
    QToolButton *toolbuttonAdd = new QToolButton();
    toolbuttonAdd->setIcon(QIcon(":/resource/images/monitorpage/addSignal.png"));
    connect(toolbuttonAdd, &QToolButton::clicked, this, [=](){
        AddECUDialog dialog(m_chnType);
        QString channelName = dialog.getChannelName();
        if (channelName.isEmpty())
            return;
        if (m_chnSet.contains(channelName))
        {
            QMessageBox::warning(this, tr("Warning"), tr("ECU Widget is already existing."));
            return;
        }
        m_chnSet.insert(channelName);
        Channel chn(m_chnType, channelName);
        p_displayTree->addChannelItem(channelName);
        SimulationArea *area = new SimulationArea(chn);
        m_simulationPages.push_back(area);
        m_stackedWidget->addWidget(area);
    });
    QToolButton *toolbuttonDel = new QToolButton();
    toolbuttonDel->setIcon(QIcon(":/resource/images/monitorpage/deleteSignal.png"));
    connect(toolbuttonDel, &QToolButton::clicked, this, [=](){
        if (p_displayTree->currentIndex().data(Qt::UserRole + 1).toUInt() != 1)
            return;
        int row = p_displayTree->currentIndex().row();
        QString channelName = p_displayTree->currentIndex().data().toString();
        auto simulationwidget = m_simulationPages.at(row);
        m_stackedWidget->removeWidget(simulationwidget);
        delete simulationwidget;
        m_simulationPages.removeAt(row);
        m_chnSet.remove(channelName);
        p_displayTree->removeChannelItem(channelName);
    });
    QToolButton *toolbuttonDelAll = new QToolButton();
    toolbuttonDelAll->setIcon(QIcon(":/resource/images/monitorpage/deleteAllSignal.png"));
    connect(toolbuttonDelAll, &QToolButton::clicked, this, [=](){
        auto simulationPages = getAllSimulationPages();
        for (const auto &simulationPage: simulationPages)
        {
            m_stackedWidget->removeWidget(simulationPage);
            delete simulationPage;
        }
        m_simulationPages.clear();
        m_chnSet.clear();
        p_displayTree->clearChannelItem();
    });
    hboxLayout->addWidget(toolbuttonAdd);
    hboxLayout->addWidget(toolbuttonDel);
    hboxLayout->addWidget(toolbuttonDelAll);
    hboxLayout->addItem(new QSpacerItem(10, 10, QSizePolicy::Expanding));
    vboxLayout->addLayout(hboxLayout);

    p_displayTree = new NetWrokDisplayTree(m_chnType);
    vboxLayout->addWidget(p_displayTree);
    p_displayTree->setMinimumWidth(100);
    splitter->addWidget(buttonWidget);
    splitter->setCollapsible(0,false);

    m_stackedWidget = new QStackedWidget(this);
    splitter->addWidget(m_stackedWidget);
    splitter->setSizes({150, 100000});
    QVBoxLayout *vLayout = new QVBoxLayout(this);
    vLayout->setSpacing(0);
    vLayout->setContentsMargins(0,0,0,0);
    vLayout->addWidget(splitter);

    connect(p_displayTree,&NetWrokDisplayTree::customItemClicked,this,&SimulationPage::onCustomItemClicked);

//    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
//    if(m_chnType == CAN)
//    {
//        connect(&obj,&ProjectObject::canNumChange,this,&SimulationPage::onChannelNumChange);
//    }
//    else if(m_chnType == LIN)
//    {
//        connect(&obj,&ProjectObject::linNumChange,this,&SimulationPage::onChannelNumChange);
//    }
//    else if(m_chnType == FLEXRAY)
//    {
//        connect(&obj,&ProjectObject::fxrNumChange,this,&SimulationPage::onChannelNumChange);
//    }
//    else
//    {
//        Q_ASSERT(false);
//    }
//    onChannelNumChange(obj.getChannelNum(m_chnType));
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

SimulationArea* SimulationPage::addSimulationArea(const QString &channelName)
{
    if (channelName.isEmpty())
        return nullptr;
    if (m_chnSet.contains(channelName))
    {
        QMessageBox::warning(this, tr("Warning"), tr("ECU Widget is already existing."));
        return nullptr;
    }
    m_chnSet.insert(channelName);
    Channel chn(m_chnType, channelName);
    p_displayTree->addChannelItem(channelName);
    SimulationArea *area = new SimulationArea(chn);
    m_simulationPages.push_back(area);
    m_stackedWidget->addWidget(area);
    return area;
}
