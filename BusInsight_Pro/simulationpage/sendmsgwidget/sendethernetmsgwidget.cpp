#include "sendethernetmsgwidget.h"

#include "ethernetperiodicmessage.h"
#include "ethernet/ecu/ethernetservicemodel.h"
#include "ethernet/ecu/ethernetconfigurationwidget.h"
#include "ethernet/ecu/ethernetservicedelegate.h"

#include <QDebug>
#include <QHBoxLayout>

SendEthernetMsgWidget::SendEthernetMsgWidget(QWidget *parent)
    : QWidget(parent)
{
    for(int i = 0; i < 10; i++)
    {
        EthernetPeriodicMessage *ethMsg = new EthernetPeriodicMessage();
        m_periodicMessages.append(ethMsg);
    }
    m_configWidget = new EthernetConfigurationWidget(Channel(Channel::CanChannel,"Ethernet-1"), m_periodicMessages, true, this);
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setSpacing(0);
    layout->setMargin(0);
    layout->addWidget(m_configWidget);
}
