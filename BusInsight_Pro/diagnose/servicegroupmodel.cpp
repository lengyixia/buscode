#include "servicegroupmodel.h"
#include "QDebug"
#include "checkdiagnosisnamecollision.h"
#include "diagnosewindow.h"
ServiceGroupModel::ServiceGroupModel(QObject *parent, bool creatFromConfig)
    : QAbstractItemModel(parent)
{
    //初始化
    rootItem=new ModelItem("Root",ModelItem::RootItem,nullptr,static_cast<DiagnoseWindow*>(parent),creatFromConfig);
}


QVariant ServiceGroupModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    // FIXME: Implement me!
    if(orientation==Qt::Horizontal)
    {
        switch (role) {
        case Qt::DisplayRole:
            return section==0?tr("Name"):tr("State");

            break;
        default:
            break;
        }
    }

    return QVariant();
}


QModelIndex ServiceGroupModel::index(int row, int column, const QModelIndex &parent) const
{
    if (parent.isValid() && parent.column() != 0) {
        return QModelIndex();
    }
    ModelItem *parentItem = getItemOfIndex(parent);
    ModelItem *childItem = parentItem->child.at(row);
    if (childItem) {
        return createIndex(row, column, childItem);
    } else {
        return QModelIndex();
    }
}

QModelIndex ServiceGroupModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return QModelIndex();
    ModelItem *childItem = getItemOfIndex(index);
    if (childItem == rootItem) {
        return QModelIndex();
    }
    if (childItem->m_parent == nullptr)
        return QModelIndex();
    return createIndex(0, 0, childItem->m_parent);
}

int ServiceGroupModel::rowCount(const QModelIndex &parent) const
{
    ModelItem *item = getItemOfIndex(parent);
    return item->child.size();
}

int ServiceGroupModel::columnCount(const QModelIndex &index) const
{
    Q_UNUSED(index);
    return 2;
}

QVariant ServiceGroupModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();
    int colunm=index.column();
    switch(role){
    case Qt::DisplayRole:
    {
            auto * item=static_cast<ModelItem*>(index.internalPointer());
            ModelItem::ItemKind kd=item->kind;
            if(colunm==0)
            {
                QString ret;
                if(kd==ModelItem::ServiceGroup||kd==ModelItem::NewGroup)
                    ret=item->Name;
                if(kd==ModelItem::ServiceItem)
                    ret=QString::number(item->serviceId,16).toUpper()+"_"+item->Name;
                if(kd==ModelItem::NewService)
                    ret=QString("+%1").arg(item->Name);
                return ret;
            }
            else
            {
                if(item->kind==ModelItem::ServiceItem)
                    return  item->state==RUNNING?"RUNNING":"STOPED";
                return "";
            }
    }
    case Qt::CheckStateRole:  //显示是否勾选
    {
        auto * item=static_cast<ModelItem*>(index.internalPointer());
        if(item->kind==ModelItem::ServiceItem&&index.column()==0)
        return item->isEnable?Qt::Checked:Qt::Unchecked;
    }
    }
    return QVariant();
}

Qt::ItemFlags ServiceGroupModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;
     Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    switch(index.column())
     {
     case Colunm_Name:
    {
        auto item=static_cast<ModelItem*>(index.internalPointer());
         if(item->kind==ModelItem::ServiceItem)
        {
            flags= flags | Qt::ItemIsUserCheckable | Qt::ItemIsDragEnabled | Qt::ItemIsDropEnabled;
            return flags;
         }
         else
            return flags&~Qt::ItemIsUserCheckable;
         break;
     }
     case Colunm_State:
         return flags&~Qt::ItemIsUserCheckable;
     }
     return flags&~Qt::ItemIsUserCheckable;
}

bool ServiceGroupModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid()) {
        return false;
    }
    if (role == Qt::CheckStateRole) {
        auto *item = static_cast<ModelItem*>(index.internalPointer());
        if (item == nullptr) return false;
        if (index.column() == 0) {
            item->isEnable=value.toBool();
            emit dataChanged(index, index);
            return true;
        }
    }
    return QAbstractItemModel::setData(index, value, role);
}

void ServiceGroupModel::AddNewGroup(ModelItem *GroupItem)
{
    beginResetModel();
    rootItem->child.insert(rootItem->child.size()-1,GroupItem);
    GroupItem->m_parent=rootItem;
    endResetModel();
}

void ServiceGroupModel::AddNewService(ModelItem *group, ModelItem *serviceItem)
{
    beginResetModel();
    serviceItem->m_parent=group;
    group->child.insert(group->child.size()-1,serviceItem);
    endResetModel();
}

QList<ModelItem*> ServiceGroupModel::getAllGroup() const
{
    return rootItem->child;
}

void ServiceGroupModel::appendNewGroup(ModelItem *GroupItem)
{
    beginResetModel();
    rootItem->child.append(GroupItem);
    GroupItem->m_parent=rootItem;
    endResetModel();
}

void ServiceGroupModel::appendNewService(ModelItem *group, ModelItem *serviceItem)
{
    beginResetModel();
    serviceItem->m_parent=group;
    group->child.append(serviceItem);
    endResetModel();
}

void ServiceGroupModel::deleteItem(ModelItem *GroupItem)
{
    beginResetModel();
    GroupItem->m_parent->child.removeOne(GroupItem) ;
    endResetModel();
}

void ServiceGroupModel::moveUpItem(ModelItem *GroupItem)
{
    beginResetModel();
    auto& itemList{GroupItem->m_parent->child};
    GroupItem->m_parent->child.swapItemsAt(itemList.indexOf(GroupItem),(itemList.indexOf(GroupItem)-1)<0?0:itemList.indexOf(GroupItem)-1);
    endResetModel();
}

void ServiceGroupModel::moveDownItem(ModelItem *GroupItem)
{
    beginResetModel();
    auto& itemList{GroupItem->m_parent->child};
    GroupItem->m_parent->child.swapItemsAt(itemList.indexOf(GroupItem),(itemList.indexOf(GroupItem)+1)>itemList.length()-2?itemList.length()-2:itemList.indexOf(GroupItem)+1);
    endResetModel();
}

void ServiceGroupModel::update()
{
 beginResetModel();
 endResetModel();
}

ModelItem *ServiceGroupModel::getItemSiblin(ModelItem *item) const
{
    auto paretn=item->m_parent;
    auto index=paretn->child.indexOf(item);
        //一定有一个添加条目的项，且在最后一个
//    qDebug()<<"index"<<index<<item<<paretn->child;
//    if(index>=(paretn->child.size()-1))
//        return paretn;
    return paretn->child.at(index+1);
}

ModelItem* ServiceGroupModel::getItemOfIndex(const QModelIndex &index) const
{
    if (index.isValid()) {
        ModelItem *item = static_cast<ModelItem *>(index.internalPointer());
        if (item) {
            return item;
        }
    }
    return rootItem;
}


