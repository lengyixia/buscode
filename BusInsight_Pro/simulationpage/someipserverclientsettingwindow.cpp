#include "someipserverclientsettingwindow.h"
#include "ui_someipserverclientsettingwindow.h"
#include "ethernetmsgdisplaydialog.h"
#include "appsingleton.h"
#include "arxmlserviceinfo.h"
#include "fielddelegate.h"
#include "fieldmodel.h"
#include "methodmodel.h"
#include "methoddelegate.h"
#include "eventgroupmodel.h"
#include "someipfordy.h"

#include <QStandardItemModel>
#include <QTreeWidgetItem>
#include <QHeaderView>
#include <QDebug>
#include <QTimer>


SomeipServerClientSettingWindow::SomeipServerClientSettingWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::SomeipServerClientSettingWindow)
{
    ui->setupUi(this);
    ui->serviceView->setHeaderHidden(true);
    ui->serviceView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    p_ServiceModel = new QStandardItemModel(this);
    ui->serviceView->setModel(p_ServiceModel);
    // setPropertiesView
    p_PropertiesModel = new QStandardItemModel(this);
    p_PropertiesModel->setHorizontalHeaderLabels(QStringList() << "Name" << "Value");
    ui->propertiesView->setModel(p_PropertiesModel);
    QTimer::singleShot(100, [=]() {
        ui->propertiesView->setColumnWidth(0, ui->propertiesView->width() / 2);
    });
    ui->propertiesView->header()->setStretchLastSection(true);
    // set Table View
    p_TraceModel = new SomeipTraceModel(this);
    ui->tableView->setModel(p_TraceModel);
    ui->tableView->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->tableView->setSelectionMode(QAbstractItemView::ExtendedSelection);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    ui->tableView->setColumnWidth(SomeipTraceModel::Name, 200);
    ui->tableView->setColumnWidth(SomeipTraceModel::Action, 70);
    ui->tableView->setColumnWidth(SomeipTraceModel::Counterpart, 200);
    QHeaderView *header = ui->tableView->horizontalHeader();
    header->setDefaultAlignment(Qt::AlignLeft);
    ui->pb_Apply->setEnabled(false);

    p_FieldModel = new FieldModel(ui->propertiesView);
    p_MethodModel = new MethodModel(ui->propertiesView);
    p_EventGrpModel = new EventGroupModel(ui->propertiesView);

    p_TopInstanceItem = new QStandardItem("Eth");
    p_ServiceModel->appendRow(p_TopInstanceItem);
    ui->serviceView->expand(p_TopInstanceItem->index());
}

SomeipServerClientSettingWindow::~SomeipServerClientSettingWindow()
{
    delete ui;
}

void SomeipServerClientSettingWindow::initServiceView()
{
    clearModelData(p_ServiceModel);
    p_TopInstanceItem = new QStandardItem("Eth");
    p_ServiceModel->appendRow(p_TopInstanceItem);
    for(auto sv : m_InstanceList)
    {
        QStandardItem *item = new QStandardItem(sv);
        p_TopInstanceItem->appendRow(item);
        auto inif = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceStrByInsName(sv);
        auto fields = AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoStrByIName(inif);
        auto methods = AppSingleton<ArxmlServiceInfo>::instance().getMethodInfoStrByIName(inif);
        auto eventGrps = AppSingleton<ArxmlServiceInfo>::instance().getEventGroupStrByIName(inif);
        for(auto field : fields)
        {
            QStandardItem *fieldItem = new QStandardItem(field);
            fieldItem->setData("field", Qt::UserRole + 2);
            item->appendRow(fieldItem);
        }
        for(auto method : methods)
        {
            QStandardItem *methodItem = new QStandardItem(method);
            methodItem->setData("method", Qt::UserRole + 2);
            item->appendRow(methodItem);
        }
        for(auto eventGrp : eventGrps)
        {
            QStandardItem *eventGrpItem = new QStandardItem(eventGrp);
            eventGrpItem->setData("eventGrp", Qt::UserRole + 2);
            item->appendRow(eventGrpItem);
        }
    }
}

void SomeipServerClientSettingWindow::addCallProcess(const QString &name, ACTION_ENUM ae, const QString &Counterpart, const QString &data)
{
    pSTD st;
    st.reset(new SomeipTraceData{name,ae,Counterpart,data});
    p_TraceModel->appendData(std::move(st));
}

void SomeipServerClientSettingWindow::on_serviceView_clicked(const QModelIndex &index)
{
    int nIndex = getNodeLevel(index);
    QStandardItem *item = p_ServiceModel->itemFromIndex(index);
    ui->pb_Apply->setEnabled(false);
    ui->cb_CounterPart->clear();
    ui->lb_Vlan->clear();
    clearModelData(p_PropertiesModel);
    if(nIndex == 0) return;
    switch (nIndex)
    {
    case 1:
    {
        QString vlanId = AppSingleton<ArxmlServiceInfo>::instance().getVlanIdStrByInstanceNm(item->text());
        ui->lb_Vlan->setText(vlanId);
        break;
    }
    case 2:
    {
        QString pmName = item->text();
        QStandardItem *itemParent = item->parent();
        if(item->data(Qt::UserRole + 2) == "field")
        {
            showFiledInfo(item->text());
        }
        else if(item->data(Qt::UserRole + 2) == "method")
        {
            showMethodInfo(item->text());
        }
        else if(item->data(Qt::UserRole + 2) == "eventGrp")
        {
            showEventGroupInfo(item->text());
        }
        QString vlanId = AppSingleton<ArxmlServiceInfo>::instance().getVlanIdStrByInstanceNm(itemParent->text());
        ui->lb_Vlan->setText(vlanId);
        ui->pb_Apply->setEnabled(true);
        break;
    }
    default:
        return;
    }
}

int SomeipServerClientSettingWindow::getNodeLevel(const QModelIndex &index)
{
    int level = 0;
    QModelIndex current = index;
    while (current.isValid())
    {
        current = current.parent();
        ++level;
    }
    return level - 1;
}

void SomeipServerClientSettingWindow::showFiledInfo(const QString &fieldName)
{
    ui->propertiesView->setModel(p_FieldModel);
    FieldDelegate *delegate = new FieldDelegate(this);
    ui->propertiesView->setItemDelegate(delegate);
    auto filedInfo = AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoByName(fieldName);
    auto cppType = AppSingleton<ArxmlServiceInfo>::instance().getCppTypeByFieldName(fieldName);
    p_FieldModel->removeAllData();
    p_FieldModel->appendData(cppType);
    p_FieldModel->expandAllItems();
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::showMethodInfo(const QString &methodName)
{
    ui->propertiesView->setModel(p_MethodModel);
    MethodDelegate *delegate = new MethodDelegate(this);
    ui->propertiesView->setItemDelegate(delegate);
    auto methodInfo = AppSingleton<ArxmlServiceInfo>::instance().getMethodInfoByName(methodName);
    p_MethodModel->removeAllData();
    p_MethodModel->appendData(methodInfo);
    p_MethodModel->expandAllItems();
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::showEventGroupInfo(const QString &eventGroupName)
{
    ui->propertiesView->setModel(p_EventGrpModel);
    auto eventGrp = AppSingleton<ArxmlServiceInfo>::instance().getEventGroupByIName(eventGroupName);
    p_EventGrpModel->removeAllData();
    p_EventGrpModel->expandAllItems();
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::clearModelData(QStandardItemModel *model)
{
    while (model->rowCount() > 0)
    {
        model->removeRow(0);
    }
}

void SomeipServerClientSettingWindow::addInstanceItem(const QString &instanceName)
{
    QStandardItem *item = new QStandardItem(instanceName);
    p_TopInstanceItem->appendRow(item);
    auto inif = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceStrByInsName(instanceName);
    auto fields = AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoStrByIName(inif);
    auto methods = AppSingleton<ArxmlServiceInfo>::instance().getMethodInfoStrByIName(inif);
    auto eventGrps = AppSingleton<ArxmlServiceInfo>::instance().getEventGroupStrByIName(inif);
    qDebug() << "addInstanceItem";
    for(auto field : fields)
    {
        QStandardItem *fieldItem = new QStandardItem(field);
        fieldItem->setData("field", Qt::UserRole + 2);
        item->appendRow(fieldItem);
    }
    for(auto method : methods)
    {
        QStandardItem *methodItem = new QStandardItem(method);
        methodItem->setData("method", Qt::UserRole + 2);
        item->appendRow(methodItem);
    }
    for(auto eventGrp : eventGrps)
    {
        QStandardItem *eventGrpItem = new QStandardItem(eventGrp);
        eventGrpItem->setData("eventGrp", Qt::UserRole + 2);
        item->appendRow(eventGrpItem);
    }
    ui->serviceView->expand(item->index());
}

void SomeipServerClientSettingWindow::expandInstanceItem(QStandardItem *item)
{
    if(item->hasChildren())
    {
        for(int row = 0; row < item->rowCount(); ++row)
        {
            QStandardItem *child = item->child(row, 0);
            if (child) ui->serviceView->expand(child->index());
        }
    }
}

void SomeipServerClientSettingWindow::configInstance(QStandardItem *itemParent)
{
    QString insName = itemParent->text();
    auto type = AppSingleton<ArxmlServiceInfo>::instance().getInstanceType(insName);
    if(type == PROVIDED_INSTANCE)
    {
        auto providedInstance = AppSingleton<ArxmlServiceInfo>::instance().getProvidedInstanceByPIName(insName);
        std::shared_ptr<Endpoint> endpoint=providedInstance->unicastEndpoint;
    }
    else if(type == REQUIRED_INSTANCE)
    {

    }
}

void SomeipServerClientSettingWindow::on_pb_Apply_clicked()
{
    addCallProcess(p_CurrentClickItem->text(), ACTION_ENUM::Apply, ui->cb_CounterPart->currentText(), "aaaa");
}

void SomeipServerClientSettingWindow::on_pb_Get_clicked()
{
     addCallProcess(p_CurrentClickItem->text(), ACTION_ENUM::Get, ui->cb_CounterPart->currentText(), "aaaa");
}

void SomeipServerClientSettingWindow::on_pb_Set_clicked()
{
    addCallProcess(p_CurrentClickItem->text(), ACTION_ENUM::Set, ui->cb_CounterPart->currentText(), "aaaa");
}

void SomeipServerClientSettingWindow::on_pushButton_clicked()
{
    auto selResults = AppSingleton<EthernetMsgDisplayDialog>::instance().getSelectResult();
    qDebug() << "on_pushButton_clicked";
    for(auto result : selResults)
    {
        if(m_InstanceList.contains(result))
        {
            continue;
        }
        addInstanceItem(result);
        m_InstanceList.append(result);
    }

}

void SomeipServerClientSettingWindow::on_propertiesView_doubleClicked(const QModelIndex &index)
{
    if(!index.isValid()) return;
    if(ui->propertiesView->model() != p_FieldModel) return;
    FieldItem *rootItem = p_FieldModel->getRootItem();
    if(!rootItem) return;
    if(rootItem->childCount() == 0) return;
    auto cppStrc = rootItem->child(0)->getCppStructure();
    FieldItem *item = static_cast<FieldItem*>(index.internalPointer());
    if(item->getItemType() != EMPTY_ELE) return;
    FieldItem *parentItem = item->parentItem();
    auto cppStructure = parentItem->getCppStructure();
    std::shared_ptr<Cpp> cppSt = std::make_shared<Cpp>(*cppStructure->temArgument->at(0));
    cppStructure->temArgument->push_back(cppSt);
    p_FieldModel->removeAllData();
    p_FieldModel->appendData(cppStrc);
    p_FieldModel->expandAllItems();
    ui->propertiesView->expandAll();
}
