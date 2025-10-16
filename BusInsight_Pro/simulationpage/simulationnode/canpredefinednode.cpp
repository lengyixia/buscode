#include "canpredefinednode.h"
#include <QDebug>
#include "databasemanager.h"
#include "canperiodicmessage.h"
#include <QScrollArea>
#include "canconfigurationwidget.h"
#include "appsingleton.h"
#include "DBC.h"
#include "arxmllib.h"
#include "arxmlhandle.h"

CanPredefinedNode::CanPredefinedNode(const QString &chnName, const QString &dbNodeName, QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName(dbNodeName);
    if(!dbNodeName.isEmpty()) addPeriodicMessageFromDb(dbNodeName);
    m_nodeConfigureWidget = new CanConfigurationWidget(Channel(Channel::CanChannel,m_chnName),m_msgList,false,this);
    m_nodeConfigureWidget->setWindowFlags(m_nodeConfigureWidget->windowFlags() | Qt::Dialog);
    m_nodeConfigureWidget->resize(1000,700);
    m_nodeConfigureWidget->setWindowTitle(getName());
    /// @date: 2025.09.09 change by mahg
    /// @brief:创建时就开始发送
    m_nodeConfigureWidget->startAll();
}

CanPredefinedNode::~CanPredefinedNode()
{
    //需要提前释放该窗口
    delete m_nodeConfigureWidget;
    qDeleteAll(m_msgList);
}

QList<QString> CanPredefinedNode::getMessageData()
{
    QList<QString> msgList;
    for(int i =0;i<m_msgList.size();++i)
    {
        CanPeriodicMessage *msg = m_msgList[i];
        QString msgStr;

        msgStr += QString("%1,").arg(msg->getId());
        msgStr += QString("%1,").arg(msg->getChnName());
        msgStr += QString("%1,").arg(msg->isFd());
        msgStr += QString("%1,").arg(msg->isBrs());
        msgStr += QString("%1,").arg(msg->getMessageLen());
        msgStr += QString("%1,").arg(msg->isEnable());
        msgStr += QString("%1,").arg(msg->getPeriod());
        msgStr += QString("%1,").arg(msg->getDelay());
        msgStr += QString("%1,").arg(msg->getTimes());
        msgStr += QString("%1,").arg(msg->getComment());
        QByteArray rowData = msg->getMessage();
        for(int i =0;i<rowData.size();++i)
        {
            msgStr += QString::number((unsigned char)rowData.at(i));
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
        QString comment = rawDataList[9];
        QByteArray data;
        for(int j =10;j<rawDataList.size();++j)
        {
            data.push_back(rawDataList[j].toInt());
        }

        CanPeriodicMessage *msg = new CanPeriodicMessage(id,chnName,isFd,isBrs,data,enable,period,delay,times,comment);
        m_msgList.push_back(msg);
    }
}

void CanPredefinedNode::addPeriodicMessageFromDb(const QString &dbNodeName)
{
    Channel channel(Channel::ChannelType::CanChannel,m_chnName);
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(channel);
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getCanArxmlLib(m_chnName);
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return;
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        std::vector<uint32_t> idList=arxmlHandle->getIdByDbNodeName(dbNodeName.toUtf8().data());
        for(const auto &id:idList)
        {
            CanPeriodicMessage *cpm = new CanPeriodicMessage;
            cpm->setDataFromDb(m_chnName,id);
            m_msgList.push_back(cpm);
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_chnName);
        QList<quint32> idList = DataBaseManager::getIdByDbNodeName(network,dbNodeName);

        for(const auto &id : idList)
        {
            CanPeriodicMessage *cpm = new CanPeriodicMessage;
            cpm->setDataFromDb(m_chnName,id);
            m_msgList.push_back(cpm);
        }
    }
}

CanConfigurationWidget *CanPredefinedNode::getCanConfigurationWidget()
{
    return m_nodeConfigureWidget;
}

void CanPredefinedNode::onLeftButtonDoubleClicked()
{
    m_nodeConfigureWidget->close(); //为了双击出现
    m_nodeConfigureWidget->show();
}

void CanPredefinedNode::setActiveState(bool active)
{
    m_nodeConfigureWidget->setActive(active);
}
