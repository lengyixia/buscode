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
    if(!dbNodeName.isEmpty()) addPeriodicMessageFromDb(dbNodeName);
}

CanPredefinedNode::~CanPredefinedNode()
{
    qDebug() << __func__;
    if(m_nodeConfigureWidget)
    {
        delete m_nodeConfigureWidget;
    }
}

QList<QString> CanPredefinedNode::getMessageData()
{
    QList<QString> msgList;
    for(int i =0;i<m_periodicMessages.size();++i)
    {
        CanPeriodicMessage *msg = static_cast<CanPeriodicMessage*>(m_periodicMessages[i]);
        QString msgStr;

        msgStr += QString("%1,").arg(msg->getId());
        msgStr += QString("%1,").arg(msg->getChnName());
        msgStr += QString("%1,").arg(msg->getIsFd());
        msgStr += QString("%1,").arg(msg->getIsBrs());
        msgStr += QString("%1,").arg(msg->getDataLen());
        msgStr += QString("%1,").arg(msg->getEnable());
        msgStr += QString("%1,").arg(msg->getPeriod());
        msgStr += QString("%1,").arg(msg->getDelay());
        msgStr += QString("%1,").arg(msg->getTimes());
        QByteArray rowData = msg->getData();
        for(int i =0;i<rowData.size();++i)
        {
            msgStr += QString("%1").arg(msg->getData(i));
            if(i+1!=rowData.size()) msgStr += ",";
        }

        msgList.append(msgStr);
    }
    return msgList;
}

void CanPredefinedNode::setMessageDatas(const QList<QString> &list)
{
    for(int i =0;i<list.size();++i)
    {
        QStringList rawDataList = list[i].split(",");
        int id = rawDataList[0].toInt();
        QString chnName = rawDataList[1];
        bool isFd = rawDataList[2].toInt();
        bool isBrs = rawDataList[3].toInt();
        bool enable = rawDataList[5].toInt();
        int period = rawDataList[6].toInt();
        int delay = rawDataList[7].toInt();
        int times = rawDataList[8].toInt();
        QByteArray data;
        for(int j =9;j<rawDataList.size();++j)
        {
            data.push_back(rawDataList[j].toInt());
        }

        CanPeriodicMessage *msg = new CanPeriodicMessage(chnName);
        m_periodicMessages.push_back(msg);
        msg->setId(id);
        msg->setChnName(chnName);
        msg->setIsFd(isFd);
        msg->setIsBrs(isBrs);
        msg->setPeriod(period);
        msg->setDelay(delay);
        msg->setTimes(times);
        msg->setData(data);
        msg->setEnable(enable);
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
            //auto pMessage = network->findMsgByID(pMsg.id);

            CanPeriodicMessage *cpm = new CanPeriodicMessage(m_chnName,this);
            cpm->setDataFromDb(m_chnName,pMsg.id);
//            cpm->setId(pMessage->id);
//            cpm->setDataLen(pMessage->size);
//            cpm->setIsFd(DBCHelper::isMessageForamtFD(pMessage, network));
//            //通过每个信号获取对应位置的值
//            QByteArray tmpdata(pMessage->size,'0');
//            for(auto jt = pMessage->m_signals.constBegin();jt!=pMessage->m_signals.constEnd();++jt)
//            {
//                const Vector::DBC::Signal *pSignal = &jt.value();
//                bool ok = false;
//                double rawvalue = DBCHelper::getDefaultSignalValue(pSignal, network, &ok);
//                pSignal->encode((uint8_t *)tmpdata.data(), rawvalue);
//            }
//            cpm->setData(tmpdata);
//            cpm->setPeriod(DBCHelper::getMessageCycleTime(pMessage, network, (quint8 *)tmpdata.data()));
//            cpm->setEnable(true);

            m_periodicMessages.push_back(cpm);
        }
    }
}

CanConfigurationWidget *CanPredefinedNode::getCanConfigurationWidget()
{
    return m_nodeConfigureWidget;
}

void CanPredefinedNode::onLeftButtonDoubleClicked()
{
    if(!m_nodeConfigureWidget)
    {
        m_nodeConfigureWidget = new CanConfigurationWidget(Channel(Channel::CanChannel,m_chnName),m_periodicMessages,false,this);
        m_nodeConfigureWidget->setWindowFlags(m_nodeConfigureWidget->windowFlags() | Qt::Dialog);
        m_nodeConfigureWidget->resize(1000,700);
    }
    m_nodeConfigureWidget->setWindowTitle(this->getName());
    m_nodeConfigureWidget->close(); //为了双击出现
    m_nodeConfigureWidget->show();
}
