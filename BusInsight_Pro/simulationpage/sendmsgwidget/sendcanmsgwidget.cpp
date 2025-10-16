#include "sendcanmsgwidget.h"
#include "canperiodicmessage.h"
#include "canmsgmodel.h"
#include "canconfigurationwidget.h"
#include "canmsgdelegate.h"

#include <QDebug>
#include <QHBoxLayout>

SendCanMsgWidget::SendCanMsgWidget(QWidget *parent)
    : QWidget(parent)
{
    m_configWidget = new CanConfigurationWidget(Channel(Channel::CanChannel,"CAN-1"),m_periodicMessages,true,this);
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setSpacing(0);
    layout->setMargin(0);
    layout->addWidget(m_configWidget);
}

SendCanMsgWidget::~SendCanMsgWidget()
{
    qDeleteAll(m_periodicMessages);
}

QList<QString> SendCanMsgWidget::getMessageData()
{
    QList<QString> msgList;
    for(int i =0;i<m_periodicMessages.size();++i)
    {
        CanPeriodicMessage *msg = m_periodicMessages[i];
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
        for(int  j=0;j<rowData.size();++j)
        {
            msgStr += QString::number(rowData[j]);
            if(j+1!=rowData.size()) msgStr += ",";
        }
        msgList.append(msgStr);
    }
    return msgList;
}

void SendCanMsgWidget::addNewPeriodicMessage(const QList<QString> &list)
{
    for(int i =0;i<list.size();++i)
    {
        m_configWidget->m_msgmodel->addNewRow(m_periodicMessages.size(),true,false);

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

        CanPeriodicMessage *msg = m_periodicMessages[i];
        msg->setId(id);
        msg->setChnName(chnName);
        msg->setFd(isFd);
        msg->setBrs(isBrs);
        msg->setPeriod(period);
        msg->setDelay(delay);
        msg->setTimes(times);
        msg->setMessage(data);
        msg->setEnable(enable);
        msg->setComment(comment);
    }
}

QString SendCanMsgWidget::addPeriodicMessageByScript(const QString channelName,const QString &messageName)
{
    return m_configWidget->addPeriodicMessageByScript(channelName,messageName);
}
