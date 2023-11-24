#include "sendcanmsgwidget.h"
#include "ui_sendmsgwidget.h"

#include "canmsgmodel.h"
#include "canmsgdelegate.h"
#include "cansigmodel.h"
#include "hierarchicalheaderview.h"
#include "periodicmessage.h"
#include <QDebug>
#include <QMessageBox>
#include "projectobject.h"
#include "hexeditdialog.h"

SendCanMsgWidget::SendCanMsgWidget(QWidget *parent)
    : SendMsgWidget(Channel::CanChannel,parent)
{
    Channel chn(Channel::CanChannel,"CAN-1");
    initMsgView(chn,m_periodicMessages);
    initSigView(chn,m_periodicMessages);
    initBtnSignals();

    connect(ui->msgTableView,&QTableView::doubleClicked,this,&SendCanMsgWidget::onMsgTableViewDoubleClicked);
    connect(ui->msgTableView,&QTableView::clicked,this,&SendCanMsgWidget::onMsgTableViewClicked);
}

QList<QString> SendCanMsgWidget::getMessageData()
{
    QList<QString> msgList;
    for(int i =0;i<m_periodicMessages.size();++i)
    {
        CanPeriodicMessage *msg = static_cast<CanPeriodicMessage*>(m_periodicMessages[i]);
        QString msgStr;

        msgStr += QString("%1,").arg(msg->getId());
        msgStr += QString("%1,").arg(msg->getChnName());
        msgStr += QString("%1,").arg(msg->getIsFd());
        msgStr += QString("%1,").arg(msg->getIsBrs());
        msgStr += QString("%1,").arg(msg->getDataLen());
        msgStr += QString("%1,").arg(msg->getEnable());
        msgStr += QString("%1,").arg(msg->getPeriod());
        msgStr += QString("%1,").arg(msg->getDelay());
        msgStr += QString("%1,").arg(msg->getTimes());
        QByteArray rowData = msg->getData();
        for(int i =0;i<rowData.size();++i)
        {
            msgStr += QString("%1").arg(msg->getData(i));
            if(i+1!=rowData.size()) msgStr += ",";
        }

        msgList.append(msgStr);
    }
    return msgList;
}

void SendCanMsgWidget::addNewPeriodicMessage(const QList<QString> &list)
{
    for(int i =0;i<list.size();++i)
    {
        m_msgmodel->addNewRow(m_periodicMessages.size());

        QStringList rawDataList = list[i].split(",");
        int id = rawDataList[0].toInt();
        QString chnName = rawDataList[1];
        bool isFd = rawDataList[2].toInt();
        bool isBrs = rawDataList[3].toInt();
        bool enable = rawDataList[5].toInt();
        int period = rawDataList[6].toInt();
        int delay = rawDataList[7].toInt();
        int times = rawDataList[8].toInt();
        QByteArray data;
        for(int j =9;j<rawDataList.size();++j)
        {
            data.push_back(rawDataList[j].toInt());
        }

        CanPeriodicMessage *msg = static_cast<CanPeriodicMessage*>(m_periodicMessages[i]);
        msg->setId(id);
        msg->setChnName(chnName);
        msg->setIsFd(isFd);
        msg->setIsBrs(isBrs);
        msg->setPeriod(period);
        msg->setDelay(delay);
        msg->setTimes(times);
        msg->setData(data);
        msg->setEnable(enable);
    }
}

void SendCanMsgWidget::initMsgView(const Channel &chn,QList<PeriodicMessage*> &periodicMessages)
{
    HierarchicalHeaderView *hv = new HierarchicalHeaderView(Qt::Horizontal, ui->msgTableView);
    hv->setHighlightSections(true);
    hv->setSectionsClickable(true);
    ui->msgTableView->setHorizontalHeader(hv);

    m_msgmodel = new CanMsgModel(chn.name,periodicMessages,this);
    ui->msgTableView->setModel(m_msgmodel);
    m_msgdelegate = new CanMsgDelegate(periodicMessages,this,true);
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

void SendCanMsgWidget::initSigView(const Channel &chn,QList<PeriodicMessage*> &periodicMessages)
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

void SendCanMsgWidget::initBtnSignals()
{
    connect(ui->addBtn,&QPushButton::clicked,this,&SendCanMsgWidget::onAddBtnClicked);
    connect(ui->delBtn,&QPushButton::clicked,this,&SendCanMsgWidget::onDelBtnClicked);
    connect(ui->enabelBtn,&QPushButton::clicked,this,&SendCanMsgWidget::onEnableBtnClicked);
    connect(ui->disableBtn,&QPushButton::clicked,this,&SendCanMsgWidget::onDisableBtnClicked);
}

void SendCanMsgWidget::onAddBtnClicked()
{
    m_msgmodel->addNewRow(m_periodicMessages.size());
}

void SendCanMsgWidget::onDelBtnClicked()
{
    QModelIndex idx = ui->msgTableView->currentIndex();
    if(!idx.isValid()) return;

    int r = idx.row();
    if(r<0 || r>=m_periodicMessages.size()) return;

    PeriodicMessage *m = m_periodicMessages[r];
    m_periodicMessages.removeAt(r);
    delete m;
    m_msgmodel->refresh();
}

void SendCanMsgWidget::onEnableBtnClicked()
{
    for(int i =0;i<m_periodicMessages.size();++i)
    {
        m_periodicMessages[i]->setEnable(true);
    }
    m_msgmodel->refresh();
}

void SendCanMsgWidget::onDisableBtnClicked()
{
    for(int i =0;i<m_periodicMessages.size();++i)
    {
        m_periodicMessages[i]->setEnable(false);
    }
    m_msgmodel->refresh();
}

void SendCanMsgWidget::onMsgTableViewDoubleClicked(const QModelIndex &index)
{
    switch (index.column())
    {
        case CanPeriodicMessage::Id:
        {
            if(m_periodicMessages.size() != index.row()) return;
            if(AppSingleton<ProjectObject>::instance().getChannelNum(Channel::CanChannel)==0)
            {
                QMessageBox::information(this,"提示","当前项目未添加CAN接口");
                return;
            }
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

void SendCanMsgWidget::onMsgTableViewClicked(const QModelIndex &index)
{
    m_sigmodel->setActivedMsgIdx(index.row());
}
