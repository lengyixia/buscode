#include "linconfigurationwidget.h"
#include "ui_linconfigurationwidget.h"
#include "hierarchicalheaderview.h"
#include "linperiodicmessage.h"
#include "linmsgmodel.h"
#include "linmsgdelegate.h"
#include "linsigmodel.h"
#include "linsigdelegate.h"
#include "projectobject.h"
#include "connobject.h"
#include "wizbus_lin.h"

LinConfigurationWidget::LinConfigurationWidget(const Channel &chn, QList<LinPeriodicMessage *> &linPeriodicMsgs, bool canSetChn, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LinConfigurationWidget)
    , m_linPeriodicMsgs(linPeriodicMsgs)
    , m_channel(chn)
    , m_canSetChannel(canSetChn)
{
    ui->setupUi(this);
    initMsgView(chn,linPeriodicMsgs);
    initSigView(chn,linPeriodicMsgs);

    connect(m_msgModel,&LinMsgModel::dataChanged,this,&LinConfigurationWidget::onLinMsgModelDataChanged);
    connect(m_sigModel,&LinMsgModel::dataChanged,this,&LinConfigurationWidget::onLinSigModelDataChanged);

    connect(&AppSingleton<ProjectObject>::instance(),QOverload<LinPeriodicMessage*,bool>::of(&ProjectObject::updateMsgModel),this,&LinConfigurationWidget::onUpdateMsgModel);

    if(!canSetChn)
    {
        ui->copyBtn->setVisible(false);
        ui->addBtn->setVisible(false);
        ui->delBtn->setVisible(false);
    }
}

LinConfigurationWidget::~LinConfigurationWidget()
{
    /// @date: 2024.03.08 change by jyq
    /// @brief:删除lin界面时，lin消息停止发送
    for(int i=0;i<m_linPeriodicMsgs.size();++i)
    {
        m_linPeriodicMsgs[i]->setEnable(false);
    }
    delete ui;
}

void LinConfigurationWidget::setActive(bool active)
{
    if(this->windowTitle() != "Schedule Table")
    {
        QString realName = AppSingleton<ConnObject>::instance().getRealName(m_channel.name);
        if(realName.isEmpty()) return;
        if(!active){
            for(int i=0;i < m_linPeriodicMsgs.size();++i)
            {
                int ret = wbClearLinSlaveData(realName.toLatin1().data(),m_linPeriodicMsgs[i]->getId());
                qDebug() << ret;
            }
        }else
        {
            for(int i=0;i < m_linPeriodicMsgs.size();++i)
            {
                int ret = 0;

                ret = wbSetLinSlaveData(realName.toLatin1().data(),
                                        m_linPeriodicMsgs[i]->getId(),
                                        (wb_uint8_t *)m_linPeriodicMsgs[i]->getMessage().data(),
                                        m_linPeriodicMsgs[i]->getMessageLen(),1);

                qDebug() << __LINE__ << ret;

                ret = wbEnableLinSlaveData(realName.toLatin1().data(),
                                           m_linPeriodicMsgs[i]->getId(),
                                           1);

                qDebug() << __LINE__ << ret;
            }
        }
    }
}

void LinConfigurationWidget::onLinMsgModelDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight)
{
    if(topLeft!=bottomRight || !topLeft.isValid()) return;
    m_sigModel->setActivedMsgIdx(topLeft.row());
}

void LinConfigurationWidget::onLinSigModelDataChanged(const QModelIndex &topLeft, const QModelIndex &bottomRight)
{

    if(topLeft!=bottomRight || !topLeft.isValid()) return;
    m_msgModel->refresh();
}

void LinConfigurationWidget::onUpdateMsgModel(LinPeriodicMessage *msg, bool updateSig)
{
    bool flag = false;
    for(int i =0;i<m_linPeriodicMsgs.size();++i)
    {
        if(m_linPeriodicMsgs[i]==msg)
        {
            flag = true;
            break;
        }
    }

    if(flag)
    {
        m_msgModel->refresh();
        if(updateSig) m_sigModel->setActivedMsgIdx(-1);
    }
}

void LinConfigurationWidget::initMsgView(const Channel &chn, QList<LinPeriodicMessage *> &linPeriodicMsgs)
{
    HierarchicalHeaderView *hv = new HierarchicalHeaderView(Qt::Horizontal, ui->msgTableView);
    hv->setHighlightSections(true);
    hv->setSectionsClickable(true);
    ui->msgTableView->setHorizontalHeader(hv);

    m_msgModel = new LinMsgModel(chn.name,linPeriodicMsgs,this);
    ui->msgTableView->setModel(m_msgModel);
    m_msgDelegate = new LinMsgDelegate(linPeriodicMsgs,m_canSetChannel,this);
    ui->msgTableView->setItemDelegate(m_msgDelegate);

    //设置列宽
    ui->msgTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->msgTableView->verticalHeader()->setDefaultSectionSize(24);
    ui->msgTableView->horizontalHeader()->setStretchLastSection(true);

    QVector<int> msgTableWidths = {
        111,69,87,63,53,61,61
    };

    const int num = static_cast<int>(LinMsgColumn::Comment);
    for(int i=0;i<num;++i)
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

void LinConfigurationWidget::initSigView(const Channel &chn, QList<LinPeriodicMessage *> &linPeriodicMsgs)
{
    HierarchicalHeaderView *hvSignal = new HierarchicalHeaderView(Qt::Horizontal, ui->sigTableView);
    hvSignal->setHighlightSections(true);
    hvSignal->setSectionsClickable(true);
    ui->sigTableView->setHorizontalHeader(hvSignal);

    m_sigModel = new LinSigModel(chn.name,linPeriodicMsgs,this);
    ui->sigTableView->setModel(m_sigModel);
    m_sigDelegate = new LinSigDelegate(linPeriodicMsgs,this);
    ui->sigTableView->setItemDelegate(m_sigDelegate);

    ui->sigTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->sigTableView->verticalHeader()->setDefaultSectionSize(24);
    ui->sigTableView->horizontalHeader()->setStretchLastSection(true);

    QVector<int> sigTableWidths = {
        200,150,150,150,50
    };

    for(int i =0;i<sigTableWidths.size();++i)
    {
        ui->sigTableView->setColumnWidth(i,sigTableWidths[i]);
    }
}

void LinConfigurationWidget::on_msgTableView_doubleClicked(const QModelIndex &index)
{
    switch (LinMsgColumn(index.column()))
    {
        case LinMsgColumn::Name:
        {
            if(m_canSetChannel) return;
            //...
            break;
        }
        case LinMsgColumn::Id:
        {
            if(!m_canSetChannel) return;    //预定义节是slave不允许手动添加消息
            m_msgModel->addNewRow(index.row());
        }
        default:
        {
            break;
        }
    }
}

void LinConfigurationWidget::on_copyBtn_clicked()
{
    const int row = ui->msgTableView->currentIndex().row();
    m_msgModel->copyRow(row);
}

void LinConfigurationWidget::on_addBtn_clicked()
{
    m_msgModel->addNewRow(m_linPeriodicMsgs.size());
}

void LinConfigurationWidget::on_delBtn_clicked()
{
    QModelIndex idx = ui->msgTableView->currentIndex();
    if(!idx.isValid()) return;

    const int r = idx.row();
    if(r<0 || r>=m_linPeriodicMsgs.size()) return;

    LinPeriodicMessage *lpm = m_linPeriodicMsgs[r];
    m_linPeriodicMsgs.removeOne(lpm);
    delete lpm;
    m_msgModel->refresh();
}

void LinConfigurationWidget::on_enablebtn_clicked()
{
    for(int i=0;i<m_linPeriodicMsgs.size();++i)
    {
        m_linPeriodicMsgs[i]->setEnable(true);
    }
    m_msgModel->refresh();
}

void LinConfigurationWidget::on_disableBtn_clicked()
{
    for(int i=0;i<m_linPeriodicMsgs.size();++i)
    {
        m_linPeriodicMsgs[i]->setEnable(false);
    }
    m_msgModel->refresh();
}

void LinConfigurationWidget::on_msgTableView_clicked(const QModelIndex &index)
{
    m_sigModel->setActivedMsgIdx(index.row());
}
