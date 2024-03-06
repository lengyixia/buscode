#include "dbobjselectdialog.h"
#include "ui_dbobjselectdialog.h"
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include "databasemanager.h"
#include "krecursivefilterproxymodel.h"
#include "utils.h"
#include "projectobject.h"
#include "appmessagebox.h"
#include "projectsavehelper.h"

DbObjSelectDialog::DbObjSelectDialog(const Channel &chn,QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DbObjSelectDialog),
    m_channel(chn)
{
    ui->setupUi(this);
    setWindowFlags((windowFlags() | Qt::Drawer) & ~Qt::WindowContextHelpButtonHint);

    ui->treeView->setStyleSheet("::item {padding: 2px}");
    ui->treeView->setIndentation(20);
    ui->treeView->setUniformRowHeights(true);
    ui->treeView->header()->setDefaultSectionSize(120);
    ui->treeView->header()->setMinimumSectionSize(35);
    ui->treeView->header()->setSortIndicator(0, Qt::AscendingOrder);
    ui->treeView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->treeView->setSelectionBehavior(QAbstractItemView::SelectRows);

    m_model = new QStandardItemModel(ui->treeView);
    m_sortModel = new Utils::KRecursiveFilterProxyModel(this);

    ui->m_lineEdit->setPlaceholderText(tr("Filter"));
    connect(ui->m_lineEdit, &QLineEdit::textChanged, this, &DbObjSelectDialog::setFilter);

    //connect(this, &QDialog::accepted, this, &DbObjSelectDialog::objectSelected);
    // update network nodes either dbc changed or bus combobox tab changed
    //connect(DataBaseManager::Instance(), &DataBaseManager::networkDatabaseUpdated, this, &XDialogObjSelect::resetBusId);
    //connect(pro, &IProject::sigTabChanged, this, &XDialogObjSelect::prepareObjectModel);

    // function not ready, hide temporary
    ui->m_dcLable->setVisible(false);

    connect(ui->m_btnOk,&QPushButton::clicked,this,&QDialog::accept);
    connect(ui->m_btnCancel,&QPushButton::clicked,this,&QDialog::reject);
}

DbObjSelectDialog::~DbObjSelectDialog()
{
    delete ui;
}

int DbObjSelectDialog::customExec()
{
    m_model->clear();
    m_sortModel->clear();
    ui->m_lineEdit->clear();

    if(!buildModels())
    {
        QStringList btnNames = {tr("Yes"),("No")};
        QString ret = AppMessageBox::information(this,"Tip","You should load a database before using this feature.Do you want to load database file?",btnNames);
        if(ret == btnNames[0])
        {
            //直接显示数据库窗口
            AppSingleton<ProjectSaveHelper>::instance().getMainwindow()->quickShowDbWindow();
        }
        return QDialog::Rejected;
    }
    return exec();
}

void DbObjSelectDialog::setFilter(const QString &filter)
{
    m_sortModel->setFilterFixedString(filter);
    ui->treeView->expandAll();
}

void DbObjSelectDialog::on_treeView_doubleClicked(const QModelIndex &index)
{
    if(index.column()!=0) return;
    if(index.isValid() && !index.child(0, 0).isValid()) accept();
}

void DbObjSelectDialog::addCanSignal(const QString &chnName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnName);
    if(!network) return;

    QStandardItem *itemNetwork = new QStandardItem(chnName);
    m_model->appendRow(itemNetwork);
    QStandardItem *itemSignals = new QStandardItem("Signals");
    itemNetwork->appendRow(itemSignals);
    for(const auto &message : network->messages)
    {
        for(const auto &sig : message.m_signals)
        {
            QStandardItem *itemSignal = new QStandardItem(sig.name);
            itemSignal->setData(message.id, ROLE_DB_VALUE);
            itemSignals->appendRow(itemSignal);
            itemSignals->setChild(itemSignal->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message.id)));
        }
    }

    // add messages
    QStandardItem *itemMessages = new QStandardItem("Message");
    itemNetwork->appendRow(itemMessages);
    for(const auto &message : network->messages)
    {
        QStandardItem *itemMsg = new QStandardItem(message.name);
        itemMessages->appendRow(itemMsg);
        itemMessages->setChild(itemMsg->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message.id)));
        for(const auto &sig : message.m_signals)
        {
            QStandardItem *itemSignal = new QStandardItem(sig.name);
            itemSignal->setData(message.id, ROLE_DB_VALUE);
            itemMsg->appendRow(itemSignal);
        }
    }

    // setup filter model
    m_sortModel->setSourceModel(m_model);
    m_sortModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_sortModel->setFilterKeyColumn(-1);
    ui->treeView->setModel(m_sortModel);
    //ui->m_treeView->expand(m_sortModel->index(0, 0));
    ui->treeView->setSelectionMode(QAbstractItemView::ExtendedSelection);

    QHeaderView *header = ui->treeView->header();
    if (header->count() > 2)
    {
        header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
        header->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    }
}

void DbObjSelectDialog::addCanNode(const QString &chnName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnName);
    if(!network) return;

    QStandardItem *itemNetwork = new QStandardItem(chnName);
    m_model->appendRow(itemNetwork);
    QStandardItem *itemNNode = new QStandardItem("Nodes");
    itemNetwork->appendRow(itemNNode);

    for(auto it = network->nodes.cbegin();it!=network->nodes.cend();++it)
    {
        QStandardItem *itemNode = new QStandardItem(it.value().name);
        itemNode->setData(it.value().name,ROLE_DB_VALUE);
        itemNNode->appendRow(itemNode);
    }

    m_sortModel->setSourceModel(m_model);
    m_sortModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_sortModel->setFilterKeyColumn(-1);
    ui->treeView->setModel(m_sortModel);
    //ui->m_treeView->expand(m_sortModel->index(0, 0));

    QHeaderView *header = ui->treeView->header();
    header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
}

void DbObjSelectDialog::addLinNode(const QString &chnName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnName);
    if(!network) return;

    QStandardItem *itemNetwork = new QStandardItem(chnName);
    m_model->appendRow(itemNetwork);
    QStandardItem *itemNNode = new QStandardItem("Nodes");
    itemNetwork->appendRow(itemNNode);

    for(const auto &node : network->nodes())
    {
        QStandardItem *itemNode = new QStandardItem(node->name());
        itemNode->setData(node->name(),ROLE_DB_VALUE);
        itemNNode->appendRow(itemNode);
    }

    m_sortModel->setSourceModel(m_model);
    m_sortModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_sortModel->setFilterKeyColumn(-1);
    ui->treeView->setModel(m_sortModel);

    QHeaderView *header = ui->treeView->header();
    header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
}

void DbObjSelectDialog::addFxrNode(const QString &chnName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnName);
    if(!network) return;

    QStandardItem *itemNetwork = new QStandardItem(chnName);
    m_model->appendRow(itemNetwork);
    QStandardItem *itemNNode = new QStandardItem("Nodes");
    itemNetwork->appendRow(itemNNode);

    auto fc = network->m_channels.values().at(0);
    for(auto node : fc->m_ecus)
    {
        QStandardItem *itemNode = new QStandardItem(node->name());
        itemNode->setData(node->name(),ROLE_DB_VALUE);
        itemNNode->appendRow(itemNode);
    }

    m_sortModel->setSourceModel(m_model);
    m_sortModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_sortModel->setFilterKeyColumn(-1);
    ui->treeView->setModel(m_sortModel);

    QHeaderView *header = ui->treeView->header();
    header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
}

//can选择数据库信号使用-------------------------------------
DbcSignalSelectDialog::DbcSignalSelectDialog(const Channel &chn, QWidget *parent)
    : DbObjSelectDialog(chn,parent)
{
    setWindowTitle("Signals");
    ui->treeView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->treeView->setSelectionBehavior(QAbstractItemView::SelectRows);
}

bool DbcSignalSelectDialog::getSelectSignal(QStringList &sigNameList, QList<quint32> &msgIdList)
{
    if (!ui->treeView->selectionModel())
        return false;

    QModelIndexList indexes = ui->treeView->selectionModel()->selection().indexes();

    if (!indexes.count())
        return false;
    for (auto index : indexes)
    {
        if (index.column() != 0) continue;

        QModelIndex sourceIndex = m_sortModel->mapToSource(index);
        if (!sourceIndex.isValid()) return false;

        QModelIndex sourceIndexC0 = sourceIndex.sibling(sourceIndex.row(), 0);
        if (!sourceIndexC0.isValid()) return false;

        QStandardItem *item = m_model->itemFromIndex(sourceIndexC0);
        QVariant var = item->data(ROLE_DB_VALUE);
        if (!var.isValid()) return false;

        sigNameList.append(sourceIndexC0.data().toString());
        msgIdList.append(var.value<quint32>());
    }
    return true;
}

bool DbcSignalSelectDialog::buildModels()
{
    if(!AppSingleton<DataBaseManager>::instance().isLoadDatabase(m_channel)) return false;
    m_model->setHorizontalHeaderLabels(QStringList()<<"Name"<<"Tx Node"<<"Id"<<"Comment");
    addCanSignal(m_channel.name);
    return true;
}
