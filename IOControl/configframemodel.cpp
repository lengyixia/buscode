#include "configframemodel.h"

ConfigFrameModel::ConfigFrameModel(QList<ConfigFrame*> &configFrames, QObject *parent)
    : QAbstractTableModel(parent), m_configFrames(configFrames)
{

}

int ConfigFrameModel::rowCount(const QModelIndex &parent) const
{
    return m_configFrames.size();
}

int ConfigFrameModel::columnCount(const QModelIndex &parent) const
{
    return m_horizontalHeaders.size();
}

QVariant ConfigFrameModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_configFrames.size() || index.column() >= m_horizontalHeaders.size())
    {
        return QVariant();
    }
    int column = index.column();
    int row = index.row();
    auto configFrame = m_configFrames[row];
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
            return configFrame->getFrameName();
        }
        case 1:
        {
            return configFrame->getFrameId();
        }
        case 2:
        {
            return configFrame->getIsUseCanFD()? "CAN FD": "CAN STD";
        }
        case 4:
        {
            return configFrame->getMaxDlc();
        }
        case 5:
        {
            return configFrame->getFrameLength();
        }
        default:
            break;
        }
        break;
        }
        case Qt::CheckStateRole:
        {
        switch (column) {
        case 3:
        {
            return configFrame->getIsUseBrs()? Qt::Checked: Qt::Unchecked;
        }
        default:
            break;
        }
        break;
        }
    }
    return QVariant();
}

Qt::ItemFlags ConfigFrameModel::flags(const QModelIndex &index) const
{
    if (!index.isValid()) return QAbstractItemModel::flags(index);

    Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    return flags | Qt::ItemIsEnabled | Qt::ItemIsUserCheckable;
}

QVariant ConfigFrameModel::headerData(int section, Qt::Orientation orientation, int role) const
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

void ConfigFrameModel::appendNewRow(int row)
{
    if (row != m_configFrames.size())
        return;
    beginInsertRows(QModelIndex(), row, row);
    m_configFrames.append(new ConfigFrame);
    endInsertRows();
}

int ConfigFrameModel::removeFrame(int row)
{
    m_configFrames.removeAt(row);
}
