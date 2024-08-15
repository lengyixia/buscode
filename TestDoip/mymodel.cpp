#include "mymodel.h"

MyModel::MyModel(QObject *parent)
    : QAbstractTableModel(parent),headerList{"Time","Type","Data"}
{
}

QVariant MyModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole) // 返回一个默认数据的表头
        return QAbstractTableModel::headerData(section, orientation, role);

    // 仅仅只是返回水平方向的表头
    if (orientation == Qt::Orientation::Horizontal) {
        return this->headerList[section];
    }

    return QAbstractTableModel::headerData(section, orientation, role);
}

int MyModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;

    return modelData.size();

    // FIXME: Implement me!
}

int MyModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return headerList.size();

    // FIXME: Implement me!
}

QVariant MyModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();
    if(role==Qt::DisplayRole)
    {
        int row=index.row();
        int colm=index.column();
        switch (colm) {
        case 0:
            return std::get<0>(modelData.at(row));
            break;
        case 1:
            return std::get<1>(modelData.at(row));
            break;
        case 2:
            return std::get<2>(modelData.at(row));
            break;
        default:
            break;
        }
    }

    // FIXME: Implement me!
    return QVariant();
}

void MyModel::appendData(const ModelData &data)
{
    beginResetModel();
    modelData.append(data);
    endResetModel();
}

void MyModel::clear()
{
    beginResetModel();
    modelData.clear();
    endResetModel();
}
