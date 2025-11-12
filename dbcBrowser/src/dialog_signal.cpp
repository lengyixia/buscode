#include "dialog_signal.h"
#include "ui_dialog_signal.h"
#include "gbldata.h"

#include <QDebug>

Dialog_Signal::Dialog_Signal(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog_Signal)
{
    ui->setupUi(this);
    //ui->m_lblAd->setFixedWidth(sizeHint().width());
}

Dialog_Signal::~Dialog_Signal()
{
    delete ui;
}

void Dialog_Signal::setObjectInfo(QString s)
{
    m_objInfo = s;

#ifndef F_NO_DEBUG
    qDebug() << "m_objInfo = " << m_objInfo;
#endif
    QStringList sl = m_objInfo.split(":");
    QString signalName = sl.at(0);
    unsigned int msgId = sl.at(1).toUInt();

    if (!m_pNetwork) return;

    Vector::DBC::Message *pMsg = m_pNetwork->findMsgByID(msgId);
    if (!pMsg) return;

    m_pSignal = pMsg->findSignalByName(signalName);
}

void Dialog_Signal::updateUIContents()
{
#ifndef F_NO_DEBUG
    qDebug() << "tracing " << __FUNCTION__ << ", line " << __LINE__;
#endif

    if (m_pSignal)
    {
        ui->m_leName->setText(m_pSignal->name);
        ui->m_leLength->setText(QString::number(m_pSignal->bitSize));
        if (m_pSignal->byteOrder == Vector::DBC::ByteOrder::Motorola)
            ui->m_cbByteOrder->setCurrentIndex(0);
        else
            ui->m_cbByteOrder->setCurrentIndex(1);
        ui->m_leUnit->setText(m_pSignal->unit);
        if (m_pSignal->valueType == Vector::DBC::ValueType::Unsigned)
            ui->m_cbValueType->setCurrentIndex(0);
        else
            ui->m_cbValueType->setCurrentIndex(1);
        ui->m_leInit->setText(QStringLiteral("0"));
        ui->m_leFactor->setText(QString::number(m_pSignal->factor));
        ui->m_leOffset->setText(QString::number(m_pSignal->offset));
        ui->m_leMinimum->setText(QString::number(m_pSignal->minimumPhysicalValue));
        ui->m_leMaximum->setText(QString::number(m_pSignal->maximumPhysicalValue));

        if (!m_pSignal->valueDescriptions.isEmpty())
        {
            QString vtName = "VtSig_" + m_pSignal->name;
            ui->m_cbValue->addItem(vtName);
        }
        else
        {
            ui->m_cbValue->addItem(QStringLiteral("<none>"));
        }
        ui->m_cbValue->setCurrentIndex(0);
    }
/*
    ui->m_leName->setDisabled(true);
    ui->m_leLength->setDisabled(true);
    ui->m_cbByteOrder->setDisabled(true);
    ui->m_leUnit->setDisabled(true);
    ui->m_cbValueType->setDisabled(true);
    ui->m_leInit->setDisabled(true);
    ui->m_leFactor->setDisabled(true);
    ui->m_leOffset->setDisabled(true);
    ui->m_leMinimum->setDisabled(true);
    ui->m_leMaximum->setDisabled(true);
    ui->m_cbValue->setDisabled(true);
*/
    ui->m_leName->setReadOnly(true);
    ui->m_leLength->setReadOnly(true);
    ui->m_cbByteOrder->setDisabled(true);
    ui->m_leUnit->setReadOnly(true);
    ui->m_cbValueType->setDisabled(true);
    ui->m_leInit->setReadOnly(true);
    ui->m_leFactor->setReadOnly(true);
    ui->m_leOffset->setReadOnly(true);
    ui->m_leMinimum->setReadOnly(true);
    ui->m_leMaximum->setReadOnly(true);
    ui->m_cbValue->setDisabled(true);

    setStyleSheet("QLineEdit[readOnly=\"true\"] {"
                  "color: #808080;"
                  "background-color: #F0F0F0;"
                  "border: 1px solid #B0B0B0;"
                  "border-radius: 0px;}");

    m_modelTree     = new QStandardItemModel(ui->m_tvAttr);
    m_modelTree->setHorizontalHeaderLabels(QStringList() << QStringLiteral("Attribute") << QStringLiteral("Value"));

    m_modelMessages  = new QStandardItemModel(ui->m_tblMessages);
    m_modelVDs = new QStandardItemModel(ui->m_tblVDs);
    m_modelReceivers = new QStandardItemModel(ui->m_tblReceivers);

    updateTableViewMessages();
    updateTableViewReceivers();
    updateTableViewValueDescriptions();
    buildTreeViewAttributes();
}

void Dialog_Signal::updateTableViewMessages()
{
    int row = 0, col = 0, colCount = 0;
    QStandardItem *item;
    QString qTempStr;
    Vector::DBC::Message *pMsg;

    if ((pMsg = m_pSignal->parentMessage) == NULL)
        return;

    prebuildTableView(ui->m_tblMessages, m_modelMessages);

    colCount = 4;
    m_modelMessages->setColumnCount(colCount);

    col = 0;
    m_modelMessages->setHeaderData(col++, Qt::Horizontal, "Message");
    m_modelMessages->setHeaderData(col++, Qt::Horizontal, "ID");
    m_modelMessages->setHeaderData(col++, Qt::Horizontal, "ID-Format");
    m_modelMessages->setHeaderData(col++, Qt::Horizontal, "DLC");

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

    postbuildTableView(ui->m_tblMessages, m_modelMessages);
}

void Dialog_Signal::updateTableViewReceivers()
{
    int row = 0, col = 0, colCount = 0;
    QStandardItem *item;
    QString qTempStr;

    if (m_pSignal == NULL) return;

    prebuildTableView(ui->m_tblReceivers, m_modelReceivers);

    colCount = 2;
    m_modelReceivers->setColumnCount(colCount);

    col = 0;
    m_modelReceivers->setHeaderData(col++, Qt::Horizontal, "Name");
    m_modelReceivers->setHeaderData(col++, Qt::Horizontal, "Address");

    QStringList &slNodes = m_pSignal->receivers;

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

void Dialog_Signal::updateTableViewValueDescriptions()
{
    int row = 0, col = 0, colCount = 0;
    QStandardItem *item;

    if (m_pSignal == NULL) return;

    prebuildTableView(ui->m_tblVDs, m_modelVDs);

    colCount = 2;
    m_modelVDs->setColumnCount(colCount);

    col = 0;
    m_modelVDs->setHeaderData(col++, Qt::Horizontal, "Value");
    m_modelVDs->setHeaderData(col++, Qt::Horizontal, "Description");
#ifndef F_NO_DEBUG
    qDebug() << "signal = " << m_pSignal->name << ", vd count = " << m_pSignal->valueDescriptions.size();
#endif

    for (auto ci = m_pSignal->valueDescriptions.constBegin();
        ci != m_pSignal->valueDescriptions.constEnd();
        ci++)
    {
        col = 0;

        item = new QStandardItem(Utility::formatHexNum(ci.key()));
        m_modelVDs->setItem(row, col++, item);

        item = new QStandardItem(ci.value());
        m_modelVDs->setItem(row, col++, item);

        row++;
    }

    postbuildTableView(ui->m_tblVDs, m_modelVDs);
}

void Dialog_Signal::prebuildTableView(QTableView *tv, QStandardItemModel *model)
{
    model->removeRows(0, model->rowCount());
    tv->reset();
}

void Dialog_Signal::postbuildTableView(QTableView *tv, QStandardItemModel *model)
{
    tv->setModel(model);
    tv->resizeColumnsToContents();
    tv->setColumnWidth(0,120);
    tv->setColumnWidth(1,120);
}

void Dialog_Signal::buildTreeViewAttributes()
{
    QString strAttrValue;
    QMap<QString, Vector::DBC::Attribute *> mapNA;

    if ((m_pNetwork == NULL) || (m_pSignal == NULL))
        return;

    GblData::dbcGetSignalAttributes(mapNA, m_pNetwork, m_pSignal);

    QStandardItem *itemCategory = new QStandardItem(
        GblData::m_publicIconMap[ITEM_ICON_Signal],
        QStringLiteral("No category assigned"));
    m_modelTree->appendRow(itemCategory);

    QMap<QString, Vector::DBC::Attribute *>::const_iterator pairNA;
    for( pairNA=mapNA.constBegin(); pairNA!=mapNA.constEnd(); ++pairNA)
    {
        strAttrValue = GblData::dbcGetStrAttributeValue(
                pairNA.value(),
                Vector::DBC::AttributeDefinition::ObjectType::Signal,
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


void Dialog_Signal::on_m_btnOK_clicked()
{
    close();
}

void Dialog_Signal::on_m_btnCancel_clicked()
{
    close();
}

void Dialog_Signal::on_m_tvAttr_clicked(const QModelIndex &index)
{
    QString idxData = index.data().toString();
    QString text;

    //qDebug() << "click on index " << idxData;

    QString s = GblData::dbcDumpAttributeDefinitionByName(idxData, m_pNetwork);
    ui->m_leAd->setText(s);
    ui->m_leAd->home(false);
}
