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
#include "dysomeip.h"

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
    connect(p_FieldModel, &FieldModel::updateVectorData, this, &SomeipServerClientSettingWindow::onUpdateVectorData);
    p_MethodModel = new MethodModel(ui->propertiesView);
    p_EventGrpModel = new EventGroupModel(ui->propertiesView);

    p_TopInstanceItem = new QStandardItem("Eth");
    p_ServiceModel->appendRow(p_TopInstanceItem);
    ui->serviceView->expand(p_TopInstanceItem->index());

    QTimer::singleShot(100, [=]() {
        libSomeIpInit(ui->sp_ClientId->value(), ui->le_Interface->text().toUtf8().constData(), ui->sp_UdpPort->value(), ui->sp_TcpPort->value());
    });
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

void SomeipServerClientSettingWindow::onUpdateVectorData()
{
    auto fieldInfo = p_FieldModel->getRootItem()->child(0)->getFieldInfo();
    if(fieldInfo == nullptr) return;
    FieldRawDataType rawData;
    FieldRawDataType tmpRawData;
    tmpRawData.resize(4);
    p_FieldModel->getRootItem()->child(0)->getRawData(rawData);
    int rawDataSize = rawData.size();
    memcpy(tmpRawData.data(), &rawDataSize, sizeof(rawDataSize));
    tmpRawData = convertToBigEndian(tmpRawData);
    rawData.insert(rawData.begin(), tmpRawData.begin(), tmpRawData.end());
    p_FieldModel->removeAllData();
    p_FieldModel->appendData(fieldInfo, rawData);
    p_FieldModel->expandAllItemsExt(rawData);
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::on_serviceView_clicked(const QModelIndex &index)
{
    int nIndex = getNodeLevel(index);
    QStandardItem *item = p_ServiceModel->itemFromIndex(index);
    ui->pb_Apply->setEnabled(false);
    ui->cb_CounterPart->clear();
    ui->lb_Vlan->clear();
    clearModelData(p_PropertiesModel);
    p_CurrentClickItem = nullptr;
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
        p_CurrentClickItem = item;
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
    p_FieldModel->appendData(filedInfo);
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

void SomeipServerClientSettingWindow::configInstance(QStandardItem *item, QStandardItem *curItem)
{
    OfferServiceInfo offer;

    QString insName = item->text();
    auto type = AppSingleton<ArxmlServiceInfo>::instance().getInstanceType(insName);
    auto interfaceInfomation = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(insName);
    auto fldx = interfaceInfomation->field;
    int fdSz = fldx->size();
    vector<ServiceField> fields;
    fields.resize(fdSz);
    int index = 0;
    for(auto fd : *fldx)
    {
        fields[index].fieldName = fd->shortName.data();
        auto status = fd->hasGetSetNotifier;
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasGetting(status))
        {
            fields[index].fieldFunction.getter=fd->getting->methodId;
        }
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasSetting(status))
        {
            fields[index].fieldFunction.setter=fd->setting->methodId;
        }
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasNotifier(status))
        {
            fields[index].fieldFunction.notify=fd->notifier->eventId;
        }
        index++;
    }
    ServiceId serviceId;
    if(type == PROVIDED_INSTANCE)
    {
        auto providedInstance = AppSingleton<ArxmlServiceInfo>::instance().getProvidedInstanceByPIName(insName);
        OfferServiceInfo offer;
        offer.serviceId=interfaceInfomation->serviceInterfaceId;
        serviceId = offer.serviceId;
        offer.instanceId=providedInstance->serviceInstanceId;
        offer.majorVersion=interfaceInfomation->interfaceMajorversion;
        offer.minorVersion=interfaceInfomation->interfaceMinorVersion;
        offer.ttl=providedInstance->sd->endpoint->ttl;
        offer.field=fields.data();
        offer.fieldNumber=fields.size();
        auto eventGrp = interfaceInfomation->eventGroup;
        vector<EventGroupInfo> eventGroups;
        eventGroups.resize(eventGrp->size());
        int index=0;
        for(auto egrp : *eventGrp)
        {
            eventGroups[index++].eventGroupId=egrp->eventGroupId;
            vector<uint16_t> events;
            auto notifiers=egrp->notifier;
            for(auto event : *notifiers)
            {
                events.push_back(event->eventId);
            }
            eventGroups[index].notifierId=events.data();
            eventGroups[index++].idNumber=events.size();
        }
        offer.eventGroup=eventGroups.data();
        offer.eventGroupNumber=eventGroups.size();
        QString optionUdpStr = ui->le_optionUdp1->text();
        if(optionUdpStr.isEmpty())
        {
            addOfferService(&offer, DataTransmitProtocol(ui->cb_useropType->currentIndex()), providedInstance->sd->endpoint->address.data(), nullptr);
        }
        else
        {
            EndPoint first;
            first.IpString=optionUdpStr.toLatin1().data();
            first.family=IpV4;
            addOfferService(&offer, DataTransmitProtocol(ui->cb_useropType->currentIndex()), providedInstance->sd->endpoint->address.data(), &first);
        }
        QString filedNm = curItem->text();
    }
    else if(type == REQUIRED_INSTANCE)
    {
        auto requiredInstance = AppSingleton<ArxmlServiceInfo>::instance().getRequiredInstanceByRIName(insName);
        RequiredServiceInfo rqsInfo;
        rqsInfo.serviceId = interfaceInfomation->serviceInterfaceId;
        serviceId = rqsInfo.serviceId;
        rqsInfo.instanceId = requiredInstance->requiredServiceInstanceId;
        rqsInfo.majorVersion = interfaceInfomation->interfaceMajorversion;
        rqsInfo.minorVersion = interfaceInfomation->interfaceMinorVersion;
        rqsInfo.ttl = requiredInstance->sd->endpoint->ttl;
        rqsInfo.field=fields.data();
        rqsInfo.fieldNumber=fields.size();
        QString optionUdpStr = ui->le_optionUdp1->text();
        if(optionUdpStr.isEmpty())
        {
            addRequiredService(&rqsInfo, requiredInstance->sd->endpoint->address.data(), nullptr);
        }
        else
        {
            EndPoint first;
            first.IpString=optionUdpStr.toLatin1().data();
            first.family=IpV4;
            addRequiredService(&rqsInfo, requiredInstance->sd->endpoint->address.data(), &first);
        }
    }
    for(auto fd : *fldx)
    {
        ElementValue value;
        readServiceFieldValue(serviceId, fd->shortName.data(), &value);
    }
}

void SomeipServerClientSettingWindow::on_pb_Apply_clicked()
{
    addCallProcess(p_CurrentClickItem->text(), ACTION_ENUM::Apply, ui->cb_CounterPart->currentText(), "aaaa");
}

void SomeipServerClientSettingWindow::on_pb_Get_clicked()
{
    addCallProcess(p_CurrentClickItem->text(), ACTION_ENUM::Get, ui->cb_CounterPart->currentText(), "aaaa");
//    auto topItem = p_FieldModel->getRootItem()->child(0);
//    auto filedInfo = topItem->getFieldInfo();
//    auto cpp = filedInfo->Cpp;
//    auto category = cpp->categry;
//    if(p_CurrentClickItem == nullptr) return;
//    auto instanceNm = p_CurrentClickItem->text();
//    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(instanceNm);
//    if(interface == nullptr) return;
//    auto serviceId = interface->serviceInterfaceId;
//    ElementValue value;
//    readServiceFieldValue(serviceId, filedInfo->shortName.data(), &value);
//    if(category == TYPE_REFERENCE)
//    {
//        ElementValue value;
//        auto dataType = cpp->type;
//        switch (dataType)
//        {
//        case bool_type:
//        {
//            bool tmpVal = value.value();
//            cpp->currntValue = tmpVal;
//            break;
//        }
//        case uint8_t_type:
//        {
//            uint8_t tmpVal = value.value();
//            cpp->currntValue = tmpVal;
//            break;
//        }
//        case int8_t_type:
//        {
//            int8_t tmpVal = value.value();
//            cpp->currntValue = tmpVal;
//            break;
//        }
//        case uint16_t_type:
//        {
//            uint16_t tmpVal = value.value();
//            cpp->currntValue = tmpVal;
//            break;
//        }
//        case int16_t_type:
//        {
//            int16_t tmpVal = value.value();
//            cpp->currntValue = tmpVal;
//            break;
//        }
//        case uint32_t_type:
//        {
//            uint32_t tmpVal = value.value();
//            cpp->currntValue = tmpVal;
//            break;
//        }
//        case int32_t_type:
//        {
//            int32_t tmpVal = value.value();
//            cpp->currntValue = tmpVal;
//            break;
//        }
//        case uint64_t_type:
//        {
//            uint8_t tmpVal = value.value();
//            cpp->currntValue = tmpVal;
//            break;
//        }
//        case int64_t_type:
//        {
//            int64_t tmpVal = value.value();
//            cpp->currntValue = tmpVal;
//            break;
//        }
//        case float_type:
//        {
//            float tmpVal = value.value();
//            cpp->currntValue = tmpVal;
//            break;
//        }
//        case double_type:
//        {
//            double tmpVal = value.value();
//            cpp->currntValue = tmpVal;
//            break;
//        }
//        default:
//        {
//            break;
//        }
//        }
//    }
//    else
//    {
//        ElementValue value;
//        RawByteArray rawData;
//        makeRawData(rawData, cpp);
//        value.setStructureValue(rawData.data(), rawData.size());
//    }
    FieldRawDataType rawData;
    uint8_t rawBytes[] = {0,0,0,0x26,0,0,0,0x1c,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,2,3,4,0,0,0,6,2,4,9,0x0a,0x14,0x64,0,0,0,2,4,5};
    size_t numElements = sizeof(rawBytes) / sizeof(rawBytes[0]);
    rawData.assign(rawBytes, rawBytes + numElements);
    auto fieldInfo = AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoByName("ADSTSFeatureStatus");
    p_FieldModel->removeAllData();
    p_FieldModel->appendData(fieldInfo, rawData);
    p_FieldModel->expandAllItemsExt(rawData);
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::on_pb_Set_clicked()
{
    addCallProcess(p_CurrentClickItem->text(), ACTION_ENUM::Set, ui->cb_CounterPart->currentText(), "aaaa");
    RawByteArray rawData;
    auto topItem = p_FieldModel->getRootItem()->child(0);
    auto filedInfo = topItem->getFieldInfo();
    auto cpp = filedInfo->Cpp;
    auto category = cpp->categry;
    if(category == TYPE_REFERENCE)
    {
        ElementValue value;
        auto dataType = cpp->type;
        switch (dataType)
        {
        case bool_type:
        {
            bool tmpVal = cpp->currntValue;
            value.setValue(ElementValueType::E_CHAR, tmpVal);
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal = cpp->currntValue;
            value.setValue(ElementValueType::E_UCHAR, tmpVal);
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal = cpp->currntValue;
            value.setValue(ElementValueType::E_CHAR, tmpVal);
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal = cpp->currntValue;
            value.setValue(ElementValueType::E_USHORT, tmpVal);
            break;
        }
        case int16_t_type:
        {
            int16_t tmpVal = cpp->currntValue;
            value.setValue(ElementValueType::E_SHORT, tmpVal);
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal = cpp->currntValue;
            value.setValue(ElementValueType::E_UINT, tmpVal);
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal = cpp->currntValue;
            value.setValue(ElementValueType::E_INT, tmpVal);
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal = cpp->currntValue;
            value.setValue(ElementValueType::E_LONGLONG, tmpVal);
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal = cpp->currntValue;
            value.setValue(ElementValueType::E_LONGLONG, tmpVal);
            break;
        }
        case float_type:
        {
            float tmpVal = cpp->currntValue;
            value.setValue(ElementValueType::E_FLOAT, tmpVal);
            break;
        }
        case double_type:
        {
            double tmpVal = cpp->currntValue;
            value.setValue(ElementValueType::E_DOUBLE, tmpVal);
            break;
        }
        default:
        {
            break;
        }
        }
        if(p_CurrentClickItem == nullptr) return;
        auto instanceNm = p_CurrentClickItem->text();
        auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(instanceNm);
        if(interface == nullptr) return;
        auto serviceId = interface->serviceInterfaceId;
        setServiceFieldValue(serviceId, filedInfo->shortName.data(), &value);
    }
    else
    {
        ElementValue value;
        std::vector<unsigned char> rawData;
        topItem->getRawData(rawData);
        unsigned char structData[255] = {0};
        memcpy(structData, rawData.data(), rawData.size());
        value.setStructureValue(structData, rawData.size());
        auto cal = rawData.data();
    }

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
