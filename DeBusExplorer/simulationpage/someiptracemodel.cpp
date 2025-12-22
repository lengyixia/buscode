#include "someiptracemodel.h"

SomeipTraceModel::SomeipTraceModel(QObject *parent)
    : QAbstractTableModel(parent)
{
    m_HeadName << "Name" << "Direction" << "Status" << "Data";
}

QVariant SomeipTraceModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if(orientation==Qt::Horizontal)
    {
        switch (role)
        {
        case Qt::DisplayRole:
            return m_HeadName.at(section);
            break;
        default:
            break;
        }
    }
    else
    {
        return QString::number(section + 1);
    }

    return QVariant();
}

int SomeipTraceModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_ModelData.size();

}

int SomeipTraceModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return 4;
}

QVariant SomeipTraceModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();
    int row=index.row();
    int colunm=index.column();
    switch (role) {
    case Qt::DisplayRole:
    {
        switch (colunm) {
        case Name:
            return m_ModelData.at(row)->name;
            break;
        case Direction:
        {
            auto enumType = m_ModelData.at(row)->direction;
            switch (enumType)
            {
            case Direction_ENUM::Tx:
                return QString("Tx");
            case Direction_ENUM::Rx:
                return QString("Rx");
            case Direction_ENUM::Method_Call:
                return QString("Method Call");
            case Direction_ENUM::Method_Response:
                return QString("Method Response");
            default:
                return QString("Unknow");
            }
            break;
        }
        case Status:
            return m_ModelData.at(row)->status;
            break;
        case Data:
            return m_ModelData.at(row)->data;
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

void SomeipTraceModel::repaintPage()
{
    beginResetModel();
    endResetModel();
}

void SomeipTraceModel::appendData(const pSTD &&data)
{
  beginResetModel();
  if(m_ModelData.size()>10000)
     m_ModelData.removeFirst();
  m_ModelData.append(data);
  endResetModel();
}

void SomeipTraceModel::clearData()
{
    beginResetModel();
    m_ModelData.clear();
    endResetModel();
}
