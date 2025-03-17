#include "someipserverclientsettingwindow.h"
#include "ui_someipserverclientsettingwindow.h"

#include <QStandardItemModel>
#include <QTreeWidgetItem>
#include <QHeaderView>
#include <QDebug>
#include <QTimer>
#include "ethernetmsgdisplaydialog.h"
#include "appsingleton.h"
#include "arxmlserviceinfo.h"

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
}

SomeipServerClientSettingWindow::~SomeipServerClientSettingWindow()
{
    delete ui;
}

void SomeipServerClientSettingWindow::initServiceView()
{
    clearModelData(p_ServiceModel);
    QStandardItem *item1 = new QStandardItem("Eth");
    p_ServiceModel->appendRow(item1);
    for(auto sv : m_ServiceList)
    {
        QStandardItem *item = new QStandardItem(sv);
        item1->appendRow(item);
        InterfaceInformation* inif = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceInformation(m_instanceMaptoInterface[sv]);
        std::vector<Field*> properities = *inif->field;
        std::vector<Method*> methods = *inif->method;
        for(auto property : properities)
        {
            QStandardItem *propertyItem = new QStandardItem(property->shortName.data());
            propertyItem->setData("property", Qt::UserRole + 2);
            item->appendRow(propertyItem);
        }
        for(auto method : methods)
        {
            QStandardItem *methodItem = new QStandardItem(method->shortName.data());
            methodItem->setData("method", Qt::UserRole + 2);
            item->appendRow(methodItem);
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
    switch (nIndex)
    {
    case 1:
    {
        showServiceInfo(item->text());
        if(m_instanceMaptoInterface.contains(item->text())) return;
        QString vlanId = AppSingleton<ArxmlServiceInfo>::instance().getVlanIdStrByInterfaceNm(m_instanceMaptoInterface[item->text()]);
        ui->lb_Vlan->setText(vlanId);
        break;
    }
    case 2:
    {
        QString pmName = item->text();
        QStandardItem *itemParent = item->parent();
        initCb_CounterPart(pmName);
        QString vlanId = AppSingleton<ArxmlServiceInfo>::instance().getVlanIdStrByInterfaceNm(m_instanceMaptoInterface[itemParent->text()]);
        ui->lb_Vlan->setText(vlanId);
        ui->pb_Apply->setEnabled(true);
        break;
    }
    default:
        return;
    }
}

void SomeipServerClientSettingWindow::initCb_CounterPart(QStandardItem *item, QStandardItem* parentItem)
{
    QString instanceName = parentItem->text();
    if(!m_instanceMaptoInterface.contains(instanceName)) return;
    ArxmlServiceInfo &asi = AppSingleton<ArxmlServiceInfo>::instance();
    InterfaceInformation *inif = asi.getInterfaceInformation(m_instanceMaptoInterface[instanceName]);
    ui->cb_CounterPart->clear();
    QString cbInfo;
    if(asi.isInterfaceProvide(inif))
    {
        ui->stackedWidget->setCurrentIndex(1);
        cbInfo = inif->providedServiceInstace->shortName.data();
    }
    else
    {
        ui->stackedWidget->setCurrentIndex(0);
        cbInfo = "All (Provider Value)";
    }
    ui->cb_CounterPart->addItem(cbInfo);
    if(item->data(Qt::UserRole + 2) == "property")
    {
        Field *field = asi.getFieldByName(item->text());
        QStandardItem *fieldItem = new QStandardItem("Value");
        QStandardItem *fieldItemType = new QStandardItem(field->cppImplementationDataType->shortName.data());
        p_PropertiesModel->appendRow({fieldItem, fieldItemType});
    }
    else if(item->data(Qt::UserRole + 2) == "method")
    {
        Method *method = asi.getMethodByName(item->text());
    }
//    on_cb_CounterPart_currentIndexChanged(0);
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

void SomeipServerClientSettingWindow::showServiceInfo(const QString &serviceName)
{
    ui->cb_CounterPart->clear();
    clearModelData(p_PropertiesModel);
    QStandardItem *rootItem = p_PropertiesModel->invisibleRootItem();
    InterfaceInformation* inif = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceInformation(m_instanceMaptoInterface[serviceName]);
    auto properties = AppSingleton<ArxmlServiceInfo>::instance().getFieldInInterface(inif);
    for(auto property : properties)
    {
        uint8_t state = property->hasGetSetNotifier;
        QStandardItem *item1 = new QStandardItem(property->shortName.data());
        QStandardItem *item2 = new QStandardItem("0");
        rootItem->appendRow({item1, item2});
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasSetting(state))
        {
            QStandardItem *item3 = new QStandardItem("Setter");
            QStandardItem *item4 = new QStandardItem(QString::number(property->setting->methodId));
            item1->appendRow({item3, item4});
        }
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasGetting(state))
        {
            QStandardItem *item3 = new QStandardItem("Getter");
            QStandardItem *item4 = new QStandardItem(QString::number(property->getting->methodId));
            item1->appendRow({item3, item4});
        }
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasNotifier(state))
        {
            QStandardItem *item3 = new QStandardItem("Notifier");
            QStandardItem *item4 = new QStandardItem(QString::number(property->notifier->eventId));
            item1->appendRow({item3, item4});
        }
    }
}

void SomeipServerClientSettingWindow::clearModelData(QStandardItemModel *model)
{
    while (model->rowCount() > 0)
    {
        model->removeRow(0);
    }
}

//void SomeipServerClientSettingWindow::on_cb_CounterPart_currentIndexChanged(int index)
//{
//    if(p_CurrentClickItem == nullptr) return;
//    clearModelData(p_PropertiesModel);
//    QStandardItem *rootItem = p_PropertiesModel->invisibleRootItem();
//    if(m_ServiceType[p_CurrentClickItem->text()] != 1)
//    {
//        ui->stackedWidget->setCurrentIndex(index);
//    }
//    else
//    {
//        ui->stackedWidget->setCurrentIndex(0);
//    }

//    if(index == 0)
//    {
//        int type = m_ServiceType[p_CurrentClickItem->text()];
//        if(type == 0)
//        {
//            QStandardItem *item1 = new QStandardItem("Value");
//            QStandardItem *item2 = new QStandardItem("0");
//            rootItem->appendRow({item1, item2});
//        }
//        else if(type == 1)
//        {
//            QStandardItem *item = new QStandardItem("Parameter");
//            rootItem->appendRow(item);
//            // 获取所有的参数
//            QStandardItem *para1 = new QStandardItem("para1");
//            QStandardItem *type1 = new QStandardItem("type1");
//            item->appendRow({para1, type1});
//            QStandardItem *para2 = new QStandardItem("para2");
//            QStandardItem *type2 = new QStandardItem("type2");
//            item->appendRow({para2, type2});
//            QStandardItem *item1 = new QStandardItem("Return");
//            rootItem->appendRow(item1);
//            QStandardItem *retVal = new QStandardItem("retValue1");
//            QStandardItem *retType = new QStandardItem("retType1");
//            item1->appendRow({retVal, retType});
//        }
//    }
//    else if(index == 1)
//    {
//        int type = m_ServiceType[p_CurrentClickItem->text()];
//        if(type == 0)
//        {
//            QStandardItem *item1 = new QStandardItem("Value");
//            QStandardItem *item2 = new QStandardItem("CppType");
//            rootItem->appendRow({item1, item2});
//            QStandardItem *item3 = new QStandardItem("UXCSpeedValue");
//            QStandardItem *item4 = new QStandardItem("38");
//            QStandardItem *item5 = new QStandardItem("TripMeterUnit");
//            QStandardItem *item6 = new QStandardItem("tripmeter_unit_km");
//            item1->appendRow({item3, item4});
//            item1->appendRow({item5, item6});
//        }
//        else if(type == 1)
//        {
//            QStandardItem *item = new QStandardItem("Parameter");
//            rootItem->appendRow(item);
//            // 获取所有的参数
//            QStandardItem *para1 = new QStandardItem("para1");
//            QStandardItem *type1 = new QStandardItem("type1");
//            item->appendRow({para1, type1});
//            QStandardItem *para2 = new QStandardItem("para2");
//            QStandardItem *type2 = new QStandardItem("type2");
//            item->appendRow({para2, type2});
//            QStandardItem *item1 = new QStandardItem("Return");
//            rootItem->appendRow(item1);
//            QStandardItem *retVal = new QStandardItem("retValue1");
//            QStandardItem *retType = new QStandardItem("retType1");
//            item1->appendRow({retVal, retType});
//        }
//    }
//}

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
    auto snList = AppSingleton<EthernetMsgDisplayDialog>::instance().getSelectResult();
    for(auto sn : snList)
    {
        if(sn.first.isEmpty() && sn.second.isEmpty()) return;
        m_ServiceList.append(sn.first);
        m_instanceMaptoInterface.insert(sn.first, sn.second);
    }
    initServiceView();

}


