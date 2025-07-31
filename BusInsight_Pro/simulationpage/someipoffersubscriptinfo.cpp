#include "someipoffersubscriptinfo.h"

#include <QTableWidgetItem>
#include <QTreeWidgetItem>
#include <QDebug>
#include <QRegExp>
#include <QMessageBox>
#include <QList>
#include <QMenu>
#include <QToolBar>

#include "projectsavehelper.h"
#include "ui_someipoffersubscriptinfo.h"
#include "someipserverclientsettingwindow.h"
#include "dysomeip.h"
#include "appsingleton.h"
#include "arxmlserviceinfo.h"
#include "someiphelp.h"

SomeipOfferSubscriptInfo::SomeipOfferSubscriptInfo(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SomeipOfferSubscriptInfo)
{
    ui->setupUi(this);
    initToolBar();
    ui->tableWidget->setColumnCount(1);
    ui->tableWidget->setHorizontalHeaderLabels(QStringList()<<"Multi Address");
    ui->tableWidget->horizontalHeader()->setStyleSheet(
        "QHeaderView::section {"
        "    border-right: 1px solid #CCCCCC;"
        "    border-bottom: 1px solid #CCCCCC;"
        "}"
        "QHeaderView::section:last {"
        "    border-right: none;"
        "}"
    );
    setWindowFlag(Qt::WindowContextHelpButtonHint,false);
    char ip[1024];
    getCurrentSdMuticastAddrs(ip,1024);
    if(!QString(ip).isEmpty())
    {
        QStringList ipList=QString(ip).split(",");
        for(auto &addr:ipList)
        {
            auto rowCount=ui->tableWidget->rowCount();
            ui->tableWidget->insertRow(rowCount);
            QTableWidgetItem *item=new QTableWidgetItem(addr);
            QRegExp ipRegExp("^((25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\\.){3}(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$");
            ui->tableWidget->setItem(rowCount,0,item);
        }
    }
    connect(ui->tableWidget,&QTableWidget::cellChanged,this,&SomeipOfferSubscriptInfo::validateIPAddress);
    m_topOfferItem=new QTreeWidgetItem(QStringList()<<"Offer Services");
    m_topFindItem=new QTreeWidgetItem(QStringList()<<"Find Services");
    ui->treeWidget->addTopLevelItems(QList<QTreeWidgetItem*>()<<m_topOfferItem<<m_topFindItem);

    ServiceNotify offerServices[1024],findServices[1024];
    uint32_t offerNumber=1024,findNumber=1024;
    getServicesNotified(offerServices,&offerNumber,findServices,&findNumber);
    qDebug()<<"offerNumber"<<offerNumber<<"findNumber"<<findNumber;
    for(int i=0;i<offerNumber;i++)
    {
        ServiceNotify offerNotify=offerServices[i];
        QString serviceName=AppSingleton<ArxmlServiceInfo>::instance().getServiceNameByServiceId(offerNotify.serviceId);
        QString instanceName=AppSingleton<ArxmlServiceInfo>::instance().getinstanceNameByinstanceId(offerNotify.serviceId,offerNotify.instanceId);
        QTreeWidgetItem* serviceItem=new QTreeWidgetItem(QStringList()<<serviceName);
        m_topOfferItem->addChild(serviceItem);
        QTreeWidgetItem* instanceItem=new QTreeWidgetItem(QStringList()<<instanceName);
        instanceItem->setData(0,SIGNALDIALOG_ITEMROLE,"Instance");
        serviceItem->addChild(instanceItem);
    }
    for(int i=0;i<findNumber;i++)
    {
        ServiceNotify findNotify=findServices[i];
        QString serviceName=AppSingleton<ArxmlServiceInfo>::instance().getServiceNameByServiceId(findNotify.serviceId);
        QString instanceName=AppSingleton<ArxmlServiceInfo>::instance().getinstanceNameByinstanceId(findNotify.serviceId,findNotify.instanceId);
        QTreeWidgetItem* serviceItem=new QTreeWidgetItem(QStringList()<<serviceName);
        m_topFindItem->addChild(serviceItem);
        QTreeWidgetItem* instanceItem=new QTreeWidgetItem(QStringList()<<instanceName);
        instanceItem->setData(0,SIGNALDIALOG_ITEMROLE,"Instance");
        serviceItem->addChild(instanceItem);
    }

    m_addtoWinMenu=new QMenu(this);
}

SomeipOfferSubscriptInfo::~SomeipOfferSubscriptInfo()
{
    delete ui;
}

void SomeipOfferSubscriptInfo::on_pb_add_clicked()
{
    auto rowCount=ui->tableWidget->rowCount();
    ui->tableWidget->insertRow(rowCount);
    QTableWidgetItem *item=new QTableWidgetItem("0.0.0.0");
    ui->tableWidget->setItem(rowCount,0,item);
}

void SomeipOfferSubscriptInfo::on_pb_delete_clicked()
{
    auto selectItems=ui->tableWidget->selectedItems();
    if(selectItems.size()==0)
        return;
    auto selectItem=selectItems[0];
    auto selectRow=selectItem->row();
    ui->tableWidget->removeRow(selectRow);
}

void SomeipOfferSubscriptInfo::on_pb_deleteall_clicked()
{
    while(ui->tableWidget->rowCount()>0)
    {
        ui->tableWidget->removeRow(0);
    }
}

void SomeipOfferSubscriptInfo::on_pb_apply_clicked()
{
    for(int i=0;i<ui->tableWidget->rowCount();i++)
    {
        auto addrItem=ui->tableWidget->item(i,0);
        QString mutiAddr=addrItem->text();
        sdJoinNewMultiAddr(mutiAddr.toStdString().data());
    }
}

void SomeipOfferSubscriptInfo::on_refresh_triggered()
{
    // 刷新所有已经加入的组播地址
    ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(0);
    char ip[1024];
    getCurrentSdMuticastAddrs(ip,1024);
    if(!QString(ip).isEmpty())
    {
        QStringList ipList=QString(ip).split(",");
        for(auto &addr:ipList)
        {
            auto rowCount=ui->tableWidget->rowCount();
            ui->tableWidget->insertRow(rowCount);
            QTableWidgetItem *item=new QTableWidgetItem(addr);
            QRegExp ipRegExp("^((25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\\.){3}(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$");
            ui->tableWidget->setItem(rowCount,0,item);
        }
    }
    // 刷新当前环境所有的Offer与Find
    while(m_topOfferItem->childCount()>0)
    {
        delete m_topOfferItem->takeChild(0);
    }
    while(m_topFindItem->childCount()>0)
    {
        delete m_topFindItem->takeChild(0);
    }

    ServiceNotify offerServices[1024],findServices[1024];
    uint32_t offerNumber=1024,findNumber=1024;
    getServicesNotified(offerServices,&offerNumber,findServices,&findNumber);
    qDebug()<<"offerNumber"<<offerNumber<<"findNumber"<<findNumber;
    for(int i=0;i<offerNumber;i++)
    {
        ServiceNotify offerNotify=offerServices[i];
        QString serviceName=AppSingleton<ArxmlServiceInfo>::instance().getServiceNameByServiceId(offerNotify.serviceId);
        QString instanceName=AppSingleton<ArxmlServiceInfo>::instance().getinstanceNameByinstanceId(offerNotify.serviceId,offerNotify.instanceId);
        QTreeWidgetItem* serviceItem=new QTreeWidgetItem(QStringList()<<serviceName);
        m_topOfferItem->addChild(serviceItem);
        QTreeWidgetItem* instanceItem=new QTreeWidgetItem(QStringList()<<instanceName);
        instanceItem->setData(0,SIGNALDIALOG_ITEMROLE,"Instance");
        serviceItem->addChild(instanceItem);
    }
    for(int i=0;i<findNumber;i++)
    {
        ServiceNotify findNotify=findServices[i];
        QString serviceName=AppSingleton<ArxmlServiceInfo>::instance().getServiceNameByServiceId(findNotify.serviceId);
        QString instanceName=AppSingleton<ArxmlServiceInfo>::instance().getinstanceNameByinstanceId(findNotify.serviceId,findNotify.instanceId);
        QTreeWidgetItem* serviceItem=new QTreeWidgetItem(QStringList()<<serviceName);
        m_topFindItem->addChild(serviceItem);
        QTreeWidgetItem* instanceItem=new QTreeWidgetItem(QStringList()<<instanceName);
        instanceItem->setData(0,SIGNALDIALOG_ITEMROLE,"Instance");
        serviceItem->addChild(instanceItem);
    }

}

void SomeipOfferSubscriptInfo::validateIPAddress(int row, int column)
{
    if(column!=0)
        return;
    QTableWidgetItem* item=ui->tableWidget->item(row,column);
    if(!item)
        return;
    QString text=item->text();
    QRegExp ipRegExp("^((25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\\.){3}(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$");

    if(!ipRegExp.exactMatch(text))
    {
        item->setText("0.0.0.0");
        QMessageBox::warning(this,tr("Input Error"),tr("Please enter a valid IPv4 address."));
    }
}

void SomeipOfferSubscriptInfo::initToolBar()
{
    const int iconSize=qApp->style()->pixelMetric(QStyle::PM_SmallIconSize);
    QToolBar *toolBar=new QToolBar(this);
    toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    toolBar->setIconSize(QSize(iconSize,iconSize));
    ui->verticalLayout_2->insertWidget(0,toolBar);
    m_addAct=toolBar->addAction(QIcon(":/resource/monitorpage/addSignal.png"),tr("Add Address"));
    connect(m_addAct,&QAction::triggered,this,&SomeipOfferSubscriptInfo::on_pb_add_clicked);
    m_delAct=toolBar->addAction(QIcon(":/resource/monitorpage/deleteSignal.png"),tr("Delete Address"));
    connect(m_delAct,&QAction::triggered,this,&SomeipOfferSubscriptInfo::on_pb_delete_clicked);
    m_delallAct=toolBar->addAction(QIcon(":/resource/monitorpage/deleteAllSignal.png"),tr("Delete All Address"));
    connect(m_delallAct,&QAction::triggered,this,&SomeipOfferSubscriptInfo::on_pb_deleteall_clicked);
    m_applyAct=toolBar->addAction(QIcon(":/resource/someip/apply_settings.svg"),tr("Apply"));
    connect(m_applyAct,&QAction::triggered,this,&SomeipOfferSubscriptInfo::on_pb_apply_clicked);
    m_refreshAct=toolBar->addAction(QIcon(":/resource/someip/refresh.svg"),tr("Refresh"));
    connect(m_refreshAct,&QAction::triggered,this,&SomeipOfferSubscriptInfo::on_refresh_triggered);

}

void SomeipOfferSubscriptInfo::on_treeWidget_customContextMenuRequested(const QPoint &pos)
{
    auto item=ui->treeWidget->itemAt(pos);
    if(!item)
        return;
    if(item->data(0,SIGNALDIALOG_ITEMROLE).toString().isEmpty()||item->data(0,SIGNALDIALOG_ITEMROLE).toString()!="Instance")
        return;
    QString instanceName=item->text(0);
    auto someipSimList=AppSingleton<ProjectSaveHelper>::instance().getSomeipSimulationList();
    m_addtoWinMenu->clear();
    QTreeWidgetItem *serviceItem=item->parent();
    if(!serviceItem)
        return;
    int role=-1;
    if(serviceItem->parent()==m_topOfferItem)
        role=0;
    else if(serviceItem->parent()==m_topFindItem)
        role=1;
    for(auto &someipSimWin:someipSimList)
    {
        QString winName=someipSimWin->windowTitle();
        QAction* action=m_addtoWinMenu->addAction(tr("add to ")+winName);
        connect(action,&QAction::triggered,[=](){
            addSelectInstance(winName,instanceName,role);
        });

        QAction* newAction=m_addtoWinMenu->addAction(tr("add to new someip simulation widget"));
        connect(newAction,&QAction::triggered,[=](){
            addSelectInstance("",instanceName,role);
        });
    }
    m_addtoWinMenu->exec(ui->treeWidget->mapToGlobal(pos));
}

void SomeipOfferSubscriptInfo::addSelectInstance(const QString &winName, const QString &instanceName, int role)
{
    auto someipSimList=AppSingleton<ProjectSaveHelper>::instance().getSomeipSimulationList();
    for(auto &someipSimulation:someipSimList)
    {
        if(someipSimulation->windowTitle()==winName)
        {
            someipSimulation->addInstance(instanceName,role);
        }
    }
}
