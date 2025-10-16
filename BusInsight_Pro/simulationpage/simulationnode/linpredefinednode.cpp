#include "linpredefinednode.h"
#include "databasemanager.h"
#include "linconfigurationwidget.h"
#include "lintransmitter.h"
#include "arxmllib.h"
#include "arxmlhandle.h"

LinPredefinedNode::LinPredefinedNode(const QString &chnName, const QString &dbNodeName, QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName(dbNodeName);
    if(!dbNodeName.isEmpty()) addPeriodicMessageFromDb(dbNodeName);

    m_nodeConfigureWidget = new LinConfigurationWidget(Channel(Channel::LinChannel,m_chnName),m_linperiodicMsgs,false,false,this);
    m_nodeConfigureWidget->setWindowFlags(m_nodeConfigureWidget->windowFlags() | Qt::Dialog);
    m_nodeConfigureWidget->resize(1000,700);
    m_nodeConfigureWidget->setWindowTitle(this->getName());
    m_nodeConfigureWidget->startAll();
}

LinPredefinedNode::~LinPredefinedNode()
{
    qDeleteAll(m_linperiodicMsgs);
    /// @date: 2024.09.03 change by mahg
    /// @brief:删除完后要清空此列表，不然在m_nodeConfigureWidget析构中又删除一次，导致崩溃
    m_linperiodicMsgs.clear();
}

QStringList LinPredefinedNode::getMessageData()
{
    QStringList msgList;
    for(int i=0;i<m_linperiodicMsgs.size();++i)
    {
        msgList << m_linperiodicMsgs[i]->toString();
    }
    return msgList;
}

void LinPredefinedNode::setMessageDatas(const QStringList &list)
{
    for(int i =0;i<list.size();++i)
    {
        LinPeriodicMessage *linMsg = new LinPeriodicMessage(false);
        linMsg->setFromString(list[i]);
        m_linperiodicMsgs.append(linMsg);
    }
}

void LinPredefinedNode::addPeriodicMessageFromDb(const QString &dbNodeName)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::LinChannel,m_chnName));
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getLinArxmlLib(m_chnName);
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return;
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        auto idList=arxmlHandle->getLinIdByDbNodeName(dbNodeName.toUtf8().data());

        for(const auto &id : idList)
        {
            LinPeriodicMessage *lpm = new LinPeriodicMessage(false);
            lpm->setDataFromDb(m_chnName,id);
            m_linperiodicMsgs.push_back(lpm);
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(m_chnName);
        QList<quint32> idList = DataBaseManager::getIdByDbNodeName(network,dbNodeName);

        for(const auto &id : idList)
        {
            LinPeriodicMessage *lpm = new LinPeriodicMessage(false);
            lpm->setDataFromDb(m_chnName,id);
            m_linperiodicMsgs.push_back(lpm);
        }
    }
}

void LinPredefinedNode::setNodeConfigureWidgetName(const QString &name)
{
    m_nodeConfigureWidget->setWindowTitle(name);
}

void LinPredefinedNode::onLeftButtonDoubleClicked()
{
    m_nodeConfigureWidget->close();
    m_nodeConfigureWidget->show();
}

void LinPredefinedNode::setActiveState(bool active)
{
    m_nodeConfigureWidget->setActive(active);
}
