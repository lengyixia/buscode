#include "dbdisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "appmessagebox.h"
#include "projectsavehelper.h"
#include "krecursivefilterproxymodel.h"
#include "databasemanager.h"
#include "projectobject.h"
#include "utils.h"

#include <QStandardItemModel>
#include <QSortFilterProxyModel>

DbDisplayDialog::DbDisplayDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DbDisplayDialog)
    , m_needUpdate(true)
    , m_model(nullptr)
    , m_sortModel(nullptr)
{
    ui->setupUi(this);
    setWindowFlag(Qt::Drawer);
    ui->treeView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->treeView->setUniformRowHeights(true);

    m_model = new QStandardItemModel(ui->treeView);
    m_sortModel = new Utils::KRecursiveFilterProxyModel(this);

    connect(ui->okBtn,&QPushButton::clicked,this,&QDialog::accept);
    connect(ui->cancelBtn,&QPushButton::clicked,this,&QDialog::reject);
    connect(&AppSingleton<DataBaseManager>::instance(),&DataBaseManager::networkDbUpdated,this,&DbDisplayDialog::onDatabaseUpdate);
}

DbDisplayDialog::~DbDisplayDialog()
{
    delete ui;
}

int DbDisplayDialog::exec()
{
    if(m_needUpdate)
    {
        m_model->clear();
        m_sortModel->clear();
        if(!buildModels())
        {
            QStringList btnNames = {tr("Yes"),("No")};
            QString ret = AppMessageBox::information(this,tr("Tip"),tr("You should load a database before using this feature.Do you want to load database file?"),btnNames);
            if(ret==btnNames[0])
            {
                AppSingleton<ProjectSaveHelper>::instance().getMainwindow()->quickShowDbWindow();
            }
            return QDialog::Rejected;
        }
        on_lineEdit_textChanged(ui->lineEdit->text());
        m_needUpdate = false;
    }
    return QDialog::exec();
}

void DbDisplayDialog::onDatabaseUpdate()
{
    m_needUpdate = true;
}

void DbDisplayDialog::on_lineEdit_textChanged(const QString &text)
{
    m_sortModel->setFilterFixedString(text);
    ui->treeView->expandAll();
}

void DbDisplayDialog::on_treeView_doubleClicked(const QModelIndex &index)
{
    if(index.column()!=0) return;
    if(index.isValid() && !index.child(0, 0).isValid()) accept();
}

/// @date: 2024.03.07 change by whm
/// @brief:lin有一些功能没有，占时不使用
QList<Channel> DbDisplayDialog::getLoadDbChannels(ChannelFlag flag)
{
    QList<Channel> chnList;
    auto &proObj = AppSingleton<ProjectObject>::instance();
    auto &dbObj = AppSingleton<DataBaseManager>::instance();
    if(flag & kCanFlag)
    {
        int canNum = proObj.getChannelNum(Channel::CanChannel);
        for(int i =0;i<canNum;++i) {
            Channel chn(Channel::CanChannel,QString("CAN-%1").arg(i+1));
            if(dbObj.isLoadDatabase(chn)) chnList.append(chn);
        }
    }
    if(flag & kLinFlag)
    {
        int linNum = proObj.getChannelNum(Channel::LinChannel);
        for(int i =0;i<linNum;++i) {
            Channel chn(Channel::LinChannel,QString("LIN-%1").arg(i+1));
            if(dbObj.isLoadDatabase(chn)) chnList.append(chn);
        }
    }
    if(flag & kFxrFlag)
    {
        int fxrNum = proObj.getChannelNum(Channel::FxrChannel);
        for(int i =0;i<fxrNum;++i) {
            Channel chn(Channel::FxrChannel,QString("FlexRay-%1").arg(i+1));
            if(dbObj.isLoadDatabase(chn)) chnList.append(chn);
        }
    }
    return chnList;
}

void DbDisplayDialog::resetChnList(const QList<Channel> &chnList)
{
    bool listUpdate = false;
    if(m_chnList.size()!=chnList.size())
    {
        listUpdate = true;
    }
    else
    {
        for(int i=0;i<m_chnList.size();++i)
        {
            if(m_chnList[i]!=chnList[i])
            {
                listUpdate = true;
                break;
            }
        }
    }

    if(listUpdate) m_needUpdate = true;
    m_chnList = chnList;
}

void DbDisplayDialog::fillCanNodeItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
    Q_ASSERT(network);

    QStandardItem *nodesItem = new QStandardItem("Nodes");
    chnNameItem->appendRow(nodesItem);
    for(auto &node : network->nodes)
    {
        QStandardItem *nodeItem = new QStandardItem(node.name);
        nodeItem->setData(node.name,Qt::UserRole+1);
        nodesItem->appendRow(nodeItem);
    }
}

void DbDisplayDialog::fillCanMessageItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
    Q_ASSERT(network);

    QStandardItem *messagesItem = new QStandardItem("Messages");
    chnNameItem->appendRow(messagesItem);
    for(const auto &message : network->messages)
    {
        QStandardItem *msgItem = new QStandardItem(message.name);
        messagesItem->appendRow(msgItem);
        messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message.id)));
        for(const auto &sig : message.m_signals)
        {
            QStandardItem *signalItem = new QStandardItem(sig.name);
            signalItem->setData(message.id, Qt::UserRole+1);
            msgItem->appendRow(signalItem);
        }
    }
}

void DbDisplayDialog::fillCanSignalItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
    Q_ASSERT(network);

    QStandardItem *signalsItem = new QStandardItem("Signals");
    chnNameItem->appendRow(signalsItem);
    for(const auto &message : network->messages)
    {
        for(const auto &sig : message.m_signals)
        {
            QStandardItem *sigItem = new QStandardItem(sig.name);
            sigItem->setData(message.id, Qt::UserRole+1);
            signalsItem->appendRow(sigItem);
            signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message.id)));
        }
    }
}

void DbDisplayDialog::fillLinNodeItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnNameItem->text());
    Q_ASSERT(network);

    QStandardItem *nodesItem = new QStandardItem("Nodes");
    chnNameItem->appendRow(nodesItem);
    for(auto &node : network->nodes())
    {
        QStandardItem *nodeItem = new QStandardItem(node->name());
        nodeItem->setData(node->name(),Qt::UserRole+1);
        nodesItem->appendRow(nodeItem);
    }
}

void DbDisplayDialog::fillLinMessageItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnNameItem->text());
    Q_ASSERT(network);

    QStandardItem *messagesItem = new QStandardItem("Messages");
    chnNameItem->appendRow(messagesItem);
    for (const auto &message : network->frames())
    {
        QStandardItem *msgItem = new QStandardItem(message->name());
        messagesItem->appendRow(msgItem);
        messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->id())));
        for(const auto &sig : message->mySignals())
        {
            QStandardItem *signalItem = new QStandardItem(sig.signal->name());
            signalItem->setData(message->id(), Qt::UserRole+1);
            msgItem->appendRow(signalItem);
        }
    }
}

void DbDisplayDialog::fillLinSignalItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnNameItem->text());
    Q_ASSERT(network);

    QStandardItem *signalsItem = new QStandardItem("Signals");
    chnNameItem->appendRow(signalsItem);
    for(const auto &message : network->frames())
    {
        for(const auto &sig : message->mySignals())
        {
            QStandardItem *sigItem = new QStandardItem(sig.signal->name());
            sigItem->setData(message->id(), Qt::UserRole+1);
            signalsItem->appendRow(sigItem);
            signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->id())));
        }
    }
}

void DbDisplayDialog::fillFxrNodeItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
    Q_ASSERT(network);

    QStandardItem *nodesItem = new QStandardItem("Nodes");
    chnNameItem->appendRow(nodesItem);
    for(auto &node : network->m_channels.values().at(0)->m_ecus)
    {
        QStandardItem *nodeItem = new QStandardItem(node->name());
        nodeItem->setData(node->name(),Qt::UserRole+1);
        nodesItem->appendRow(nodeItem);
    }
}

void DbDisplayDialog::fillFxrMessageItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
    Q_ASSERT(network);

    QStandardItem *messagesItem = new QStandardItem("Messages");
    chnNameItem->appendRow(messagesItem);
    for(const auto &message : network->m_frames)
    {
        QStandardItem *msgItem = new QStandardItem(message->name());
        messagesItem->appendRow(msgItem);
        messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->m_slotId)));
        for(const auto &sig : message->m_signals)
        {
            QStandardItem *signalItem = new QStandardItem(sig->name());
            signalItem->setData(QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition)),Qt::UserRole+1);
            msgItem->appendRow(signalItem);
        }
    }
}

void DbDisplayDialog::fillFxrSignalItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
    Q_ASSERT(network);

    //test
    //QMap<QString,int> testMap;

    QStandardItem *signalsItem = new QStandardItem("Signals");
    chnNameItem->appendRow(signalsItem);
    for(const auto &message : network->m_frames)
    {
        for(const auto &sig : message->m_signals)
        {
            QStandardItem *sigItem = new QStandardItem(sig->name());
            sigItem->setData(QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition)),Qt::UserRole+1);
            signalsItem->appendRow(sigItem);
            signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->m_slotId)));
            //testMap[sig->name()]++;
        }
    }
//    for(auto it = testMap.begin();it!=testMap.end();++it)
//    {
//        if(it.value()!=1) qDebug() << it.key() << it.value();
//    }
//    qDebug() << "结束";

//    for(auto it = network->m_signalNameMap.begin();it!=network->m_signalNameMap.end();++it)
//    {
//        testSet.remove(it.key());
//        //qDebug() << it.key();
//    }

//    for(auto it = testSet.begin();it!=testSet.end();++it)
//    {
//        qDebug() << *it;
//    }
}
