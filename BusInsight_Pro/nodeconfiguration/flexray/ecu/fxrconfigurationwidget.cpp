#include "fxrconfigurationwidget.h"
#include "ui_fxrconfigurationwidget.h"
#include "hierarchicalheaderview.h"
#include "fxrperiodicmessage.h"
#include "fxrmsgmodel.h"
#include "fxrmsgdelegate.h"
#include "fxrsigmodel.h"
#include "fxrsigdelegate.h"
#include "projectobject.h"

#include <QTimer>
#include <QDebug>

FxrConfigurationWidget::FxrConfigurationWidget(const Channel &chn, QList<FxrPeriodicMessage *> &fxrPeriodicMsgs, bool canSetChn, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FxrConfigurationWidget)
    , m_fxrPeriodicMsgs(fxrPeriodicMsgs)
    , m_channel(chn)
    , m_canSetChannel(canSetChn)
{
    ui->setupUi(this);

    initMsgView(chn,fxrPeriodicMsgs);
    initSigView(chn,fxrPeriodicMsgs);

    connect(m_msgModel,&FxrMsgModel::dataChanged,this,&FxrConfigurationWidget::onFxrMsgModelDataChanged);
    connect(m_sigModel,&FxrSigModel::dataChanged,this,&FxrConfigurationWidget::onFxrSigModelDataChanged);
    connect(&AppSingleton<ProjectObject>::instance(),&ProjectObject::updateFxrMsgModel,m_msgModel,&FxrMsgModel::refresh);
}

FxrConfigurationWidget::~FxrConfigurationWidget()
{
    delete ui;
}

void FxrConfigurationWidget::onFxrMsgModelDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight)
{
    if(topLeft!=bottomRight || !topLeft.isValid()) return;
    m_sigModel->setActivedMsgIdx(topLeft.row());
}

void FxrConfigurationWidget::onFxrSigModelDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight)
{
    if(topLeft!=bottomRight || !topLeft.isValid()) return;
    m_msgModel->refresh();
}

void FxrConfigurationWidget::on_msgTableView_doubleClicked(const QModelIndex &index)
{
    FxrMsgColumn fxrMsgCol = FxrMsgColumn(index.column());
    switch (fxrMsgCol)
    {
        case FxrMsgColumn::Id:
        {
            m_msgModel->addNewRow(index.row(),m_active);
            break;
        }
        default:
        {
            break;
        }
    }
}

void FxrConfigurationWidget::initMsgView(const Channel &chn, QList<FxrPeriodicMessage*> &fxrPeriodicMsgs)
{
    HierarchicalHeaderView *hv = new HierarchicalHeaderView(Qt::Horizontal, ui->msgTableView);
    hv->setHighlightSections(true);
    hv->setSectionsClickable(true);
    ui->msgTableView->setHorizontalHeader(hv);

    m_msgModel = new FxrMsgModel(chn.name,fxrPeriodicMsgs,this);
    ui->msgTableView->setModel(m_msgModel);
    m_msgDelegate = new FxrMsgDelegate(fxrPeriodicMsgs,m_canSetChannel,this);
    ui->msgTableView->setItemDelegate(m_msgDelegate);

    //设置列宽
    ui->msgTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->msgTableView->verticalHeader()->setDefaultSectionSize(24);
    ui->msgTableView->horizontalHeader()->setStretchLastSection(true);
    QVector<int> msgTableWidths = {
        111,48,47,77,78,57,29,29,63,53,113,29,29,29,29,29,29,29,29,29,87
    };
    for(int i =0;i<msgTableWidths.size();++i)
    {
        ui->msgTableView->setColumnWidth(i,msgTableWidths[i]);
    }
}

void FxrConfigurationWidget::initSigView(const Channel &chn, QList<FxrPeriodicMessage *> &fxrPeriodicMsgs)
{
    HierarchicalHeaderView *hvSignal = new HierarchicalHeaderView(Qt::Horizontal, ui->sigTableView);
    hvSignal->setHighlightSections(true);
    hvSignal->setSectionsClickable(true);
    ui->sigTableView->setHorizontalHeader(hvSignal);

    m_sigModel = new FxrSigModel(chn.name,fxrPeriodicMsgs,this);
    ui->sigTableView->setModel(m_sigModel);
    m_sigDelegate = new FxrSigDelegate(fxrPeriodicMsgs,this);
    ui->sigTableView->setItemDelegate(m_sigDelegate);

    //设置列宽
    ui->sigTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->sigTableView->verticalHeader()->setDefaultSectionSize(24);
    ui->sigTableView->horizontalHeader()->setStretchLastSection(true);
    QVector<int> msgTableWidths = {
        260,120,240,120
    };
    for(int i =0;i<msgTableWidths.size();++i)
    {
        ui->sigTableView->setColumnWidth(i,msgTableWidths[i]);
    }
}

void FxrConfigurationWidget::on_msgTableView_clicked(const QModelIndex &index)
{
    m_sigModel->setActivedMsgIdx(index.row());
}
