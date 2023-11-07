#include "canpredefinednode.h"
#include <QDebug>
#include "databasemanager.h"
#include "periodicmessage.h"
#include <QScrollArea>
#include "nodeconfigurationwindow.h"
#include "appsingleton.h"

CanPredefinedNode::CanPredefinedNode(const QString &chnName, const QString &dbNodeName, QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName("ECU");
    addPeriodicMessageFromDb(dbNodeName);
}

CanPredefinedNode::~CanPredefinedNode()
{
    if(m_nodeConfigureWindow)
    {
        delete m_nodeConfigureWindow;
    }
}

void CanPredefinedNode::addPeriodicMessageFromDb(const QString &dbNodeName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_chnName);
    if(!network) return;
    auto node = network->findNodeByName(dbNodeName);
    if(!node) return;

    for(auto it = network->messages.cbegin();it!=network->messages.cend();++it)
    {
        const Vector::DBC::Message pMsg = it.value();
        int newfd = 0;
        if(pMsg.transmitter.isEmpty())
        {
            if(pMsg.transmitters.contains(node->name)) newfd = 1;
        }
        else
        {
            if(pMsg.transmitter == node->name) newfd = 1;
        }

        if(newfd == 1)
        {
            auto pMessage = network->findMsgByID(pMsg.id);

            CanPeriodicMessage *cpm = new CanPeriodicMessage(m_chnName,this);
            cpm->setId(pMessage->id);
            m_periodicMessages.push_back(cpm);
        }
    }
}

void CanPredefinedNode::onLeftButtonDoubleClicked()
{
    QWidget *centerwidget = static_cast<QWidget*>(this->parent());
    //QMdiSubWindow *w = new QMdiSubWindow(centerwidget);
    //w->setWindowFlags(w->windowFlags() & ~Qt::WindowMinMaxButtonsHint);
    if(!m_nodeConfigureWindow)
    {
        m_nodeConfigureWindow = new NodeConfigurationWindow(Channel(Channel::CanChannel,m_chnName),m_periodicMessages,centerwidget);
    }
    m_nodeConfigureWindow->setWindowTitle(this->getName());

    QScrollArea *area = static_cast<QScrollArea*>(centerwidget->parent());
    QSize size = area->size();
    m_nodeConfigureWindow->resize(size * 0.9);
    m_nodeConfigureWindow->move(size.width()*0.05,size.height()*0.05);
    m_nodeConfigureWindow->show();
}
