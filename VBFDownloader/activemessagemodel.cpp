#include "activemessagemodel.h"

#include "activeperiodicmessage.h"

ActiveMessageModel::ActiveMessageModel(QList<ActivePeriodicMessage *> &activeMessageList, QObject *parent)
    : QAbstractTableModel(parent), m_activeMessageList(activeMessageList)
{

}

int ActiveMessageModel::rowCount(const QModelIndex &parent) const
{
    return m_activeMessageList.size();
}

int ActiveMessageModel::columnCount(const QModelIndex &parent) const
{
    return 8;
}

QVariant ActiveMessageModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid()) return QVariant();
    int row = index.row();
    int col = index.column();
    if (m_activeMessageList.size() <= row) return QVariant();
    //std::shared_ptr<TxDataMessage> msgdata = m_periodicMessages[row]->getData();
    ActivePeriodicMessage *message = m_activeMessageList[row];
    ColumnType msgCol = ColumnType(col);
    switch (role)
    {
        case Qt::DisplayRole:
        {
        switch (msgCol) {
        case ColumnType::Delay:
            return message->getMessageDelay();
        case ColumnType::Period:
            return message->getMessagePeriod();
        case ColumnType::FrameType:
            return message->getFrameType();
        case ColumnType::EnableBrs:
            return message->isEnableBrs();
        case ColumnType::MsgID:
            return message->getMessageId();
        case ColumnType::Length:
            return message->getDataLenght();
        case ColumnType::Data:
            return message->getData().toHex().toUpper();
        default:
            break;
        }
        case Qt::CheckStateRole:
        {
            switch (msgCol)
            {
            case ColumnType::Enable:
                return message->isEnable();
            case ColumnType::EnableBrs:
                return message->isEnableBrs();
            default:
                break;
            }
        }
        }
    }
    return QVariant();
}

bool ActiveMessageModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid()) return false;
    int row = index.row();
    int col = index.column();
    if (m_activeMessageList.size() <= row) return false;
    //std::shared_ptr<TxDataMessage> msgdata = m_periodicMessages[row]->getData();
    ActivePeriodicMessage *message = m_activeMessageList[row];
    ColumnType msgCol = ColumnType(col);
    switch (role)
    {
        case Qt::DisplayRole:
        {
        switch (msgCol) {
        case ColumnType::Delay:
        {
            int delay = value.toString().toInt();
            message->setMessageDelay(delay);
            emit dataChanged(index, index);
            return true;
        }
        case ColumnType::Period:
        {
            int period = value.toString().toInt();
            message->setMessagePeriod(period);
            emit dataChanged(index, index);
            return true;
        }
        case ColumnType::FrameType:
        {
            int frameType = value.toString().toInt();
            message->setFrameType(frameType);
            emit dataChanged(index, index);
            return true;
        }
        case ColumnType::EnableBrs:
        {
            bool enableBrs = value.toBool();
            message->enableBrs(enableBrs);
            emit dataChanged(index, index);
            return true;
        }
        case ColumnType::MsgID:
        {
            int messageId = message->getMessageId();
            message->setMessageId(messageId);
            emit dataChanged(index, index);
            return true;
        }
        case ColumnType::Length:
        {
            int length = value.toString().toInt();
            message->setDataLength(length);
            emit dataChanged(index, index);
            return true;
        }
        case ColumnType::Data:
        {
            QByteArray data = value.toByteArray();
            message->setData(data);
            emit dataChanged(index, index);
            return true;
        }
        default:
            break;
        }
        case Qt::CheckStateRole:
        {
            switch (msgCol)
            {
            case ColumnType::Enable:
            {
                bool enable = value.toBool();
                message->setEnable(enable);
                emit dataChanged(index, index);
                return true;
            }
            case ColumnType::EnableBrs:
            {
                bool enableBrs = value.toBool();
                message->enableBrs(enableBrs);
                emit dataChanged(index, index);
                return true;
            }
            default:
                break;
            }
        }
    }
    }
    return false;
}

QVariant ActiveMessageModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if ((orientation == Qt::Vertical) && (role == Qt::DisplayRole)) {
        return (section < m_activeMessageList.size() ? QString::number(section+1) : "");
    }

    return QAbstractItemModel::headerData(section, orientation, role);
}

void ActiveMessageModel::addNewRow(int row)
{
    if(row != m_activeMessageList.size()) return;

    ActivePeriodicMessage *cpm = new ActivePeriodicMessage;
    cpm->setEnable(false);
    m_activeMessageList.append(cpm);
    emit dataChanged(index(row,0,QModelIndex()),index(row,columnCount()-1,QModelIndex()));
}
