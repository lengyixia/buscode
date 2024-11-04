#include "mymodel.h"

MyModel::MyModel(QObject *parent)
    : QAbstractTableModel(parent),headerList{"Channel","TxTime","Service","ServiceData","EndTime","Result","ResponseData"}
{
    timer=new QTimer(this);
    timer->setInterval(100);
    timer->callOnTimeout(this,&MyModel::frushTable);
    timer->start();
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
            return QString::number(modelData.at(row).channel);
            break;
        case 1:
            return modelData.at(row).txTime;
            break;
        case 2:
            return modelData.at(row).service.toHex();
            break;
        case 3:
            return modelData.at(row).serviceData.toHex(' ');
            break;
        case 4:
            return modelData.at(row).endTime;
            break;
        case 5:
            return modelData.at(row).ret;
            break;
        case 6:
            return modelData.at(row).rxData.toHex(' ');
            break;
        default:
            break;
        }
    }

    // FIXME: Implement me!
    return QVariant();
}

void MyModel::appendData(const DiagnoseInfo &data)
{
    dataBuffer.append(data);
}

void MyModel::frushTable()
{
    if(dataBuffer.isEmpty())
        return;
    beginResetModel();
    modelData.append(dataBuffer);
    dataBuffer.clear();
    if(modelData.size()>10000)
       modelData.erase(modelData.begin(),modelData.end()-10000);
    endResetModel();
}

void MyModel::clear()
{
    beginResetModel();
    modelData.clear();
    endResetModel();
}
