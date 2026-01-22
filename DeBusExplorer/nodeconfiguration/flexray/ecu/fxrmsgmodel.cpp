#include "fxrmsgmodel.h"
#include "fxrperiodicmessage.h"
#include "utils.h"
#include "FibexKey.h"
#include "databasemanager.h"
#include "autosararxmllib.h"
#include "AutosarArxmlHandle.h"

static const QStringList syncList = { "None","Sync","Startup" };
static const QStringList txFlagList = { "Event Triggered","Time Triggered" };

FxrMsgModel::FxrMsgModel(const QString &chnName, QList<FxrPeriodicMessage *> &fxrPeriodicMsgs,bool fromEcu, QObject *parent)
    : QAbstractTableModel(parent)
    , m_chnName(chnName)
    , m_fxrPeriodicMsgs(fxrPeriodicMsgs)
    , m_fromEcu(fromEcu)
{
    fillHeaderModel(m_horizontalHeaderModel);
}

int FxrMsgModel::rowCount(const QModelIndex &parent) const
{

    return 256;
}

int FxrMsgModel::columnCount(const QModelIndex &parent) const
{
    return 22;
}

QVariant FxrMsgModel::data(const QModelIndex &index, int role) const
{
    if(role == Qt::UserRole)
    {
        QVariant v;
        v.setValue((QObject*)&m_horizontalHeaderModel);
        return v;
    }
    else if(role == Qt::UserRole + 1)
    {
        QVariant v;
        v.setValue((QObject*)&m_verticalHeaderModel);
        return v;
    }
    if(!index.isValid()) return QVariant();

    const int curRow = index.row();
    const int curCol = index.column();
    if(m_fxrPeriodicMsgs.size()<=curRow) return QVariant();

    FxrPeriodicMessage *msgData = m_fxrPeriodicMsgs[curRow];
    const FxrMsgColumn enumCol = FxrMsgColumn(curCol);
    switch (role)
    {
        case Qt::TextAlignmentRole:
        {
            return QVariant(Qt::AlignLeft | Qt::AlignVCenter);
        }
        case Qt::DisplayRole:
        {
            switch (enumCol)
            {
                case FxrMsgColumn::Name:
                {
                    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,msgData->getChnName()));
                    if(isArxml)
                    {
                        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(msgData->getChnName());
                        if(AutosarArxmlHandle)
                        {
                            auto fbFrame=AutosarArxmlHandle->getFbFrame(msgData->getId(),msgData->getOffset(),msgData->getRepetition());
                            if(fbFrame)
                            {
                                return fbFrame->name.data();
                            }
                        }
                    }
                    else
                    {
                        quint16 id = msgData->getId();
                        FibexFrameKey key(id,msgData->getOffset(),msgData->getRepetition());
                        auto frame = AppSingleton<DataBaseManager>::instance().getFbFrame(msgData->getChnName(),key);
                        if(frame) return frame->name();
                    }
                    return Utils::Base::formatHexNum(msgData->getId());
                    break;
                }
                case FxrMsgColumn::Id:
                {
                    return Utils::Base::formatHexNum(msgData->getId());
                    break;
                }
                case FxrMsgColumn::Offset:
                {
                    return msgData->getOffset();
                    break;
                }
                case FxrMsgColumn::Repetition:
                {
                    return msgData->getRepetition();
                    break;
                }
                case FxrMsgColumn::Channel:
                {
                    return msgData->getChnName();
                    break;
                }
                case FxrMsgColumn::FlexrayChannel:
                {
                auto channelType = msgData->getChannelFlexrayChannel();
                if (channelType == 0)
                {
                    return "Channel_A";
                }
                else if (channelType == 1)
                {
                    return "Channel_B";
                }
                else if (channelType == 2)
                {
                    return "All_Channel";
                }
                break;
                }
                case FxrMsgColumn::Sync:
                {
                    return syncList[msgData->getSync()];
                    break;
                }
                case FxrMsgColumn::DataLen:
                {
                    return msgData->getMessageLen();
                    break;
                }
                case FxrMsgColumn::TxFlag:
                {
                    return txFlagList[msgData->getTxFlag()];
                    break;
                }
                case FxrMsgColumn::Bit0:
                case FxrMsgColumn::Bit1:
                case FxrMsgColumn::Bit2:
                case FxrMsgColumn::Bit3:
                case FxrMsgColumn::Bit4:
                case FxrMsgColumn::Bit5:
                case FxrMsgColumn::Bit6:
                 case FxrMsgColumn::Bit7:
                {
                    int idx = curCol - static_cast<int>(FxrMsgColumn::Bit0);
                    if(msgData->getMessageLen() > idx) return Utils::Base::formatHexNumber(msgData->getBitData(idx)&0xFF);
                    break;
                }
                case FxrMsgColumn::Add:
                {
                    if(msgData->getMessageLen() > 8) return "...";
                    break;
                }
                case FxrMsgColumn::Comment:
                {
                    return msgData->getComment();
                    break;
                }
                default:
                {
                    break;
                }
            }
            break;
        }
        case Qt::CheckStateRole:
        {
            switch (enumCol)
            {
                case FxrMsgColumn::NF:
                {
                    return msgData->isNF() ? Qt::Checked : Qt::Unchecked;
                    break;
                }
                case FxrMsgColumn::PP:
                {
                    return msgData->isPP() ? Qt::Checked : Qt::Unchecked;
                    break;
                }
                case FxrMsgColumn::Enable:
                {
                    return msgData->isEnable() ? Qt::Checked : Qt::Unchecked;
                    break;
                }
                default:
                {
                    break;
                }
            }
            break;
        }
        default:
        {
            break;
        }
    }
    return QVariant();
}

Qt::ItemFlags FxrMsgModel::flags(const QModelIndex &index) const
{
    if (!index.isValid()) return QAbstractItemModel::flags(index);

    Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    QString id = index.sibling(index.row(), 1).data().toString();
    if (id.isEmpty() && (m_fxrPeriodicMsgs.size() <= index.row()))
    {
        flags &= (~Qt::ItemIsEditable);
        return flags;
    }

    switch (FxrMsgColumn(index.column()))
    {
        case FxrMsgColumn::Name:
            flags &= (~Qt::ItemIsEditable);
            break;
        case FxrMsgColumn::Id:
        case FxrMsgColumn::Offset:
        case FxrMsgColumn::Repetition:
            if(m_fromEcu) flags &= (~Qt::ItemIsEditable);
            else flags |= (Qt::ItemIsEnabled | Qt::ItemIsEditable);
            break;
        case FxrMsgColumn::NF:
        case FxrMsgColumn::PP:
        case FxrMsgColumn::Enable:
            flags |= (Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);
            break;
        case FxrMsgColumn::Add:
            flags &= (~Qt::ItemIsEditable);
            break;
        default:
            flags |= (Qt::ItemIsEnabled | Qt::ItemIsEditable);
            break;
    }
    return flags;
}

bool FxrMsgModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if(!index.isValid()) return false;

    const int curRow = index.row();
    const int curCol = index.column();
    if(m_fxrPeriodicMsgs.size() <= curRow) return false;

    FxrPeriodicMessage *fxrMsg = m_fxrPeriodicMsgs[curRow];
    const FxrMsgColumn enumCol = FxrMsgColumn(curCol);
    switch (role)
    {
        case Qt::EditRole:
        {
            switch (enumCol)
            {
                case FxrMsgColumn::Id:
                {
                    quint16 id = value.toString().toUShort(nullptr,16);
                    fxrMsg->setId(id);
                    emit dataChanged(index, index);
                    return true;
                    break;
                }
                case FxrMsgColumn::Offset:
                {
                    fxrMsg->setOffset(value.toInt());
                    emit dataChanged(index, index);
                    return true;
                    break;
                }
                case FxrMsgColumn::Repetition:
                {
                    fxrMsg->setRepetition(value.toInt());
                    emit dataChanged(index, index);
                    return true;
                    break;
                }
                case FxrMsgColumn::Channel:
                {
                    fxrMsg->setChnName(value.toString());
                    emit dataChanged(index, index);
                    return true;
                    break;
                }
                case FxrMsgColumn::FlexrayChannel:
                {
                auto flexrayChannelName = value.toString();
                if (flexrayChannelName == "Channel_A")
                {
                    fxrMsg->setFlexrayChannel(0);
                }
                else if (flexrayChannelName == "Channel_B")
                {
                    fxrMsg->setFlexrayChannel(1);
                }
                else if(flexrayChannelName == "All_Channel")
                {
                    fxrMsg->setFlexrayChannel(2);
                }
                emit dataChanged(index, index);
                return true;
                break;
                }
                case FxrMsgColumn::Sync:
                {
                    int idx = syncList.indexOf(value.toString());
                    fxrMsg->setSync(idx);
                    emit dataChanged(index, index);
                    return true;
                    break;
                }
                case FxrMsgColumn::DataLen:
                {
                    fxrMsg->setMessageLen(value.toInt());
                    emit dataChanged(index, index);
                    return true;
                    break;
                }
                case FxrMsgColumn::TxFlag:
                {
                    int idx = txFlagList.indexOf(value.toString());
                    fxrMsg->setTxFlag(idx);
                    emit dataChanged(index, index);
                    return true;
                    break;
                }
                case FxrMsgColumn::Bit0:
                case FxrMsgColumn::Bit1:
                case FxrMsgColumn::Bit2:
                case FxrMsgColumn::Bit3:
                case FxrMsgColumn::Bit4:
                case FxrMsgColumn::Bit5:
                case FxrMsgColumn::Bit6:
                case FxrMsgColumn::Bit7:
                {
                    int idx = curCol - static_cast<int>(FxrMsgColumn::Bit0);
                    fxrMsg->setBitData(idx,(quint8)value.toString().toInt(nullptr,16));
                    emit dataChanged(index, index);
                    return true;
                    break;
                }
                case FxrMsgColumn::Comment:
                {
                    fxrMsg->setComment(value.toString());
                    emit dataChanged(index, index);
                    return true;
                    break;
                }
                default:
                {
                    break;
                }
            }
            break;
        }
        case Qt::CheckStateRole:
        {
            switch (enumCol)
            {
                case FxrMsgColumn::NF:
                {
                    fxrMsg->setNF(value.toInt()==Qt::Checked);
                    emit dataChanged(index, index);
                    return true;
                    break;
                }
                case FxrMsgColumn::PP:
                {
                    fxrMsg->setPP(value.toInt()==Qt::Checked);
                    emit dataChanged(index, index);
                    return true;
                    break;
                }
                case FxrMsgColumn::Enable:
                {
                    fxrMsg->setEnable(value.toInt()==Qt::Checked);
                    emit dataChanged(index, index);
                    return true;
                    break;
                }
                default:
                {
                    break;
                }
            }
            break;
        }
        default:
        {
            break;
        }
    }
    return false;
}

QVariant FxrMsgModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if ((orientation == Qt::Vertical) && (role == Qt::DisplayRole)) {
        return (section < m_fxrPeriodicMsgs.size() ? QString::number(section+1) : "");
    }

    return QAbstractItemModel::headerData(section, orientation, role);
}

void FxrMsgModel::addNewRow(int row,bool active)
{
    if(row != m_fxrPeriodicMsgs.size()) return;

    FxrPeriodicMessage *fpm = new FxrPeriodicMessage;
    fpm->setActive(active);
    if(m_fxrPeriodicMsgs.size()>0)
    {
        FxrPeriodicMessage *copyFpm{m_fxrPeriodicMsgs.last()};
        fpm->setOffset(copyFpm->getOffset());
        fpm->setRepetition(copyFpm->getRepetition());
        fpm->setChnName(copyFpm->getChnName());
        fpm->setSync(copyFpm->getSync());
        fpm->setNF(copyFpm->isNF());
        fpm->setPP(copyFpm->isPP());
        fpm->setTxFlag(copyFpm->getTxFlag());
    }
    m_fxrPeriodicMsgs.append(fpm);
    emit dataChanged(index(row,0,QModelIndex()),index(row,columnCount()-1,QModelIndex()));
}

void FxrMsgModel::copyRow(int row)
{
    if(row<0 || row>=m_fxrPeriodicMsgs.size()) return;

    beginInsertRows(QModelIndex(),row,row);
    FxrPeriodicMessage *fpm = new FxrPeriodicMessage(*m_fxrPeriodicMsgs[row]);
    m_fxrPeriodicMsgs.insert(row,fpm);
    endInsertRows();
}

QString FxrMsgModel::getMsgChnName(const QModelIndex &index)
{
    if(!index.isValid()||index.row()>=m_fxrPeriodicMsgs.size())
        return "";
    return m_fxrPeriodicMsgs.at(index.row())->getChnName();
}

QString FxrMsgModel::getCurMsgName(const QModelIndex &index)
{
    if(!index.isValid()||index.row()>=m_fxrPeriodicMsgs.size())
        return "";
    auto p=m_fxrPeriodicMsgs.at(index.row());
    FibexFrameKey frkey(p->getId(),p->getOffset(),p->getRepetition());
    QVariant val;
    val.setValue(frkey);
    auto chname=m_fxrPeriodicMsgs.at(index.row())->getChnName();

    return AppSingleton<DataBaseManager>::instance().getFrameNameByIdVarient(chname,val);
}

void FxrMsgModel::refresh()
{
    beginResetModel();
    endResetModel();
}

void FxrMsgModel::fillHeaderModel(QStandardItemModel &headerModel)
{
    QList<QStandardItem*> l;
    QStandardItem *rootItem = nullptr;

    rootItem = new QStandardItem(tr("Message Name"));
    headerModel.setItem(0,0,rootItem);

    rootItem = new QStandardItem(tr("Message Parameters"));
    l.clear();
    l.push_back(new QStandardItem(tr("SlotID")));
    rootItem->appendColumn(l);
    l.clear();
    l.push_back(new QStandardItem(tr("Offset")));
    rootItem->appendColumn(l);
    l.clear();
    l.push_back(new QStandardItem(tr("Repetition")));
    rootItem->appendColumn(l);
    l.clear();
    l.push_back(new QStandardItem(tr("Interface")));
    rootItem->appendColumn(l);
    l.clear();
    l.push_back(new QStandardItem(tr("Channel")));
    rootItem->appendColumn(l);
    l.clear();
    l.push_back(new QStandardItem(tr("Sync")));
    rootItem->appendColumn(l);
    l.clear();
    l.push_back(new QStandardItem(tr("NF")));
    rootItem->appendColumn(l);
    l.clear();
    l.push_back(new QStandardItem(tr("PP")));
    rootItem->appendColumn(l);
    l.clear();
    l.push_back(new QStandardItem(tr("DataLen")));
    rootItem->appendColumn(l);
    headerModel.setItem(0,1,rootItem);

    rootItem = new QStandardItem(tr("Triggering"));
    l.clear();
    l.push_back(new QStandardItem(tr("Enable")));
    rootItem->appendColumn(l);
    l.clear();
    l.push_back(new QStandardItem(tr("Tx Flag")));
    rootItem->appendColumn(l);
    headerModel.setItem(0,2,rootItem);

    rootItem =new QStandardItem(tr("Data Field"));
    for(int i =0;i<8;++i)
    {
        l.clear();
        l.push_back(new QStandardItem(QString::number(i)));
        rootItem->appendColumn(l);
    }
    l.clear();
    l.push_back(new QStandardItem("+"));
    rootItem->appendColumn(l);
    headerModel.setItem(0,3,rootItem);

    rootItem = new QStandardItem(tr("Comment"));
    headerModel.setItem(0,4,rootItem);
}
