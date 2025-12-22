#include "canmsgmodel.h"
#include "canperiodicmessage.h"
#include "utils.h"
#include "databasemanager.h"
#include "appmessagebox.h"
#include "projectobject.h"
#include "autosararxmllib.h"
#include "AutosarArxmlHandle.h"

CanMsgModel::CanMsgModel(const QString &chnName, QList<CanPeriodicMessage*> &periodicMessages, QObject *parent)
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
    return 20;
}

QVariant CanMsgModel::data(const QModelIndex &index, int role) const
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
    //std::shared_ptr<TxDataMessage> msgdata = m_periodicMessages[row]->getData();
    CanPeriodicMessage *msgdata = m_periodicMessages[row];
    CanMsgColumn canMsgCol = CanMsgColumn(col);
    switch (role)
    {
        case Qt::TextAlignmentRole:
            return QVariant(Qt::AlignLeft | Qt::AlignVCenter);
        case Qt::DisplayRole:
        {
            switch (canMsgCol)
            {
                case CanMsgColumn::Name:
                {
                    quint32 id = msgdata->getId();
                    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(CAN,msgdata->getChnName()));
                    if(isArxml)
                    {
                        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(msgdata->getChnName());
                        if(AutosarArxmlHandle)
                        {
                            auto frame=AutosarArxmlHandle->getCanFrameById(id);
                            if(frame)
                                return frame->name.data();
                        }
                    }
                    else
                    {
                        auto message = AppSingleton<DataBaseManager>::instance().getDbcMessagePtr(msgdata->getChnName(),id);
                        if(message) return message->name;
                    }
                    return Utils::Base::formatHexNum(id);
                }
                case CanMsgColumn::Id:
                    return Utils::Base::formatHexNum(msgdata->getId());
                case CanMsgColumn::Channel:
                    return msgdata->getChnName();
                case CanMsgColumn::Format:
                    return (msgdata->isFd() ? "CAN FD" : "CAN STD");
                case CanMsgColumn::DataLen:
                    return msgdata->getMessageLen();
                case CanMsgColumn::Period:
                    return m_periodicMessages[row]->getPeriod();
                case CanMsgColumn::Delay:
                    return m_periodicMessages[row]->getDelay();
                case CanMsgColumn::Times:
                    return m_periodicMessages[row]->getTimes();
                case CanMsgColumn::Bit0:
                case CanMsgColumn::Bit1:
                case CanMsgColumn::Bit2:
                case CanMsgColumn::Bit3:
                case CanMsgColumn::Bit4:
                case CanMsgColumn::Bit5:
                case CanMsgColumn::Bit6:
                case CanMsgColumn::Bit7:
                {
                    int idx = col - static_cast<int>(CanMsgColumn::Bit0);
                    if(msgdata->getMessageLen() > idx) return Utils::Base::formatHexNumber(msgdata->getBitData(idx)&0xFF);
                    return QVariant();
                }
                case CanMsgColumn::Add:
                    if(msgdata->getMessageLen() > 8) return "...";
                    return QVariant();
                case CanMsgColumn::Comment:
                    return msgdata->getComment();
                default:
                    break;
            }
            break;
        }
        case Qt::CheckStateRole:
        {
            switch (canMsgCol)
            {
                case CanMsgColumn::Brs:
                    return (msgdata->isBrs() ? Qt::Checked : Qt::Unchecked);
                case CanMsgColumn::Enable:
                    return (m_periodicMessages[row]->isEnable() ? Qt::Checked : Qt::Unchecked);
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

    switch (CanMsgColumn(index.column()))
    {
        case CanMsgColumn::Name:
            flags &= (~Qt::ItemIsEditable);
            break;
        case CanMsgColumn::Brs:
            flags |= (Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);
            break;
        case CanMsgColumn::Enable:
            flags |= (Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);
            break;
        case CanMsgColumn::Add:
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

    CanPeriodicMessage *msgdata = m_periodicMessages[row];
    CanMsgColumn canMsgCol = CanMsgColumn(col);
    switch (role)
    {
        case Qt::EditRole:
        {
            switch (canMsgCol)
            {
                case CanMsgColumn::Id:
                {
                    quint32 id = value.toString().toLongLong(nullptr,16);
                    if(msgdata->getId() != id)
                    {
                        msgdata->setId(id);
                        emit dataChanged(index,index);
                    }
                    return true;
                }
                case CanMsgColumn::Channel:
                {
                    msgdata->setChnName(value.toString());
                    emit dataChanged(index,index);
                    return true;
                }
                case CanMsgColumn::Format:
                {
                    if(value.toString()=="CAN STD")
                    {
                        msgdata->setBrs(false);
                        msgdata->setMessageLen(qMin(msgdata->getMessageLen(),8));
                        msgdata->setFd(false);
                    }
                    else msgdata->setFd(true);
                    emit dataChanged(index, index);
                    return true;
                }
                case CanMsgColumn::DataLen:
                {
                    msgdata->setMessageLen(value.toInt());
                    emit dataChanged(index, index);
                    return true;
                }
                case CanMsgColumn::Period:
                {
                    int period = value.toInt();
                    msgdata->setPeriod(period);
                    emit dataChanged(index, index);
                    return true;
                }
                case CanMsgColumn::Delay:
                {
                    quint32 t = value.toUInt();
                    msgdata->setDelay(t);
                    emit dataChanged(index,index);
                    return true;
                }
                case CanMsgColumn::Times:
                {
                    quint32 t = value.toUInt();
                    if(msgdata->getPeriod()==0)
                    {
                        if(t==1) return false;
                        AppMessageBox::information(nullptr,tr("Setting Failed"),tr("If period set as zero,the times must be one."));
                        return false;
                    }
                    msgdata->setTimes(t);
                    emit dataChanged(index,index);
                    return true;
                }
                case CanMsgColumn::Bit0:
                case CanMsgColumn::Bit1:
                case CanMsgColumn::Bit2:
                case CanMsgColumn::Bit3:
                case CanMsgColumn::Bit4:
                case CanMsgColumn::Bit5:
                case CanMsgColumn::Bit6:
                case CanMsgColumn::Bit7:
                {
                    int idx = col - static_cast<int>(CanMsgColumn::Bit0);
                    msgdata->setBitData(idx,(quint8)value.toString().toInt(nullptr,16));
                    emit dataChanged(index, index);
                    return true;
                }
                case CanMsgColumn::Comment:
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
            switch (canMsgCol)
            {
                case CanMsgColumn::Brs:
                {
                    if(!msgdata->isFd()) return false;
                    msgdata->setBrs(value.toInt()==Qt::Checked);
                    emit dataChanged(index, index);
                    return true;
                }
                case CanMsgColumn::Enable:
                {
                    bool enable = value.toInt()==Qt::Checked;
                    if(enable && msgdata->getPeriod()==0)
                    {
                        if(msgdata->isActive() && AppSingleton<ProjectObject>::instance().isRunning())
                        {
                            msgdata->sendMessage();
                        }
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

QVariant CanMsgModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if ((orientation == Qt::Vertical) && (role == Qt::DisplayRole)) {
        return (section < m_periodicMessages.size() ? QString::number(section+1) : "");
    }

    return QAbstractItemModel::headerData(section, orientation, role);
}

void CanMsgModel::addNewRow(int row, bool active, bool isenable)
{
    if(row != m_periodicMessages.size()) return;

    CanPeriodicMessage *cpm = new CanPeriodicMessage;
    cpm->setActive(active);
    cpm->setEnable(isenable);
    if(m_periodicMessages.size()>0)
    {
        CanPeriodicMessage *copyCpm{m_periodicMessages.last()};
        cpm->setFd(copyCpm->isFd());
        cpm->setBrs(copyCpm->isBrs());
        cpm->setPeriod(copyCpm->getPeriod());
        cpm->setDelay(copyCpm->getDelay());
        cpm->setTimes(copyCpm->getTimes());
    }
    m_periodicMessages.append(cpm);
    emit dataChanged(index(row,0,QModelIndex()),index(row,columnCount()-1,QModelIndex()));
}

void CanMsgModel::copyRow(int row, const QModelIndex &parent)
{
    if(row<0 || row>=m_periodicMessages.size()) return;

    CanPeriodicMessage *cpm = new CanPeriodicMessage(*m_periodicMessages[row]);
    m_periodicMessages.insert(row,cpm);
    beginInsertRows(parent, row, row);
    endInsertRows();
}

QString CanMsgModel::getCurChnName(const QModelIndex &index)
{
    if(!index.isValid()||index.row()>=m_periodicMessages.size())
        return "";
    return m_periodicMessages.at(index.row())->getChnName();
}

QString CanMsgModel::getCurMsgName(const QModelIndex &index)
{
    if(!index.isValid()||index.row()>=m_periodicMessages.size())
        return "";
    auto id= m_periodicMessages.at(index.row())->getId();
    auto chnname=m_periodicMessages.at(index.row())->getChnName();
    return AppSingleton<DataBaseManager>::instance().getFrameNameByIdVarient(chnname,id);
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

