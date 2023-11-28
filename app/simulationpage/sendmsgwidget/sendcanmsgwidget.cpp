#include "sendcanmsgwidget.h"
#include "periodicmessage.h"
#include "canmsgmodel.h"
#include <QHBoxLayout>
#include "canconfigurationwidget.h"
#include "canmsgdelegate.h"

SendCanMsgWidget::SendCanMsgWidget(QWidget *parent)
    : QWidget(parent)
{
    m_configWidget = new CanConfigurationWidget(Channel(Channel::CanChannel,"CAN-1"),m_periodicMessages,this);
    m_configWidget->m_msgdelegate->setCanSetChannel(true);
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setSpacing(0);
    layout->setMargin(0);
    layout->addWidget(m_configWidget);
}

QList<QString> SendCanMsgWidget::getMessageData()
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

void SendCanMsgWidget::addNewPeriodicMessage(const QList<QString> &list)
{
    for(int i =0;i<list.size();++i)
    {
        m_configWidget->m_msgmodel->addNewRow(m_periodicMessages.size());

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

        CanPeriodicMessage *msg = static_cast<CanPeriodicMessage*>(m_periodicMessages[i]);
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
