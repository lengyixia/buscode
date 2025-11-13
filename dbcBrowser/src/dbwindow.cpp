#include "dbwindow.h"
#include "ui_dbwindow.h"
#include "gbldata.h"
#include "dialog_network.h"
#include "dialog_message.h"
#include "dialog_signal.h"
#include "dialog_ecu_ecu.h"
#include "dialog_node.h"
#include "krecursivefilterproxymodel.h"

#include <QStatusBar>

using namespace Utils;

static QStandardItem *getTreeViewItemBySortModel(QTreeView *tv,
                                                 const QSortFilterProxyModel *sortModel,
                                                 const QStandardItemModel *model,
                                                 const QModelIndex &index)
{
    QModelIndexList indexes = tv->selectionModel()->selection().indexes();

    if (!indexes.count())
        return NULL;
    QModelIndex sourceIndex = sortModel->mapToSource(indexes.at(0));
    if (!sourceIndex.isValid())
        return NULL;
    QStandardItem *pItem = model->itemFromIndex(sourceIndex);

    return pItem;
}

DbWindow::DbWindow(QMainWindow *parent) :
    QMainWindow(parent),
    ui(new Ui::DbWindow)
{
    // Intialize the variables
    ui->setupUi(this);

    ui->m_splMain->setContentsMargins(0, 0, 0, 0);
    //ui->m_tvMain->setStyleSheet("::item {padding: 2px}");
    ui->m_tblMain->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft);
    // resize will make the speed slow, so we can disable it in old pc
    //ui->m_tblMain->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->m_tblMain->verticalHeader()->setDefaultSectionSize(16);
    //ui->m_tblMain->horizontalHeader()->setStretchLastSection(false);


    m_dbcFile       = new Vector::DBC::DbcFile();
    m_modelTree     = new QStandardItemModel(ui->m_tvMain);
    m_modelTable    = new QStandardItemModel(ui->m_tblMain);
    m_sortModel     = new KRecursiveFilterProxyModel(this);

    ui->m_lineEdit->setPlaceholderText(tr("Filter"));
    connect(ui->m_lineEdit, &QLineEdit::textChanged, this, &DbWindow::setFilter);

#ifdef TRY_DELTA_MODEL
    m_deltaModel    = new DeltaModel(ui->m_tblMain);
#endif
}

DbWindow::~DbWindow()
{
    delete ui;
    delete m_dbcFile;
#if 0
    delete m_modelTree;
    delete m_modelTable;
#endif
}

void DbWindow::setFilter(const QString &filter)
{
    m_sortModel->setFilterFixedString(filter);
    if (filter.isEmpty()) {
        ui->m_tvMain->collapseAll();
    } else {
        ui->m_tvMain->expandAll();
    }
}

void DbWindow::tvAddNodeNetworks()
{
    QString dbcName;
    QStandardItem *item;

    dbcName = GblData::dbcGetDBName(m_curFile, m_network);

#ifndef F_NO_DEBUG
    qDebug() << "dbcName = " << dbcName << endl;
#endif

    QStandardItem *itemNetworks = new QStandardItem(
        GblData::m_publicIconMap[ITEM_ICON_Network],
        QStringLiteral("Networks"));
    itemNetworks->setData(MARK_CATEGORY_NETWORK, ROLE_DBC_MARK);
    m_modelTree->appendRow(itemNetworks);

    QStandardItem *itemNetwork = new QStandardItem(
        GblData::m_publicIconMap[ITEM_ICON_Network],
        dbcName);
    itemNetwork->setData(MARK_OBJECT_NETWORK, ROLE_DBC_MARK);
    itemNetworks->appendRow(itemNetwork);

    item = new QStandardItem(
        GblData::m_publicIconMap[ITEM_ICON_Message],
        QStringLiteral("Tx Messages"));
    item->setData(MARK_ITEM_CAT_NETWORK_TXMESSAGE, ROLE_DBC_MARK);
    itemNetwork->appendRow(item);

    item = new QStandardItem(
        GblData::m_publicIconMap[ITEM_ICON_Signal],
        QStringLiteral("Signals"));
    item->setData(MARK_ITEM_CAT_NETWORK_SIGNALS, ROLE_DBC_MARK);
    itemNetwork->appendRow(item);

    for (auto node : m_network->nodes)
    {
        item = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Node],
            node.name);
        item->setData(MARK_ITEM_CAT_NETWORK_NODE, ROLE_DBC_MARK);
        itemNetwork->appendRow(item);
    }
}

void DbWindow::tvAddNodeECUs()
{
    QStandardItem *item;

    QStandardItem *itemECUs = new QStandardItem(
        GblData::m_publicIconMap[ITEM_ICON_ECU],
        QStringLiteral("ECUs"));
    itemECUs->setData(MARK_CATEGORY_ECU, ROLE_DBC_MARK);
    m_modelTree->appendRow(itemECUs);

    QMap<QString, Vector::DBC::Node>::const_iterator ciNode;

    for (ciNode = m_network->nodes.constBegin();
        ciNode != m_network->nodes.constEnd();
        ciNode++)
    {
        QStandardItem *itemECU = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_ECU],
            ciNode.value().name);
        itemECU->setData(MARK_ITEM_CAT_ECU_ECU, ROLE_DBC_MARK);
        itemECUs->appendRow(itemECU);

        item = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_ENV],
            QStringLiteral("Environment Variables"));
        itemECU->appendRow(item);

        item = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Node],
            ciNode.value().name);
        item->setData(MARK_ITEM_CAT_NETWORK_NODE, ROLE_DBC_MARK);
        itemECU->appendRow(item);
    }
}

void DbWindow::tvAddNodeENVVar()
{
    QStandardItem *item;

    item = new QStandardItem(
        GblData::m_publicIconMap[ITEM_ICON_ENV],
        QStringLiteral("Environment Variables"));
    item->setData(MARK_CATEGORY_ENV, ROLE_DBC_MARK);
    m_modelTree->appendRow(item);
}

void DbWindow::tvAddNodeNetworkNodes()
{
    QStandardItem *item;

    QStandardItem *itemNNode = new QStandardItem(
        GblData::m_publicIconMap[ITEM_ICON_Node],
        QStringLiteral("Network nodes"));
    itemNNode->setData(MARK_CATEGORY_NODE, ROLE_DBC_MARK);
    m_modelTree->appendRow(itemNNode);

    QMap<QString, Vector::DBC::Node>::const_iterator ciNode;

    for (ciNode = m_network->nodes.constBegin();
        ciNode != m_network->nodes.constEnd();
        ciNode++)
    {
        QStandardItem *itemNode = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Node],
            ciNode.value().name);
        itemNode->setData(MARK_ITEM_CAT_NODES_NODE, ROLE_DBC_MARK);
        itemNNode->appendRow(itemNode);

        QStandardItem *itemTxMsg = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Message],
            QStringLiteral("Tx Messages"));
        itemTxMsg->setData(MARK_ITEM_CAT_NODES_TXMESSAGES, ROLE_DBC_MARK);
        itemNode->appendRow(itemTxMsg);

        QStandardItem *itemRxMsg = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Message],
            QStringLiteral("Rx Messages"));
        itemRxMsg->setData(MARK_ITEM_CAT_NODES_RXMESSAGES, ROLE_DBC_MARK);
        itemNode->appendRow(itemRxMsg);

        QStandardItem *itemTxMapSignal = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Signal],
            QStringLiteral("Mapped Tx Signals"));
        itemTxMapSignal->setData(MARK_ITEM_CAT_NODES_TXMAPSIGS, ROLE_DBC_MARK);
        itemNode->appendRow(itemTxMapSignal);

        QStandardItem *itemRxMapSignal = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Signal],
            QStringLiteral("Mapped Rx Signals"));
        itemRxMapSignal->setData(MARK_ITEM_CAT_NODES_RXMAPSIGS, ROLE_DBC_MARK);
        itemNode->appendRow(itemRxMapSignal);

        QList<Vector::DBC::Message *> xMsgs;
        xMsgs = GblData::dbcGetTxMessages4Node(ciNode.value().name, m_network);
        for (auto txMsg : xMsgs)
        {
            QString msgStr = txMsg->name +
                QString(" (0x") + QString::number(txMsg->id, 16).toUpper() + QString(")");
            item = new QStandardItem(
                GblData::m_publicIconMap[ITEM_ICON_Message],
                msgStr);

			item->setData(MARK_ITEM_CAT_NODES_TXMESSAGES_MSG, ROLE_DBC_MARK);
			item->setData(txMsg->id, ROLE_DBC_VALUE);
            itemTxMsg->appendRow(item);

            for (auto sig : txMsg->m_signals)
            {
                item = new QStandardItem(
                    GblData::m_publicIconMap[ITEM_ICON_Signal],
                    sig->name);
                item->setData(MARK_ITEM_CAT_NODES_TXMAPSIGS_SIG, ROLE_DBC_MARK);
                item->setData(txMsg->id, ROLE_DBC_VALUE);

                itemTxMapSignal->appendRow(item);
            }
        }

        xMsgs = GblData::dbcGetRxMessages4Node(ciNode.value().name, m_network);
        for (auto rxMsg : xMsgs)
        {
            QString msgStr = rxMsg->name +
                QString(" (0x") + QString::number(rxMsg->id, 16).toUpper() + QString(")");
            item = new QStandardItem(
                GblData::m_publicIconMap[ITEM_ICON_Message],
                msgStr);
			item->setData(MARK_ITEM_CAT_NODES_RXMESSAGES_MSG, ROLE_DBC_MARK);
			item->setData(rxMsg->id, ROLE_DBC_VALUE);
            itemRxMsg->appendRow(item);

            for (auto sig : rxMsg->m_signals)
            {
                item = new QStandardItem(
                    GblData::m_publicIconMap[ITEM_ICON_Signal],
                    sig->name);
                item->setData(MARK_ITEM_CAT_NODES_RXMAPSIGS_SIG, ROLE_DBC_MARK);
                item->setData(rxMsg->id, ROLE_DBC_VALUE);

                itemRxMapSignal->appendRow(item);
            }
        }
    }
}

void DbWindow::tvAddNodeMessages()
{
    QStandardItem *item;

    QStandardItem *itemMessages = new QStandardItem(
        GblData::m_publicIconMap[ITEM_ICON_Message],
        QStringLiteral("Messages"));
    itemMessages->setData(MARK_CATEGORY_MESSAGE, ROLE_DBC_MARK);
    m_modelTree->appendRow(itemMessages);

    for (auto message : m_network->messages)
    {
        QString sName = message->name +
            " (" +
            "0x" +
            QString::number(message->id, 16).toUpper() +
            ")";
        QStandardItem *itemMsg = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Message],
            sName);
        itemMsg->setData(MARK_ITEM_CAT_MESSAGES_MSG, ROLE_DBC_MARK);
        itemMsg->setData(message->id, ROLE_DBC_VALUE);
        itemMessages->appendRow(itemMsg);

        for (auto sig : message->m_signals)
        {
            item = new QStandardItem(
                GblData::m_publicIconMap[ITEM_ICON_Signal],
                sig->name);
            item->setData(MARK_ITEM_CAT_MESSAGES_MSG_SIGNAL, ROLE_DBC_MARK);
            item->setData(message->id, ROLE_DBC_VALUE);
            itemMsg->appendRow(item);
        }
    }
}

void DbWindow::tvAddNodeSignals()
{
    QStandardItem *item;

    QStandardItem *itemSignals = new QStandardItem(
        GblData::m_publicIconMap[ITEM_ICON_Signal],
        QStringLiteral("Signals"));
    itemSignals->setData(MARK_CATEGORY_SIGNAL, ROLE_DBC_MARK);
    m_modelTree->appendRow(itemSignals);

#ifdef SUPPORT_NETWORK_SIGNAL
    for (auto pSignal : m_network->pSignals)
    {
        QStandardItem *itemSignal = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Signal],
            pSignal->name);
        itemSignal->setData(MARK_ITEM_CAT_SIGNALS_SIG, ROLE_DBC_MARK);
        itemSignal->setData(pSignal->parentMessage->id, ROLE_DBC_VALUE);
        itemSignals->appendRow(itemSignal);

        if (!pSignal->valueDescriptions.empty())
        {
            QString vtName = "VtSig_" + pSignal->name;
            QStandardItem *itemSignalVt = new QStandardItem(
                GblData::m_publicIconMap[ITEM_ICON_Val],
                vtName);
            itemSignal->appendRow(itemSignalVt);

            for (auto ci = pSignal->valueDescriptions.constBegin();
                ci != pSignal->valueDescriptions.constEnd();
                ci++)
            {
                QString vtValue = "0x" + QString::number(ci.key(), 16).toUpper() +
                " : " + ci.value();
                item = new QStandardItem(
                    GblData::m_publicIconMap[ITEM_ICON_Val],
                    vtValue);
                itemSignalVt->appendRow(item);
            }
        }
    }
#else
    for (auto message : m_network->messages)
    for (auto sig : message.m_signals)
    {
        Vector::DBC::Signal pSignal = &sig;

        QStandardItem *itemSignal = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Signal],
            pSignal->name);
        itemSignal->setData(MARK_ITEM_CAT_SIGNALS_SIG, ROLE_DBC_MARK);
        itemSignal->setData(message.id, ROLE_DBC_VALUE);
        itemSignals->appendRow(itemSignal);

        if (!pSignal->valueDescriptions.empty())
        {
            QString vtName = "VtSig_" + pSignal->name;
            QStandardItem *itemSignalVt = new QStandardItem(
                GblData::m_publicIconMap[ITEM_ICON_Val],
                vtName);
            itemSignal->appendRow(itemSignalVt);

            for (auto ci = pSignal->valueDescriptions.constBegin();
                ci != pSignal->valueDescriptions.constEnd();
                ci++)
            {
                QString vtValue = "0x" + QString::number(ci.key(), 16).toUpper() +
                " : " + ci.value();
                item = new QStandardItem(
                    GblData::m_publicIconMap[ITEM_ICON_Val],
                    vtValue);
                itemSignalVt->appendRow(item);
            }
        }
    }
#endif
}

void DbWindow::buildTreeView()
{
    tvAddNodeNetworks();
    tvAddNodeECUs();
    tvAddNodeENVVar();
    tvAddNodeNetworkNodes();
    tvAddNodeMessages();
    tvAddNodeSignals();

    //ui->m_tvMain->setModel(m_modelTree);

    // setup filter model
    m_sortModel->setSourceModel(m_modelTree);
    m_sortModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_sortModel->setFilterKeyColumn(-1);
    ui->m_tvMain->setModel(m_sortModel);
    ui->m_tvMain->expand(m_sortModel->index(0, 0));
}

void DbWindow::prebuildTableView()
{
#ifdef TRY_DELTA_MODEL
    m_deltaModel->removeRows(0, m_deltaModel->rowCount());
#endif
    m_modelTable->removeRows(0, m_modelTable->rowCount());
    ui->m_tblMain->reset();
}

void DbWindow::postbuildTableView()
{
    ui->m_tblMain->setModel(m_modelTable);
    // resize will cause the table slow
    //ui->m_tblMain->resizeColumnsToContents();
    ui->m_tblMain->setColumnWidth(0,180);
    ui->m_tblMain->setColumnWidth(1,240);
	// change the cell padding between rows
	QHeaderView *verticalHeader = ui->m_tblMain->verticalHeader();
	verticalHeader->setDefaultSectionSize(verticalHeader->fontMetrics().height()+5);
}

#ifdef TRY_DELTA_MODEL
void DbWindow::postbuildTableView_deltaModel()
{
    ui->m_tblMain->setModel(m_deltaModel);
    //ui->m_tblMain->resizeColumnsToContents();
    ui->m_tblMain->setColumnWidth(0,120);
    ui->m_tblMain->setColumnWidth(1,120);
}
#endif

void DbWindow::updateTableViewNetworks()
{
    int row = 0, col = 0, count = 0;
    QMap<QString, Vector::DBC::Attribute *> mapNA;
    QString strAttrValue;
    QStandardItem *item;

    prebuildTableView();

    //count = GblData::dbcGetNetworkAttributes(mapNA, m_network);
    count += 3; // add Name, Protocol and Comment
    m_modelTable->setColumnCount(count);

    m_modelTable->setHeaderData(col, Qt::Horizontal, QStringLiteral("Name"));
    QString dbcName = GblData::dbcGetDBName(m_curFile, m_network);
    item = new QStandardItem(GblData::m_publicIconMap[ITEM_ICON_Network], dbcName);
    m_modelTable->setItem(row, col++, item);

    m_modelTable->setHeaderData(col, Qt::Horizontal, QStringLiteral("Protocol"));
    item = new QStandardItem(QStringLiteral("CAN"));
    m_modelTable->setItem(row, col++, item);

    m_modelTable->setHeaderData(col, Qt::Horizontal, QStringLiteral("Comment"));
    item = new QStandardItem(QStringLiteral(""));
    m_modelTable->setItem(row, col++, item);

    postbuildTableView();
}

void DbWindow::updateTableViewTxMessages()
{
    int row = 0, col = 0, colCount = 0;
    QString qTempStr;
    std::set<std::string> setAttrsName;
    std::map<std::string, QString> mapAttr; // store attribute default value
    std::set<std::string>::iterator itSet;
    std::map<std::string, Vector::DBC::Attribute>::iterator itMap;
    QStandardItem *item;

    prebuildTableView();

    colCount = 6;
    m_modelTable->setColumnCount(colCount);

#ifndef F_NO_DEBUG
    qDebug() << "colCount = " << colCount << endl;
#endif

    col = 0;
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Message");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Node");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "ID");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "ID-Format");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "DLC");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Transmitter");

    /* loop over messages */
    for (auto message : m_network->messages)
    {
        if (!message->transmitter.isEmpty())
        {
            col = 0;

            item = new QStandardItem(
                GblData::m_publicIconMap[ITEM_ICON_Message],
                message->name);
            item->setData(MARK_ITEM_CAT_MESSAGES_MSG, ROLE_DBC_MARK);
            m_modelTable->setItem(row, col++, item);

            item = new QStandardItem(message->transmitter);
            m_modelTable->setItem(row, col++, item);

            QString sId = QString("0x") + QString::number(message->id, 16).toUpper();
            item = new QStandardItem(sId);
            m_modelTable->setItem(row, col++, item);

            item = new QStandardItem(QStringLiteral("CAN Standard"));
            m_modelTable->setItem(row, col++, item);

            item = new QStandardItem(QString::number(message->frameSize, 10));
            m_modelTable->setItem(row, col++, item);

            item = new QStandardItem(message->transmitter);
            m_modelTable->setItem(row, col++, item);

            row++;
        }
        else
        {
            for (auto transmitter : message->transmitters)
            {
                col = 0;

                item = new QStandardItem(
                    GblData::m_publicIconMap[ITEM_ICON_Message],
                    message->name);
                item->setData(MARK_ITEM_CAT_MESSAGES_MSG, ROLE_DBC_MARK);
                m_modelTable->setItem(row, col++, item);

                item = new QStandardItem(transmitter);
                m_modelTable->setItem(row, col++, item);

                QString sId = QString("0x") + QString::number(message->id, 16).toUpper();
                item = new QStandardItem(sId);
                m_modelTable->setItem(row, col++, item);

                item = new QStandardItem(QStringLiteral("CAN Standard"));
                m_modelTable->setItem(row, col++, item);

                item = new QStandardItem(QString::number(message->frameSize, 10));
                m_modelTable->setItem(row, col++, item);

                item = new QStandardItem(transmitter);
                m_modelTable->setItem(row, col++, item);

                row++;
            }
        }
    }

    postbuildTableView();

    statusBar()->showMessage(tr("%1 Messages").arg(row));
}

void DbWindow::updateTableViewNetworkSignals()
{
    int row = 0, colCount = 0;
    QMap<QString, QString> mapAttr; // store attribute default value

    prebuildTableView();

    colCount = 13;
    m_modelTable->setColumnCount(colCount);

#ifndef F_NO_DEBUG
    qDebug() << "colCount = " << colCount << endl;
#endif

    insertSignalAttributesHeader2Model(mapAttr);
    /* loop over signals */
    for (auto message : m_network->messages)
    for (auto sig : message->m_signals)
    {
        insertSignalAttributesValue2Model(row++, mapAttr, message.get(), sig.get());
    }

    postbuildTableView();
    statusBar()->showMessage(tr("%1 Signals").arg(row));
}

void DbWindow::insertSignalAttributesHeader2Model(QMap<QString, QString> &mapAttr)
{
    int col = 0;

    Q_UNUSED(mapAttr);

    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Name");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Message");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Multiplexing/Group");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Startbit");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Length");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Byte Order");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Value Type");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Factor");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Offset");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Minimum");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Maximum");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Unit");
    //m_modelTable->setHeaderData(col++, Qt::Horizontal, "Value Table");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Comment");
}

void DbWindow::insertSignalAttributesValue2Model(
    int row,
    QMap<QString, QString> &mapAttr,
    const Vector::DBC::Message *pMessage,
    const Vector::DBC::Signal *pSignal
    )
{
    int col = 0;
    QStandardItem *item;
    QString qTempStr;

    Q_UNUSED(mapAttr);

    item = new QStandardItem(
        GblData::m_publicIconMap[ITEM_ICON_Signal],
        pSignal->name);
    item->setData(MARK_ITEM_CAT_SIGNALS_SIG, ROLE_DBC_MARK);
    item->setData(pMessage->id, ROLE_DBC_VALUE);
    m_modelTable->setItem(row, col++, item);

    item = new QStandardItem(pMessage->name);
    m_modelTable->setItem(row, col++, item);

    QString tempStr = GblData::dbcGetMessageSignalGroup(
        pSignal->name,
        pMessage
        );
    if (tempStr.isEmpty())
    {
        item = new QStandardItem(QStringLiteral("-"));
    }
    else
    {
        item = new QStandardItem(tempStr);
    }
    m_modelTable->setItem(row, col++, item);

    /// @date: 2024.05.29 change by mahg
    /// @brief:我们软件显示的startbit和 canoe显示的不一致，通过算法，处理，显示一致
//    item = new QStandardItem(QString::number(pSignal->startBit, 10));
    //改为
    item = new QStandardItem(QString::number(pSignal->getSignalRealStartBit(), 10));
    //--------------------------------
    m_modelTable->setItem(row, col++, item);
/*
    if (pMessage->transmitter.empty())
    {
        item = new QStandardItem(QStringLiteral("<<multiple>>"));
    }
    else
    {
        item = new QStandardItem(QString::fromStdString(pMessage->transmitter));
    }
    m_modelTable->setItem(row, col++, item);
*/
    item = new QStandardItem(QString::number(pSignal->bitSize, 10));
    m_modelTable->setItem(row, col++, item);

    if (pSignal->byteOrder == Vector::DBC::ByteOrder::BigEndian)
        qTempStr = QObject::tr("Motorola");
    else
        qTempStr = QObject::tr("Intel");
    item = new QStandardItem(qTempStr);
    m_modelTable->setItem(row, col++, item);


    if (pSignal->valueType == Vector::DBC::ValueType::Unsigned)
        qTempStr = QObject::tr("Unsigned");
    else
        qTempStr = QObject::tr("Signed");
    item = new QStandardItem(qTempStr);
    m_modelTable->setItem(row, col++, item);

    item = new QStandardItem(QString::number(pSignal->factor, 10, 0));
    m_modelTable->setItem(row, col++, item);

    item = new QStandardItem(QString::number(pSignal->offset, 10, 0));
    m_modelTable->setItem(row, col++, item);

    item = new QStandardItem(QString::number(pSignal->minimumPhysicalValue, 10, 0));
    m_modelTable->setItem(row, col++, item);

    if (pSignal->maximumPhysicalValue < 65535)
        item = new QStandardItem(QString::number(pSignal->maximumPhysicalValue, 10, 0));
    else
        item = new QStandardItem(QObject::tr("%1").arg(pSignal->maximumPhysicalValue,0,'e',3));
    m_modelTable->setItem(row, col++, item);

    item = new QStandardItem(pSignal->unit);
    m_modelTable->setItem(row, col++, item);

    item = new QStandardItem(pSignal->comment);
    m_modelTable->setItem(row, col++, item);
}

void DbWindow::updateTableViewNetworkNode(QString nodeName)
{
    int row = 0, colCount = 0;
    QMap<QString, QString> mapAttr; // store attribute default value

    prebuildTableView();

    colCount = 13;
    m_modelTable->setColumnCount(colCount);

#ifndef F_NO_DEBUG
    qDebug() << "colCount = " << colCount << endl;
#endif

    insertSignalAttributesHeader2Model(mapAttr);

    QList<Vector::DBC::Message *> xMsgs;
    xMsgs = GblData::dbcGetTxMessages4Node(nodeName, m_network);
    for (auto txMsg : xMsgs)
    {
        for (auto sig : txMsg->m_signals)
        {
            insertSignalAttributesValue2Model(row++, mapAttr, txMsg, sig.get());
        }
    }

    xMsgs = GblData::dbcGetRxMessages4Node(nodeName, m_network);
    for (auto rxMsg : xMsgs)
    {
        for (auto sig : rxMsg->m_signals)
        {
            insertSignalAttributesValue2Model(row++, mapAttr, rxMsg, sig.get());
        }
    }

    postbuildTableView();
    statusBar()->showMessage(tr("%1 Signals").arg(row));
}

// TABLE ECUs ------------------------------------------------------------

void DbWindow::updateTableViewECUs()
{
    int row = 0;

    prebuildTableView();

    m_modelTable->setColumnCount(3);
    m_modelTable->setHeaderData(0, Qt::Horizontal, "Name");
    m_modelTable->setHeaderData(1, Qt::Horizontal, "Comment");
    m_modelTable->setHeaderData(2, Qt::Horizontal, "");

    for (auto node: m_network->nodes)
    {
        QStandardItem *item = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_ECU], node.name);
        item->setData(MARK_ITEM_CAT_ECU_ECU, ROLE_DBC_MARK);
        m_modelTable->setItem(row, 0, item);

        item = new QStandardItem(QStringLiteral(""));
        m_modelTable->setItem(row, 1, item);

        row++;
    }

    postbuildTableView();
}

void DbWindow::updateTableViewECUsECU(QString ecuName)
{
    int row = 0, col = 0, colCount = 0;
    QMap<QString, Vector::DBC::Node>::const_iterator itNodes;
    QStandardItem *item;

    prebuildTableView();

    if ((itNodes = m_network->nodes.find(ecuName)) == m_network->nodes.constEnd())
        return;

    colCount = 3;
    m_modelTable->setColumnCount(colCount);

    m_modelTable->setHeaderData(col, Qt::Horizontal, "Node");
    item = new QStandardItem(
        GblData::m_publicIconMap[ITEM_ICON_Node],
        itNodes.value().name);
    item->setData(MARK_ITEM_CAT_NODES_NODE, ROLE_DBC_MARK);
    m_modelTable->setItem(row, col++, item);

    m_modelTable->setHeaderData(col, Qt::Horizontal, "ECU");
    item = new QStandardItem(itNodes.value().name);
    m_modelTable->setItem(row, col++, item);

    m_modelTable->setHeaderData(col, Qt::Horizontal, "Comment");
    item = new QStandardItem(QStringLiteral(""));
    m_modelTable->setItem(row, col++, item);

    postbuildTableView();
}

// TABLE Environment Variables ------------------------------------------------------------
void DbWindow::updateTableViewEnvVars()
{
    int col = 0, row = 0;
    QString qTempStr;

    prebuildTableView();
#if 0
    m_modelTable->setColumnCount(10);
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Name");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Type");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Unit");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Minimum");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Maximum");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Initial Value");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Length [Byte]");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Access");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Value Table");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Comment");

    for (auto ev: m_network->environmentVariables)
    {
        col = 0;

        QString qTempStr = QString::fromStdString(ev.second.name);
        QStandardItem *item = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_ENV], qTempStr);
        m_modelTable->setItem(row, col++, item);

        if (ev.second.type == Vector::DBC::EnvironmentVariable::Type::Integer)
            qTempStr = QObject::tr("Integer");
        else if (ev.second.type == Vector::DBC::EnvironmentVariable::Type::Float)
            qTempStr = QObject::tr("Float");
        else if (ev.second.type == Vector::DBC::EnvironmentVariable::Type::String)
            qTempStr = QObject::tr("String");
        else
            qTempStr = QObject::tr("Data");
        item = new QStandardItem(qTempStr);
        m_modelTable->setItem(row, col++, item);

        item = new QStandardItem(QString::fromStdString(ev.second.unit));
        m_modelTable->setItem(row, col++, item);

        item = new QStandardItem(QString::number(ev.second.minimum, 10, 0));
        m_modelTable->setItem(row, col++, item);

        if (ev.second.maximum < 65535)
            item = new QStandardItem(QString::number(ev.second.maximum, 10, 0));
        else
            item = new QStandardItem(QObject::tr("%1").arg(ev.second.maximum,0,'e',3));
        m_modelTable->setItem(row, col++, item);

        if (ev.second.initialValue < 65535)
            item = new QStandardItem(QString::number(ev.second.initialValue, 10, 0));
        else
            item = new QStandardItem(QObject::tr("%1").arg(ev.second.initialValue,0,'e',3));
        m_modelTable->setItem(row, col++, item);

        item = new QStandardItem(QString::number(ev.second.dataSize, 10, 0));
        m_modelTable->setItem(row, col++, item);

        if (ev.second.accessType == Vector::DBC::EnvironmentVariable::AccessType::Unrestricted)
            qTempStr = QObject::tr("Unrestricted");
        else if (ev.second.accessType == Vector::DBC::EnvironmentVariable::AccessType::Read)
            qTempStr = QObject::tr("Read");
        else if (ev.second.accessType == Vector::DBC::EnvironmentVariable::AccessType::Write)
            qTempStr = QObject::tr("Write");
        else
            qTempStr = QObject::tr("ReadWrite");
        item = new QStandardItem(qTempStr);
        m_modelTable->setItem(row, col++, item);

        if (!ev.second.valueDescriptions.empty())
        {
            qTempStr = "VtSig_" + QString::fromStdString(ev.second.name);
        }
        else
        {
            qTempStr = "-";
        }
        item = new QStandardItem(qTempStr);
        m_modelTable->setItem(row, col++, item);

        item = new QStandardItem(QString::fromStdString(ev.second.comment));
        m_modelTable->setItem(row, col++, item);

        row++;
    }
#endif
    postbuildTableView();
}

// TABLE Network Nodes ------------------------------------------------------------

void DbWindow::updateTableViewNodes()
{
    int row = 0, col = 0, colCount = 0;
    QStandardItem *item;

    prebuildTableView();

    colCount = 3;
    m_modelTable->setColumnCount(colCount);
#ifndef F_NO_DEBUG
    qDebug() << "colCount = " << colCount << endl;
#endif

    col = 0;
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Name");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Address");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Comment");

    for(auto node : m_network->nodes)
    {
        col = 0;

        item = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Node],
            node.name);
        item->setData(MARK_ITEM_CAT_NODES_NODE, ROLE_DBC_MARK);
        m_modelTable->setItem(row, col++, item);

        item = new QStandardItem(QStringLiteral("0x00"));
        m_modelTable->setItem(row, col++, item);

        item = new QStandardItem(node.comment);
        m_modelTable->setItem(row, col++, item);

        row++;
    }

    postbuildTableView();

    statusBar()->showMessage(tr("%1 Nodes").arg(row));
}

void DbWindow::updateTableViewNodesMessages(QString nodeName, int msgType)
{
    int row = 0, col = 0, colCount = 0;
    QString qTempStr;
    QMap<QString, QString> mapAttr;
    QStandardItem *item;

    prebuildTableView();

    colCount = 6;
    m_modelTable->setColumnCount(colCount);

    col = 0;
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Message");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Node");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "ID");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "ID-Format");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "DLC");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Comment");

    QList<Vector::DBC::Message *> xMsgs;
    if (msgType == TYPE_TX_OBJECT)
        xMsgs = GblData::dbcGetTxMessages4Node(nodeName, m_network);
    else
        xMsgs = GblData::dbcGetRxMessages4Node(nodeName, m_network);

    for (auto xMsg : xMsgs)
    {
        col = 0;

        item = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Message],
            xMsg->name);
        item->setData(MARK_ITEM_CAT_MESSAGES_MSG, ROLE_DBC_MARK);
        m_modelTable->setItem(row, col++, item);

        item = new QStandardItem(nodeName);
        m_modelTable->setItem(row, col++, item);

        QString sId = QString("0x") + QString::number(xMsg->id, 16).toUpper();
        item = new QStandardItem(sId);
        m_modelTable->setItem(row, col++, item);

        item = new QStandardItem(QStringLiteral("CAN Standard"));
        m_modelTable->setItem(row, col++, item);

        item = new QStandardItem(QString::number(xMsg->frameSize, 10));
        m_modelTable->setItem(row, col++, item);

        item = new QStandardItem(xMsg->comment);
        m_modelTable->setItem(row, col++, item);

        row++;
    }

	postbuildTableView();
}

void DbWindow::updateTableViewNodesMessagesMsg(unsigned int msgId)
{
    int row = 0, colCount = 0;
    QMap<unsigned int, Vector::DBC::PMessage>::const_iterator itMsg;
    QMap<QString, QString> mapAttr;

#ifndef F_NO_DBEUG
	/* find the message id */
    qDebug() << "msg id = " << msgId << endl;
#endif

    itMsg = m_network->messages.find(msgId);
    if (itMsg == m_network->messages.constEnd())
        return;

    prebuildTableView();

    colCount = 13;
    m_modelTable->setColumnCount(colCount);

    insertSignalAttributesHeader2Model(mapAttr);

    for (auto sig : itMsg.value()->m_signals)
    {
        insertSignalAttributesValue2Model(row, mapAttr, itMsg.value().get(), sig.get());
        row++;
    }

}

void DbWindow::updateTableViewNodesMappedSignals(QString nodeName, int type)
{
    int row = 0, colCount = 0;
    QMap<QString, QString> mapAttr;

    prebuildTableView();

    colCount = 13;
    m_modelTable->setColumnCount(colCount);

    insertSignalAttributesHeader2Model(mapAttr);
    QList<Vector::DBC::Message *> xMsgs;
    if (type == TYPE_TX_OBJECT)
        xMsgs = GblData::dbcGetTxMessages4Node(nodeName, m_network);
    else
        xMsgs = GblData::dbcGetRxMessages4Node(nodeName, m_network);

    for (auto xMsg : xMsgs)
    {
        for (auto sig : xMsg->m_signals)
        {
            insertSignalAttributesValue2Model(row, mapAttr, xMsg, sig.get());
            row++;
        }
    }

}

void DbWindow::updateTableViewNodesMappedSignalsSignal(QString nodeName, QString sigName, int type)
{
    int row = 0, colCount = 0;
    QMap<QString, QString> mapAttr;
    Vector::DBC::Signal *pSignal;
    Vector::DBC::Message *pMessage;

    if (type == TYPE_TX_OBJECT)
        pSignal = GblData::dbcGetTxSignal4Node(nodeName, sigName, &pMessage, m_network);
    else
        pSignal = GblData::dbcGetRxSignal4Node(nodeName, sigName, &pMessage, m_network);

    if (pSignal == nullptr)
        return;

    prebuildTableView();

    colCount = 13;
    m_modelTable->setColumnCount(colCount);

    insertSignalAttributesHeader2Model(mapAttr);
    insertSignalAttributesValue2Model(row, mapAttr, pMessage, pSignal);
}

// TABLE Network Messages ------------------------------------------------------------

void DbWindow::updateTableViewMessages()
{
    int row = 0, col = 0, colCount = 0;
    QString qTempStr;
    std::set<std::string> setAttrsName;
    std::map<std::string, QString> mapAttr; // store attribute default value
    std::set<std::string>::iterator itSet;
    std::map<std::string, Vector::DBC::Attribute>::iterator itMap;
    QStandardItem *item;

    prebuildTableView();

    colCount = 5;
#ifndef F_NO_DEBUG
    qDebug() << "colCount = " << colCount << endl;
#endif

    m_modelTable->setColumnCount(colCount);

    col = 0;
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Name");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "ID");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "ID-Format");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "DLC");
    m_modelTable->setHeaderData(col++, Qt::Horizontal, "Transmitter");

    /* loop over messages */
    for (auto message : m_network->messages)
    {
        col = 0;

        item = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Message],
            message->name);
        item->setData(MARK_ITEM_CAT_MESSAGES_MSG, ROLE_DBC_MARK);
        m_modelTable->setItem(row, col++, item);

        QString sId = QString("0x") + QString::number(message->id, 16).toUpper();
        item = new QStandardItem(sId);
        m_modelTable->setItem(row, col++, item);

        item = new QStandardItem(QStringLiteral("CAN Standard"));
        m_modelTable->setItem(row, col++, item);

        item = new QStandardItem(QString::number(message->frameSize, 10));
        m_modelTable->setItem(row, col++, item);

        if (message->transmitters.size() > 0)
        {
            item = new QStandardItem(QStringLiteral("-- Multiple Transmitters --"));
        }
        else
        {
            item = new QStandardItem(message->transmitter);
        }
        m_modelTable->setItem(row, col++, item);

        row++;
    }

    postbuildTableView();
    statusBar()->showMessage(tr("%1 Messages").arg(row));
}

void DbWindow::updateTableViewSignals()
{
    int row = 0, colCount = 0;
    QMap<QString, QString> mapAttr; // store attribute default value

    prebuildTableView();

    colCount = 13;

#ifdef ATTRIBUTE_TABLE_LIST
    GblData::dbcGetAttributesDefault(
        mapAttr,
        Vector::DBC::AttributeDefinition::ObjectType::Signal,
        m_network);

    colCount += mapAttr.size();
#endif

#ifndef F_NO_DEBUG
    qDebug() << "colCount = " << colCount << endl;
#endif

#ifdef TRY_DELTA_MODEL
    postbuildTableView_deltaModel();
    statusBar()->showMessage(tr("%1 Signals").arg(m_deltaModel->rowCount()));
#else
    m_modelTable->setColumnCount(colCount);

    insertSignalAttributesHeader2Model(mapAttr);

#ifdef SUPPORT_NETWORK_SIGNAL
    for (auto pSignal : m_network->pSignals)
    {
        insertSignalAttributesValue2Model(row++, mapAttr, pSignal->parentMessage, pSignal.get());
    }
#else
    for (auto message : m_network->messages)
    for (auto sig : message.m_signals)
    {
        insertSignalAttributesValue2Model(row++, mapAttr, &message, &sig);
    }
#endif
    postbuildTableView();
    statusBar()->showMessage(tr("%1 Signals").arg(row));
#endif
}

void DbWindow::updateTableViewSignalsSignal(QString sigName, unsigned int msgId)
{
    int row = 0, colCount = 0;
    QMap<QString, QString> mapAttr;
    QMap<unsigned int, Vector::DBC::PMessage>::const_iterator itMsg;
    QMap<QString, Vector::DBC::PSignal>::const_iterator itSignal;

    itMsg = m_network->messages.find(msgId);
	if (itMsg == m_network->messages.constEnd())
        return;

    itSignal = itMsg.value()->m_signals.find(sigName);
    if (itSignal == itMsg.value()->m_signals.constEnd())
		return;

    prebuildTableView();

    colCount = 13;
    m_modelTable->setColumnCount(colCount);

    insertSignalAttributesHeader2Model(mapAttr);
    insertSignalAttributesValue2Model(row, mapAttr, itMsg.value().get(), itSignal.value().get());
}

void DbWindow::buildTableView()
{
    updateTableViewNetworks();
}

bool DbWindow::loadFile(const QString &fileName)
{
    if ((fileName.isEmpty()) || (!QFile::exists(fileName)))
    {
#ifndef F_NO_DEBUG
        qDebug() << "Filename is empty or file not exist " << endl;
#endif
        return false;
    }

    setCurrentFile(fileName);

    if (m_dbcFile->load(fileName) != Vector::DBC::Status::Ok)
    {
#ifndef F_NO_DEBUG
        qDebug() << "Fail to open file " << m_curFile << endl;
#endif
        return false;
    }
	m_network = m_dbcFile->network();
#ifdef TRY_DELTA_MODEL
    m_deltaModel->setNetwork(m_network);
#endif
    buildTreeView();
    buildTableView();

    return true;
}

QString DbWindow::strippedName(const QString &fullFileName)
{
    return QFileInfo(fullFileName).fileName();
}

QString DbWindow::userFriendlyCurrentFile()
{
    return strippedName(m_curFile);
}

void DbWindow::setCurrentFile(const QString &fileName)
{
    m_curFile = QFileInfo(fileName).canonicalFilePath();
    m_isUntitled = false;
    //document()->setModified(false);
    setWindowModified(false);
    setWindowTitle(userFriendlyCurrentFile() + "[*]");
}

void DbWindow::popupDialog(const int itemType, const QStandardItemModel *model,
                           const QSortFilterProxyModel *sortModel, const QModelIndex &index)
{
    QString s;

#ifndef F_NO_DEBUG
    qDebug() << tr("selected itemType = %1").arg(itemType);
#endif

    switch(itemType) {
    case MARK_OBJECT_NETWORK: {
        Dialog_Network *dialog = new Dialog_Network(this);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        s = QString("Network\"") + index.data().toString() + QString("\"");
        dialog->setWindowTitle(s);
        //dialog->setOperateItemValue(index.data().toString());
        dialog->setOperateItemIndex(index);
        dialog->updateUIContents();
        dialog->exec();
        break;
    }
    case MARK_ITEM_CAT_MESSAGES_MSG:
    case MARK_ITEM_CAT_NODES_TXMESSAGES_MSG:
    case MARK_ITEM_CAT_NODES_RXMESSAGES_MSG: {
        Dialog_Message *dialog = new Dialog_Message(this);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        s = QString("Message\"") + index.data().toString() + QString("\"");
        dialog->setWindowTitle(s);
        dialog->setNetwork(m_network);
        dialog->setObjectInfo(index.data().toString());
        dialog->updateUIContents();
        dialog->exec();
        break;
    }
    case MARK_ITEM_CAT_SIGNALS_SIG:
    case MARK_ITEM_CAT_MESSAGES_MSG_SIGNAL:
    case MARK_ITEM_CAT_NODES_TXMAPSIGS_SIG:
    case MARK_ITEM_CAT_NODES_RXMAPSIGS_SIG: {
        Dialog_Signal *dialog = new Dialog_Signal(this);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        s = QString("Signal\"") + index.data().toString() + QString("\"");
        dialog->setWindowTitle(s);
        dialog->setNetwork(m_network);

        QStandardItem* currentItem;
        if (sortModel == NULL) {
            currentItem = model->itemFromIndex(index);
        } else {
            currentItem = getTreeViewItemBySortModel(ui->m_tvMain, sortModel, model, index);
        }
        if (currentItem == NULL)
            break;
        QVariant var = currentItem->data(ROLE_DBC_VALUE);
        unsigned int msgId = var.value<unsigned int>();
        dialog->setObjectInfo(index.data().toString() + ":" + QString::number(msgId));
        dialog->updateUIContents();
        dialog->exec();
        break;
    }
    case MARK_ITEM_CAT_ECU_ECU: {
        Dialog_Ecu_Ecu *dialog = new Dialog_Ecu_Ecu(index.data().toString(), m_network, this);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        s = QString("ECU\"") + index.data().toString() + QString("\"");
        dialog->setWindowTitle(s);
        dialog->exec();
        break;
    }
    case MARK_ITEM_CAT_NETWORK_NODE:
    case MARK_ITEM_CAT_NODES_NODE: {
        Dialog_Node *dialog = new Dialog_Node(index.data().toString(), m_network, this);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        s = QString("Node\"") + index.data().toString() + QString("\"");
        dialog->setWindowTitle(s);
        dialog->exec();
        break;
    }
    }
}

void DbWindow::on_m_tvMain_clicked(const QModelIndex &index)
{
    QString str;
    QStandardItem *currentItem =
            getTreeViewItemBySortModel(ui->m_tvMain, m_sortModel, m_modelTree, index);
    if (currentItem == NULL)
        return;
    QVariant var = currentItem->data(ROLE_DBC_MARK);

#ifndef F_NO_DEBUG
    qDebug() << "TREE ITEM" << var << " selected\n";
#endif
    switch(var.value<int>())
    {
        case MARK_CATEGORY_NETWORK:
            updateTableViewNetworks();
            break;
        case MARK_CATEGORY_ECU:
            updateTableViewECUs();
            break;
        case MARK_CATEGORY_ENV:
            updateTableViewEnvVars();
            break;
        case MARK_CATEGORY_NODE:
            updateTableViewNodes();
            break;
        case MARK_CATEGORY_MESSAGE:
            updateTableViewMessages();
            break;
        case MARK_CATEGORY_SIGNAL:
            updateTableViewSignals();
            break;
        case MARK_ITEM_CAT_NETWORK_TXMESSAGE:
            updateTableViewTxMessages();
            break;
        case MARK_ITEM_CAT_NETWORK_SIGNALS:
            updateTableViewNetworkSignals();
            break;
        case MARK_ITEM_CAT_NETWORK_NODE:
        case MARK_ITEM_CAT_NODES_NODE:
            updateTableViewNetworkNode(index.data().toString());
            break;
        case MARK_ITEM_CAT_ECU_ECU:
            updateTableViewECUsECU(index.data().toString());
            break;
        case MARK_ITEM_CAT_NODES_TXMESSAGES:
            updateTableViewNodesMessages(index.parent().data().toString(), TYPE_TX_OBJECT);
            break;
        case MARK_ITEM_CAT_NODES_RXMESSAGES:
            updateTableViewNodesMessages(index.parent().data().toString(), TYPE_RX_OBJECT);
            break;
        case MARK_ITEM_CAT_NODES_TXMAPSIGS:
            updateTableViewNodesMappedSignals(index.parent().data().toString(), TYPE_TX_OBJECT);
            break;
        case MARK_ITEM_CAT_NODES_RXMAPSIGS:
            updateTableViewNodesMappedSignals(index.parent().data().toString(), TYPE_RX_OBJECT);
            break;
		case MARK_ITEM_CAT_NODES_TXMESSAGES_MSG:
		case MARK_ITEM_CAT_NODES_RXMESSAGES_MSG:
		{
			QVariant var = currentItem->data(ROLE_DBC_VALUE);
            unsigned int msgId = var.value<unsigned int>();
            updateTableViewNodesMessagesMsg(msgId);
            break;
		}
        case MARK_ITEM_CAT_NODES_TXMAPSIGS_SIG:
            updateTableViewNodesMappedSignalsSignal(
                index.parent().parent().data().toString(),
                index.data().toString(),
                TYPE_TX_OBJECT);
            break;
        case MARK_ITEM_CAT_NODES_RXMAPSIGS_SIG:
            updateTableViewNodesMappedSignalsSignal(
                index.parent().parent().data().toString(),
                index.data().toString(),
                TYPE_RX_OBJECT);
            break;
        case MARK_ITEM_CAT_MESSAGES_MSG:
        {
            QVariant var = currentItem->data(ROLE_DBC_VALUE);
            unsigned int msgId = var.value<unsigned int>();
            updateTableViewNodesMessagesMsg(msgId);
            break;
        }
        case MARK_ITEM_CAT_MESSAGES_MSG_SIGNAL:
        case MARK_ITEM_CAT_SIGNALS_SIG:
        {
            QVariant var = currentItem->data(ROLE_DBC_VALUE);
            unsigned int msgId = var.value<unsigned int>();
            updateTableViewSignalsSignal(index.data().toString(), msgId);
            break;
        }
    }
}

void DbWindow::on_m_tvMain_doubleClicked(const QModelIndex &index)
{
    QString str;
    QStandardItem *currentItem =
            getTreeViewItemBySortModel(ui->m_tvMain, m_sortModel, m_modelTree, index);
    if (currentItem == NULL)
        return;
    QVariant varObject = currentItem->data(ROLE_DBC_MARK);

    int objectType = varObject.value<int>();

#ifndef F_NO_DEBUG
    qDebug() << "doubleClicked on treeView\n";
#endif

    popupDialog(objectType, m_modelTree, m_sortModel, index);
}

void DbWindow::on_m_tblMain_doubleClicked(const QModelIndex &index)
{
    QString str;
    QModelIndex indexC0;

    indexC0 = index.sibling(index.row(), 0);
    if (!indexC0.isValid()) return;

    QStandardItem* currentItem = m_modelTable->itemFromIndex(indexC0);
    QVariant varObject = currentItem->data(ROLE_DBC_MARK);

    int objectType = varObject.value<int>();

#ifndef F_NO_DEBUG
    qDebug() << "doubleClicked on tableView\n";
#endif

    popupDialog(objectType, m_modelTable, NULL, indexC0);
}
