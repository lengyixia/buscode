#include "ethernetconfigurationwidget.h"
#include "ui_ethernetconfigurationwidget.h"

#include "ethernetservicemodel.h"
#include "ethernetservicedelegate.h"
#include "hierarchicalheaderview.h"
#include "ethernetperiodicmessage.h"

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
    m_msgdelegate = new EthernetServiceDelegate(periodicMessages,m_ethSetChannel, this);
    ui->msgTableView->setItemDelegate(m_msgdelegate);


    //设置列宽
    ui->msgTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->msgTableView->verticalHeader()->setDefaultSectionSize(16);
    ui->msgTableView->verticalHeader()->setMinimumWidth(24);

    ui->msgTableView->horizontalHeader()->setStretchLastSection(true);

    QVector<int> msgTableWidths = {
        111,70,70,70,70,120,120,70,70,70
    };

    const int num = static_cast<int>(EthernetServiceColumn::Comment);
    for(int i =0;i<num;++i)
    {
        if(i<msgTableWidths.size())
        {
            ui->msgTableView->setColumnWidth(i,msgTableWidths[i]);
        }
        else
        {
            ui->msgTableView->setColumnWidth(i,29);
        }
    }

}
