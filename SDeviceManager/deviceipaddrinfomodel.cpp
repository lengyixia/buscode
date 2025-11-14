#include "deviceipaddrinfomodel.h"

DeviceIpAddrInfoModel::DeviceIpAddrInfoModel(QObject *parent)
    : QAbstractTableModel(parent)
{
    colunmHeadData<<"Device Name"<<"Ip Address"<<"Mask";
}

QVariant DeviceIpAddrInfoModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    // FIXME: Implement me!
    if(role!=Qt::DisplayRole)
        return QVariant();
    if(orientation!=Qt::Horizontal)
        return QVariant();
    if(section>=colunmHeadData.size())
        return QVariant();
    return colunmHeadData.at(section);
}

int DeviceIpAddrInfoModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return modelData.size();
    // FIXME: Implement me!

}

int DeviceIpAddrInfoModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return colunmHeadData.size();
    // FIXME: Implement me!
}

QVariant DeviceIpAddrInfoModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();
    if(role!=Qt::DisplayRole)
        return QVariant();
    auto & ref=modelData.at(index.row());
    switch (index.column()) {
    case 0:
        return ref.first;
        break;
    case 1:
        return ref.second.ip;
        break;
    case 2:
        return ref.second.mask;
        break;
    default:
        return QVariant();
        break;
    }

    // FIXME: Implement me!
    return QVariant();
}

void DeviceIpAddrInfoModel::updateModelData(QList<QPair<QString, DeviceIpAddrInfo> > &data)
{
    beginResetModel();
    modelData.swap(data);
    endResetModel();
}
