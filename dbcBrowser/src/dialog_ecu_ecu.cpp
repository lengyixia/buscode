#include "dialog_ecu_ecu.h"
#include "ui_dialog_ecu_ecu.h"
#include "gbldata.h"

#include <QDebug>

Dialog_Ecu_Ecu::Dialog_Ecu_Ecu(QString s, Vector::DBC::Network *net, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog_Ecu_Ecu)
{
    ui->setupUi(this);

    m_objInfo = s;
    m_pNetwork = net;

    m_pNode = m_pNetwork->findNodeByName(m_objInfo);

    if (m_pNode)
    {
        ui->m_leName->setText(m_pNode->name);
    }

    ui->m_leName->setReadOnly(true);
    setStyleSheet("QLineEdit[readOnly=\"true\"] {"
                  "color: #808080;"
                  "background-color: #F0F0F0;"
                  "border: 1px solid #B0B0B0;"
                  "border-radius: 0px;}");

    m_modelNodes  = new QStandardItemModel(ui->m_tblNodes);
    m_modelEnVars = new QStandardItemModel(ui->m_tblEnvVars);
    m_modelAttrs = new QStandardItemModel(ui->m_tvAttrs);

    //ui->m_tabWidget->setCurrentIndex(0);

    updateTableViewNodes();
    // ECU doesn't have attributes
}

Dialog_Ecu_Ecu::~Dialog_Ecu_Ecu()
{
    delete ui;
}

void Dialog_Ecu_Ecu::prebuildTableView(QTableView *tv, QStandardItemModel *model)
{
    model->removeRows(0, model->rowCount());
    tv->reset();
}

void Dialog_Ecu_Ecu::postbuildTableView(QTableView *tv, QStandardItemModel *model)
{
    tv->setModel(model);
    tv->resizeColumnsToContents();
    tv->setColumnWidth(0,120);
    tv->setColumnWidth(1,120);
}

void Dialog_Ecu_Ecu::updateTableViewNodes()
{
    int row = 0, col = 0, colCount = 0;
    QStandardItem *item;

    prebuildTableView(ui->m_tblNodes, m_modelNodes);

    colCount = 3;
    m_modelNodes->setColumnCount(colCount);

    col = 0;
    m_modelNodes->setHeaderData(col++, Qt::Horizontal, "Name");
    m_modelNodes->setHeaderData(col++, Qt::Horizontal, "Address");
    m_modelNodes->setHeaderData(col++, Qt::Horizontal, "");

    for(auto node : m_pNetwork->nodes)
    {
        col = 0;

        item = new QStandardItem(
            GblData::m_publicIconMap[ITEM_ICON_Node],
            node.name);
        m_modelNodes->setItem(row, col++, item);

        item = new QStandardItem(QStringLiteral("0x00"));
        m_modelNodes->setItem(row, col++, item);

        row++;
    }

    postbuildTableView(ui->m_tblNodes, m_modelNodes);
}

void Dialog_Ecu_Ecu::on_m_btnOK_clicked()
{
    close();
}

void Dialog_Ecu_Ecu::on_m_btnCancel_clicked()
{
    close();
}

void Dialog_Ecu_Ecu::on_m_tvAttrs_clicked(const QModelIndex &index)
{

}
