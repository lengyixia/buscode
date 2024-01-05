#include "servicemodel.h"
#include "udsservicefactory.h"
#include "cdddata.h"
#include "utils.h"
#include <QMimeData>

/// @date: 2023.08.30 change by name
/// @brief:

ServiceModel::ServiceModel(UDSClient *udsClient, ServiceTreeItem *curGroupItem, QObject *parent)
    : QAbstractItemModel(parent),
      m_curGroupItem(curGroupItem),
      m_udsClient(udsClient)
{
    m_sendThread = new UdsSendThread(m_udsClient);
    connect(this, &ServiceModel::intervalChanged, m_sendThread, &UdsSendThread::changeInterval);
    connect(this, &ServiceModel::stopSendThread, m_sendThread, &UdsSendThread::stopWorkThread);
    connect(m_sendThread, &UdsSendThread::finished, this, &ServiceModel::deleteLater);
    connect(m_sendThread, &UdsSendThread::allServiceSent, this, &ServiceModel::allServiceSent);
    connect(this, &ServiceModel::destroyed, m_sendThread, &UdsSendThread::deleteLater);
    initServiceInfo();
    initDefaultItem();
}

ServiceModel::~ServiceModel()
{
    emit stopSendThread();
    m_sendThread->quit();
    m_sendThread->wait();
    delete m_rootItem;
}

void ServiceModel::initDefaultItem()
{
    QVector<QVariant> header;
    header.push_back("Name");
    header.push_back("State");

    m_rootItem = new ServiceTreeItem(header);
}


void ServiceModel::removeServiceItem(ServiceTreeItem *treeItem)
{
    const int row = treeItem->row();
    if (row == -1)
        return;
    QModelIndex idx = createIndex(row, 0, treeItem);
    removeRows(row, 1, idx.parent());
}

bool ServiceModel::removeRows(int row, int count, const QModelIndex &parent)
{
#ifndef F_NO_DEBUG

#endif
    beginRemoveRows(parent, row, row + count - 1);
    for (int i = row + count -1; i >= row; i--) {
        ServiceTreeItem *item = m_curGroupItem->deleteItem(row);
        if (m_curGroupItem->childItems().indexOf(item) == -1) {
            delete item;
        }
    }
    endRemoveRows();

    return true;
}

QModelIndex ServiceModel::index(int row, int column, const QModelIndex &parent) const
{
    if (parent.isValid() && parent.column() != 0) {
        return QModelIndex();
    }
    ServiceTreeItem *parentItem = getItem(parent);
    ServiceTreeItem *childItem = parentItem->child(row);
    if (childItem) {
        return createIndex(row, column, childItem);
    } else {
        return QModelIndex();
    }
}

// ok
QModelIndex ServiceModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return QModelIndex();

    ServiceTreeItem *childItem = getItem(index);
    if (childItem == m_rootItem) {
        return QModelIndex();
    }
    ServiceTreeItem *parentItem = childItem->parentItem();
    if (parentItem == nullptr)
        return QModelIndex();
    return createIndex(0, 0, parentItem);
}

int ServiceModel::rowCount(const QModelIndex &parent) const
{
    ServiceTreeItem *item = getItem(parent);
    return item->childCount();
}

int ServiceModel::columnCount(const QModelIndex &parent) const
{
    return m_rootItem->columnCount();
}

// ok
ServiceTreeItem * ServiceModel::getItem(const QModelIndex &index) const
{
    if (index.isValid()) {
        ServiceTreeItem *item = static_cast<ServiceTreeItem *>(index.internalPointer());
        if (item) {
            return item;
        }
    }
    return m_rootItem;
}

QVariant ServiceModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();
    if (role == Qt::DisplayRole) {
        ServiceTreeItem *item = getItem(index);
        QString prefix;
        if (index.column() == 0 &&
            item->itemData()->getType() != ServiceGroup &&
            item->itemData()->getType() != ADD_NEW_SERVICE
                ) {

           prefix= QString::number(item->itemData()->getType(), 16).toUpper() + " - ";
           return prefix + item->itemData()->serviceName();
        }
        if (index.column() == 1 && (item->itemData()->getType() == ADD_NEW_SERVICE
                                    || item->itemData()->getType() == ServiceGroup)) {
            return QVariant();
        }
        return item->itemData()->data(index.column());
    }
    if (role == Qt::CheckStateRole) {
        ServiceTreeItem *item = getItem(index);
        if (item->itemData()->getType() != ServiceGroup && index.column() == 0 && item->itemData()->getType() != ADD_NEW_SERVICE) {
            return item->itemData()->isEnabled() ? Qt::Checked : Qt::Unchecked;
        }
    }
    return QVariant();
}

void ServiceModel::initServiceInfo()
{
    for (int i = 0; i < UDS_SERVICE_NUM; i++) {
        if (!Uds_Names[i].isEmpty()) {
            m_serviceInfo[Uds_Names[i].mid(6)] = Uds_Type[i];
        }
    }
}

bool ServiceModel::insertRows(int row, int count, const QModelIndex &parent)
{
    if (m_curGroupItem == nullptr) {
        m_curGroupItem = m_rootItem;
    }
    bool success = false;
    if (count != 1) return false;
    beginInsertRows(parent, row, row + count - 1);
    success = m_curGroupItem->insertItem(row, m_itemAboutToAdd);
    endInsertRows();

    return success;
}



void ServiceModel::updateCurrentGroupItem(ServiceTreeItem *item)
{
    m_curGroupItem = item;
}

void ServiceModel::updageCurrentModelIndexParent(QModelIndex &parent)
{
    m_parentModelIndex = parent;
}

QVariant ServiceModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole) {
        return m_rootItem->data(section);
    }
    return QVariant();
}

bool ServiceModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid()) {
        return false;
    }
    if (role == Qt::CheckStateRole) {
        ServiceTreeItem *item = static_cast<ServiceTreeItem*>(index.internalPointer());
        if (item == nullptr || item->itemData() == nullptr) return false;
        if (index.column() == 0 && item->itemData()->getType() != ServiceMenu) {
            item->itemData()->setEnabled(value.toBool());
            item->setIsChecked(value.toBool());
            emit dataChanged(index, index);
            return true;
        }
    }
    return QAbstractItemModel::setData(index, value, role);
}

QModelIndex ServiceModel::getModelIndexFromService(UdsServiceObject *service) const
{
    //QModelIndex UdsServiceModel::index(int row, int column, const QModelIndex &parent) const
    //1. row
    //2. column 1
    //3. parent QModelIndex(0,0,QModelIndex());

    int idx = m_rootItem->child(0)->getServiceIndex(service);
    if (idx != -1) {
        return index(idx, 1, index(0, 0, QModelIndex()));
    }

    return QModelIndex();
}

void ServiceModel::handleServiceStateChanged(const UdsLogFormat &log)
{

    UdsServiceObject *service = dynamic_cast<UdsServiceObject *>(sender());
    if (nullptr == service) {
        return;
    }

    //get QModelIndex from service
    QModelIndex index = getModelIndexFromService(service);
    if (index != QModelIndex()) {
        emit dataChanged(index, index);
    }

    emit sighandleServiceLogInfo(log);
}


QList<ServiceTreeItem *> ServiceModel::getGroupServiceList() const
{
    QList<ServiceTreeItem *> groupList = m_rootItem->childItems();
    return groupList;
}

ServiceTreeItem *ServiceModel::nodeForIndex(const QModelIndex &index) const
{
    if (!index.isValid())
        return m_rootItem;
    else
        return static_cast<ServiceTreeItem *>(index.internalPointer());
}

Qt::ItemFlags ServiceModel::flags(const QModelIndex &index) const
{
    // TODO we may add drap & drap action on items
    if (!index.isValid())
        return Qt::NoItemFlags;

//    Qt::ItemFlags flags = Qt::ItemIsEnabled | Qt::ItemIsSelectable | QAbstractItemModel::flags(index);
    Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    switch (index.column()) {
        case eCOL_NAME: {
            flags |= Qt::ItemIsUserCheckable;
            ServiceTreeItem *serviceItem = nodeForIndex(index);
            if (serviceItem != m_rootItem &&
                serviceItem->itemData()->getType() != ADD_NEW_SERVICE &&
                serviceItem->itemData()->getType() != ServiceGroup) { // ADD_NEW_SERVICE and ServiceGroup node can't be dragdrop
                flags = flags | Qt::ItemIsDragEnabled | Qt::ItemIsDropEnabled;
            }
            break;
        }
        case eCOL_STATE: {
            flags &= ~Qt::ItemIsUserCheckable;
            break;
        }
    }
     return flags;
}

Qt::DropActions ServiceModel::supportedDropActions() const
{
    return Qt::MoveAction;
}

Qt::DropActions ServiceModel::supportedDragActions() const
{
    return Qt::MoveAction;
}

static const char s_treeNodeMimeType[] = "application/x-treenode";

QStringList ServiceModel::mimeTypes() const
{
    return QStringList() << s_treeNodeMimeType;
}

QMimeData *ServiceModel::mimeData(const QModelIndexList &indexes) const
{
    QMimeData *mimeData = new QMimeData;
    QByteArray data; //a kind of RAW format for datas

    //QDataStream is independant on the OS or proc architecture
    //serialization of C++'s basic data types, like char, short, int, char *, etc.
    //Serialization of more complex data is accomplished
    //by breaking up the data into primitive units.
    QDataStream stream(&data, QIODevice::WriteOnly);
    QList<ServiceTreeItem *> nodes;

    foreach (const QModelIndex &index, indexes) {
            ServiceTreeItem *node = nodeForIndex(index);
            if (!nodes.contains(node))
                nodes << node;
    }
    stream << QCoreApplication::applicationPid();
    stream << nodes.count();
    foreach (ServiceTreeItem *node, nodes) {
        stream << reinterpret_cast<qlonglong>(node);
    }

    mimeData->setData(s_treeNodeMimeType, data);
    return mimeData;
}

bool ServiceModel::dropMimeData(const QMimeData *mimeData, Qt::DropAction action, int row, int column, const QModelIndex &parent)
{
    Q_ASSERT(action == Qt::MoveAction);
    Q_UNUSED(column);
    //test if the data type is the good one
    if (!mimeData->hasFormat(s_treeNodeMimeType)) {
        return false;
    }
    QByteArray data = mimeData->data(s_treeNodeMimeType);
    QDataStream stream(&data, QIODevice::ReadOnly);
    qint64 senderPid;
    stream >> senderPid;
    if (senderPid != QCoreApplication::applicationPid()) {
        // Let's not cast pointers that come from another process...
        return false;
    }

    ServiceTreeItem *parentNode = nodeForIndex(parent);
    Q_ASSERT(parentNode);
    int count;
    stream >> count;

    QModelIndex tmpParent = parent;
#ifdef F_NO_DEBUG
    qDebug() << tr("count = %1, row = %2, col = %3").arg(count).arg(row).arg(column);
#endif
    if (row == -1) {

        // valid index means: drop onto item. when drop onto item, the moved
        // item should insert before it.
        //
        if (parent.isValid()) {
            row = parent.row();
            tmpParent = parent.parent();
            parentNode = nodeForIndex(tmpParent);
        } else {
            // invalid index means: append at bottom, before 'New Service'
            row = rowCount(parent)-1;
        }
    }
    for (int i = 0; i < count; ++i) {
        // Decode data from the QMimeData
        qlonglong nodePtr;
        stream >> nodePtr;
        ServiceTreeItem *node = reinterpret_cast<ServiceTreeItem *>(nodePtr);
        beginInsertRows(tmpParent, row, row);
        parentNode->insertItem(row, node);
        endInsertRows();

        // We don't need remove the node, since Qt will do it if these function
        // return true.
        ++row;
    }

    return true;
}

void ServiceModel::stopLaunchService()
{
    emit sigSetCurrentServiceState(ServiceObject::STOPPED);
    m_sendThread->sendStop();
}

void ServiceModel::launchService(ServiceTreeItem *item)
{
    /*
     * 1. service  = udsServiceObject launch single service
     * 2. service  = service group, launch all services in one group
     * 3. service  = nullptr, launch all groups
     */
    resetServiceState(item);
    if (m_sendThread->threadState() == UdsSendThreadState::STOPPED) {
        m_sendThread->addUdsService(item);
        m_sendThread->sendStart();
    } else if (m_sendThread->threadState() == UdsSendThreadState::RUNNING){
        m_sendThread->sendStop();
    }
}

void ServiceModel::resetServiceState(ServiceTreeItem *item)
{
    // reset state
    if (item != nullptr && item->itemData() != nullptr) {
        item->itemData()->setServiceState(ServiceObject::STOPPED);
        if (item->itemData()->getType() == ServiceGroup) {
            for (int i = 0; i < item->childCount(); i++) {
                if (item->child(i) != nullptr && item->child(i)->itemData() != nullptr) {
                    if (item->child(i)->itemData()->getType() != ServiceMenu) {
                        item->child(i)->itemData()->setServiceState(ServiceObject::STOPPED);
                    }
                }
            }
        }
    }
}

ServiceTreeItem *ServiceModel::createGroupItem(QString itemName, quint32 interval)
{
    ServiceTreeItem *groupItem = new ServiceTreeItem(new GroupServiceObject(itemName, interval, nullptr), m_rootItem);
    ServiceTreeItem *newServiceItem = new ServiceTreeItem(new UdsServiceObject(nullptr, "", QString("+ New Service"), ADD_NEW_SERVICE), groupItem);
    groupItem->insertItem(0, newServiceItem);
    return groupItem;
}

ServiceTreeItem *ServiceModel::createDispalyGroupItem(const QString &itemName, quint32 interval)
{
    ServiceTreeItem *groupItem = new ServiceTreeItem(new GroupServiceObject(itemName, interval, nullptr), m_rootItem);
    return groupItem;
}
//ServiceTreeItem *ServiceModel::createServiceItem(QString itemName)
//{
//    ServiceTreeItem *setviceItem = new ServiceTreeItem(new UdsServiceObject(nullptr, "", QString(itemName), ServiceMenu), m_curGroupItem);
////    m_curGroupItem
//}


UdsServiceObject *ServiceModel::createUdsService(ServiceType type, ServiceData &serviceData/*, bool isCdd*/)
{

    UdsServiceObject *service;

    service = UDSServiceFactory::create(m_udsClient, type);
    /// @date: 2022.12.30 change by mahg
    /// @brief:修复保存后的值再读取前面会增加 ff 的问题
//    QByteArray idAndRawData = Utils::Base::hexString2ByteArray(QString::number(serviceData.serviceId, 16) + serviceData.rawData);
    QByteArray idAndRawData = Utils::Base::hexString2ByteArray(serviceData.rawData);
    qInfo()<<"idAndRawData:"<<idAndRawData;
    service->setRawData(idAndRawData);
    service->setServiceName(serviceData.serviceName);
    service->setEnabled(serviceData.enable);
    service->setRequestID(serviceData.requestId);
    service->setResponseID(serviceData.responseId);
    service->setPhyRequest(serviceData.phyRequest);
    service->setSuppressPosRspMsgIndicationBit(serviceData.suppressPositiveResponse);
    if (nullptr == service) {
        return nullptr;
    }
    connect(service, &UdsServiceObject::sigServiceLog, this, &ServiceModel::handleServiceStateChanged);
    connect(this, &ServiceModel::sigSetCurrentServiceState, service, &UdsServiceObject::setServiceState);
    if (service->getType() == DownloadFunctionBlock) {
        UdsDownloadFuncBlock *download = dynamic_cast<UdsDownloadFuncBlock *>(service);
        if (nullptr == download) {
            return nullptr;
        }
    }
    return service;
}

void ServiceModel::addService(QString name, quint8 id, quint32 requestId, quint32 responseId, QByteArray &rawData, bool enabled, bool phyRequest, ServiceTreeItem * parent, bool suppressPositiveResponse)
{
    if (!parent) return; // a service must have a parent //该函数未被调用

    m_curGroupItem = parent;
    //1. get the service type
    ServiceType serviceType = static_cast<ServiceType>(id);

    //2. create the specific service
    ServiceData serviceData(id, rawData, name);
    m_serviceAboutToAdd = createUdsService(serviceType, serviceData);
    if (nullptr == m_serviceAboutToAdd) {
        return;
    }
    qInfo()<<"被调用"<<rawData;
    m_serviceAboutToAdd->setRawData(rawData);
    m_serviceAboutToAdd->setRequestID(requestId);
    m_serviceAboutToAdd->setResponseID(responseId);
    m_serviceAboutToAdd->setServiceName(name);
    m_serviceAboutToAdd->setEnabled(enabled);
    m_serviceAboutToAdd->setPhyRequest(phyRequest);

    //3. insertRows(m_rootService->rowCount() + 1, 1);

    int rowIndex = parent->childCount() - 1;
    m_itemAboutToAdd = new ServiceTreeItem(m_serviceAboutToAdd, m_curGroupItem);

    insertRows(rowIndex, 1);

    //emit serviceAdded(rowIndex);

    m_serviceAboutToAdd = nullptr;
    m_curGroupItem = nullptr;
}

ServiceTreeItem * ServiceModel::addGroup(QString groupName, quint32 interval)
{
    ServiceTreeItem *item = nullptr;
    m_itemAboutToAdd = createGroupItem(groupName, interval);
    int rowIndex = m_rootItem->childCount();
    m_curGroupItem = nullptr; // this must be set to nullptr
    insertRows(rowIndex, 1);
    item = m_itemAboutToAdd;
    m_itemAboutToAdd = nullptr;
    m_curGroupItem = nullptr;
    beginResetModel();
    endResetModel();
    return item;
}

ServiceTreeItem *ServiceModel::insertGroup(const QString &groupName, int pos, quint32 interval)
{
    ServiceTreeItem *item = nullptr;
    m_itemAboutToAdd = createGroupItem(groupName, interval);
    int rowIndex = pos;
    m_curGroupItem = nullptr; // this must be set to nullptr
    if(pos < 0) rowIndex = 0;
    else if(pos > m_rootItem->childCount()) rowIndex = m_rootItem->childCount();
    insertRows(rowIndex, 1);
    item = m_itemAboutToAdd;
    m_itemAboutToAdd = nullptr;
    m_curGroupItem = nullptr;
    beginResetModel();
    endResetModel();
    return item;
}

ServiceTreeItem *ServiceModel::addDisplayGroup(const QString &groupName, quint32 interval)
{
    ServiceTreeItem *item = nullptr;
    m_itemAboutToAdd = createDispalyGroupItem(groupName, interval);
    int rowIndex = m_rootItem->childCount();
    m_curGroupItem = nullptr; // this must be set to nullptr
    insertRows(rowIndex, 1);
    item = m_itemAboutToAdd;
    m_itemAboutToAdd = nullptr;
    m_curGroupItem = nullptr;
    beginResetModel();
    endResetModel();
    return item;
}

void ServiceModel::removeGroup(const QModelIndex &index)
{
    ServiceTreeItem *topitem = getItem(index);
    topitem->removeChildren(0,topitem->childCount());
    m_rootItem->removeChildren(index.row(),1);
    beginResetModel();
    endResetModel();
}

void ServiceModel::handleAddNewServiceItem(ServiceData &serviceData, ServiceTreeItem *parentItem, int row)
{;
    //1. get the service type
    ServiceType serviceType = ServiceType(serviceData.serviceId);
    //2. create the specific service
    m_serviceAboutToAdd = createUdsService(serviceType, serviceData);

    if (nullptr == m_serviceAboutToAdd) {
        return;
    }
    m_curGroupItem = parentItem;
    if (m_curGroupItem == nullptr) {
        return;
    }
    int rowIndex = row;
    m_itemAboutToAdd = new ServiceTreeItem(m_serviceAboutToAdd, m_curGroupItem);
    insertRows(rowIndex, 1, createIndex(0, 0, m_curGroupItem));
    m_rootItem = m_curGroupItem->parentItem();
    m_serviceAboutToAdd = nullptr;
    m_itemAboutToAdd = nullptr;
}

ServiceTreeItem *ServiceModel::rootItem() const
{
    return m_rootItem;
}

UdsServiceObject* ServiceModel::getServiceObjectByName(const QString& serviceName)
{
    // the first child is the first  group, only one group exist now
    for (auto serviceItem : m_rootItem->child(0)->childItems()) {
        auto serviceObject = qobject_cast<UdsServiceObject*>(serviceItem->itemData());

        if (serviceObject->serviceName() == serviceName) {
            return serviceObject;
        }
    }

    return nullptr;
}
