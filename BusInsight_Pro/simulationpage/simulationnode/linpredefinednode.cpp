#include "linpredefinednode.h"
#include "databasemanager.h"
#include "linconfigurationwidget.h"
#include "lintransmitter.h"

LinPredefinedNode::LinPredefinedNode(const QString &chnName, const QString &dbNodeName, QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName(dbNodeName);
    if(!dbNodeName.isEmpty()) addPeriodicMessageFromDb(dbNodeName);
}

LinPredefinedNode::~LinPredefinedNode()
{
    qDeleteAll(m_linperiodicMsgs);
}

void LinPredefinedNode::addPeriodicMessageFromDb(const QString &dbNodeName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(m_chnName);
    QList<quint32> idList = DataBaseManager::getIdByDbNodeName(network,dbNodeName);

    for(const auto &id : idList)
    {
        LinPeriodicMessage *lpm = new LinPeriodicMessage(false);
        lpm->setDataFromDb(m_chnName,id);
        lpm->configureSlaveMessage();
        m_linperiodicMsgs.push_back(lpm);
    }
}

void LinPredefinedNode::onLeftButtonDoubleClicked()
{
    if(!m_nodeConfigureWidget)
    {
        m_nodeConfigureWidget = new LinConfigurationWidget(Channel(Channel::LinChannel,m_chnName),m_linperiodicMsgs,false,this);
        m_nodeConfigureWidget->setWindowFlags(m_nodeConfigureWidget->windowFlags() | Qt::Dialog);
        m_nodeConfigureWidget->resize(1000,700);
    }
    m_nodeConfigureWidget->setWindowTitle(this->getName());
    m_nodeConfigureWidget->close(); //为了双击出现
    m_nodeConfigureWidget->show();
}

void LinPredefinedNode::setActiveState(bool active)
{
    if(!m_nodeConfigureWidget)
    {
        m_nodeConfigureWidget = new LinConfigurationWidget(Channel(Channel::LinChannel,m_chnName),m_linperiodicMsgs,false,this);
        m_nodeConfigureWidget->setWindowFlags(m_nodeConfigureWidget->windowFlags() | Qt::Dialog);
        m_nodeConfigureWidget->resize(1000,700);
    }
    m_nodeConfigureWidget->setWindowTitle(this->getName());
    m_nodeConfigureWidget->close();
    m_nodeConfigureWidget->setActive(active);
}
