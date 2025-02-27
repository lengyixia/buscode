#include "ethernetconfigurationwidget.h"
#include "ui_ethernetconfigurationwidget.h"

#include "ethernetservicemodel.h"
#include "ethernetservicedelegate.h"
#include "ethernetpropertiesmodel.h"
#include "ethernetpropertiesdelegate.h"
#include "hierarchicalheaderview.h"
#include "ethernetperiodicmessage.h"
#include "projectobject.h"
#include "ethernetmsgdisplaydialog.h"

EthernetConfigurationWidget::EthernetConfigurationWidget(const Channel &chn, QList<EthernetPeriodicMessage*> &periodicMessages, QWidget *parent)
    : QWidget(parent)
    , m_periodicMessages(periodicMessages)
    , m_channel(chn)
    , ui(new Ui::EthernetConfigurationWidget)
{
    ui->setupUi(this);
    initMsgView(chn, periodicMessages);
    initPtView(chn, periodicMessages);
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
    m_msgdelegate = new EthernetServiceDelegate(periodicMessages, this);
    ui->msgTableView->setItemDelegate(m_msgdelegate);


    //设置列宽
    ui->msgTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->msgTableView->verticalHeader()->setDefaultSectionSize(24);
    ui->msgTableView->verticalHeader()->setMinimumWidth(24);

    ui->msgTableView->horizontalHeader()->setStretchLastSection(true);

    QVector<int> msgTableWidths = {
        111,70,70,70,70,120,120,70,70,70,70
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

void EthernetConfigurationWidget::initPtView(const Channel &chn, QList<EthernetPeriodicMessage *> &periodicMessages)
{
    HierarchicalHeaderView *hv = new HierarchicalHeaderView(Qt::Horizontal, ui->msgTableView);
    hv->setHighlightSections(true);
    hv->setSectionsClickable(true);
    ui->ptTableView->setHorizontalHeader(hv);

    m_PtModel = new EthernetPropertiesModel(chn, periodicMessages, this);
    ui->ptTableView->setModel(m_PtModel);
    m_PtDelegate = new EthernetPropertiesDelegate(periodicMessages, this);
    ui->ptTableView->setItemDelegate(m_PtDelegate);
    ui->ptTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->ptTableView->verticalHeader()->setDefaultSectionSize(24);
    ui->ptTableView->verticalHeader()->setMinimumWidth(24);
    ui->ptTableView->horizontalHeader()->setStretchLastSection(true);
    QVector<int> ptTableWidths = {
        111,70,70,70,70,120,120,70,70,70
    };
    const int num = static_cast<int>(EthernetPropertiesColumn::Comment);
    for(int i = 0;i < num; ++i)
    {
        if(i < ptTableWidths.size())
        {
            ui->ptTableView->setColumnWidth(i, ptTableWidths[i]);
        }
        else
        {
            ui->ptTableView->setColumnWidth(i, 29);
        }
    }
}

void EthernetConfigurationWidget::setSericeFromDb()
{
    auto &ethServiceDialog = AppSingleton<EthernetMsgDisplayDialog>::instance();
    std::tuple<bool,QString,QString,quint32> selectService;
    selectService = ethServiceDialog.getService();
    if(!std::get<0>(selectService)) return;
    int row = ui->msgTableView->currentIndex().row();
    if(row == m_periodicMessages.size())
    {
        // 创建新的服务
        m_msgmodel->addNewRow(m_periodicMessages.size(),m_active,false);
    }
    // 根据数据库找到对应服务，修改message
}

void EthernetConfigurationWidget::on_msgTableView_doubleClicked(const QModelIndex &index)
{
    EthernetServiceColumn serviceCol = EthernetServiceColumn(index.column());
    switch (serviceCol)
    {
    case EthernetServiceColumn::Name:
    {
        if(m_periodicMessages.count() < index.row()) return;
        setSericeFromDb();
        break;
    }
    case EthernetServiceColumn::Id:
    {
        m_msgmodel->addNewRow(index.row(),m_active,false);
        break;
    }
    default:
        break;
    }
}

void EthernetConfigurationWidget::on_msgTableView_clicked(const QModelIndex &index)
{
    if(!index.isValid()) return;
    QString chn=m_msgmodel->getCurChnName(index);
    if(chn.isEmpty()) return;
    Channel c(m_channel.type, chn);
    m_PtModel->setChannel(c);
    m_PtModel->setActivedMsgIdx(index.row());
}

void EthernetConfigurationWidget::on_copyBtn_clicked()
{
    int row = ui->msgTableView->currentIndex().row();
    m_msgmodel->copyRow(row);
}

void EthernetConfigurationWidget::on_addBtn_clicked()
{
    m_msgmodel->addNewRow(m_periodicMessages.size(), m_active, false);
}

void EthernetConfigurationWidget::on_delBtn_clicked()
{
    QModelIndex idx = ui->msgTableView->currentIndex();
    if(!idx.isValid()) return;
    int r = idx.row();
    if(r < 0 || r >= m_periodicMessages.size()) return;
    EthernetPeriodicMessage *msg = m_periodicMessages[r];
    m_periodicMessages.removeAt(r);
    delete msg;
    m_msgmodel->refresh();
}

void EthernetConfigurationWidget::on_enableBtn_clicked()
{
    for(int i = 0; i<m_periodicMessages.size(); ++i)
    {
        m_periodicMessages[i]->setEnable(true);
    }
    isEnable = true;
    m_msgmodel->refresh();
}

void EthernetConfigurationWidget::on_disableBtn_clicked()
{
    for(int i = 0; i < m_periodicMessages.size(); ++i)
    {
        m_periodicMessages[i]->setEnable(false);
    }
    isEnable = false;
    m_msgmodel->refresh();
}

void EthernetConfigurationWidget::on_findBtn_clicked()
{

}
