#include "arxmlfiledialog.h"
#include "ui_arxmlfiledialog.h"

#include <QStandardItemModel>
#include <QDebug>
#include <QMenu>
#include <QFileDialog>

ArxmlFileDialog::ArxmlFileDialog(const Channel& chn, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ArxmlFileDialog),
    m_model(nullptr),
    m_sortModel(nullptr),
    m_Chn(chn)
{
    ui->setupUi(this);
    setWindowTitle(chn.name + "Message Select Page");
    ui->treeView->header()->setSortIndicator(0, Qt::AscendingOrder);
    ui->treeView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->treeView->setUniformRowHeights(true);
    m_model = new QStandardItemModel(ui->treeView);
    ui->treeView->setModel(m_model);
    setWindowFlag(Qt::WindowContextHelpButtonHint, false);
    ui->treeView->setHeaderHidden(true);
    ui->treeView->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->treeView->setEditTriggers(QAbstractItemView::NoEditTriggers);


}

ArxmlFileDialog::~ArxmlFileDialog()
{
    delete ui;
}

int ArxmlFileDialog::exec()
{
    m_model->clear();
    ui->filter_lineEdit->clear();
    buildModels();
    return QDialog::exec();
}

int getLevel(const QStandardItem *item) {
    int level = 0;
    const QStandardItem *current = item;
    while ((current = current->parent()) != nullptr) {
        level++;
    }
    return level;
}

void ArxmlFileDialog::setArxmlFileList(const QStringList &arxmlFileList)
{
    m_ArxmlFileList = arxmlFileList;
}

void ArxmlFileDialog::setInterfaceList(const QStringList &interfaceList)
{
    m_InterfaceList = interfaceList;
}

void ArxmlFileDialog::setServiceMap(const QMap<QString, QStringList> &serivceMap)
{
    m_ServiceMap = serivceMap;
}

void ArxmlFileDialog::setPdusList(const QStringList &pdusList)
{
    m_PdusList = pdusList;
}

void ArxmlFileDialog::buildModels()
{
    for(auto file : m_ArxmlFileList)
    {
        qDebug() << file;
        QStandardItem *fileNameItem = new QStandardItem(file);
        m_model->appendRow(fileNameItem);
        createInterfaceItem(fileNameItem);
        createPdusItem(fileNameItem);
    }
}

void ArxmlFileDialog::createInterfaceItem(QStandardItem *fileNameItem)
{
    QStandardItem *interfanceItem = new QStandardItem("Interfaces");
    for(auto interface : m_InterfaceList)
    {
        qDebug() << interface;
        QStandardItem *ifItem = new QStandardItem(interface);
        QStringList serviceNames = m_ServiceMap[interface];
        for(auto service : serviceNames)
        {
            QStandardItem *serviceItem = new QStandardItem(service);
            ifItem->appendRow(serviceItem);
        }
        interfanceItem->appendRow(ifItem);
    }
    fileNameItem->appendRow(interfanceItem);
}

void ArxmlFileDialog::createPdusItem(QStandardItem *fileNameItem)
{
    QStandardItem *pdusItem = new QStandardItem("Pdus");
    for(auto pdu : m_PdusList)
    {
        qDebug() << pdu;
        QStandardItem *pduItem = new QStandardItem(pdu);
        QStringList serviceNames = m_ServiceMap[pdu];
        for(auto service : serviceNames)
        {
            QStandardItem *serviceItem = new QStandardItem(service);
            pduItem->appendRow(serviceItem);
        }
        pdusItem->appendRow(pduItem);
    }
    fileNameItem->appendRow(pdusItem);
}

void ArxmlFileDialog::on_treeView_customContextMenuRequested(const QPoint &pos)
{
    QModelIndex index = ui->treeView->indexAt(pos);
    if(!index.isValid()) return;
    QStandardItem *item = m_model->itemFromIndex(index);
    if(item == nullptr) return;
    int level = getLevel(item);
    QMenu menu;
    switch (level)
    {
    case 0:
    {
        qDebug() << "on_treeView_customContextMenuRequested";
        menu.addAction(QIcon(),tr("Remove Arxml File"),[=](){
            QString fileName = item->text();
            m_model->removeRow(index.row());
            // 调用SDK移除Arxml文件函数
        });
    }
    break;
    case 1:
    {

    }
    break;
    case 2:
    break;
    case 3:
    {
        menu.addAction(QIcon(),tr("Properties"),[=](){
            QString serviceName = item->text();
            // 调用SDK获取服务详细信息
        });
    }
    break;
    default:
        break;
    }
    menu.exec(ui->treeView->mapToGlobal(pos));
}

void ArxmlFileDialog::on_load_Btn_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, tr("Load Arxml File."), QDir::currentPath(), "ARXML Files (*.arxml)");
    // 调用SDK函数将文件与通道关联
}
