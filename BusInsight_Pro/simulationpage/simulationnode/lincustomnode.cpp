#include "lincustomnode.h"
#include "linconfigurationwidget.h"

LinCustomNode::LinCustomNode(const QString &chnName,QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName("Custom");
    m_nodeConfigureWidget = new LinConfigurationWidget(Channel(Channel::LinChannel,m_chnName),m_linperiodicMsgs,false,true,this);
    m_nodeConfigureWidget->setWindowFlags(m_nodeConfigureWidget->windowFlags() | Qt::Dialog);
    m_nodeConfigureWidget->resize(1000,700);
    m_nodeConfigureWidget->setWindowTitle(this->getName());

    m_nodeConfigureWidget->startAll();
}

LinCustomNode::~LinCustomNode()
{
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

void LinCustomNode::onLeftButtonDoubleClicked()
{
    m_nodeConfigureWidget->close();
    m_nodeConfigureWidget->show();
}

void LinCustomNode::setActiveState(bool active)
{
    m_nodeConfigureWidget->setActive(active);
}
