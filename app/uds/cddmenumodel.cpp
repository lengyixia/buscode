#include "cddmenumodel.h"
#include "cdddata.h"

/// @date: 2023.08.30 change by name
/// @brief:
CddMenuModel::CddMenuModel(CddData * cdd, QObject *parent)
    : QAbstractItemModel(parent),
      m_cddData(cdd)
{
    m_rootItem = new cddMenuTreeItem(QVector<QVariant>{"Head"}, nullptr);
    setUpModelData();
}

CddMenuModel::~CddMenuModel()
{
    delete m_rootItem;
}

QModelIndex CddMenuModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!hasIndex(row, column, parent)) {
        return QModelIndex();
    }

    cddMenuTreeItem *parentItem;
    if (!parent.isValid()) {
        parentItem = m_rootItem;
    } else {
        parentItem = static_cast<cddMenuTreeItem *>(parent.internalPointer());
    }

    cddMenuTreeItem *childItem = parentItem->child(row);
    if (childItem) {
        return createIndex(row, column, childItem);
    }
    return QModelIndex();
}

QModelIndex CddMenuModel::parent(const QModelIndex &child) const
{
    if (!child.isValid()) {
        return QModelIndex();
    }

    cddMenuTreeItem *childItem = static_cast<cddMenuTreeItem *>(child.internalPointer());
    cddMenuTreeItem *parentItem = childItem->parentItem();
    if (parentItem == m_rootItem) {
        return QModelIndex();
    }
    return createIndex(parentItem->row(), 0, parentItem);

}

int CddMenuModel::rowCount(const QModelIndex &parent) const
{
    if (parent.column() > 0) {
        return 0;
    }
    cddMenuTreeItem *parentItem = nullptr;
    if (!parent.isValid()) {
        parentItem = m_rootItem;
    } else {
        parentItem = static_cast<cddMenuTreeItem*>(parent.internalPointer());
    }
    qDebug() << __func__ << parentItem->childCount();
    return parentItem->childCount();
}

int CddMenuModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        qDebug() << static_cast<cddMenuTreeItem*>(parent.internalPointer())->columnCount();

        return static_cast<cddMenuTreeItem*>(parent.internalPointer())->columnCount();
    }
    qDebug() << __func__ << m_rootItem->columnCount();
    return m_rootItem->columnCount();
}

QVariant CddMenuModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid()) {
        return QVariant();
    }
    if (Qt::DisplayRole != role) {
        return QVariant();
    }

    cddMenuTreeItem *item = static_cast<cddMenuTreeItem*>(index.internalPointer());
    if (item) {
        return item->data(index.column());
    }
    return QVariant();
}

cddMenuTreeItem* CddMenuModel::createNewCddMenu(ServiceData& service, cddMenuTreeItem *parent)
{
    QString info = QString::number(service.serviceId, 16).toUpper() + " " + QString(service.rawData.toHex(' ').toUpper() + " - " + service.serviceName);
    return new cddMenuTreeItem(QVector<QVariant>{info}, parent);
}

void CddMenuModel::setUpModelData()
{
    // add service here
    // 1. add Sessions
    cddMenuTreeItem *item = new cddMenuTreeItem(QVector<QVariant>{"Sessions"}, m_rootItem);
    QList<ServiceData> sd = m_cddData->getSession();
    for (ServiceData & service: sd) {
        item->appendChild(createNewCddMenu(service, item));
        m_serviceInfo.insert(service.serviceName, ServiceType(service.serviceId));
    }
    m_rootItem->appendChild(item);


    // 2. Identification
    item = new cddMenuTreeItem(QVector<QVariant>{"Identification"}, m_rootItem);
    sd = m_cddData->getIdentification();
    for (ServiceData & service: sd) {
        item->appendChild(createNewCddMenu(service, item));
        m_serviceInfo.insert(service.serviceName, ServiceType(service.serviceId));
    }
    m_rootItem->appendChild(item);

    // 3. Security Access
    item = new cddMenuTreeItem(QVector<QVariant>{"Security Access"}, m_rootItem);
    sd = m_cddData->getSecurityAccess();
    for (ServiceData & service: sd) {
        item->appendChild(createNewCddMenu(service, item));
        m_serviceInfo.insert(service.serviceName, ServiceType(service.serviceId));
    }
    m_rootItem->appendChild(item);


    // 4. Control DTC Settings
    item = new cddMenuTreeItem(QVector<QVariant>{"Control DTC Setting"}, m_rootItem);
    sd = m_cddData->getControlDTCSetting();
    for (ServiceData & service: sd) {
        item->appendChild(createNewCddMenu(service, item));
        m_serviceInfo.insert(service.serviceName, ServiceType(service.serviceId));
    }
    m_rootItem->appendChild(item);


    // 5. Routine
    item = new cddMenuTreeItem(QVector<QVariant>{"Routine"}, m_rootItem);
    sd = m_cddData->getRoutine();
    for (ServiceData & service: sd) {
        item->appendChild(createNewCddMenu(service, item));
        m_serviceInfo.insert(service.serviceName, ServiceType(service.serviceId));
    }

    m_rootItem->appendChild(item);


    // 6. Communication Control
    item = new cddMenuTreeItem(QVector<QVariant>{"Communication Control"}, m_rootItem);
    sd = m_cddData->getCommunicationControl();
    for (ServiceData & service: sd) {
        item->appendChild(createNewCddMenu(service, item));
        m_serviceInfo.insert(service.serviceName, ServiceType(service.serviceId));
    }
    m_rootItem->appendChild(item);

    // 7. Ecu Reset

    item = new cddMenuTreeItem(QVector<QVariant>{"Ecu Reset"}, m_rootItem);
    sd = m_cddData->getEcuReset();
    for (ServiceData & service: sd) {
        item->appendChild(createNewCddMenu(service, item));
        m_serviceInfo.insert(service.serviceName, ServiceType(service.serviceId));
    }
    m_rootItem->appendChild(item);

    // 8. Fault Memory
    item = new cddMenuTreeItem(QVector<QVariant>{"Fault Memory"}, m_rootItem);
    sd = m_cddData->getFaultMemory();
    for (ServiceData & service: sd) {
        item->appendChild(createNewCddMenu(service, item));
        m_serviceInfo.insert(service.serviceName, ServiceType(service.serviceId));
    }
    m_rootItem->appendChild(item);

    // 9. Tester Present
    item = new cddMenuTreeItem(QVector<QVariant>{"Tester Present"}, m_rootItem);
    sd = m_cddData->getTesterPresent();
    for (ServiceData & service: sd) {
        item->appendChild(createNewCddMenu(service, item));
        m_serviceInfo.insert(service.serviceName, ServiceType(service.serviceId));
    }
    m_rootItem->appendChild(item);

    // 10. Raw Telegrams
    item = new cddMenuTreeItem(QVector<QVariant>{"Raw Telegrams"}, m_rootItem);
    item->appendChild(new cddMenuTreeItem(QVector<QVariant>{"Create raw value"}, item));
    m_rootItem->appendChild(item);

    for (int i = 0; i < m_rootItem->childCount(); i++) {
        qDebug() << i << " " << m_rootItem->child(i)->data(0);
    }
}

void CddMenuModel::addGroup(const QString &groupName)
{

}

void CddMenuModel::addGroupItem(const QString &groupName, const QString &groupItem)
{

}
