#include "dialog_node.h"
#include "ui_dialog_node.h"
#include "gbldata.h"

#include <QDebug>

Dialog_Node::Dialog_Node(QString s, Vector::DBC::Network *net, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog_Node)
{
    ui->setupUi(this);

    m_objInfo = s;
    m_pNetwork = net;

    m_pNode = m_pNetwork->findNodeByName(m_objInfo);

    if (m_pNode)
    {
        ui->m_leName->setText(m_pNode->name);
    }
    ui->m_leAddress->setText("0x0");

    ui->m_leName->setReadOnly(true);
    ui->m_leAddress->setReadOnly(true);
    setStyleSheet("QLineEdit[readOnly=\"true\"] {"
                  "color: #808080;"
                  "background-color: #F0F0F0;"
                  "border: 1px solid #B0B0B0;"
                  "border-radius: 0px;}");

    m_modelTree     = new QStandardItemModel(ui->m_tvAttrs);
    m_modelTree->setHorizontalHeaderLabels(QStringList() << QStringLiteral("Attribute") << QStringLiteral("Value"));

    m_modelMessages  = new QStandardItemModel(ui->m_tblTxMessages);
    m_modelTxSignals = new QStandardItemModel(ui->m_tblTxSignals);
    m_modelRxSignals = new QStandardItemModel(ui->m_tblRxSignals);
    m_modelECUs = new QStandardItemModel(ui->m_tblECUs);
    m_modelNetworks = new QStandardItemModel(ui->m_tblNetworks);

    buildTreeViewAttributes();
    updateTableViewMessages();
    updateTableViewMappedTxSignals();
    updateTableViewMappedRxSignals();
    updateTableViewECUs();
    updateTableViewNetworks();
}

Dialog_Node::~Dialog_Node()
{
    delete ui;
}

void Dialog_Node::prebuildTableView(QTableView *tv, QStandardItemModel *model)
{
    model->removeRows(0, model->rowCount());
    tv->reset();
}

void Dialog_Node::postbuildTableView(QTableView *tv, QStandardItemModel *model)
{
    tv->setModel(model);
    tv->resizeColumnsToContents();
    tv->setColumnWidth(0,120);
    tv->setColumnWidth(1,120);
}

void Dialog_Node::updateTableViewMessages()
{
    int row = 0, col = 0, colCount = 0;
    QStandardItem *item;
    QString qTempStr;
    QList<Vector::DBC::Message *> xMsgs;

    if (m_pNode == NULL) return;

    prebuildTableView(ui->m_tblTxMessages, m_modelMessages);

    colCount = 4;
    m_modelMessages->setColumnCount(colCount);

    col = 0;
    m_modelMessages->setHeaderData(col++, Qt::Horizontal, "Message");
    m_modelMessages->setHeaderData(col++, Qt::Horizontal, "ID");
    m_modelMessages->setHeaderData(col++, Qt::Horizontal, "ID-Format");
    m_modelMessages->setHeaderData(col++, Qt::Horizontal, "DLC");

    xMsgs = GblData::dbcGetTxMessages4Node(m_pNode->name, m_pNetwork);

    for (auto pMsg : xMsgs)
    {
        col = 0;
        item = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Message],
            pMsg->name);
        m_modelMessages->setItem(row, col++, item);

        item = new QStandardItem(Utility::formatHexNum(pMsg->id));
        m_modelMessages->setItem(row, col++, item);

        item = new QStandardItem(QStringLiteral("CAN Standard"));
        m_modelMessages->setItem(row, col++, item);

        item = new QStandardItem(QString::number(pMsg->frameSize, 10));
        m_modelMessages->setItem(row, col++, item);

        row++;
    }

    postbuildTableView(ui->m_tblTxMessages, m_modelMessages);
}

static inline void insertSignalAttributesHeader2Model(QStandardItemModel *model)
{
    int col = 0;

    model->setHeaderData(col++, Qt::Horizontal, "Name");
    model->setHeaderData(col++, Qt::Horizontal, "Message");
    model->setHeaderData(col++, Qt::Horizontal, "Multiplexing/Group");
    model->setHeaderData(col++, Qt::Horizontal, "Startbit");
    model->setHeaderData(col++, Qt::Horizontal, "Length");
    model->setHeaderData(col++, Qt::Horizontal, "Byte Order");
    model->setHeaderData(col++, Qt::Horizontal, "Value Type");
}

static inline void insertSignalAttributesValue2Model(
    int row,
    QStandardItemModel *model,
    const Vector::DBC::Message *pMessage,
    const Vector::DBC::Signal *pSignal
    )
{
    int col = 0;
    QStandardItem *item;
    QString qTempStr;

    item = new QStandardItem(
        GblData::m_publicIconMap[ITEM_ICON_Signal],
        pSignal->name);
    item->setData(MARK_ITEM_CAT_SIGNALS_SIG, ROLE_DBC_MARK);
    item->setData(pMessage->id, ROLE_DBC_VALUE);
    model->setItem(row, col++, item);

    item = new QStandardItem(pMessage->name);
    model->setItem(row, col++, item);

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
    model->setItem(row, col++, item);

    item = new QStandardItem(QString::number(pSignal->startBit, 10));
    model->setItem(row, col++, item);

    item = new QStandardItem(QString::number(pSignal->bitSize, 10));
    model->setItem(row, col++, item);

    if (pSignal->byteOrder == Vector::DBC::ByteOrder::BigEndian)
        qTempStr = QObject::tr("Motorola");
    else
        qTempStr = QObject::tr("Intel");
    item = new QStandardItem(qTempStr);
    model->setItem(row, col++, item);

    if (pSignal->valueType == Vector::DBC::ValueType::Unsigned)
        qTempStr = QObject::tr("Unsigned");
    else
        qTempStr = QObject::tr("Signed");
    item = new QStandardItem(qTempStr);
    model->setItem(row, col++, item);
}

void Dialog_Node::updateTableViewMappedTxSignals()
{
    int row = 0, col = 0, colCount = 0;

    if (m_pNode == NULL) return;

    prebuildTableView(ui->m_tblTxSignals, m_modelTxSignals);

    colCount = 7;
    m_modelTxSignals->setColumnCount(colCount);

    insertSignalAttributesHeader2Model(m_modelTxSignals);
    QList<Vector::DBC::Message *> xMsgs;

    xMsgs = GblData::dbcGetTxMessages4Node(m_pNode->name, m_pNetwork);

    for (auto xMsg : xMsgs)
    {
        for (auto sig : xMsg->m_signals)
        {
            insertSignalAttributesValue2Model(row, m_modelTxSignals, xMsg, sig.get());
            row++;
        }
    }

    postbuildTableView(ui->m_tblTxSignals, m_modelTxSignals);
}

void Dialog_Node::updateTableViewMappedRxSignals()
{
    int row = 0, col = 0, colCount = 0;

    if (m_pNode == NULL) return;

    prebuildTableView(ui->m_tblRxSignals, m_modelRxSignals);

    colCount = 7;
    m_modelRxSignals->setColumnCount(colCount);

    insertSignalAttributesHeader2Model(m_modelRxSignals);
    QList<Vector::DBC::Message *> xMsgs;

    xMsgs = GblData::dbcGetRxMessages4Node(m_pNode->name, m_pNetwork);

    for (auto xMsg : xMsgs)
    {
        for (auto sig : xMsg->m_signals)
        {
            insertSignalAttributesValue2Model(row, m_modelRxSignals, xMsg, sig.get());
            row++;
        }
    }

    postbuildTableView(ui->m_tblRxSignals, m_modelRxSignals);
}

void Dialog_Node::updateTableViewECUs()
{
    int row = 0, col = 0, colCount = 0;
    QStandardItem *item;

    if (m_pNode == NULL) return;

    prebuildTableView(ui->m_tblECUs, m_modelECUs);

    colCount = 2;
    m_modelECUs->setColumnCount(colCount);

    col = 0;
    m_modelECUs->setHeaderData(col++, Qt::Horizontal, "Name");
    m_modelECUs->setHeaderData(col++, Qt::Horizontal, "");

    col = 0;
    item = new QStandardItem(
        GblData::m_publicIconMap[ITEM_ICON_ECU],
        m_pNode->name);
    m_modelECUs->setItem(row, col++, item);

    postbuildTableView(ui->m_tblECUs, m_modelECUs);
}

void Dialog_Node::updateTableViewNetworks()
{
    int row = 0, col = 0, colCount = 0;
    QStandardItem *item;

    if (m_pNode == NULL) return;

    prebuildTableView(ui->m_tblNetworks, m_modelNetworks);

    colCount = 3;
    m_modelNetworks->setColumnCount(colCount);

    col = 0;
    m_modelNetworks->setHeaderData(col++, Qt::Horizontal, "Name");
    m_modelNetworks->setHeaderData(col++, Qt::Horizontal, "Protocol");
    m_modelNetworks->setHeaderData(col++, Qt::Horizontal, "");

    col = 0;
    item = new QStandardItem(
        GblData::m_publicIconMap[ITEM_ICON_Network],
        m_pNetwork->name);
    m_modelNetworks->setItem(row, col++, item);

    item = new QStandardItem(QStringLiteral("CAN"));
    m_modelNetworks->setItem(row, col++, item);

    postbuildTableView(ui->m_tblNetworks, m_modelNetworks);
}

void Dialog_Node::buildTreeViewAttributes()
{
    QString strAttrValue;
    QMap<QString, Vector::DBC::Attribute *> mapNA;

    GblData::dbcGetNodeAttributes(mapNA, m_pNetwork, m_pNode);

    QStandardItem *itemCategory = new QStandardItem(
        GblData::m_publicIconMap[ITEM_ICON_Node],
        QStringLiteral("No category assigned"));
    m_modelTree->appendRow(itemCategory);

    QMap<QString, Vector::DBC::Attribute *>::const_iterator pairNA;
    for( pairNA=mapNA.constBegin(); pairNA!=mapNA.constEnd(); ++pairNA)
    {
        strAttrValue = GblData::dbcGetStrAttributeValue(
                pairNA.value(),
                Vector::DBC::AttributeDefinition::ObjectType::Node,
                m_pNetwork);

        QStandardItem *itemAttr = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Val],
            pairNA.key());
        itemCategory->appendRow(itemAttr);
        itemCategory->setChild(itemAttr->index().row(),1,new QStandardItem(strAttrValue));
    }

    ui->m_tvAttrs->setModel(m_modelTree);
    ui->m_tvAttrs->expandAll();
}

void Dialog_Node::on_m_btnOK_clicked()
{
    close();
}

void Dialog_Node::on_m_btnCancel_clicked()
{
    close();
}

void Dialog_Node::on_m_tvAttrs_clicked(const QModelIndex &index)
{
    QModelIndex indexC0 = index.sibling(index.row(), 0);
    if (!indexC0.isValid()) return;

    QString idxData = indexC0.data().toString();
    QString text;

    //qDebug() << "click on index " << idxData;

    QString s = GblData::dbcDumpAttributeDefinitionByName(idxData, m_pNetwork);
    ui->m_leAd->setText(s);
    ui->m_leAd->home(false);
}
