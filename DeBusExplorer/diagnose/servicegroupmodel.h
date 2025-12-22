#ifndef SERVICEGROUPMODEL_H
#define SERVICEGROUPMODEL_H

#include <QAbstractItemModel>
#include <QSharedPointer>
#include "ServiceInfo.h"

class ServiceGroupModel : public QAbstractItemModel
{
    Q_OBJECT

public:
    enum colunmName{
        Colunm_Name=0,
        Colunm_State
    };
    ServiceGroupModel(QObject *parent = nullptr,bool creatFromConfig=false);

    // Header:
    QVariant headerData(int section,
                        Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    // Basic functionality:
    QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &index) const override;

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex & index= QModelIndex()) const override;

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const Q_DECL_OVERRIDE;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;

    void AddNewGroup(ModelItem* GroupItem );
    void AddNewService(ModelItem* group,ModelItem* serviceItem);
    QList<ModelItem*> getAllGroup() const;

    void appendNewGroup(ModelItem* GroupItem );
    void appendNewService(ModelItem* group,ModelItem* serviceItem);

    void deleteItem(ModelItem* GroupItem);
    void moveUpItem(ModelItem* GroupItem);
    void moveDownItem(ModelItem* GroupItem);

    void update();
    ModelItem* getRootItem()const{return rootItem;}
    ModelItem* getItemSiblin(ModelItem* item)const;
private:
    ModelItem *getItemOfIndex(const QModelIndex &index)const;
    ModelItem* rootItem;

};

#endif // SERVICEGROUPMODEL_H
