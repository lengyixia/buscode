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
    QList<quint32> idList = DataBaseManager::getIdByDbNodeName(network,dbNodeName);

    for(const auto &id : idList)
    {
        CanPeriodicMessage *cpm = new CanPeriodicMessage(m_chnName,this);
        cpm->setDataFromDb(m_chnName,id);
        m_periodicMessages.push_back(cpm);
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
