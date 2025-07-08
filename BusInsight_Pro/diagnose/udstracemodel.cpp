#include "udstracemodel.h"
#include "qdebug.h"
#include "bscore.h"
#include "appsingleton.h"

UdsTraceModel::UdsTraceModel(QObject *parent)
    : QAbstractTableModel(parent)
{
    headName<<tr("Time")<<tr("Type")<<tr("Result")<<tr("Data");

}

QVariant UdsTraceModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    // FIXME: Implement me!
    if(orientation==Qt::Horizontal)
    {
        switch (role) {
        case Qt::DisplayRole:
            return headName.at(section);

            break;
        default:
            break;
        }
    }else {
        return QString::number(section + 1);
    }

    return QVariant();
}

int UdsTraceModel::rowCount(const QModelIndex &) const
{
    return modelData.size();
}

int UdsTraceModel::columnCount(const QModelIndex &) const
{
    return headName.size();
}

QVariant UdsTraceModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    int row=index.row();
    int colunm=index.column();
    switch (role) {
    case Qt::DisplayRole:
    {
        switch (colunm) {
        case Time:
            return modelData.at(row)->time;

            break;
        case Type:
            return modelData.at(row)->type?"Response":"Request";

            break;
        case Result:
            return QString::number(modelData.at(row)->ret);

            break;
        case Data:
            return modelData.at(row)->data.toHex(' ');

            break;
        default:
            break;
        }

    }

        break;
    default:
        break;
    }
    return QVariant();
}

void UdsTraceModel::repaintPage()
{
    beginResetModel();
    endResetModel();
}

void UdsTraceModel::appendData(const pUTD &&data)
{
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    emit bsCore.eventTrigger(BsCore::eUds, QVariant::fromValue(data.get()));
    auto ret{bsCore.eventOperation(BsCore::eUds, QVariant::fromValue(data.get()))};
    qDebug()<<"ret:"<<ret;

    beginResetModel();
    if(modelData.size()>10000)
        modelData.removeFirst();
    modelData.append(data);
    endResetModel();
}

void UdsTraceModel::clearData()
{
    beginResetModel();
    modelData.clear();
    endResetModel();
}
