#include "configsignalmodel.h"
#include "configsignal.h"

ConfigSignalModel::ConfigSignalModel(QList<ConfigSignal*> &configSignals, QObject *parent) : QAbstractTableModel(parent), m_configSignals(configSignals)
{

}

int ConfigSignalModel::rowCount(const QModelIndex &parent) const
{
    return m_configSignals.size();
}

int ConfigSignalModel::columnCount(const QModelIndex &parent) const
{
    return m_horizontalHeaders.size();
}

QVariant ConfigSignalModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_configSignals.size() || index.column() >= m_horizontalHeaders.size())
    {
        return QVariant();
    }
    int column = index.column();
    int row = index.row();
    auto configSignal = m_configSignals[row];
    switch (role)
    {
        case Qt::TextAlignmentRole:
            return QVariant(Qt::AlignLeft | Qt::AlignVCenter);
        case Qt::DisplayRole:
        {
        switch (column)
        {
        case 0:
        {
            return configSignal->getSignalName();
        }
        case 1:
        {
            return configSignal->getIsBigEndian() ? "Motorola": "Intel";
        }
        case 2:
        {
            return configSignal->getValueType() == 0? "Int": "Unknow";
        }
        case 3:
        {
            return QString::number(configSignal->getSignalLength());
        }
        case 4:
        {

            return QString::number(configSignal->getStartbit());
        }
        case 5:
        {
            return QString::number(configSignal->getInitValue());
        }
        case 6:
        {
            return QString::number(configSignal->getFactor());
        }
        case 7:
        {
            return QString::number(configSignal->getOffset());
        }
        default:
            break;
        }
        break;
        }
        default:
            break;
    }
    return QVariant();
}

QVariant ConfigSignalModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole)
    {
        return QVariant();
    }

    if (orientation == Qt::Horizontal && section < m_horizontalHeaders.size())
    {
        return m_horizontalHeaders[section];
    }
    return QVariant();
}

void ConfigSignalModel::appendNewRow(int row)
{
    if (row != m_configSignals.size())
        return;
    beginInsertRows(QModelIndex(), row, row);
    m_configSignals.append(new ConfigSignal);
    endInsertRows();
}
