#include "sendlinmsgwidget.h"
#include "linperiodicmessage.h"
#include "linconfigurationwidget.h"
#include <QHBoxLayout>

SendLinMsgWidget::SendLinMsgWidget(QWidget *parent)
    : QWidget(parent)
{
    m_configWidget = new LinConfigurationWidget(Channel(Channel::LinChannel,"LIN-1"),m_linperiodicMsgs,true,true,this);
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setSpacing(0);
    layout->setMargin(0);
    layout->addWidget(m_configWidget);
}
