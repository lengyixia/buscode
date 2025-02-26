#include "ethernetconfigurationwidget.h"
#include "ui_ethernetconfigurationwidget.h"

#include "ethernetservicemodel.h"
#include "ethernetservicedelegate.h"
#include "hierarchicalheaderview.h"

EthernetConfigurationWidget::EthernetConfigurationWidget(const Channel &chn, QList<EthernetPeriodicMessage*> &periodicMessages, bool ethSetChn, QWidget *parent)
    : QWidget(parent)
    , m_periodicMessages(periodicMessages)
    , m_channel(chn)
    , m_ethSetChannel(ethSetChn)
    , ui(new Ui::EthernetConfigurationWidget)
{
    ui->setupUi(this);
    initMsgView(chn, periodicMessages);
}

EthernetConfigurationWidget::~EthernetConfigurationWidget()
{
    delete ui;
}

void EthernetConfigurationWidget::initMsgView(const Channel &chn, QList<EthernetPeriodicMessage *> &periodicMessages)
{
    HierarchicalHeaderView *hv = new HierarchicalHeaderView(Qt::Horizontal, ui->msgTableView);
    hv->setHighlightSections(true);
    hv->setSectionsClickable(true);
    ui->msgTableView->setHorizontalHeader(hv);

    m_msgmodel = new EthernetServiceModel(chn.name, periodicMessages, this);
    ui->msgTableView->setModel(m_msgmodel);

}
