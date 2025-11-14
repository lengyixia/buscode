#include "sendlinmsgwidget.h"
#include "linperiodicmessage.h"
#include "linconfigurationwidget.h"
#include <QHBoxLayout>

SendLinMsgWidget::SendLinMsgWidget(QWidget *parent)
    : QWidget(parent)
{
    m_configWidget = new LinConfigurationWidget(Channel(Channel::LinChannel,"LIN-1"),m_linperiodicMsgs,true,true,this);//默认创建LIN-1消息
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setSpacing(0);
    layout->setMargin(0);
    layout->addWidget(m_configWidget);
}

SendLinMsgWidget::~SendLinMsgWidget()
{
    qDeleteAll(m_linperiodicMsgs);
}

QStringList SendLinMsgWidget::getMessageData()
{
    QStringList msgList;
    for(int i =0;i<m_linperiodicMsgs.size();++i)
    {
        msgList << m_linperiodicMsgs[i]->toString();
    }
    return msgList;
}

void SendLinMsgWidget::addNewPeriodicMessage(const QStringList &list)
{
    for(int i =0;i<list.size();++i)
    {
        LinPeriodicMessage *linMsg = new LinPeriodicMessage(true);
        linMsg->setFromString(list[i]);
        m_linperiodicMsgs.append(linMsg);
    }
}

QString SendLinMsgWidget::addPeriodicMessageByScript(const QString channelName, const QString &messageName)
{
    return m_configWidget->addPeriodicMessageByScript(channelName,messageName);
}
