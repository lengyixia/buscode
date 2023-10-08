#include "canconfigurationwidget.h"
#include "ui_canconfigurationwidget.h"
#include "canmsgmodel.h"
#include "canmsgdelegate.h"
#include "hierarchicalheaderview.h"
#include "periodicmessage.h"

CanConfigurationWidget::CanConfigurationWidget(const Channel &chn,QList<PeriodicMessage*> &periodicMessages,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CanConfigurationWidget)
{
    ui->setupUi(this);

    HierarchicalHeaderView *hv = new HierarchicalHeaderView(Qt::Horizontal, ui->msgTableView);
    hv->setHighlightSections(true);
    hv->setSectionsClickable(true);
    ui->msgTableView->setHorizontalHeader(hv);

    m_msgmodel = new CanMsgModel(chn.name,periodicMessages);
    ui->msgTableView->setModel(m_msgmodel);
    m_msgdelegate = new CanMsgDelegate(periodicMessages);
    ui->msgTableView->setItemDelegate(m_msgdelegate);

    //设置列宽
    ui->msgTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->msgTableView->verticalHeader()->setDefaultSectionSize(24);
    ui->msgTableView->horizontalHeader()->setStretchLastSection(true);

    ui->msgTableView->resizeColumnToContents(CanPeriodicMessage::Name);
    ui->msgTableView->resizeColumnToContents(CanPeriodicMessage::Brs);
    ui->msgTableView->resizeColumnToContents(CanPeriodicMessage::Enable);
    for(int i =CanPeriodicMessage::Bit0;i<=CanPeriodicMessage::Add;++i)
    {
        ui->msgTableView->setColumnWidth(i, 32);
    }
    ui->msgTableView->resizeColumnToContents(CanPeriodicMessage::Comment);
}

CanConfigurationWidget::~CanConfigurationWidget()
{
    delete ui;
}

void CanConfigurationWidget::on_msgTableView_doubleClicked(const QModelIndex &index)
{
    switch (index.column())
    {
        case CanPeriodicMessage::Id:
        {
            m_msgmodel->addNewRow(index.row());
            break;
        }
        default:
        {
            break;
        }
    }
}
