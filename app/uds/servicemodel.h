#ifndef SERVICEMODEL_H
#define SERVICEMODEL_H
/// @date: 2023.08.30 change by name
/// @brief:
#include <QObject>
#include <QAbstractItemModel>
#include "udsserviceobject.h"
#include "servicetreeitem.h"
#include "udssendthread.h"
#include <QMutex>

class ServiceData;

class ServiceModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    enum {
        eCOL_NAME,
        eCOL_STATE,
        eCOL_MAX
    };
    explicit ServiceModel(UDSClient *udsClient, ServiceTreeItem *curGroupItem, QObject *parent = nullptr);
    ~ServiceModel();
signals:
    void stopSendThread();
    void allServiceSent();
    void intervalChanged(int delay);
//    void updateNewServicesItem(ServiceObject *m_serviceAboutToAdd);

public slots:
    void handleServiceStateChanged(const UdsLogFormat &log);
    // QAbstractItemModel interface
public:
    QModelIndex index(int row, int column, const QModelIndex &parent) const override;
    QModelIndex parent(const QModelIndex &child) const override;
    int rowCount(const QModelIndex &parent) const override;
    int columnCount(const QModelIndex &parent) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex()) override;
    virtual Qt::ItemFlags flags(const QModelIndex &index) const Q_DECL_OVERRIDE;
    QList<GroupServiceObject*> m_serviceGroups;
    void handleAddNewServiceItem(ServiceData &serviceData, ServiceTreeItem *parentItem, int row);
    void updateCurrentGroupItem(ServiceTreeItem *item);
    void updageCurrentModelIndexParent(QModelIndex &parent);
    // QAbstractItemModel interface
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const override;
    ServiceTreeItem *createGroupItem(QString itemName, quint32 interval);
    ServiceTreeItem *createDispalyGroupItem(const QString &itemName, quint32 interval);
    void initServiceInfo();
    void launchService(ServiceTreeItem *item);
    void addService(QString name, quint8 id, quint32 requestId, quint32 responseId, QByteArray &rawData, bool enabled, bool phyRequest, ServiceTreeItem * parent = nullptr, bool suppressPositiveResponse = false);
    ServiceTreeItem *m_rootItem = Q_NULLPTR;
    ServiceTreeItem *m_curGroupItem = Q_NULLPTR;
    QHash<QString, ServiceType> m_serviceInfo;
    void resetServiceState(ServiceTreeItem *item);
    void stopLaunchService();
    ServiceTreeItem *rootItem() const;
    UdsServiceObject *createUdsService(ServiceType type, ServiceData &serviceData/*, bool isCdd = false*/);
    ServiceTreeItem *addGroup(QString groupName, quint32 serviceInernals);
    ServiceTreeItem *insertGroup(const QString &groupName,int pos,quint32 serviceInernals);
    ServiceTreeItem *addDisplayGroup(const QString &groupName, quint32 serviceInernals);
    void removeGroup(const QModelIndex &index);
    QList<ServiceTreeItem *> getGroupServiceList() const;
    UdsServiceObject* getServiceObjectByName(const QString& serviceName);

    Qt::DropActions supportedDropActions() const Q_DECL_OVERRIDE;
    Qt::DropActions supportedDragActions() const Q_DECL_OVERRIDE;
    QStringList mimeTypes() const Q_DECL_OVERRIDE;
    QMimeData *mimeData(const QModelIndexList &indexes) const Q_DECL_OVERRIDE;
    bool dropMimeData(const QMimeData* data, Qt::DropAction action, int row, int column, const QModelIndex & parent);

signals:
    void sigSetCurrentServiceState(const ServiceObject::ServiceState &serviceState);
    void sighandleServiceLogInfo(UdsLogFormat log);
private:
    QModelIndex getModelIndexFromService(UdsServiceObject *service) const;
    void initDefaultItem();
    ServiceTreeItem *nodeForIndex(const QModelIndex &index) const;
    ServiceTreeItem * getItem(const QModelIndex &index) const;

    //UdsServiceObject *m_serviceAboutToAdd = Q_NULLPTR;
    UdsServiceObject *m_serviceAboutToAdd = Q_NULLPTR;
    UDSClient *m_udsClient = nullptr;
    QModelIndex m_parentModelIndex;
    UdsSendThread *m_sendThread = nullptr;
    ServiceTreeItem *m_itemAboutToAdd = nullptr;

    // QAbstractItemModel interface
public:
    void removeServiceItem(ServiceTreeItem *treeItem);
    bool removeRows(int row, int count, const QModelIndex &parent) override;
};

#endif // SERVICEMODEL_H
