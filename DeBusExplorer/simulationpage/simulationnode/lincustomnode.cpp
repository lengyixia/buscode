#include "lincustomnode.h"
#include "linconfigurationwidget.h"
#include "devicelinkmanager.h"
#include "Debus_LIN.h"

LinCustomNode::LinCustomNode(const QString &chnName,QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName("Custom");
}

LinCustomNode::~LinCustomNode()
{
    if(m_nodeConfigureWidget)
        delete m_nodeConfigureWidget;
    qDeleteAll(m_linperiodicMsgs);
    /// @date: 2024.09.03 change by mahg
    /// @brief:删除完后要清空此列表，不然在m_nodeConfigureWidget析构中又删除一次，导致崩溃
    m_linperiodicMsgs.clear();
}

QStringList LinCustomNode::getMessageData()
{
    QStringList msgList;
    for(int i =0;i<m_linperiodicMsgs.size();++i)
    {
        msgList << m_linperiodicMsgs[i]->toString();
    }
    return msgList;
}

void LinCustomNode::setMessageDatas(const QStringList &list)
{
    for(int i =0;i<list.size();++i)
    {
        LinPeriodicMessage *linMsg = new LinPeriodicMessage(false);
        linMsg->setFromString(list[i]);
        m_linperiodicMsgs.append(linMsg);
    }
}

void LinCustomNode::setActive(bool b)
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

void LinCustomNode::onLeftButtonDoubleClicked()
{
    if(!m_nodeConfigureWidget)
    {
        m_nodeConfigureWidget = new LinConfigurationWidget(Channel(LIN,m_chnName),m_linperiodicMsgs,active,false,true,this);
        m_nodeConfigureWidget->setWindowFlags(m_nodeConfigureWidget->windowFlags() | Qt::Dialog);
        m_nodeConfigureWidget->resize(1000,700);
        m_nodeConfigureWidget->setWindowTitle(this->getName());
    }
    m_nodeConfigureWidget->showNormal();
}

void LinCustomNode::setActiveState(bool active)
{
   setActive(active);
}
