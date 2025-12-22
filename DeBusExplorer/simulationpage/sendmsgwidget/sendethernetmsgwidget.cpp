#include "sendethernetmsgwidget.h"

#include "ethernetperiodicmessage.h"
#include "ethernet/ecu/ethernetservicemodel.h"
#include "ethernet/ecu/ethernetconfigurationwidget.h"

#include <QDebug>
#include <QHBoxLayout>

SendEthernetMsgWidget::SendEthernetMsgWidget(QWidget *parent)
    : QWidget(parent)
{
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setSpacing(0);
    layout->setMargin(0);
    layout->addWidget(m_configWidget);
}
