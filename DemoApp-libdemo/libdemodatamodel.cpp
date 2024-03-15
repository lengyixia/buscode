#include "libdemodatamodel.h"
#include <QDebug>
#include <QColor>

LibDemoDataModel::LibDemoDataModel(QObject *parent)
    : QAbstractTableModel(parent)
{
    modelData.reserve(512);
}

LibDemoDataModel::~LibDemoDataModel()
{
}

QVariant LibDemoDataModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    qDebug()<<"sssssssssssssssssssss";
    if (role != Qt::DisplayRole)
        return QVariant();

    if (orientation == Qt::Horizontal) {
        switch (Column(section))
        {
        case Column::Time:
            return QString(tr("Time"));
        case Column::Channel:
            return QString(tr("Channel"));
        case Column::ID:
            return QString(tr("Id"));
        case Column::Data:
            return QString(tr("Data"));
        case Column::ErrorCode:
            return QString(tr("ErrorCode"));
        default:
            return QString("");
        }
    } else {
        return QString::number(section + 1);
    }

    return QVariant();
}

int LibDemoDataModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;

    // FIXME: Implement me!
    return modelData.size();
}

int LibDemoDataModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return int(Column::ErrorCode)+1;
    // FIXME: Implement me!
}

QVariant LibDemoDataModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();
    if(index.row()>=modelData.size())
        return QVariant();

    switch (role) {
    case Qt::DisplayRole:
        switch ((Column)index.column()) {
        case Column::Time:
            return modelData[index.row()]->time;

            break;
        case Column::Channel:
            return modelData[index.row()]->channel;

            break;
        case Column::ID:
            return modelData[index.row()]->id;

            break;
        case Column::Data:
            return modelData[index.row()]->data;

            break;
        case Column::ErrorCode:
            return modelData[index.row()]->errorcode;

            break;

        default:
            return "";
            break;
        }
    case Qt::BackgroundRole:
    {
        if(modelData[index.row()]->showRed)
            return QColor("red");
        else
            return QColor("white");

    }
        break;
    default:
        return QVariant();
        break;
    }
    // FIXME: Implement me!
    return QVariant();
}

#define MAX_MODEL_SIZE 5000
void LibDemoDataModel::appendData(const PDataPoter &srcdata)
{
    if(srcdata->size()>MAX_MODEL_SIZE){
        modelData.clear();
        modelData.insert(modelData.end(),srcdata->begin()+srcdata->size()-MAX_MODEL_SIZE,srcdata->end());
    }
    else
    {
        if(modelData.size()+srcdata->size()>MAX_MODEL_SIZE)
        {
            modelData.erase(modelData.begin(),modelData.begin()+modelData.size()+srcdata->size()-MAX_MODEL_SIZE);
            modelData.insert(modelData.end(),srcdata->begin(),srcdata->end());
        }
        else
           modelData.insert(modelData.end(),srcdata->begin(),srcdata->end());
    }
}

void LibDemoDataModel::rePage()
{
        beginResetModel();
        endResetModel();
}

