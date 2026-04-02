#include "linpredefinednode.h"
#include "databasemanager.h"
#include "linconfigurationwidget.h"
#include "lintransmitter.h"
#include "autosararxmllib.h"
#include "AutosarArxmlHandle.h"
#include "devicelinkmanager.h"
#include "Debus_LIN.h"

LinPredefinedNode::LinPredefinedNode(const QString &chnName, const QString &dbNodeName, QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName(dbNodeName);
    if(!dbNodeName.isEmpty()) addPeriodicMessageFromDb(dbNodeName);

    for(int i=0;i<m_linperiodicMsgs.size();++i)
    {
        m_linperiodicMsgs[i]->setEnable(true);
    }
}

LinPredefinedNode::~LinPredefinedNode()
{
    if(m_nodeConfigureWidget)
        delete m_nodeConfigureWidget;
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
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(LIN,m_chnName));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getLinAutosarArxmlHandle(m_chnName);
        if(!AutosarArxmlHandle)
            return;
        auto idList=AutosarArxmlHandle->getLinIdByDbNodeName(dbNodeName.toUtf8().data());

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

        for(const auto &id : std::as_const(idList))
        {
            LinPeriodicMessage *lpm = new LinPeriodicMessage(false);
            lpm->setDataFromDb(m_chnName,id);
            m_linperiodicMsgs.push_back(lpm);
        }
    }
}

void LinPredefinedNode::setActive(bool b)
{
    active = active;
    QString realName = AppSingleton<DeviceLinkManager>::instance().getRealName(m_chnName);
    if(realName.isEmpty()) return;
    if(!active)
    {
        for(int i=0;i < m_linperiodicMsgs.size();++i)
        {
            int ret = ClearLinSlaveData(realName.toLatin1().data(),m_linperiodicMsgs[i]->getId());
        }
    }
    else
    {
        for(int i=0;i < m_linperiodicMsgs.size();++i)
        {
            int ret = 0;
            ret = SetLinSlaveData(realName.toLatin1().data(),
                                  m_linperiodicMsgs[i]->getId(),
                                  (c_uint8_t *)m_linperiodicMsgs[i]->getMessage().data(),
                                  m_linperiodicMsgs[i]->getMessageLen(),1);
            ret = EnableLinSlaveData(realName.toLatin1().data(),
                                     m_linperiodicMsgs[i]->getId(),
                                     1);
        }
    }
}

void LinPredefinedNode::onLeftButtonDoubleClicked()
{
    if(!m_nodeConfigureWidget)
    {
        m_nodeConfigureWidget = new LinConfigurationWidget(Channel(LIN,m_chnName),m_linperiodicMsgs,active,false,false,this);
        m_nodeConfigureWidget->setWindowFlags(m_nodeConfigureWidget->windowFlags() | Qt::Dialog);
        m_nodeConfigureWidget->resize(1000,700);
        m_nodeConfigureWidget->setWindowTitle(this->getName());
    }
    m_nodeConfigureWidget->showNormal();
}

void LinPredefinedNode::setActiveState(bool active)
{
    setActive(active);
}
