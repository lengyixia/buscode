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
            return systemVariable->getVariableName();
            break;
        }
        case TableColumn::DataType:
        {
            return systemVariable->getDataTypeStr();
            break;
        }
        case TableColumn::InitialValue:
        {
            return systemVariable->getInitialValue();
            break;
        }
        case TableColumn::Min:
        {
            return systemVariable->getMin();
            break;
        }
        case TableColumn::Max:
        {
            return systemVariable->getMax();
            break;
        }
        case TableColumn::Location:
        {
            return systemVariable->getLocation();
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

bool SystemVariablesModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if(!index.isValid())
    {
        return false;
    }
    auto row{index.row()};
    auto column{index.column()};

    if(role==Qt::EditRole)
    {
        auto systemVariable{&((*m_systemVariableList)[row])};
        switch ((TableColumn)column)
        {
        case TableColumn::Variable:
        {
            systemVariable->setVariableName(value.toString());
            break;
        }
        case TableColumn::DataType:
        {
            systemVariable->setDataType(value.toInt());
            break;
        }
        case TableColumn::InitialValue:
        {
            systemVariable->setInitialValue(value.toDouble());
            break;
        }
        case TableColumn::Min:
        {
            systemVariable->setMin(value.toDouble());
            break;
        }
        case TableColumn::Max:
        {
            systemVariable->setMax(value.toDouble());
            break;
        }
        case TableColumn::Location:
        {
            systemVariable->setLocation(value.toString());
            break;
        }
        default:
        {
            sawarn<<"Wrong column:"<<column;
        }
        }
        emit dataChanged(index,index);
    }
    return QAbstractTableModel::setData(index,value,role);
}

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
    if((int)TableColumn::Variable==index.column())
    {
        return QAbstractTableModel::flags(index)&(~Qt::ItemIsEditable);
    }
    else
    {
        return QAbstractTableModel::flags(index)|Qt::ItemIsEditable;
    }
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

