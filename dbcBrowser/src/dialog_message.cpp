#include "dialog_message.h"
#include "ui_dialog_message.h"
#include "gbldata.h"

#include <QDebug>

Dialog_Message::Dialog_Message(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog_Message)
{
    ui->setupUi(this);
}

Dialog_Message::~Dialog_Message()
{
    delete ui;
}

void Dialog_Message::setObjectInfo(QString s)
{
    bool ok;

    m_objInfo = s;

    if (!m_pNetwork) return;

    QString msgName = m_objInfo.split(" ").at(0);
    if (m_objInfo.indexOf("(") != -1)
    {
        int idxStart = (m_objInfo.indexOf("(") + 1);
        int idxEnd = (m_objInfo.indexOf(")") - 1);
        QString sMsgId = m_objInfo.mid(idxStart, (idxEnd-idxStart+1));
        quint32 msgId = sMsgId.toUInt(&ok, 0);
        m_pMessage = m_pNetwork->findMsgByID(msgId);
#ifndef F_NO_DEBUG
        qDebug() << "sMsgId = " << sMsgId << "," << idxStart << "," << idxEnd <<", id = " << msgId;
#endif
    }
    else
    {
        m_pMessage = m_pNetwork->findMsgByName(msgName);
    }
}

void Dialog_Message::updateUIContents()
{
    if (m_pMessage)
    {
        ui->m_leName->setText(m_pMessage->name);

        QString sId = "0x" + QString::number(m_pMessage->id, 16).toUpper();
        ui->m_leId->setText(sId);
        ui->m_sbDlc->setRange(1, 255);
        ui->m_sbDlc->setValue(m_pMessage->frameSize);

        if (m_pMessage->transmitter.isEmpty())
        {
            for (int i=m_pMessage->transmitters.size()-1; i>=0; i--)
            {
                ui->m_cbTransmitter->addItem(m_pMessage->transmitters.at(i));
            }
        }
        else
        {
            ui->m_cbTransmitter->addItem(m_pMessage->transmitter);
        }
        ui->m_cbTransmitter->setCurrentIndex(0);
        ui->m_leCycle->setText("0");
    }

    ui->m_leName->setReadOnly(true);
    ui->m_cbType->setDisabled(true);
    ui->m_leId->setReadOnly(true);
    ui->m_sbDlc->setDisabled(true);
    ui->m_cbTransmitter->setDisabled(true);
    ui->m_cbTx->setDisabled(true);
    ui->m_leCycle->setReadOnly(true);
    setStyleSheet("QLineEdit[readOnly=\"true\"] {"
                  "color: #808080;"
                  "background-color: #F0F0F0;"
                  "border: 1px solid #B0B0B0;"
                  "border-radius: 0px;}");

    m_modelTree     = new QStandardItemModel(ui->m_tvAttr);
    m_modelTree->setHorizontalHeaderLabels(QStringList() << QStringLiteral("Attribute") << QStringLiteral("Value"));

    m_modelSignals  = new QStandardItemModel(ui->m_tblSignals);
    m_modelTransmitters = new QStandardItemModel(ui->m_tblTransmitters);
    m_modelReceivers = new QStandardItemModel(ui->m_tblReceivers);

    updateTableViewSignals();
    updateTableViewTransmitters();
    updateTableViewReceivers();
    buildTreeViewAttributes();
}

void Dialog_Message::prebuildTableView(QTableView *tv, QStandardItemModel *model)
{
    model->removeRows(0, model->rowCount());
    tv->reset();
}

void Dialog_Message::postbuildTableView(QTableView *tv, QStandardItemModel *model)
{
    tv->setModel(model);
    tv->resizeColumnsToContents();
    tv->setColumnWidth(0,120);
    tv->setColumnWidth(1,120);
}

void Dialog_Message::updateTableViewSignals()
{
    int row = 0, col = 0, colCount = 0;
    QStandardItem *item;
    QString qTempStr;

    if (m_pMessage == NULL) return;

    prebuildTableView(ui->m_tblSignals, m_modelSignals);

#ifndef F_NO_DEBUG
    qDebug() << "colCount = " << colCount << endl;
#endif

    colCount = 7;
    m_modelSignals->setColumnCount(colCount);

    col = 0;
    m_modelSignals->setHeaderData(col++, Qt::Horizontal, "Signal");
    m_modelSignals->setHeaderData(col++, Qt::Horizontal, "Message");
    m_modelSignals->setHeaderData(col++, Qt::Horizontal, "Multiplexing/Group");
    m_modelSignals->setHeaderData(col++, Qt::Horizontal, "Startbit");
    m_modelSignals->setHeaderData(col++, Qt::Horizontal, "Length");
    m_modelSignals->setHeaderData(col++, Qt::Horizontal, "Byte Order");
    m_modelSignals->setHeaderData(col++, Qt::Horizontal, "Value Type");

    for (auto sig : m_pMessage->m_signals)
    {
        col = 0;

        Vector::DBC::Signal *pSignal = sig.get();
        item = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Signal],
            pSignal->name);
        m_modelSignals->setItem(row, col++, item);

        item = new QStandardItem(m_pMessage->name);
        m_modelSignals->setItem(row, col++, item);

        QString tempStr = GblData::dbcGetMessageSignalGroup(
            pSignal->name,
            m_pMessage
            );
        if (tempStr.isEmpty())
        {
            item = new QStandardItem(QStringLiteral("-"));
        }
        else
        {
            item = new QStandardItem(tempStr);
        }
        m_modelSignals->setItem(row, col++, item);

        item = new QStandardItem(QString::number(pSignal->getSignalRealStartBit(), 10));
        m_modelSignals->setItem(row, col++, item);

        item = new QStandardItem(QString::number(pSignal->bitSize, 10));
        m_modelSignals->setItem(row, col++, item);

        if (pSignal->byteOrder == Vector::DBC::ByteOrder::BigEndian)
            qTempStr = QObject::tr("Motorola");
        else
            qTempStr = QObject::tr("Intel");
        item = new QStandardItem(qTempStr);
        m_modelSignals->setItem(row, col++, item);


        if (pSignal->valueType == Vector::DBC::ValueType::Unsigned)
            qTempStr = QObject::tr("Unsigned");
        else
            qTempStr = QObject::tr("Signed");
        item = new QStandardItem(qTempStr);
        m_modelSignals->setItem(row, col++, item);

        row++;
    }

    postbuildTableView(ui->m_tblSignals, m_modelSignals);

}

void Dialog_Message::updateTableViewTransmitters()
{
    int row = 0, col = 0, colCount = 0;
    QStandardItem *item;
    QString qTempStr;

    if (m_pMessage == NULL) return;

    prebuildTableView(ui->m_tblTransmitters, m_modelTransmitters);

#ifndef F_NO_DEBUG
    qDebug() << "colCount = " << colCount << endl;
#endif

    colCount = 2;
    m_modelTransmitters->setColumnCount(colCount);

    col = 0;
    m_modelTransmitters->setHeaderData(col++, Qt::Horizontal, "Name");
    m_modelTransmitters->setHeaderData(col++, Qt::Horizontal, "Address");

    if (m_pMessage->transmitter.isEmpty())
    {
        for (int i = 0; i < m_pMessage->transmitters.size(); i++)
        {
            col = 0;

            item = new QStandardItem(
                GblData::m_publicIconMap[ITEM_ICON_Node],
                m_pMessage->transmitters.at(i));
            m_modelTransmitters->setItem(row, col++, item);

            item = new QStandardItem(QStringLiteral("0x0"));
            m_modelTransmitters->setItem(row, col++, item);

            row++;
        }
    }
    else
    {
            col = 0;
            item = new QStandardItem(
                GblData::m_publicIconMap[ITEM_ICON_Node],
                m_pMessage->transmitter);
            m_modelTransmitters->setItem(row, col++, item);

            item = new QStandardItem(QStringLiteral("0x0"));
            m_modelTransmitters->setItem(row, col++, item);
    }

    postbuildTableView(ui->m_tblTransmitters, m_modelTransmitters);
}

void Dialog_Message::updateTableViewReceivers()
{
    int row = 0, col = 0, colCount = 0;
    QStandardItem *item;
    QString qTempStr;
    QStringList slNodes;

    if (m_pMessage == NULL) return;

    prebuildTableView(ui->m_tblReceivers, m_modelReceivers);

#ifndef F_NO_DEBUG
    qDebug() << "colCount = " << colCount << endl;
#endif

    colCount = 2;
    m_modelReceivers->setColumnCount(colCount);

    col = 0;
    m_modelReceivers->setHeaderData(col++, Qt::Horizontal, "Name");
    m_modelReceivers->setHeaderData(col++, Qt::Horizontal, "Address");

    slNodes = GblData::dbcGetRxNodesByMessage(m_pMessage);

    for (int i = 0; i < slNodes.size(); i++)
    {
        col = 0;

        item = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Node],
            slNodes.at(i));
        m_modelReceivers->setItem(row, col++, item);

        item = new QStandardItem(QStringLiteral("0x0"));
        m_modelReceivers->setItem(row, col++, item);

        row++;
    }

    postbuildTableView(ui->m_tblReceivers, m_modelReceivers);
}

void Dialog_Message::buildTreeViewAttributes()
{
    QString strAttrValue;
    QMap<QString, Vector::DBC::Attribute *> mapNA;

    GblData::dbcGetMessageAttributes(mapNA, m_pNetwork, m_pMessage);

    QStandardItem *itemCategory = new QStandardItem(
        GblData::m_publicIconMap[ITEM_ICON_Message],
        QStringLiteral("No category assigned"));
    m_modelTree->appendRow(itemCategory);

    QMap<QString, Vector::DBC::Attribute *>::const_iterator pairNA;
    for( pairNA=mapNA.constBegin(); pairNA!=mapNA.constEnd(); ++pairNA)
    {
        strAttrValue = GblData::dbcGetStrAttributeValue(
                pairNA.value(),
                Vector::DBC::AttributeDefinition::ObjectType::Message,
                m_pNetwork);

        QStandardItem *itemAttr = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Val],
            pairNA.key());
        itemCategory->appendRow(itemAttr);
        itemCategory->setChild(itemAttr->index().row(),1,new QStandardItem(strAttrValue));
    }

    ui->m_tvAttr->setModel(m_modelTree);
    ui->m_tvAttr->expandAll();
}

void Dialog_Message::on_m_btnCancel_clicked()
{
    close();
}

void Dialog_Message::on_m_btnOK_clicked()
{
    close();
}

void Dialog_Message::on_m_tvAttr_clicked(const QModelIndex &index)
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
