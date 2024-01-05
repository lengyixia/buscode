#ifndef CDDMENUMODEL_H
#define CDDMENUMODEL_H
/// @date: 2023.08.30 change by name
/// @brief:
#include "cddmenutreeitem.h"
#include <QAbstractItemModel>
#include "serviceinfo.h"

class CddData;
class ServiceData;
enum ServiceType;

class CddMenuModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    explicit CddMenuModel(CddData * cdd, QObject *parent = nullptr);
    ~CddMenuModel();

signals:

public slots:

    // QAbstractItemModel interface
public:
    QModelIndex index(int row, int column, const QModelIndex &parent) const;
    QModelIndex parent(const QModelIndex &child) const;
    int rowCount(const QModelIndex &parent) const;
    int columnCount(const QModelIndex &parent) const;
    QVariant data(const QModelIndex &index, int role) const;
    void addGroup(const QString &groupName);
    void addGroupItem(const QString &groupName, const QString &groupItem);
    QHash<QString, ServiceType> getServiceInfo(){ return m_serviceInfo; }

private:
    void setUpModelData();
    cddMenuTreeItem* createNewCddMenu(ServiceData& service, cddMenuTreeItem *parent);
    cddMenuTreeItem *m_rootItem;
    CddData *m_cddData;
    QHash<QString, ServiceType> m_serviceInfo;
};

#endif // CDDMENUMODEL_H
