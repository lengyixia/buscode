#include "someiptracemodel.h"

SomeipTraceModel::SomeipTraceModel(QObject *parent)
    : QAbstractTableModel(parent)
{
    m_HeadName << "Name" << "Action" << "Counterpart" << "Data";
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
        case Action:
        {
            auto enumType = m_ModelData.at(row)->action;
            switch (enumType)
            {
            case ACTION_ENUM::Get:
                return QString("Get");
            case ACTION_ENUM::Set:
                return QString("Set");
            case ACTION_ENUM::Apply:
                return QString("Apply");
            case ACTION_ENUM::Return:
                return QString("Return");
            default:
                return QString("Unknow");
            }
            break;
        }
        case Counterpart:
            return m_ModelData.at(row)->counterPart;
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
