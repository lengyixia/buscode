#include "SysVarsModel.h"
#include"lasaLog.h"
#include<QColor>
#include"bscore.h"

SysVarsModel::SysVarsModel(QObject *parent):QAbstractTableModel{parent},m_sysVarList{&AppSingleton<BsCore>::instance().m_sysVarList}
{

}

int SysVarsModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_sysVarList->length();
}

int SysVarsModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_columnCount;
}

QVariant SysVarsModel::data(const QModelIndex &index, int role) const
{
    if(!index.isValid())
    {
        return QVariant{};
    }
    auto row{index.row()};
    auto column{index.column()};
    if(role==Qt::DisplayRole||role==Qt::EditRole)
    {
        auto systemVariable{&((*m_sysVarList)[row])};
        switch ((TableColumn)column)
        {
        case TableColumn::Variable:
        {
            return systemVariable->m_name;
            break;
        }
        case TableColumn::DataType:
        {
            return systemVariable->m_type;
            break;
        }
        case TableColumn::InitialValue:
        {
            return systemVariable->m_initialValue;
            break;
        }
        case TableColumn::Min:
        {
            return systemVariable->m_min;
            break;
        }
        case TableColumn::Max:
        {
            return systemVariable->m_max;
            break;
        }
        case TableColumn::Location:
        {
            return systemVariable->m_location;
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

QVariant SysVarsModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if(Qt::DisplayRole!=role)
    {
        return QVariant{};
    }
    if(Qt::Horizontal==orientation)
    {
        switch ((TableColumn)section)
        {
        case TableColumn::Variable:
        {
            return tr("Variable");
            break;
        }
        case TableColumn::DataType:
        {
            return tr("Datatype");
            break;
        }
        case TableColumn::InitialValue:
        {
            return tr("Initial Value");
            break;
        }
        case TableColumn::Min:
        {
            return tr("Min");
            break;
        }
        case TableColumn::Max:
        {
            return tr("Max");
            break;
        }
        case TableColumn::Location:
        {
            return tr("Location");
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

bool SysVarsModel::removeRows(int position, int rows, const QModelIndex &index)
{
    beginRemoveRows(index,position,position+rows-1);
    for(auto row{0};row<rows;++row)
    {
        m_sysVarList->removeAt(position+row);
    }
    endRemoveRows();
    return true;
}

Qt::ItemFlags SysVarsModel::flags(const QModelIndex &index) const
{
    if(!index.isValid())
    {
        return Qt::ItemIsEnabled;
    }

    return QAbstractTableModel::flags(index)&(~Qt::ItemIsEditable);
}

bool SysVarsModel::appendRow(const SysVar &variable)
{
    beginInsertRows(QModelIndex{},m_sysVarList->length(),m_sysVarList->length());
    m_sysVarList->append(variable);
    endInsertRows();
    return insertRows(m_sysVarList->length(),1,QModelIndex{});
}

SysVar &SysVarsModel::getData(const QModelIndex &index)
{
    return (*m_sysVarList)[index.row()];
}

