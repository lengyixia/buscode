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
            int delay = value.toString().toInt();
            if (message->getMessageDelay())
            {
                message->setMessageDelay(delay);
                emit dataChanged(index, index);
            }
            quint32 id = value.toString().toLongLong(nullptr,16);
            if(message->getId() != id)
            {
                msgdata->setId(id);
                emit dataChanged(index,index);
            }
            return true;
        }

        case ColumnType::Delay:
            return message->setMessageDelay(value.toUInt());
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
    return QVariant();
}

QVariant ActiveMessageModel::headerData(int section, Qt::Orientation orientation, int role) const
{

}
