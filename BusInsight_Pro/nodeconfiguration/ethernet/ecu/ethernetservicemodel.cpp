#include "ethernetservicemodel.h"

#include "ethernetperiodicmessage.h"
#include "utils.h"

EthernetServiceModel::EthernetServiceModel(const QString &chnName, QList<EthernetPeriodicMessage *> &periodicMessages, QObject *parent)
    : QAbstractTableModel(parent)
    , m_chnName(chnName)
    , m_periodicMessages(periodicMessages)
{

}

int EthernetServiceModel::rowCount(const QModelIndex &parent) const
{
    return 256;
}

int EthernetServiceModel::columnCount(const QModelIndex &parent) const
{
    return 20;
}

QVariant EthernetServiceModel::data(const QModelIndex &index, int role) const
{
    if(role == Qt::UserRole)
    {
        QVariant v;
        v.setValue((QObject*)&m_horizontalHeaderModel);
        return v;
    }
    else if(role == Qt::UserRole+1)
    {
        QVariant v;
        v.setValue((QObject*)&m_verticalHeaderModel);
        return v;
    }
    if (!index.isValid()) return QVariant();
    int row = index.row();
    int col = index.column();
    if (m_periodicMessages.size() <= row) return QVariant();
    EthernetPeriodicMessage *msgdata = m_periodicMessages[row];
    EthernetServiceColumn ethernetMsgCol = EthernetServiceColumn(col);
    switch (role)
    {
        case Qt::TextAlignmentRole:
            return QVariant(Qt::AlignLeft | Qt::AlignVCenter);
        case Qt::DisplayRole:
        {
            switch (ethernetMsgCol)
            {
                case EthernetServiceColumn::Name:
                {
                    quint32 id = msgdata->getId();
                    // 根据id获取ServiceName
//                    auto message = AppSingleton<DataBaseManager>::instance().getDbcMessagePtr(msgdata->getChnName(),id);
//                    if(message) return message->name;
                    return Utils::Base::formatHexNum(id);
                }
                case EthernetServiceColumn::Id:
                    return Utils::Base::formatHexNum(msgdata->getId());
                case EthernetServiceColumn::Channel:
                    return msgdata->getChnName();
                case EthernetServiceColumn::WorkMode:
                {
                    auto workMode = msgdata->getWorkMode();
                    if(workMode == EthernertWorkMode::CLIENT)
                    {
                        return "Client";
                    }
                    else
                    {
                        return "Server";
                    }
                }
                case EthernetServiceColumn::DataLen:
                    return msgdata->getMessageLen();
                case EthernetServiceColumn::Period:
                    return m_periodicMessages[row]->getPeriod();
                case EthernetServiceColumn::Delay:
                    return m_periodicMessages[row]->getDelay();
                case EthernetServiceColumn::Times:
                    return m_periodicMessages[row]->getTimes();
                case EthernetServiceColumn::Bit0:
                case EthernetServiceColumn::Bit1:
                case EthernetServiceColumn::Bit2:
                case EthernetServiceColumn::Bit3:
                case EthernetServiceColumn::Bit4:
                case EthernetServiceColumn::Bit5:
                case EthernetServiceColumn::Bit6:
                case EthernetServiceColumn::Bit7:
                {
                    int idx = col - static_cast<int>(EthernetServiceColumn::Bit0);
                    if(msgdata->getMessageLen() > idx) return Utils::Base::formatHexNumber(msgdata->getBitData(idx)&0xFF);
                    return QVariant();
                }
                case EthernetServiceColumn::Add:
                    if(msgdata->getMessageLen() > 8) return "...";
                    return QVariant();
                case EthernetServiceColumn::Comment:
                    return msgdata->getComment();
                default:
                    break;
            }
            break;
        }
    }
    return QVariant();
}

Qt::ItemFlags EthernetServiceModel::flags(const QModelIndex &index) const
{
    if (!index.isValid()) return QAbstractItemModel::flags(index);

    Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    QString id = index.sibling(index.row(), 1).data().toString();
    if (id.isEmpty() && (m_periodicMessages.size() <= index.row()))
    {
        flags &= (~Qt::ItemIsEditable);
        return flags;
    }

    switch (EthernetServiceColumn(index.column()))
    {
        case EthernetServiceColumn::Name:
            flags &= (~Qt::ItemIsEditable);
            break;
        case EthernetServiceColumn::Enable:
            flags |= (Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);
            break;
        case EthernetServiceColumn::Add:
            flags &= (~Qt::ItemIsEditable);
            break;
        default:
            flags |= (Qt::ItemIsEnabled | Qt::ItemIsEditable);
            break;
    }
    return flags;
}

bool EthernetServiceModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid()) return false;

    int row = index.row();
    int col = index.column();
    if(m_periodicMessages.size() <= row) return false;

    EthernetPeriodicMessage *msgdata = m_periodicMessages[row];
    EthernetServiceColumn ethMsgCol = EthernetServiceColumn(col);
    switch (role)
    {
        case Qt::EditRole:
        {
            switch (ethMsgCol)
            {
                case EthernetServiceColumn::Id:
                {
                    quint32 id = value.toString().toLongLong(nullptr,16);
                    if(msgdata->getId() != id)
                    {
                        msgdata->setId(id);
                        emit dataChanged(index,index);
                    }
                    return true;
                }
                case EthernetServiceColumn::Channel:
                {
                    msgdata->setChnName(value.toString());
                    emit dataChanged(index,index);
                    return true;
                }
                case EthernetServiceColumn::WorkMode:
                {
                    if(value.toString()=="Client")
                    {
                        msgdata->setWorkMode(EthernertWorkMode::CLIENT);
                    }
                    else
                    {
                        msgdata->setWorkMode(EthernertWorkMode::SERVER);
                    }
                    emit dataChanged(index, index);
                    return true;
                }
                case EthernetServiceColumn::Vlan:
                {
                    // msgdata->setMessageLen(value.toInt());
                    emit dataChanged(index, index);
                    return true;
                }
                case EthernetServiceColumn::DestinationIp:
                {
                    msgdata->setMessageLen(value.toInt());
                    emit dataChanged(index, index);
                    return true;
                }
                case EthernetServiceColumn::DestinationPort:
                {
                    msgdata->setMessageLen(value.toInt());
                    emit dataChanged(index, index);
                    return true;
                }
                case EthernetServiceColumn::TriggerMode:
                {
                    msgdata->setMessageLen(value.toInt());
                    emit dataChanged(index, index);
                    return true;
                }
                case EthernetServiceColumn::Methods:
                {
                    msgdata->setMessageLen(value.toInt());
                    emit dataChanged(index, index);
                    return true;
                }
                case EthernetServiceColumn::Events:
                {
                    msgdata->setMessageLen(value.toInt());
                    emit dataChanged(index, index);
                    return true;
                }
                case EthernetServiceColumn::Period:
                {
                    int period = value.toInt();
                    msgdata->setPeriod(period);
                    emit dataChanged(index, index);
                    return true;
                }
                case EthernetServiceColumn::Delay:
                {
                    quint32 t = value.toUInt();
                    msgdata->setDelay(t);
                    emit dataChanged(index,index);
                    return true;
                }
                case EthernetServiceColumn::Times:
                {

                    emit dataChanged(index,index);
                }
                case EthernetServiceColumn::Comment:
                {
                    msgdata->setComment(value.toString());
                    emit dataChanged(index, index);
                    return true;
                }
                default:
                    break;
            }
            break;
        }
        case Qt::CheckStateRole:
        {
            switch (ethMsgCol)
            {
                case EthernetServiceColumn::Enable:
                {
                    bool enable = value.toInt()==Qt::Checked;
                    if(enable && msgdata->getPeriod()==0)
                    {
//                        if(msgdata->isActive() && AppSingleton<ProjectObject>::instance().isRunning())
//                        {
//                            msgdata->sendMessage();
//                        }
                        return false;
                    }
                    msgdata->setEnable(enable);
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

QVariant EthernetServiceModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if ((orientation == Qt::Vertical) && (role == Qt::DisplayRole)) {
        return (section < m_periodicMessages.size() ? QString::number(section+1) : "");
    }

    return QAbstractItemModel::headerData(section, orientation, role);
}

void EthernetServiceModel::addNewRow(int row, bool active, bool isenable)
{
    if(row != m_periodicMessages.size()) return;

    EthernetPeriodicMessage *epm = new EthernetPeriodicMessage;
    epm->setActive(active);
    epm->setEnable(isenable);
    m_periodicMessages.append(epm);
    emit dataChanged(index(row,0,QModelIndex()),index(row,columnCount()-1,QModelIndex()));
}

void EthernetServiceModel::copyRow(int row, const QModelIndex &parent)
{
    if(row<0 || row>=m_periodicMessages.size()) return;

    EthernetPeriodicMessage *cpm = new EthernetPeriodicMessage(*m_periodicMessages[row]);
    m_periodicMessages.insert(row,cpm);
    beginInsertRows(parent, row, row);
    endInsertRows();
}

QString EthernetServiceModel::getCurChnName(const QModelIndex &index)
{
    if(!index.isValid()||index.row()>=m_periodicMessages.size())
            return "";
    return m_periodicMessages.at(index.row())->getChnName();
}

void EthernetServiceModel::refresh()
{
    beginResetModel();
    endResetModel();
}

void EthernetServiceModel::fillHeaderModel(QStandardItemModel &headerModel)
{
    QStandardItem *rootItem, *cell;
    QList<QStandardItem *> l;

    rootItem = new QStandardItem(tr("Message Name"));
    headerModel.setItem(0, 0, rootItem);

    rootItem = new QStandardItem(tr("Service Parameters"));
    l.clear();
    cell = new QStandardItem(tr("Identifier"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    l.clear();
    cell = new QStandardItem(tr("Channel"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    l.clear();
    cell = new QStandardItem(tr("WorkMode"));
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
