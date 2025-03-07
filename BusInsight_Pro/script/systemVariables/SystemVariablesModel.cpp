#include "SystemVariablesModel.h"
#include"lasaLog.h"
#include<QColor>
#include"bscore.h"

SystemVariablesModel::SystemVariablesModel(QObject *parent):QAbstractTableModel{parent},m_systemVariableList{&AppSingleton<BsCore>::instance().m_systemVariableList}
{

}

int SystemVariablesModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_systemVariableList->length();
}

int SystemVariablesModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_columnCount;
}

QVariant SystemVariablesModel::data(const QModelIndex &index, int role) const
{
    if(!index.isValid())
    {
        return QVariant{};
    }
    auto row{index.row()};
    auto column{index.column()};
    if(role==Qt::DisplayRole||role==Qt::EditRole)
    {
        auto systemVariable{&((*m_systemVariableList)[row])};
        switch ((TableColumn)column)
        {
        case TableColumn::Variable:
        {
            return systemVariable->name();
            break;
        }
        case TableColumn::DataType:
        {
            return systemVariable->dataType();
            break;
        }
        case TableColumn::InitialValue:
        {
            if(systemVariable->dataType()==VariableDataTypes::m_uint64)
            {
                return systemVariable->value().m_uint64;
            }
            else if(systemVariable->dataType()==VariableDataTypes::m_int64)
            {
                return systemVariable->value().m_int64;
            }
            else if(systemVariable->dataType()==VariableDataTypes::m_double64)
            {
                return systemVariable->value().m_double64;
            }
            else if(systemVariable->dataType()==VariableDataTypes::m_string)
            {
                return systemVariable->value().m_string;
            }
            else if(systemVariable->dataType()==VariableDataTypes::m_bool)
            {
                return systemVariable->value().m_bool;
            }
            else
                return QVariant{};
            break;
        }
        case TableColumn::Min:
        {
            if(systemVariable->dataType()==VariableDataTypes::m_uint64)
            {
                return systemVariable->min().m_uint64;
            }
            else if(systemVariable->dataType()==VariableDataTypes::m_int64)
            {
                return systemVariable->min().m_int64;
            }
            else if(systemVariable->dataType()==VariableDataTypes::m_double64)
            {
                return systemVariable->min().m_double64;
            }
            else if(systemVariable->dataType()==VariableDataTypes::m_string)
            {
                return systemVariable->min().m_string;
            }
            else if(systemVariable->dataType()==VariableDataTypes::m_bool)
            {
                return systemVariable->min().m_bool;
            }
            else
                return QVariant{};
            break;
        }
        case TableColumn::Max:
        {
            if(systemVariable->dataType()==VariableDataTypes::m_uint64)
            {
                return systemVariable->max().m_uint64;
            }
            else if(systemVariable->dataType()==VariableDataTypes::m_int64)
            {
                return systemVariable->max().m_int64;
            }
            else if(systemVariable->dataType()==VariableDataTypes::m_double64)
            {
                return systemVariable->max().m_double64;
            }
            else if(systemVariable->dataType()==VariableDataTypes::m_string)
            {
                return systemVariable->max().m_string;
            }
            else if(systemVariable->dataType()==VariableDataTypes::m_bool)
            {
                return systemVariable->max().m_bool;
            }
            else
                return QVariant{};
            break;
        }
        case TableColumn::Location:
        {
            return systemVariable->location();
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

//bool SystemVariablesModel::setData(const QModelIndex &index, const QVariant &value, int role)
//{
//    if(!index.isValid())
//    {
//        return false;
//    }
//    auto row{index.row()};
//    auto column{index.column()};

//    //if(role==Qt::EditRole)
//    {
//        auto systemVariable{&((*m_systemVariableList)[row])};
//        switch ((TableColumn)column)
//        {
//        case TableColumn::Variable:
//        {
//            systemVariable->setName(value.toString());
//            break;
//        }
//        case TableColumn::DataType:
//        {
//            systemVariable->setDataType(value.toInt());
//            break;
//        }
//        case TableColumn::InitialValue:
//        {
//            systemVariable->setInitialValue(value.toDouble());
//            break;
//        }
//        case TableColumn::Min:
//        {
//            systemVariable->setMin(value.toDouble());
//            break;
//        }
//        case TableColumn::Max:
//        {
//            systemVariable->setMax(value.toDouble());
//            break;
//        }
//        case TableColumn::Location:
//        {
//            systemVariable->setLocation(value.toString());
//            break;
//        }
//        default:
//        {
//            sawarn<<"Wrong column:"<<column;
//        }
//        }
//        emit dataChanged(index,index);
//    }
//    return QAbstractTableModel::setData(index,value,role);
//}

QVariant SystemVariablesModel::headerData(int section, Qt::Orientation orientation, int role) const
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

//bool SystemVariablesModel::insertRows(int position, int rows, const QModelIndex &index)
//{
//    Q_UNUSED(index);
//    beginInsertRows(QModelIndex{},position,position);
//    for(auto row{0};row<rows;++row)
//    {
//        m_caliList.insert(position,m_tobeInserted);
//    }
//    endInsertRows();
//    return true;;
//}

bool SystemVariablesModel::removeRows(int position, int rows, const QModelIndex &index)
{
    beginRemoveRows(index,position,position+rows-1);
    for(auto row{0};row<rows;++row)
    {
        m_systemVariableList->removeAt(position+row);
    }
    endRemoveRows();
    return true;
}

Qt::ItemFlags SystemVariablesModel::flags(const QModelIndex &index) const
{
    if(!index.isValid())
    {
        return Qt::ItemIsEnabled;
    }

    return QAbstractTableModel::flags(index)&(~Qt::ItemIsEditable);
}

bool SystemVariablesModel::appendRow(const SystemVariable &variable)
{

    beginInsertRows(QModelIndex{},m_systemVariableList->length(),m_systemVariableList->length());
    m_systemVariableList->append(variable);
    endInsertRows();
    return insertRows(m_systemVariableList->length(),1,QModelIndex{});
}

SystemVariable &SystemVariablesModel::getData(const QModelIndex &index)
{
    return (*m_systemVariableList)[index.row()];
}

