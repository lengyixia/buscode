#include "DiscreteMappingModel.h"
#include"lasaLog.h"
#include<QColor>
#include"bscore.h"

DiscreteMappingModel::DiscreteMappingModel(QList<QPair<QString, int> > &discreteMapping, QObject *parent):
    QAbstractTableModel{parent},
    m_discreteMapping{&discreteMapping}
{
}

int DiscreteMappingModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_discreteMapping->length();
}

int DiscreteMappingModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return 2;
}

QVariant DiscreteMappingModel::data(const QModelIndex &index, int role) const
{
    if(!index.isValid())
    {
        return QVariant{};
    }
    auto row{index.row()};
    auto column{index.column()};
    if(role==Qt::DisplayRole||role==Qt::EditRole)
    {
        auto mappingPair{m_discreteMapping->at(row)};
        switch ((TableColumn)column)
        {
        case TableColumn::Name:
        {
            return mappingPair.first;
            break;
        }
        case TableColumn::Value:
        {
            return mappingPair.second;
            break;
        }
        default:
        {
            return QVariant{};
        }
        }
    }
    return QVariant{};
}

bool DiscreteMappingModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if(!index.isValid())
    {
        return false;
    }
    auto row{index.row()};
    auto column{index.column()};
    if(role==Qt::DisplayRole||role==Qt::EditRole)
    {
        switch ((TableColumn)column)
        {
        case TableColumn::Name:
        {
            (*m_discreteMapping)[row].first=value.toString();
            return true;
            break;
        }
        case TableColumn::Value:
        {
            (*m_discreteMapping)[row].second=value.toDouble();
            return true;
            break;
        }
        default:
        {
            return false;
        }
        }
    }
    return false;
}

QVariant DiscreteMappingModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if(Qt::DisplayRole!=role)
    {
        return QVariant{};
    }
    if(Qt::Horizontal==orientation)
    {
        switch ((TableColumn)section)
        {
        case TableColumn::Name:
        {
            return tr("Name");
            break;
        }
        case TableColumn::Value:
        {
            return tr("Value");
            break;
        }
        default:
        {
            return QVariant{};
            break;
        }
        }
    }
    return QVariant{};
}

bool DiscreteMappingModel::removeRows(int position, int rows, const QModelIndex &index)
{
    beginRemoveRows(index,position,position+rows-1);
    for(auto row{0};row<rows;++row)
    {
        m_discreteMapping->removeAt(position+row);
    }
    endRemoveRows();
    return true;
}

Qt::ItemFlags DiscreteMappingModel::flags(const QModelIndex &index) const
{
    if(!index.isValid())
    {
        return Qt::ItemIsEnabled;
    }

    return QAbstractTableModel::flags(index)|Qt::ItemIsEditable;
}

bool DiscreteMappingModel::appendRow(const QString &name,const double &value)
{
    beginInsertRows(QModelIndex{},m_discreteMapping->length(),m_discreteMapping->length());
    m_discreteMapping->append(QPair<QString,double>{name,value});
    endInsertRows();
    return insertRows(m_discreteMapping->length(),1,QModelIndex{});
}


