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
#include "SettingsManager.h"
#include "instanceproperties.h"

#include <QStandardItemModel>
#include <QTreeWidgetItem>
#include <QHeaderView>
#include <QDebug>
#include <QTimer>
#include <QMenu>


typedef vector<uint16_t> VecUint16;
typedef shared_ptr<VecUint16> PVecUint16;

SomeipServerClientSettingWindow::SomeipServerClientSettingWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::SomeipServerClientSettingWindow)
{
    ui->setupUi(this);
    qRegisterMetaType<ElementValue>("ElementValue");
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
    ui->tableView->setColumnWidth(SomeipTraceModel::Direction, 70);
    ui->tableView->setColumnWidth(SomeipTraceModel::Status, 200);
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

    p_instanceMenu = new QMenu(this);
    ui->serviceView->setContextMenuPolicy(Qt::CustomContextMenu);
    someIpManger=SomeIpManager::Instance();
    connect(someIpManger, SIGNAL(sigRecvFieldValue), this, SLOT(onSigRecvFieldValue));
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
    for(auto& sv : m_InstanceList)
    {
        QString instanceNm = sv.first;
        QString fileNm = sv.second;
        QStandardItem *item = new QStandardItem(instanceNm);
        item->setData(fileNm, Qt::UserRole + 3);
        p_TopInstanceItem->appendRow(item);
        auto inif = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceStrByInsName(fileNm, instanceNm);
        auto fields = AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoStrByIName(fileNm, inif);
        auto methods = AppSingleton<ArxmlServiceInfo>::instance().getMethodInfoStrByIName(fileNm, inif);
        auto eventGrps = AppSingleton<ArxmlServiceInfo>::instance().getEventGroupStrByIName(fileNm, inif);
        for(auto& field : fields)
        {
            QStandardItem *fieldItem = new QStandardItem(field);
            fieldItem->setData("field", Qt::UserRole + 2);
            item->appendRow(fieldItem);
        }
        for(auto& method : methods)
        {
            QStandardItem *methodItem = new QStandardItem(method);
            methodItem->setData("method", Qt::UserRole + 2);
            item->appendRow(methodItem);
        }
        for(auto& eventGrp : eventGrps)
        {
            QStandardItem *eventGrpItem = new QStandardItem(eventGrp);
            eventGrpItem->setData("eventGrp", Qt::UserRole + 2);
            item->appendRow(eventGrpItem);
        }
    }
}

void SomeipServerClientSettingWindow::addCallProcess(const QString &name, Direction_ENUM direction, const QString &status, const QString &data)
{
    pSTD st;
    st.reset(new SomeipTraceData{name,direction,status,data});
    p_TraceModel->appendData(std::move(st));
}

void SomeipServerClientSettingWindow::onUpdateVectorData()
{
    auto fieldInfo = p_FieldModel->getRootItem()->child(0)->getFieldInfo();
    if(fieldInfo == nullptr) return;
    FieldRawDataType rawData;
    p_FieldModel->getRootItem()->child(0)->getRawData(rawData);
    int rawLen = rawData.size();
    FieldRawDataType tmpData;
    tmpData.resize(4);
    memcpy(tmpData.data(), &rawLen, sizeof(int));
    tmpData = convertToBigEndian(tmpData);
    rawData.insert(rawData.begin(), tmpData.begin(), tmpData.end());
    p_FieldModel->removeAllData();
    bool flag;
    p_FieldModel->appendData(fieldInfo, rawData, flag);
    p_FieldModel->expandAllItemsExt(rawData, flag);
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::onSigRecvFieldValue(ServiceId serviceId, MethodId method, const QString &fieldName, const ElementValue *value)
{
    if(p_CurrentClickItem == nullptr) return;
    auto currentFieldName = p_CurrentClickItem->text();
    if(currentFieldName != fieldName) return;
    auto fileNameItem = p_CurrentClickItem->parent();
    if(fileNameItem == nullptr) return;
    auto fileName = fileNameItem->text();
    auto filedInfo = AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoByName(fileName, fieldName);
    p_FieldModel->removeAllData();
    if(value->elementType == E_UNKOWN_TYPE)
    {
        p_FieldModel->appendData(filedInfo);
        p_FieldModel->expandAllItems();
        addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Rx, "Offer Not Exist", "");
    }
    else
    {
        auto cpp = filedInfo->Cpp;
        FieldRawDataType rawData;
        QString showInfo;
        getTraceData(rawData, showInfo);
        bool errorFlag = false;
        makeRawDataByElementValue(rawData, cpp, *value);
        p_FieldModel->appendData(filedInfo, rawData, errorFlag);
        p_FieldModel->expandAllItemsExt(rawData, errorFlag);
        if(errorFlag)
        {
            p_FieldModel->removeAllData();
            p_FieldModel->appendData(filedInfo);
            p_FieldModel->expandAllItems();
            addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Rx, "Fail", showInfo);
        }
        else
        {
            addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Rx, "Success", showInfo);
        }
    }
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::on_serviceView_clicked(const QModelIndex &index)
{
    qDebug() << "on_serviceView_clicked";
    int nIndex = getNodeLevel(index);
    QStandardItem *item = p_ServiceModel->itemFromIndex(index);
    ui->pb_Apply->setEnabled(false);
    ui->lb_Vlan->clear();
    clearModelData(p_PropertiesModel);
    if(nIndex == 0) return;
    switch (nIndex)
    {
    case 1:
    {
        QString fileNm = item->data(Qt::UserRole + 3).toString();
        QString vlanId = AppSingleton<ArxmlServiceInfo>::instance().getVlanIdStrByInstanceNm(fileNm, item->text());
        ui->lb_Vlan->setText(vlanId);
        break;
    }
    case 2:
    {
        p_CurrentClickItem = item;
        QString pmName = item->text();
        QStandardItem *itemParent = item->parent();
        QString fileNm = itemParent->data(Qt::UserRole + 3).toString();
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
        QString vlanId = AppSingleton<ArxmlServiceInfo>::instance().getVlanIdStrByInstanceNm(fileNm, itemParent->text());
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
    FieldRawDataType rawData;
    FieldDelegate *delegate = new FieldDelegate(this);
    if(p_CurrentClickItem == nullptr) return;
    auto instanceItem = p_CurrentClickItem->parent();
    QString fileNm = instanceItem->data(Qt::UserRole + 3).toString();
    ui->propertiesView->setItemDelegate(delegate);
    auto filedInfo = AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoByName(fileNm, fieldName);
    auto cppType = AppSingleton<ArxmlServiceInfo>::instance().getCppTypeByFieldName(fileNm, fieldName);
    auto instanceNm = instanceItem->text();
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileNm, instanceNm);
    auto serviceId = interface->serviceInterfaceId;
    auto cpp = filedInfo->Cpp;
    ElementValue value;
    int ret = someIpManger->readFieldValue(serviceId, fieldName.toLatin1().data(), &value);
    p_FieldModel->removeAllData();
    qDebug() << "ret" << ret;
    if(ret != 0)
    {
        p_FieldModel->appendData(filedInfo);
        p_FieldModel->expandAllItems();
        addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Rx, "Fail", "");
    }
    else
    {
        if(value.elementType==E_UNKOWN_TYPE)
        {
            p_FieldModel->appendData(filedInfo);
            p_FieldModel->expandAllItems();
            addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Rx, "Offer Not Exist", "");
        }
        else
        {
            makeRawDataByElementValue(rawData, cpp, value);
            bool errorFlag = false;
            p_FieldModel->appendData(filedInfo, rawData, errorFlag);
            p_FieldModel->expandAllItemsExt(rawData ,errorFlag);
            QString showInfo;
            getTraceData(rawData, showInfo);
            if(errorFlag)
            {
                p_FieldModel->removeAllData();
                p_FieldModel->appendData(filedInfo);
                p_FieldModel->expandAllItems();
                addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Rx, "Fail", showInfo);
            }
            else
            {
                addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Rx, "Success", showInfo);
            }
        }
    }
    auto instanceType = AppSingleton<ArxmlServiceInfo>::instance().getInstanceType(fileNm, instanceNm);
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::showMethodInfo(const QString &methodName)
{
    ui->propertiesView->setModel(p_MethodModel);
    MethodDelegate *delegate = new MethodDelegate(this);
    if(p_CurrentClickItem == nullptr) return;
    auto instanceItem = p_CurrentClickItem->parent();
    QString fileNm = instanceItem->data(Qt::UserRole + 3).toString();
    ui->propertiesView->setItemDelegate(delegate);
    auto methodInfo = AppSingleton<ArxmlServiceInfo>::instance().getMethodInfoByName(fileNm, methodName);
    p_MethodModel->removeAllData();
    p_MethodModel->appendData(methodInfo);
    p_MethodModel->expandAllItems();
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::showEventGroupInfo(const QString &eventGroupName)
{
    ui->propertiesView->setModel(p_EventGrpModel);
    if(p_CurrentClickItem == nullptr) return;
    auto instanceItem = p_CurrentClickItem->parent();
    QString fileNm = instanceItem->data(Qt::UserRole + 3).toString();
    auto eventGrp = AppSingleton<ArxmlServiceInfo>::instance().getEventGroupByIName(fileNm, eventGroupName);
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

void SomeipServerClientSettingWindow::addInstanceItem(const QPair<QString, QString> instanceList)
{
    QString instanceName = instanceList.first;
    QString fileName = instanceList.second;
    QStandardItem *item = new QStandardItem(instanceName);
    item->setData(fileName, Qt::UserRole + 3);
    p_TopInstanceItem->appendRow(item);
    auto inif = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceStrByInsName(fileName, instanceName);
    auto fields = AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoStrByIName(fileName, inif);
    auto methods = AppSingleton<ArxmlServiceInfo>::instance().getMethodInfoStrByIName(fileName, inif);
    auto eventGrps = AppSingleton<ArxmlServiceInfo>::instance().getEventGroupStrByIName(fileName, inif);
    for(auto& field : fields)
    {
        QStandardItem *fieldItem = new QStandardItem(field);
        fieldItem->setData("field", Qt::UserRole + 2);
        item->appendRow(fieldItem);
    }
    for(auto& method : methods)
    {
        QStandardItem *methodItem = new QStandardItem(method);
        methodItem->setData("method", Qt::UserRole + 2);
        item->appendRow(methodItem);
    }
//    for(auto& eventGrp : eventGrps)
//    {
//        QStandardItem *eventGrpItem = new QStandardItem(eventGrp);
//        eventGrpItem->setData("eventGrp", Qt::UserRole + 2);
//        item->appendRow(eventGrpItem);
//    }
    ui->serviceView->expand(item->index());
    configInstance(item, nullptr);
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
    ui->cb_EventGroup->hide();
    QString insName = item->text();
    QString fileName = item->data(Qt::UserRole + 3).toString();
    auto type = AppSingleton<ArxmlServiceInfo>::instance().getInstanceType(fileName, insName);
    auto interfaceInfomation = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, insName);
    auto fldx = interfaceInfomation->field;
    int fdSz = fldx->size();
    vector<ServiceField> fields;
    fields.resize(fdSz);
    int index = 0;
    for(auto& fd : *fldx)
    {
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
        fields[index].fieldName=fd->shortName.c_str();
        setFileInfoValue(fields[index], fd->Cpp);
        index++;
    }
    if(type == REQUIRED_INSTANCE)
    {
        auto providedInstance = AppSingleton<ArxmlServiceInfo>::instance().getRequiredInstanceByRIName(fileName, insName);
        OfferServiceInfo offer;
        offer.serviceId=interfaceInfomation->serviceInterfaceId;
        offer.instanceId=providedInstance->requiredServiceInstanceId;
        offer.majorVersion=interfaceInfomation->interfaceMajorversion;
        offer.minorVersion=interfaceInfomation->interfaceMinorVersion;
        offer.ttl=providedInstance->sd->endpoint->ttl;
        offer.field=fields.data();
        offer.fieldNumber=fields.size();
        auto eventGrp = interfaceInfomation->eventGroup;
        vector<EventGroupInfo> eventGroups;
        eventGroups.resize(eventGrp->size());
        int index=0;
        QList<PVecUint16> PVecUint16List;
        for(auto& egrp : *eventGrp)
        {
            eventGroups[index].eventGroupId=egrp->eventGroupId;
            PVecUint16 events(new VecUint16);
            auto notifiers=egrp->notifier;
            for(auto& event : *notifiers)
            {
                events->push_back(event->eventId);
            }
            eventGroups[index].notifierId=events->data();
            eventGroups[index].idNumber=events->size();
            index++;
            PVecUint16List.append(events);
        }
        offer.eventGroup=eventGroups.data();
        offer.eventGroupNumber=eventGroups.size();
        std::shared_ptr<Endpoint> endpoint=providedInstance->unicastEndpoint;
        auto string=QString::fromStdString(endpoint->address);
        auto lastp=string.lastIndexOf(".");
        string.remove(lastp+1,string.size());
        string.append("1");
        EndPoint first;
        QByteArray arr=string.toLatin1();
        first.IpString=arr.data();
        first.family=IpV4;

        someIpManger->addOfferService(this->winId(),&offer, UseUdpOnly, providedInstance->sd->endpoint->address.data(), &first);
        ui->stackedWidget->setCurrentIndex(0);
        ui->cb_CounterPart->blockSignals(true);
        ui->cb_CounterPart->setCurrentIndex(0);
        ui->cb_CounterPart->blockSignals(false);
        ui->cb_EventGroup->show();
    }
    else if(type == PROVIDED_INSTANCE)
    {
        auto requiredInstance = AppSingleton<ArxmlServiceInfo>::instance().getProvidedInstanceByPIName(fileName, insName);
        RequiredServiceInfo rqsInfo;
        rqsInfo.serviceId = interfaceInfomation->serviceInterfaceId;
        rqsInfo.instanceId = requiredInstance->serviceInstanceId;
        rqsInfo.majorVersion = interfaceInfomation->interfaceMajorversion;
        rqsInfo.minorVersion = interfaceInfomation->interfaceMinorVersion;
        rqsInfo.ttl = requiredInstance->sd->endpoint->ttl;
        rqsInfo.field=fields.data();
        rqsInfo.fieldNumber=fields.size();

        std::shared_ptr<Endpoint> endpoint=requiredInstance->unicastEndpoint;
        auto string=QString::fromStdString(endpoint->address);
        auto index=string.lastIndexOf(".");
        string.remove(index+1,string.size());
        string.append("1");
        EndPoint first;
        QByteArray arr=string.toLatin1();
        first.IpString=arr.data();
        first.family=IpV4;
        someIpManger->addRequiredService(this->winId(),&rqsInfo, requiredInstance->sd->endpoint->address.data(), &first);
        ui->stackedWidget->setCurrentIndex(1);
        ui->cb_CounterPart->blockSignals(true);
        ui->cb_CounterPart->setCurrentIndex(1);
        ui->cb_CounterPart->blockSignals(false);
    }

}

void SomeipServerClientSettingWindow::removeInstance(const QString &fileNm, const QString &instanceNm)
{
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileNm, instanceNm);
    if(interface == nullptr) return;
    auto serviceId = interface->serviceInterfaceId;
    auto index = ui->cb_CounterPart->currentIndex();
    if(index == 0)
    {
        someIpManger->rmOfferService(winId(), serviceId);
    }
    else
    {
        someIpManger->rmRequiredService(winId(), serviceId);
    }
}

void SomeipServerClientSettingWindow::getTraceData(RawByteArray &rawData, QString &showInfo)
{
    showInfo.clear();
    for(size_t i = 0; i < rawData.size(); ++i)
    {
        showInfo += QString("%1").arg(static_cast<unsigned char>(rawData[i]), 2, 16, QChar('0'));
        if (i < rawData.size() - 1)
        {
            showInfo += " ";
        }
    }
}

void SomeipServerClientSettingWindow::makeRawDataByElementValue(RawByteArray &rawData, std::shared_ptr<Cpp> cppType, ElementValue value)
{
    auto category = cppType->categry;
    if(category == TYPE_REFERENCE)
    {
        auto dataType = cppType->type;
        switch (dataType)
        {
        case bool_type:
        {
            bool tmpVal = value.value();
            rawData.resize(1);
            memcpy(rawData.data(), &tmpVal, sizeof(bool));
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal = value.value();
            rawData.resize(1);
            memcpy(rawData.data(), &tmpVal, sizeof(uint8_t));
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal = value.value();
            rawData.resize(1);
            memcpy(rawData.data(), &tmpVal, sizeof(int8_t));
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal = value.value();
            rawData.resize(2);
            memcpy(rawData.data(), &tmpVal, sizeof(uint16_t));
            break;
        }
        case int16_t_type:
        {
            int16_t tmpVal = value.value();
            rawData.resize(2);
            memcpy(rawData.data(), &tmpVal, sizeof(int16_t));
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal = value.value();
            rawData.resize(4);
            memcpy(rawData.data(), &tmpVal, sizeof(uint32_t));
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal = value.value();
            rawData.resize(4);
            memcpy(rawData.data(), &tmpVal, sizeof(int32_t));
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal = value.value();
            rawData.resize(8);
            memcpy(rawData.data(), &tmpVal, sizeof(uint64_t));
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal = value.value();
            rawData.resize(8);
            memcpy(rawData.data(), &tmpVal, sizeof(int64_t));
            break;
        }
        case float_type:
        {
            float tmpVal = value.value();
            rawData.resize(4);
            memcpy(rawData.data(), &tmpVal, sizeof(float));
            break;
        }
        case double_type:
        {
            double tmpVal = value.value();
            rawData.resize(8);
            memcpy(rawData.data(), &tmpVal, sizeof(double));
            break;
        }
        default:
        {
            break;
        }
        }
    }
    else
    {
        rawData.resize(value.getTypeLen());
        memcpy(rawData.data(), value.Data.structureData, value.getTypeLen());
    }
}

void SomeipServerClientSettingWindow::setFileInfoValue(ServiceField &serviceField, std::shared_ptr<Cpp> cpp)
{
    if(cpp == nullptr) return;
    auto category = cpp->categry;
    ElementValue value;
    if(category == TYPE_REFERENCE)
    {
        auto type = cpp->type;
        switch (type)
        {
        case bool_type:
        {
            bool tmpVal = cpp->currntValue;
            serviceField.fieldValue.setValue(ElementValueType::E_CHAR, tmpVal);
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal = cpp->currntValue;
            serviceField.fieldValue.setValue(ElementValueType::E_UCHAR, tmpVal);
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal = cpp->currntValue;
            serviceField.fieldValue.setValue(ElementValueType::E_CHAR, tmpVal);
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal = cpp->currntValue;
            serviceField.fieldValue.setValue(ElementValueType::E_USHORT, tmpVal);
            break;
        }
        case int16_t_type:
        {
            int16_t tmpVal = cpp->currntValue;
            serviceField.fieldValue.setValue(ElementValueType::E_SHORT, tmpVal);
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal = cpp->currntValue;
            serviceField.fieldValue.setValue(ElementValueType::E_UINT, tmpVal);
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal = cpp->currntValue;
            serviceField.fieldValue.setValue(ElementValueType::E_INT, tmpVal);
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal = cpp->currntValue;
            serviceField.fieldValue.setValue(ElementValueType::E_LONGLONG, tmpVal);
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal = cpp->currntValue;
            serviceField.fieldValue.setValue(ElementValueType::E_LONGLONG, tmpVal);
            break;
        }
        case float_type:
        {
            float tmpVal = cpp->currntValue;
            serviceField.fieldValue.setValue(ElementValueType::E_FLOAT, tmpVal);
            break;
        }
        case double_type:
        {
            double tmpVal = cpp->currntValue;
            serviceField.fieldValue.setValue(ElementValueType::E_DOUBLE, tmpVal);
            break;
        }
        default:
        {
            break;
        }
        }
    }
    else
    {
        RawDataType rawData;
        int ret = someIpManger->makeRawData(rawData, cpp);
        if(ret == -1)
        {
            qDebug() << __LINE__;
            return;
        }
        serviceField.fieldValue.setStructureValue(rawData.data(), rawData.size());
    }
}

void SomeipServerClientSettingWindow::fillCbEventGroupInfo(std::shared_ptr<std::vector< std::shared_ptr<EventGroup>>> pEventGroup)
{
    for(auto &event : *pEventGroup)
    {
        QString cbItemInfo = QString::fromStdString(event->shortName.data()) + "(0x" + QString::number(event->eventGroupId, 16) + ")";
        ui->cb_EventGroup->addItem(cbItemInfo, event->eventGroupId);
    }
}

void SomeipServerClientSettingWindow::on_pb_Apply_clicked()
{
    RawByteArray rawData;
    auto topItem = p_FieldModel->getRootItem()->child(0);
    auto filedInfo = topItem->getFieldInfo();
    if(filedInfo == nullptr) return;
    if(p_CurrentClickItem == nullptr) return;
    auto instanceNm = p_CurrentClickItem->parent()->text();
    auto fileNm = p_CurrentClickItem->parent()->data(Qt::UserRole + 3).toString();
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileNm, instanceNm);
    if(interface == nullptr) return;
    auto serviceId = interface->serviceInterfaceId;
    auto cpp = filedInfo->Cpp;
    auto category = cpp->categry;
    int ret = 0;
    if(category == TYPE_REFERENCE)
    {
        ElementValue value;
        auto dataType = cpp->type;
        switch (dataType)
        {
        case bool_type:
        {
            bool tmpVal = topItem->getDataExt(cpp).toBool();
            value.setValue(ElementValueType::E_CHAR, tmpVal);
            rawData.resize(1);
            memcpy(rawData.data(), &tmpVal, sizeof(bool));
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal = topItem->getDataExt(cpp).toUInt();
            value.setValue(ElementValueType::E_UCHAR, tmpVal);
            rawData.resize(1);
            memcpy(rawData.data(), &tmpVal, sizeof(uint8_t));
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal = topItem->getDataExt(cpp).toInt();
            value.setValue(ElementValueType::E_CHAR, tmpVal);
            rawData.resize(1);
            memcpy(rawData.data(), &tmpVal, sizeof(int8_t));
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal = topItem->getDataExt(cpp).toUInt();
            value.setValue(ElementValueType::E_USHORT, tmpVal);
            rawData.resize(2);
            memcpy(rawData.data(), &tmpVal, sizeof(uint16_t));
            break;
        }
        case int16_t_type:
        {
            int16_t tmpVal = topItem->getDataExt(cpp).toInt();
            value.setValue(ElementValueType::E_SHORT, tmpVal);
            rawData.resize(2);
            memcpy(rawData.data(), &tmpVal, sizeof(int16_t));
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal = topItem->getDataExt(cpp).toUInt();
            value.setValue(ElementValueType::E_UINT, tmpVal);
            rawData.resize(4);
            memcpy(rawData.data(), &tmpVal, sizeof(uint32_t));
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal = topItem->getDataExt(cpp).toInt();
            value.setValue(ElementValueType::E_INT, tmpVal);
            rawData.resize(4);
            memcpy(rawData.data(), &tmpVal, sizeof(int32_t));
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal = topItem->getDataExt(cpp).toULongLong();
            value.setValue(ElementValueType::E_LONGLONG, tmpVal);
            rawData.resize(8);
            memcpy(rawData.data(), &tmpVal, sizeof(uint64_t));
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal = topItem->getDataExt(cpp).toLongLong();
            value.setValue(ElementValueType::E_LONGLONG, tmpVal);
            rawData.resize(8);
            memcpy(rawData.data(), &tmpVal, sizeof(int64_t));
            break;
        }
        case float_type:
        {
            float tmpVal = topItem->getDataExt(cpp).toFloat();
            value.setValue(ElementValueType::E_FLOAT, tmpVal);
            rawData.resize(sizeof(float));
            memcpy(rawData.data(), &tmpVal, sizeof(float));
            break;
        }
        case double_type:
        {
            double tmpVal = topItem->getDataExt(cpp).toDouble();
            value.setValue(ElementValueType::E_DOUBLE, tmpVal);
            rawData.resize(sizeof(double));
            memcpy(rawData.data(), &tmpVal, sizeof(double));
            break;
        }
        default:
        {
            break;
        }
        }
        if(p_CurrentClickItem == nullptr) return;
        ret = someIpManger->setFielValue(serviceId, filedInfo->shortName.data(), &value);
    }
    else
    {
        ElementValue value;
        topItem->getRawData(rawData);
        value.setStructureValue(rawData.data(), rawData.size());
        ret = someIpManger->setFielValue(serviceId, filedInfo->shortName.data(), &value);
    }
    int rawDataSize = rawData.size();
    RawByteArray tmpData;
    tmpData.resize(4);
    memcpy(tmpData.data(), &rawDataSize, sizeof(rawDataSize));
    tmpData = convertToLittleEndian(tmpData);
    rawData.insert(rawData.begin(), tmpData.begin(), tmpData.end());
    QString showData;
    getTraceData(rawData, showData);
    if(ret == 0)
    {
        addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Tx, "Success", showData);
    }
    else
    {
        addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Tx, "Fail", showData);
    }
}

void SomeipServerClientSettingWindow::on_pb_Get_clicked()
{
    auto topItem = p_FieldModel->getRootItem()->child(0);
    auto filedInfo = topItem->getFieldInfo();
    auto cpp = filedInfo->Cpp;
    if(p_CurrentClickItem == nullptr) return;
    auto instanceNm = p_CurrentClickItem->parent()->text();
    auto fileNm = p_CurrentClickItem->parent()->data(Qt::UserRole + 3).toString();
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileNm, instanceNm);
    if(interface == nullptr) return;
    auto serviceId = interface->serviceInterfaceId;
    p_FieldModel->removeAllData();
    ElementValue value;
    int ret = someIpManger->readFieldValue(serviceId, filedInfo->shortName.data(), &value);
    if(ret != 0)
    {
        p_FieldModel->appendData(filedInfo);
        p_FieldModel->expandAllItems();
        addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Rx, "Fail", "");
    }
    else
    {
        if(value.elementType==E_UNKOWN_TYPE)
        {
            p_FieldModel->appendData(filedInfo);
            p_FieldModel->expandAllItems();
            addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Rx, "Offer Not Exist", "");
        }
        else
        {
            FieldRawDataType rawData;
            makeRawDataByElementValue(rawData, cpp, value);
            bool errorFlag = false;
            p_FieldModel->appendData(filedInfo, rawData, errorFlag);
            p_FieldModel->expandAllItemsExt(rawData ,errorFlag);
            QString showInfo;
            getTraceData(rawData, showInfo);
            if(errorFlag)
            {
                p_FieldModel->removeAllData();
                p_FieldModel->appendData(filedInfo);
                p_FieldModel->expandAllItems();
                addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Rx, "Fail", showInfo);
            }
            else
            {
                addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Rx, "Success", showInfo);
            }
        }
    }
    ui->propertiesView->expandAll();
}

void SomeipServerClientSettingWindow::on_pb_Set_clicked()
{
    RawByteArray rawData;
    auto topItem = p_FieldModel->getRootItem()->child(0);
    auto filedInfo = topItem->getFieldInfo();
    if(filedInfo == nullptr) return;
    if(p_CurrentClickItem == nullptr) return;
    auto instanceNm = p_CurrentClickItem->parent()->text();
    auto fileNm = p_CurrentClickItem->parent()->data(Qt::UserRole + 3).toString();
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileNm, instanceNm);
    if(interface == nullptr) return;
    auto serviceId = interface->serviceInterfaceId;
    auto cpp = filedInfo->Cpp;
    auto category = cpp->categry;
    int ret = 0;
    if(category == TYPE_REFERENCE)
    {
        ElementValue value;
        auto dataType = cpp->type;
        switch (dataType)
        {
        case bool_type:
        {
            bool tmpVal = topItem->getDataExt(cpp).toBool();
            value.setValue(ElementValueType::E_CHAR, tmpVal);
            rawData.resize(1);
            memcpy(rawData.data(), &tmpVal, sizeof(bool));
            break;
        }
        case uint8_t_type:
        {
            uint8_t tmpVal = topItem->getDataExt(cpp).toUInt();
            value.setValue(ElementValueType::E_UCHAR, tmpVal);
            rawData.resize(1);
            memcpy(rawData.data(), &tmpVal, sizeof(uint8_t));
            break;
        }
        case int8_t_type:
        {
            int8_t tmpVal = topItem->getDataExt(cpp).toInt();
            value.setValue(ElementValueType::E_CHAR, tmpVal);
            rawData.resize(1);
            memcpy(rawData.data(), &tmpVal, sizeof(int8_t));
            break;
        }
        case uint16_t_type:
        {
            uint16_t tmpVal = topItem->getDataExt(cpp).toUInt();
            value.setValue(ElementValueType::E_USHORT, tmpVal);
            rawData.resize(2);
            memcpy(rawData.data(), &tmpVal, sizeof(uint16_t));
            break;
        }
        case int16_t_type:
        {
            int16_t tmpVal = topItem->getDataExt(cpp).toInt();
            value.setValue(ElementValueType::E_SHORT, tmpVal);
            rawData.resize(2);
            memcpy(rawData.data(), &tmpVal, sizeof(int16_t));
            break;
        }
        case uint32_t_type:
        {
            uint32_t tmpVal = topItem->getDataExt(cpp).toUInt();
            value.setValue(ElementValueType::E_UINT, tmpVal);
            rawData.resize(4);
            memcpy(rawData.data(), &tmpVal, sizeof(uint32_t));
            break;
        }
        case int32_t_type:
        {
            int32_t tmpVal = topItem->getDataExt(cpp).toInt();
            value.setValue(ElementValueType::E_INT, tmpVal);
            rawData.resize(4);
            memcpy(rawData.data(), &tmpVal, sizeof(int32_t));
            break;
        }
        case uint64_t_type:
        {
            uint64_t tmpVal = topItem->getDataExt(cpp).toULongLong();
            value.setValue(ElementValueType::E_LONGLONG, tmpVal);
            rawData.resize(8);
            memcpy(rawData.data(), &tmpVal, sizeof(uint64_t));
            break;
        }
        case int64_t_type:
        {
            int64_t tmpVal = topItem->getDataExt(cpp).toLongLong();
            value.setValue(ElementValueType::E_LONGLONG, tmpVal);
            rawData.resize(8);
            memcpy(rawData.data(), &tmpVal, sizeof(int64_t));
            break;
        }
        case float_type:
        {
            float tmpVal = topItem->getDataExt(cpp).toFloat();
            value.setValue(ElementValueType::E_FLOAT, tmpVal);
            rawData.resize(sizeof(float));
            memcpy(rawData.data(), &tmpVal, sizeof(float));
            break;
        }
        case double_type:
        {
            double tmpVal = topItem->getDataExt(cpp).toDouble();
            value.setValue(ElementValueType::E_DOUBLE, tmpVal);
            rawData.resize(sizeof(double));
            memcpy(rawData.data(), &tmpVal, sizeof(double));
            break;
        }
        default:
        {
            break;
        }
        }
        if(p_CurrentClickItem == nullptr) return;
        ret = someIpManger->setFielValue(serviceId, filedInfo->shortName.data(), &value);
    }
    else
    {
        ElementValue value;
        topItem->getRawData(rawData);
        value.setStructureValue(rawData.data(), rawData.size());
        ret = someIpManger->setFielValue(serviceId, filedInfo->shortName.data(), &value);
    }
    int rawDataSize = rawData.size();
    RawByteArray tmpData;
    tmpData.resize(4);
    memcpy(tmpData.data(), &rawDataSize, sizeof(rawDataSize));
    tmpData = convertToLittleEndian(tmpData);
    rawData.insert(rawData.begin(), tmpData.begin(), tmpData.end());
    QString showData;
    getTraceData(rawData, showData);
    if(ret == 0)
    {
        addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Tx, "Success", showData);
    }
    else
    {
        addCallProcess(p_CurrentClickItem->text(), Direction_ENUM::Tx, "Fail", showData);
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

void SomeipServerClientSettingWindow::on_cb_CounterPart_currentIndexChanged(int index)
{
    if(p_CurrentClickItem == nullptr) return;
    auto instanceItem = p_CurrentClickItem->parent();
    auto fileNm = p_CurrentClickItem->parent()->data(Qt::UserRole + 3).toString();
    if(instanceItem == nullptr) return;
    QString insName = instanceItem->text();
    auto type = AppSingleton<ArxmlServiceInfo>::instance().getInstanceType(fileNm, insName);
    auto interfaceInfomation = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileNm ,insName);
    auto fldx = interfaceInfomation->field;
    int fdSz = fldx->size();
    vector<ServiceField> fields;
    fields.resize(fdSz);
    int inx = 0;
    for(auto& fd : *fldx)
    {
        auto status = fd->hasGetSetNotifier;
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasGetting(status))
        {
            fields[inx].fieldFunction.getter=fd->getting->methodId;
        }
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasSetting(status))
        {
            fields[inx].fieldFunction.setter=fd->setting->methodId;
        }
        if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasNotifier(status))
        {
            fields[inx].fieldFunction.notify=fd->notifier->eventId;
        }
        fields[inx].fieldName=fd->shortName.c_str();
        inx++;
    }
    if(type == REQUIRED_INSTANCE)
    {
        auto providedInstance = AppSingleton<ArxmlServiceInfo>::instance().getRequiredInstanceByRIName(fileNm, insName);
        if(index == 0)
        {
            OfferServiceInfo offer;
            offer.serviceId=interfaceInfomation->serviceInterfaceId;
            offer.instanceId=providedInstance->requiredServiceInstanceId;
            offer.majorVersion=interfaceInfomation->interfaceMajorversion;
            offer.minorVersion=interfaceInfomation->interfaceMinorVersion;
            offer.ttl=providedInstance->sd->endpoint->ttl;
            offer.field=fields.data();
            offer.fieldNumber=fields.size();
            auto eventGrp = interfaceInfomation->eventGroup;
            vector<EventGroupInfo> eventGroups;
            eventGroups.resize(eventGrp->size());
            int index=0;
            for(auto& egrp : *eventGrp)
            {
                eventGroups[index].eventGroupId=egrp->eventGroupId;
                vector<uint16_t> events;
                auto notifiers=egrp->notifier;
                for(auto& event : *notifiers)
                {
                    events.push_back(event->eventId);
                }
                eventGroups[index].notifierId=events.data();
                eventGroups[index].idNumber=events.size();
                index++;
            }
            offer.eventGroup=eventGroups.data();
            offer.eventGroupNumber=eventGroups.size();
            std::shared_ptr<Endpoint> endpoint=providedInstance->unicastEndpoint;
            auto string=QString::fromStdString(endpoint->address);
            auto lastp=string.lastIndexOf(".");
            string.remove(lastp+1,string.size());
            string.append("1");
            EndPoint first;
            QByteArray arr=string.toLatin1();
            first.IpString=arr.data();
            first.family=IpV4;
            someIpManger->rmRequiredService(winId(), offer.serviceId);
            someIpManger->addOfferService(winId(),&offer, UseUdpOnly, providedInstance->sd->endpoint->address.data(), &first);
        }
        else
        {
            RequiredServiceInfo rqsInfo;
            rqsInfo.serviceId = interfaceInfomation->serviceInterfaceId;
            rqsInfo.instanceId = providedInstance->requiredServiceInstanceId;
            rqsInfo.majorVersion = interfaceInfomation->interfaceMajorversion;
            rqsInfo.minorVersion = interfaceInfomation->interfaceMinorVersion;
            rqsInfo.ttl = providedInstance->sd->endpoint->ttl;
            rqsInfo.field=fields.data();
            rqsInfo.fieldNumber=fields.size();
            std::shared_ptr<Endpoint> endpoint=providedInstance->unicastEndpoint;
            auto string=QString::fromStdString(endpoint->address);
            auto index=string.lastIndexOf(".");
            string.remove(index+1,string.size());
            string.append("1");
            EndPoint first;
            QByteArray arr=string.toLatin1();
            first.IpString=arr.data();
            first.family=IpV4;
            someIpManger->rmOfferService(winId(), rqsInfo.serviceId);
            someIpManger->addRequiredService(winId(),&rqsInfo, providedInstance->sd->endpoint->address.data(), &first);
        }
    }
    else if(type == PROVIDED_INSTANCE)
    {
        auto requiredInstance = AppSingleton<ArxmlServiceInfo>::instance().getProvidedInstanceByPIName(fileNm, insName);
        if(index == 0)
        {
            OfferServiceInfo offer;
            offer.serviceId=interfaceInfomation->serviceInterfaceId;
            offer.instanceId=requiredInstance->serviceInstanceId;
            offer.majorVersion=interfaceInfomation->interfaceMajorversion;
            offer.minorVersion=interfaceInfomation->interfaceMinorVersion;
            offer.ttl=requiredInstance->sd->endpoint->ttl;
            offer.field=fields.data();
            offer.fieldNumber=fields.size();
            auto eventGrp = interfaceInfomation->eventGroup;
            vector<EventGroupInfo> eventGroups;
            eventGroups.resize(eventGrp->size());
            int index=0;
            for(auto& egrp : *eventGrp)
            {
                eventGroups[index].eventGroupId=egrp->eventGroupId;
                vector<uint16_t> events;
                auto notifiers=egrp->notifier;
                for(auto& event : *notifiers)
                {
                    events.push_back(event->eventId);
                }
                eventGroups[index].notifierId=events.data();
                eventGroups[index].idNumber=events.size();
                index++;
            }
            offer.eventGroup=eventGroups.data();
            offer.eventGroupNumber=eventGroups.size();
            std::shared_ptr<Endpoint> endpoint=requiredInstance->unicastEndpoint;
            auto string=QString::fromStdString(endpoint->address);
            auto lastp=string.lastIndexOf(".");
            string.remove(lastp+1,string.size());
            string.append("1");
            EndPoint first;
            QByteArray arr=string.toLatin1();
            first.IpString=arr.data();
            first.family=IpV4;
            someIpManger->rmRequiredService(winId(), offer.serviceId);
            someIpManger->addOfferService(winId(),&offer, UseUdpOnly, requiredInstance->sd->endpoint->address.data(), &first);
        }
        else
        {
            RequiredServiceInfo rqsInfo;
            rqsInfo.serviceId = interfaceInfomation->serviceInterfaceId;
            rqsInfo.instanceId = requiredInstance->serviceInstanceId;
            rqsInfo.majorVersion = interfaceInfomation->interfaceMajorversion;
            rqsInfo.minorVersion = interfaceInfomation->interfaceMinorVersion;
            rqsInfo.ttl = requiredInstance->sd->endpoint->ttl;
            rqsInfo.field=fields.data();
            rqsInfo.fieldNumber=fields.size();
            std::shared_ptr<Endpoint> endpoint=requiredInstance->unicastEndpoint;
            auto string=QString::fromStdString(endpoint->address);
            auto index=string.lastIndexOf(".");
            string.remove(index+1,string.size());
            string.append("1");
            EndPoint first;
            QByteArray arr=string.toLatin1();
            first.IpString=arr.data();
            first.family=IpV4;
            someIpManger->rmOfferService(winId(), rqsInfo.serviceId);
            someIpManger->addRequiredService(winId(),&rqsInfo, requiredInstance->sd->endpoint->address.data(), &first);
        }
        }
    ui->stackedWidget->setCurrentIndex(index);
}

void SomeipServerClientSettingWindow::on_serviceView_customContextMenuRequested(const QPoint &pos)
{
    qDebug() << "on_serviceView_customContextMenuRequested";
    auto index = ui->serviceView->indexAt(pos);
    if(!index.isValid()) return;
    auto item = p_ServiceModel->itemFromIndex(index);
    if(item == nullptr) return;
    int nodeLevel = getNodeLevel(index);
    if(nodeLevel != 1) return;
    QAction actRemove;
    actRemove.setText(tr("Remove instance"));
    connect(&actRemove, &QAction::triggered, [=](){
        int row = item->row();
        QString instanceNm = item->text();
        QString fileNm = item->data(Qt::UserRole + 3).toString();
        removeInstance(fileNm, instanceNm);
        auto parentItem = item->parent();
        if(parentItem != nullptr)
        {
            parentItem->removeRow(row);
        }
        ui->serviceView->reset();
        ui->serviceView->expandAll();
    });
    p_instanceMenu->addAction(&actRemove);
    QAction actProperties;
    actProperties.setText(tr("Properties"));
    connect(&actProperties, &QAction::triggered, [=](){
        QString instanceNm = item->text();
        QString fileNm = item->data(Qt::UserRole + 3).toString();
        InstanceProperties instanceProperties(fileNm, instanceNm);
        instanceProperties.exec();
    });
    p_instanceMenu->addAction(&actProperties);
    auto globalPoint = ui->serviceView->viewport()->mapToGlobal(pos);
    p_instanceMenu->move(globalPoint);
    p_instanceMenu->exec();

}

void SomeipServerClientSettingWindow::on_pushButton_2_clicked()
{
    if(p_CurrentClickItem == nullptr) return;
    auto fieldName = p_CurrentClickItem->text();
    auto parentItem = p_CurrentClickItem->parent();
    auto fileName = parentItem->data(Qt::UserRole + 3).toString();
    auto fieldInfo = AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoByName(fileName, fieldName);
    RawDataType rawData;
    someIpManger->makeRawData(rawData, fieldInfo->Cpp);
    QString showInfo;
    getTraceData(rawData, showInfo);
    qDebug() << showInfo;
}

void SomeipServerClientSettingWindow::on_cb_EventGroup_currentIndexChanged(const QString &arg1)
{

}
