#include "sendfxrmsgwidget.h"
#include "fxrconfigurationwidget.h"
#include "fxrperiodicmessage.h"

#include <QDebug>
#include <QHBoxLayout>

SendFxrMsgWidget::SendFxrMsgWidget(QWidget *parent)
    : QWidget(parent)
{
    FxrConfigurationWidget *fcw = new FxrConfigurationWidget(Channel(Channel::FxrChannel,"FlexRay-1"),m_fxrPeriodicMsgs,false,this);
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setSpacing(0);
    layout->setMargin(0);
    layout->addWidget(fcw);
}

SendFxrMsgWidget::~SendFxrMsgWidget()
{
    qDeleteAll(m_fxrPeriodicMsgs);
}

QStringList SendFxrMsgWidget::getMessageData()
{
    QStringList msgList;
    for(int i =0;i<m_fxrPeriodicMsgs.size();++i)
    {
        msgList << m_fxrPeriodicMsgs[i]->toString();
    }
    return msgList;
}

void SendFxrMsgWidget::addNewPeriodicMessage(const QStringList &list)
{
    for(int i=0;i<list.size();++i)
    {
        FxrPeriodicMessage *fxrMsg = new FxrPeriodicMessage;
        fxrMsg->setFromString(list[i]);
        m_fxrPeriodicMsgs.append(fxrMsg);
    }
}
