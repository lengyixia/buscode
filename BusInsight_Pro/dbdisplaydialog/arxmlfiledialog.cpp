#include "arxmlfiledialog.h"
#include "ui_arxmlfiledialog.h"

#include <QStandardItemModel>
#include <QDebug>
#include <QMenu>
#include <QFileDialog>
#include "appsingleton.h"
#include "arxmlserviceinfo.h"
#include "servicepropertiesdialog.h"
#include "appmessagebox.h"

ArxmlFileDialog::ArxmlFileDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ArxmlFileDialog),
    m_model(nullptr),
    m_sortModel(nullptr)
{
    ui->setupUi(this);
    setWindowTitle("Arxml File Load Page");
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
    updateDialog();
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

//void ArxmlFileDialog::updateDialog()
//{
//    m_model->clear();
//    auto fileList = AppSingleton<ArxmlServiceInfo>::instance().getFileListLoaded();
//    for(auto fl : fileList)
//    {
//        QStandardItem *fileItem = new QStandardItem(fl);
//        m_model->appendRow(fileItem);
//        auto interfaceList = AppSingleton<ArxmlServiceInfo>::instance().getInterfacesInFile(fl);
//        auto pduList = AppSingleton<ArxmlServiceInfo>::instance().getPdusInFile(fl);
//        QStandardItem *pdusItem = new QStandardItem("Pdus");
//        QStandardItem *interfacesItem = new QStandardItem("Interfaces");
//        fileItem->appendRow(interfacesItem);
//        fileItem->appendRow(pdusItem);
//        for(auto itf : interfaceList)
//        {
//            QStandardItem *interfaceItem = new QStandardItem(itf);
//            interfacesItem->appendRow(interfaceItem);
//            auto serviceList = AppSingleton<ArxmlServiceInfo>::instance().getServicesInInterface(itf);
//            for(auto sl : serviceList)
//            {
//                QStandardItem *serviceItem = new QStandardItem(sl);
//                interfaceItem->appendRow(serviceItem);
//            }
//        }
//        for(auto pdu : pduList)
//        {
//            QStandardItem *pduItem = new QStandardItem(pdu);
//            pdusItem->appendRow(pduItem);
//            auto serviceList = AppSingleton<ArxmlServiceInfo>::instance().getServicesInPdus(pdu);
//            for(auto sl : serviceList)
//            {
//                QStandardItem *serviceItem = new QStandardItem(sl);
//                pduItem->appendRow(serviceItem);
//            }
//        }

//    }
//}

void ArxmlFileDialog::updateDialog()
{
    m_model->clear();
    auto fileList = AppSingleton<ArxmlServiceInfo>::instance().getFileListLoaded();
    for(auto fl : fileList)
    {
        QStandardItem *fileItem = new QStandardItem(fl);
        m_model->appendRow(fileItem);
        auto inifList = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceInformationStrsByFName(fl);
        for(auto itf : inifList)
        {
            QStandardItem *interfaceItem = new QStandardItem(itf);
            auto psvList = AppSingleton<ArxmlServiceInfo>::instance().getPsvcStrByIName(itf);
            for(auto psv : psvList)
            {
                QStandardItem *psvItem = new QStandardItem(psv);
                interfaceItem->appendRow(psvItem);
            }
            auto rsvList = AppSingleton<ArxmlServiceInfo>::instance().getRsvcStrByIName(itf);
            for(auto rsv : rsvList)
            {
                QStandardItem *rsvItem = new QStandardItem(rsv);
                interfaceItem->appendRow(rsvItem);
            }
            fileItem->appendRow(interfaceItem);
        }
    }
    ui->treeView->setModel(nullptr);
    ui->treeView->setModel(m_model);
}

void ArxmlFileDialog::loadArxmlResult(int ret)
{
    ui->load_Btn->setEnabled(true);
    if(!ret) AppMessageBox::critical(this,tr("Arxml Load Error"),QString("An error occurred while loading Arxml File"));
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
        menu.addAction(QIcon(),tr("Remove Arxml File"),[=](){
            QString fileName = item->text();
            m_model->removeRow(index.row());
            AppSingleton<ArxmlServiceInfo>::instance().unloadArxmlFile(fileName);
        });
    }
    break;
    case 1:
    {
        menu.addAction(QIcon(),tr("Properties"),[=](){
            QString serviceName = item->text();
            // 调用SDK获取服务详细信息
            ServicePropertiesDialog *dialog = new ServicePropertiesDialog(serviceName, this);
            connect(dialog, &ServicePropertiesDialog::finished, dialog, &ServicePropertiesDialog::deleteLater);
            dialog->show();
        });
    }
    break;
    case 2:
    break;
    case 3:
    {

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
    if(fileName.isEmpty()) return;
    auto notify = std::bind(&ArxmlFileDialog::loadArxmlResult, this, std::placeholders::_1);
    AppSingleton<ArxmlServiceInfo>::instance().loadArxmlFile(fileName, notify, false);
}


