#include "nodeconfigurationwindow.h"
#include "canconfigurationwidget.h"
#include <QDebug>

NodeConfigurationWindow::NodeConfigurationWindow(const Channel &chn,QList<PeriodicMessage*> &periodicMessages,QWidget *parent)
    : QMdiSubWindow(parent)
{
    this->setWindowFlags(this->windowFlags() & ~Qt::WindowMinMaxButtonsHint);

    switch (chn.type)
    {
    case Channel::CanChannel:
        this->setWidget(new CanConfigurationWidget(chn,periodicMessages));
        break;
    default:
        Q_ASSERT(false);
        break;
    }
}

NodeConfigurationWindow::~NodeConfigurationWindow()
{
    qDebug() << __func__;
}

void NodeConfigurationWindow::showEvent(QShowEvent *showEvent)
{
    Q_UNUSED(showEvent);
    this->widget()->show();
}
