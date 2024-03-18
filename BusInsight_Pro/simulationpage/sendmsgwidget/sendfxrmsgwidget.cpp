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
