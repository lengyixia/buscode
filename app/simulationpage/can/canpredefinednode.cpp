#include "canpredefinednode.h"
#include <QDebug>
#include "databasemanager.h"
#include "periodicmessage.h"
#include <QScrollArea>
#include "nodeconfigurationwindow.h"
#include "appsingleton.h"
#include "DBC.h"

CanPredefinedNode::CanPredefinedNode(const QString &chnName, const QString &dbNodeName, QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName(dbNodeName);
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
            cpm->setDataLen(pMessage->size);
            cpm->setIsFd(DBCHelper::isMessageForamtFD(pMessage, network));
            //通过每个信号获取对应位置的值
            QByteArray tmpdata(pMessage->size,'0');
            for(auto jt = pMessage->m_signals.constBegin();jt!=pMessage->m_signals.constEnd();++jt)
            {
                const Vector::DBC::Signal *pSignal = &jt.value();
                bool ok = false;
                double rawvalue = DBCHelper::getDefaultSignalValue(pSignal, network, &ok);
                pSignal->encode((uint8_t *)tmpdata.data(), rawvalue);
            }
            cpm->setData(tmpdata);
            cpm->setPeriod(DBCHelper::getMessageCycleTime(pMessage, network, (quint8 *)tmpdata.data()));
            cpm->setEnable(true);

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
