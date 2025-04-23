#include "ResponseMappingModel.h"
#include"lasaLog.h"
#include"RequestWidget.h"
#include<QColor>

ResponseMappingModel::ResponseMappingModel(QObject *parent):
    QAbstractTableModel{parent}
{
    initMapping();
}

int ResponseMappingModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_mapping.count();
}

int ResponseMappingModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_columnCount;
}

QVariant ResponseMappingModel::data(const QModelIndex &index, int role) const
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

QVariant ResponseMappingModel::headerData(int section, Qt::Orientation orientation, int role) const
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

bool ResponseMappingModel::removeRows(int position, int rows, const QModelIndex &index)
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

Qt::ItemFlags ResponseMappingModel::flags(const QModelIndex &index) const
{
    if(!index.isValid())
    {
        return Qt::ItemIsEnabled;
    }
    return QAbstractTableModel::flags(index)&(~Qt::ItemIsEditable);
}

bool ResponseMappingModel::appendRow(const QPair<QString, QString> &newPair)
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

QPair<QString, QString> ResponseMappingModel::getData(const QModelIndex &index)
{
    auto dataIterator(m_mapping.cbegin()+index.row());
    return qMakePair<QString,QString>(dataIterator.key(),dataIterator.value());
}

void ResponseMappingModel::initMapping()
{
    m_mapping.insert("5001","default session");
    m_mapping.insert("5002009600c8","programming session(150ms,2000ms)");
    m_mapping.insert("5003009600c8","extended diagnostic session(150ms,2000ms)");//
    m_mapping.insert("5004","safetySystem diagnostic session");
    m_mapping.insert("7f0112","sub-function not supported.");
    m_mapping.insert("7f0113","incorrect Message Length Or Invalid Format");
    m_mapping.insert("7f0122","conditions Not Correct");
}

