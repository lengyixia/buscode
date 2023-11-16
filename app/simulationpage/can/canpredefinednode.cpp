#include "canpredefinednode.h"
#include <QDebug>
#include "databasemanager.h"
#include "periodicmessage.h"
#include <QScrollArea>
#include "canconfigurationwidget.h"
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
    if(m_nodeConfigureWidget)
    {
        delete m_nodeConfigureWidget;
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
    if(!m_nodeConfigureWidget)
    {
        m_nodeConfigureWidget = new CanConfigurationWidget(Channel(Channel::CanChannel,m_chnName),m_periodicMessages,nullptr);
    }
    m_nodeConfigureWidget->setWindowTitle(this->getName());

    m_nodeConfigureWidget->resize(1000,700);
    m_nodeConfigureWidget->show();
}
