#include "canconfigurationwidget.h"
#include "ui_canconfigurationwidget.h"
#include <QDebug>
#include "canmsgmodel.h"
#include "canmsgdelegate.h"
#include "cansigmodel.h"
#include "hierarchicalheaderview.h"
#include "periodicmessage.h"
#include "hexeditdialog.h"

CanConfigurationWidget::CanConfigurationWidget(const Channel &chn,QList<PeriodicMessage*> &periodicMessages,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CanConfigurationWidget)
    , m_periodicMessages(periodicMessages)
{
    ui->setupUi(this);
    this->setWindowFlags(this->windowFlags() | Qt::WindowStaysOnTopHint);
    initMsgView(chn,periodicMessages);
    initSigView(chn,periodicMessages);
}

CanConfigurationWidget::~CanConfigurationWidget()
{
    qDebug() << __func__;
    delete ui;
}

void CanConfigurationWidget::initMsgView(const Channel &chn,QList<PeriodicMessage*> &periodicMessages)
{
    HierarchicalHeaderView *hv = new HierarchicalHeaderView(Qt::Horizontal, ui->msgTableView);
    hv->setHighlightSections(true);
    hv->setSectionsClickable(true);
    ui->msgTableView->setHorizontalHeader(hv);

    m_msgmodel = new CanMsgModel(chn.name,periodicMessages,this);
    ui->msgTableView->setModel(m_msgmodel);
    m_msgdelegate = new CanMsgDelegate(periodicMessages);
    ui->msgTableView->setItemDelegate(m_msgdelegate);

    //CanSigModel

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

void CanConfigurationWidget::initSigView(const Channel &chn,QList<PeriodicMessage*> &periodicMessages)
{
    HierarchicalHeaderView *hvSignal = new HierarchicalHeaderView(Qt::Horizontal, ui->sigTableView);
    hvSignal->setHighlightSections(true);
    hvSignal->setSectionsClickable(true);
    ui->sigTableView->setHorizontalHeader(hvSignal);

    m_sigmodel = new CanSigModel(chn,periodicMessages);
    ui->sigTableView->setModel(m_sigmodel);
//    m_sigdelegate = new CanMsgDelegate(periodicMessages);
//    ui->sigTableView->setItemDelegate(m_sigdelegate);

    ui->sigTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->sigTableView->verticalHeader()->setDefaultSectionSize(24);
    ui->sigTableView->horizontalHeader()->setStretchLastSection(true);

    ui->sigTableView->setColumnWidth(static_cast<int>(CanSigModel::CanSigCol::Dec), 25);
    ui->sigTableView->setColumnWidth(static_cast<int>(CanSigModel::CanSigCol::Inc), 25);
    ui->sigTableView->setColumnWidth(static_cast<int>(CanSigModel::CanSigCol::Enable), 48);
    ui->sigTableView->resizeColumnToContents(static_cast<int>(CanSigModel::CanSigCol::Enable));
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
        case CanPeriodicMessage::Add:
        {
            if(m_periodicMessages.count() <= index.row()) return;
            HexEditDialog dialog(&m_periodicMessages[index.row()]->getDataRef(), this);
            dialog.exec();
            break;
        }
        default:
        {
            break;
        }
    }
}

void CanConfigurationWidget::on_msgTableView_clicked(const QModelIndex &index)
{
    m_sigmodel->setActivedMsgIdx(index.row());
}
