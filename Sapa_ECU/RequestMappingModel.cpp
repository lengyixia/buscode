#include "RequestMappingModel.h"
#include"lasaLog.h"
#include"RequestWidget.h"
#include<QColor>

RequestMappingModel::RequestMappingModel(QObject *parent):
    QAbstractTableModel{parent}
{
    initMapping();
}

int RequestMappingModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_mapping.count();
}

int RequestMappingModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_columnCount;
}

QVariant RequestMappingModel::data(const QModelIndex &index, int role) const
{
    if(!index.isValid())
    {
        return QVariant{};
    }
    auto row{index.row()};
    auto column{index.column()};
    if(role==Qt::DisplayRole)
    {
        auto tmp{m_mapping.cbegin()+row};
        if(column==(int)TableColumn::Value)
        {
            return tmp.key();
        }
        else
        {
            return tmp.value();
        }
    }
    return QVariant{};
}

QVariant RequestMappingModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if(Qt::DisplayRole!=role)
    {
        return QVariant{};
    }
    if(Qt::Horizontal==orientation)
    {
        switch ((TableColumn)section)
        {
        case TableColumn::Value:
        {
            return tr("Value");
            break;
        }
        case TableColumn::Description:
        {
            return tr("Description");
            break;
        }
        }
    }
    return QVariant{};
}

bool RequestMappingModel::removeRows(int position, int rows, const QModelIndex &index)
{
//    beginRemoveRows(index,position,position+rows-1);
//    for(auto row{0};row<rows;++row)
//    {
//        m_sysVarList->removeAt(position+row);
//    }
//    updateFilteredList();
//    endRemoveRows();
//    updataPythonSrc();
    return true;
}

Qt::ItemFlags RequestMappingModel::flags(const QModelIndex &index) const
{
    if(!index.isValid())
    {
        return Qt::ItemIsEnabled;
    }
    return QAbstractTableModel::flags(index)&(~Qt::ItemIsEditable);
}

bool RequestMappingModel::appendRow(const QPair<QString, QString> &newPair)
{
//    emit AppSingleton<BsCore>::instance().sigSysVarUpdated();
//    beginInsertRows(QModelIndex{},m_sysVarList->length(),m_sysVarList->length());
//    m_sysVarList->append(variable);
//    updateFilteredList();
//    endInsertRows();
//    updataPythonSrc();
//    return insertRows(m_sysVarList->length(),1,QModelIndex{});
    m_mapping.insert(newPair.first,newPair.second);
    return true;
}

QPair<QString, QString> RequestMappingModel::getData(const QModelIndex &index)
{
    auto dataIterator(m_mapping.cbegin()+index.row());
    return qMakePair<QString,QString>(dataIterator.key(),dataIterator.value());
}

void RequestMappingModel::initMapping()
{
    m_mapping.insert("1001","switch to default session");
    m_mapping.insert("1002","switch to programming session");
    m_mapping.insert("1003","switch to extended diagnostic session");
    m_mapping.insert("1004","switch to safetySystem diagnostic session");
}

