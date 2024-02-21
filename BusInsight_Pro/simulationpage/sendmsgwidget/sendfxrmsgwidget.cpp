#include "sendfxrmsgwidget.h"
#include "fxrconfigurationwidget.h"

#include <QHBoxLayout>

SendFxrMsgWidget::SendFxrMsgWidget(QWidget *parent)
    : QWidget(parent)
{
    FxrConfigurationWidget *fcw = new FxrConfigurationWidget(Channel(Channel::FxrChannel,"FlexRay-1"),m_fxrPeriodicMsgs,true,this);
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setSpacing(0);
    layout->setMargin(0);
    layout->addWidget(fcw);
}
