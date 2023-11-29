#include "canmsgmodel.h"
#include "periodicmessage.h"
#include "utils.h"
#include "databasemanager.h"

CanMsgModel::CanMsgModel(const QString &chnName, QList<PeriodicMessage *> &periodicMessages, QObject *parent)
    : QAbstractTableModel(parent)
    , m_chnName(chnName)
    , m_periodicMessages(periodicMessages)
{
    fillHeaderModel(m_horizontalHeaderModel);
}

int CanMsgModel::rowCount(const QModelIndex &parent) const
{
    return 256;
}

int CanMsgModel::columnCount(const QModelIndex &parent) const
{
    return CanPeriodicMessage::End;
}

QVariant CanMsgModel::data(const QModelIndex &index, int role) const
{
    if(role == Qt::UserRole)
    {
        QVariant v;
        v.setValue((QObject*)&m_horizontalHeaderModel);
        return v;
    }
    if(role == Qt::UserRole+1)
    {
        QVariant v;
        v.setValue((QObject*)&m_verticalHeaderModel);
        return v;
    }

    if (!index.isValid()) return QVariant();

    int row = index.row();
    int col = index.column();
    if (m_periodicMessages.size() <= row) return QVariant();
    //std::shared_ptr<TxDataMessage> msgdata = m_periodicMessages[row]->getData();
    CanPeriodicMessage *msgdata = static_cast<CanPeriodicMessage*>(m_periodicMessages[row]);
    switch (role)
    {
        case Qt::TextAlignmentRole:
            return QVariant(Qt::AlignLeft | Qt::AlignVCenter);
        case Qt::DisplayRole:
        {
            switch (col)
            {
                case CanPeriodicMessage::Name:
                {
                    quint32 id = msgdata->getId();
                    bool ok = false;
                    auto message = AppSingleton<DataBaseManager>::instance().getDbcMessage(msgdata->getChnName(),id,ok);
                    if(ok) return message.name;
                    return Utils::Base::formatHexNum(id);
                }
                case CanPeriodicMessage::Id:
                    return Utils::Base::formatHexNum(msgdata->getId());
                case CanPeriodicMessage::Chn:
                    return msgdata->getChnName();
                case CanPeriodicMessage::Format:
                    return (msgdata->getIsFd() ? "CAN FD" : "CAN STD");
                case CanPeriodicMessage::DataLen:
                    return msgdata->getDataLen();
                case CanPeriodicMessage::Period:
                    return m_periodicMessages[row]->getPeriod();
                case CanPeriodicMessage::Delay:
                    return m_periodicMessages[row]->getDelay();
                case CanPeriodicMessage::Times:
                    return m_periodicMessages[row]->getTimes();
                case CanPeriodicMessage::Bit0:
                case CanPeriodicMessage::Bit1:
                case CanPeriodicMessage::Bit2:
                case CanPeriodicMessage::Bit3:
                case CanPeriodicMessage::Bit4:
                case CanPeriodicMessage::Bit5:
                case CanPeriodicMessage::Bit6:
                case CanPeriodicMessage::Bit7:
                {
                    int idx = col - CanPeriodicMessage::Bit0;
                    if(msgdata->getDataLen() > idx) return Utils::Base::formatHexNumber(msgdata->getData(idx)&0xFF);
                    return QVariant();
                }
                case CanPeriodicMessage::Add:
                    if(msgdata->getDataLen() > 8) return "...";
                    return QVariant();
                case CanPeriodicMessage::Comment:
                    return QVariant();
                default:
                    break;
            }
            break;
        }
        case Qt::CheckStateRole:
        {
            switch (col)
            {
                case CanPeriodicMessage::Brs:
                    return (msgdata->getIsBrs() ? Qt::Checked : Qt::Unchecked);
                case CanPeriodicMessage::Enable:
                    return (m_periodicMessages[row]->getEnable() ? Qt::Checked : Qt::Unchecked);
                default:
                    break;
            }
        }
    }
    return QVariant();
}

Qt::ItemFlags CanMsgModel::flags(const QModelIndex &index) const
{
    if (!index.isValid()) return QAbstractItemModel::flags(index);

    Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    QString id = index.sibling(index.row(), 1).data().toString();
    if (id.isEmpty() && (m_periodicMessages.size() <= index.row()))
    {
        flags &= (~Qt::ItemIsEditable);
        return flags;
    }

    switch (index.column())
    {
        case CanPeriodicMessage::Name:
            flags &= (~Qt::ItemIsEditable);
            break;
        case CanPeriodicMessage::Brs:
            flags |= (Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);
            break;
        case CanPeriodicMessage::Enable:
            flags |= (Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);
            break;
        case CanPeriodicMessage::Add:
            flags &= (~Qt::ItemIsEditable);
            break;
        default:
            flags |= (Qt::ItemIsEnabled | Qt::ItemIsEditable);
            break;
    }
    return flags;
}

bool CanMsgModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid()) return false;

    int row = index.row();
    int col = index.column();

    if(m_periodicMessages.size() <= row) return false;
    CanPeriodicMessage *msgdata = static_cast<CanPeriodicMessage*>(m_periodicMessages[row]);
    switch (role)
    {
        case Qt::EditRole:
        {
            switch (col)
            {
                case CanPeriodicMessage::Id:
                {
                    quint32 id = value.toString().toLongLong(nullptr,16);
                    if(msgdata->getId() != id)
                    {
                        msgdata->setId(id);
                        emit dataChanged(index,index);
                    }
                    break;
                }
                case CanPeriodicMessage::Chn:
                {
                    msgdata->setChnName(value.toString());
                    emit dataChanged(index,index);
                    break;
                }
                case CanPeriodicMessage::Format:
                {
                    if(value.toString()=="CAN STD")
                    {
                        msgdata->setIsBrs(false);
                        msgdata->setDataLen(qMin(msgdata->getDataLen(),8));
                        msgdata->setIsFd(false);
                    }
                    else msgdata->setIsFd(true);
                    emit dataChanged(index, index);
                    return true;
                }
                case CanPeriodicMessage::DataLen:
                {
                    msgdata->setDataLen(value.toInt());
                    emit dataChanged(index, index);
                    return true;
                }
                case CanPeriodicMessage::Period:
                {
                    int period = value.toInt();
                    msgdata->setPeriod(period);
                    emit dataChanged(index, index);
                    return true;
                }
                case CanPeriodicMessage::Delay:
                {
                    quint32 t = value.toUInt();
                    msgdata->setDelay(t);
                    emit dataChanged(index,index);
                    break;
                }
                case CanPeriodicMessage::Times:
                {
                    quint32 t = value.toUInt();
                    msgdata->setTimes(t);
                    emit dataChanged(index,index);
                    return true;
                }
                case CanPeriodicMessage::Bit0:
                case CanPeriodicMessage::Bit1:
                case CanPeriodicMessage::Bit2:
                case CanPeriodicMessage::Bit3:
                case CanPeriodicMessage::Bit4:
                case CanPeriodicMessage::Bit5:
                case CanPeriodicMessage::Bit6:
                case CanPeriodicMessage::Bit7:
                {
                    int idx = col - CanPeriodicMessage::Bit0;
                    msgdata->setData(idx,(quint8)value.toString().toInt(nullptr,16));
                    emit dataChanged(index, index);
                    return true;
                }
                case CanPeriodicMessage::Comment:
                {
                    return true;
                }
                default:
                    break;
            }
        }
        case Qt::CheckStateRole:
        {
            switch (col)
            {
                case CanPeriodicMessage::Brs:
                {
                    if(!msgdata->getIsFd()) return false;
                    msgdata->setIsBrs(value.toInt()==Qt::Checked);
                    emit dataChanged(index, index);
                    return true;
                }
                case CanPeriodicMessage::Enable:
                {
                    msgdata->setEnable(value.toInt()==Qt::Checked);
                    emit dataChanged(index, index);
                    return true;
                }
                default:
                    break;
            }
        }
    }
    return false;
}

QVariant CanMsgModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if ((orientation == Qt::Vertical) && (role == Qt::DisplayRole)) {
        return (section < m_periodicMessages.size() ? QString::number(section+1) : "");
    }

    return QAbstractItemModel::headerData(section, orientation, role);
}

void CanMsgModel::addNewRow(int row)
{
    if(row != m_periodicMessages.size()) return;

    CanPeriodicMessage *cpm = new CanPeriodicMessage(m_chnName,this);
    m_periodicMessages.append(cpm);
    emit dataChanged(index(row,0,QModelIndex()),index(row,columnCount()-1,QModelIndex()));

    connect(cpm,&CanPeriodicMessage::sendOver,this,&CanMsgModel::refresh);
}

void CanMsgModel::copyRow(int row, const QModelIndex &parent)
{
    if(row<0 || row>=m_periodicMessages.size()) return;

    beginInsertRows(parent, row, row);
    CanPeriodicMessage *cpm = new CanPeriodicMessage(m_chnName,this);
    *cpm = *static_cast<CanPeriodicMessage*>(m_periodicMessages[row]);
    m_periodicMessages.insert(row,cpm);
    endInsertRows();

    connect(cpm,&CanPeriodicMessage::sendOver,this,&CanMsgModel::refresh);
}

void CanMsgModel::refresh()
{
    beginResetModel();
    endResetModel();
}

void CanMsgModel::fillHeaderModel(QStandardItemModel &headerModel)
{
    QStandardItem *rootItem, *cell;
    QList<QStandardItem *> l;

    rootItem = new QStandardItem(tr("Message Name"));
    headerModel.setItem(0, 0, rootItem);

    rootItem = new QStandardItem(tr("Message Parameters"));
    l.clear();
    cell = new QStandardItem(tr("Identifier"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    l.clear();
    cell = new QStandardItem(tr("Channel"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    l.clear();
    cell = new QStandardItem(tr("Format"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    l.clear();
    cell = new QStandardItem(tr("Brs"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    l.clear();
    cell = new QStandardItem(tr("DataLen"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    headerModel.setItem(0, 1, rootItem);

    rootItem = new QStandardItem(tr("Triggering"));
    l.clear();
    cell = new QStandardItem(tr("Enable"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    l.clear();

    cell = new QStandardItem(tr("Period"));
    l.push_back(cell);
    rootItem->appendColumn(l);

    l.clear();
    cell = new QStandardItem(tr("Delay"));
    l.push_back(cell);
    rootItem->appendColumn(l);

    l.clear();
    cell = new QStandardItem(tr("Times"));
    l.push_back(cell);
    rootItem->appendColumn(l);


    headerModel.setItem(0, 2, rootItem);

    rootItem = new QStandardItem(tr("Data Field"));
    for (int i = 0; i < 8; i++) {
        l.clear();
        cell = new QStandardItem(tr("%1").arg(i));
        l.push_back(cell);
        rootItem->appendColumn(l);
    }
    l.clear();
    cell = new QStandardItem(tr("+"));
    l.push_back(cell);
    rootItem->appendColumn(l);

    headerModel.setItem(0, 3, rootItem);

    rootItem = new QStandardItem(tr("Comment"));
    headerModel.setItem(0, 4, rootItem);
}

