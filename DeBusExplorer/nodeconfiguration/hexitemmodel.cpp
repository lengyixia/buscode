#include "hexitemmodel.h"

#include <QApplication>
#include <QPalette>
#include <QDebug>

int HexItemModel::INVALID_POSITION = -1;

HexItemModel::HexItemModel(QByteArray *byteSource, QObject *parent)
    : QAbstractTableModel(parent)
    , m_byteSource(byteSource)
{
    m_hexColumnCount = 8;
}

int HexItemModel::columnCount(const QModelIndex & parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return m_hexColumnCount;
}

int HexItemModel::rowCount(const QModelIndex & parent) const
{
    if (parent.isValid()) {
        return 0;
    }

    int rows = m_byteSource->size()/m_hexColumnCount;
    return (m_byteSource->size()%m_hexColumnCount)?(rows+1):rows;
}

QVariant HexItemModel::data(const QModelIndex &index, int role) const
{
    int pos = position(index);
    switch (role) {
    case Qt::DisplayRole: {
        if (pos != INVALID_POSITION) {
            return QString("%1").arg(static_cast<quint8>(m_byteSource->at(pos)), 2, 16, QChar('0')).toUpper();
        }
        break;
    }

    case Qt::BackgroundRole: {
        if (pos != INVALID_POSITION) {
            if ((index.column() / 4) % 2 == 0)
                return QVariant(QApplication::palette().base().color());
            else if ((index.column() / 4) % 2 == 1)
                return QVariant(QApplication::palette().base().color().darker(110));
            else
                return QVariant();
        }
        break;
    }

    case Qt::ForegroundRole: {
        if (pos != INVALID_POSITION) {
            QColor val = QApplication::palette().text().color();
            return QVariant(val);
        }
        break;
    }

    case Qt::ToolTipRole:
        break;

    case Qt::TextAlignmentRole: {
        return Qt::AlignCenter;
    }
    case Qt::FontRole: {
        break;
    }
    }

    return QVariant();
}

QVariant HexItemModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole)
             return QVariant();

    if (orientation == Qt::Horizontal) {
        if (section < m_hexColumnCount) {
            return QString("%1").arg(section, 2, 10, QChar('0'));
        }
    } else {
        if (section < rowCount()) {
            return QString("0x%1").arg(static_cast<quint64>(section * m_hexColumnCount), 2, 16, QChar('0'));
        }
    }

    return QVariant();
}

Qt::ItemFlags HexItemModel::flags(const QModelIndex &index) const
{
    if (!index.isValid() || m_byteSource->size() <= 0)
        return Qt::ItemIsEnabled;

    if (index.column() >= m_hexColumnCount)
        return Qt::ItemIsEnabled;

    if ((m_hexColumnCount * index.row() + index.column()) < m_byteSource->size())
        return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
    else
        return Qt::ItemIsEnabled;
}

bool HexItemModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (index.isValid() && role == Qt::EditRole) {
        QByteArray hexVal = QByteArray::fromHex(value.toByteArray());
        if (hexVal.isEmpty())
            return false;

        int pos = m_hexColumnCount * index.row() + index.column();
        int size = m_byteSource->size();
        if (size <= 0)
            return false;

        (*m_byteSource)[pos] = hexVal[0];
        emit dataChanged(index, index);
        return true;
    }
    return false;
}

int HexItemModel::position(const QModelIndex &index) const
{
    if (index.isValid() && index.column() < m_hexColumnCount && index.column() > -1 ) {
        int pos = m_hexColumnCount * index.row() + index.column();
        return ((pos < m_byteSource->size() && pos < INT_MAX) ? pos : INVALID_POSITION);
    } else {
        return INVALID_POSITION;
    }
}

void HexItemModel::modelSourceArrayChanged()
{
    m_hexColumnCount=m_byteSource->size();
    beginResetModel();
    endResetModel();
}
