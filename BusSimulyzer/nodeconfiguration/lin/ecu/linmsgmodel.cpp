#include "linmsgmodel.h"
#include "linpredefinednode.h"
#include "databasemanager.h"
#include "utils.h"
#include "autosararxmllib.h"
#include "AutosarArxmlHandle.h"

LinMsgModel::LinMsgModel(const QString &chnName, QList<LinPeriodicMessage *> &linPeriodicMsgs,bool isMaster,QObject *parent)
    : QAbstractTableModel(parent)
    , m_chnName(chnName)
    , m_linPeriodicMsgs(linPeriodicMsgs)
    , m_isMaster(isMaster)
{
    fillHeaderModel(m_horizontalHeaderModel);
}

int LinMsgModel::rowCount(const QModelIndex &) const
{
    return 256;
}

int LinMsgModel::columnCount(const QModelIndex &) const
{
    return 18;
}

QVariant LinMsgModel::data(const QModelIndex &index, int role) const
{
    if(role == Qt::UserRole)
    {
        QVariant v;
        v.setValue((QObject*)&m_horizontalHeaderModel);
        return v;
    }
    if(role == Qt::UserRole + 1)
    {
        QVariant v;
        v.setValue((QObject*)&m_verticalHeaderModel);
        return v;
    }
    if(!index.isValid()) return QVariant();

    const int curRow = index.row();
    const int curCol = index.column();
    if(m_linPeriodicMsgs.size()<=curRow) return QVariant();
    LinPeriodicMessage *linMsg = m_linPeriodicMsgs[curRow];
    const LinMsgColumn enumCol = LinMsgColumn(curCol);
    switch(role)
    {
    case Qt::TextAlignmentRole:
    {
        return QVariant(Qt::AlignLeft | Qt::AlignVCenter);
    }
    case Qt::DisplayRole:
    {
        switch (enumCol)
        {
        case LinMsgColumn::Name:
        {
            quint8 id = linMsg->getId();
            bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(LIN,linMsg->getChnName()));
            if(isArxml)
            {
                auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getLinAutosarArxmlHandle(linMsg->getChnName());
                if(AutosarArxmlHandle)
                {
                    auto frame=AutosarArxmlHandle->getLinFrameById(id);
                    if(frame)
                        return frame->name.data();
                }
            }
            else
            {
                auto message = AppSingleton<DataBaseManager>::instance().getLdfFrame(linMsg->getChnName(),id);
                if(message) return message->name();
            }
            return Utils::Base::formatHexNum(id);
        }
        case LinMsgColumn::Id:
        {
            return Utils::Base::formatHexNum(linMsg->getId());
        }
        case LinMsgColumn::Channel:
        {
            return linMsg->getChnName();
        }
        case LinMsgColumn::DataLen:
        {
            return linMsg->getMessageLen();
        }
        case LinMsgColumn::Delay:
        {
            return linMsg->getDelay();
        }
        case LinMsgColumn::Times:
        {
            return linMsg->getTimes();
        }
        case LinMsgColumn::Bit0:
        case LinMsgColumn::Bit1:
        case LinMsgColumn::Bit2:
        case LinMsgColumn::Bit3:
        case LinMsgColumn::Bit4:
        case LinMsgColumn::Bit5:
        case LinMsgColumn::Bit6:
        case LinMsgColumn::Bit7:
        {
            int idx = curCol - static_cast<int>(LinMsgColumn::Bit0);
            if(linMsg->getMessageLen() > idx) return Utils::Base::formatHexNumber(linMsg->getBitData(idx)&0xFF);
            return QVariant();
        }
        case LinMsgColumn::Add:
            return QString("...");
        case LinMsgColumn::Checksum:
        {
            return Utils::Base::formatHexNumber(linMsg->getChecksumData()&0xFF);
        }
        case LinMsgColumn::Comment:
            return linMsg->getComment();
        default:
        {
            break;
        }
        }
        break;
    }
    case Qt::CheckStateRole:
    {
        if(enumCol == LinMsgColumn::Enable)
        {
            return linMsg->isEnable() ? Qt::Checked : Qt::Unchecked;
        }
        if(enumCol == LinMsgColumn::UseUserChecksum)
        {
            return linMsg->isUseUserChecksum() ? Qt::Checked : Qt::Unchecked;
        }
    }
    default:
    {
        break;
    }
    }
    return QVariant();
}

Qt::ItemFlags LinMsgModel::flags(const QModelIndex &index) const
{
    Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    if(!index.isValid()) return flags;
    const int curRow = index.row();
    const int curCol = index.column();
    QString id = index.sibling(curRow,static_cast<int>(LinMsgColumn::Id)).data().toString();
    if(id.isEmpty() && m_linPeriodicMsgs.size()<=curRow)
    {
        flags &= (~Qt::ItemIsEditable);
        return flags;
    }

    switch (LinMsgColumn(curCol))
    {
    case LinMsgColumn::Name:
        flags &= (~Qt::ItemIsEditable);
        break;
    case LinMsgColumn::Enable:
        flags |= (Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);
        break;
    case LinMsgColumn::Add:
        flags &= (~Qt::ItemIsEditable);
        break;
    case LinMsgColumn::UseUserChecksum:
        flags |= (Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);
        break;
    case LinMsgColumn::Checksum:
    {
        if(m_linPeriodicMsgs[index.row()]->isUseUserChecksum())
        {
            flags |= (Qt::ItemIsEnabled | Qt::ItemIsEditable);
        }
        else
        {
            flags &= (~Qt::ItemIsEditable);
        }
        break;
    }
    default:
        flags |= (Qt::ItemIsEnabled | Qt::ItemIsEditable);
        break;
    }
    return flags;
}

bool LinMsgModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if(!index.isValid()) return false;

    const int curRow = index.row();
    const int curCol = index.column();

    if(m_linPeriodicMsgs.size() <= curRow) return false;
    LinPeriodicMessage *linMsg = m_linPeriodicMsgs[curRow];
    const LinMsgColumn enumCol = LinMsgColumn(curCol);
    switch (role)
    {
    case Qt::EditRole:
    {
        switch (enumCol)
        {
        case LinMsgColumn::Id:
        {
            quint8 id = (quint8)value.toString().toInt(nullptr,16);
            linMsg->setId(id);
            emit dataChanged(index,index);
            return true;
        }
        case LinMsgColumn::Channel:
        {
            linMsg->setChnName(value.toString());
            emit dataChanged(index,index);
            return true;
        }
        case LinMsgColumn::DataLen:
        {
            linMsg->setMessageLen(value.toInt());
            emit dataChanged(index,index);
            return true;
        }
        case LinMsgColumn::Delay:
        {
            linMsg->setDelay(value.toInt());
            emit dataChanged(index,index);
            return true;
        }
        case LinMsgColumn::Times:
        {
            linMsg->setTimes(value.toInt());
            emit dataChanged(index,index);
            return true;
        }
        case LinMsgColumn::Bit0:
        case LinMsgColumn::Bit1:
        case LinMsgColumn::Bit2:
        case LinMsgColumn::Bit3:
        case LinMsgColumn::Bit4:
        case LinMsgColumn::Bit5:
        case LinMsgColumn::Bit6:
        case LinMsgColumn::Bit7:
        {
            int idx = curCol - static_cast<int>(LinMsgColumn::Bit0);
            linMsg->setBitData(idx,(quint8)value.toString().toInt(nullptr,16));
            emit dataChanged(index,index);
            return true;
        }
        case LinMsgColumn::Checksum:
        {
            linMsg->setChecksumData((quint8)value.toString().toInt(nullptr,16));
            emit dataChanged(index,index);
            return true;
        }
        case LinMsgColumn::Comment:
        {
            linMsg->setComment(value.toString());
            emit dataChanged(index, index);
            return true;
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
        if(enumCol == LinMsgColumn::Enable)
        {
            bool enable = (value.toInt()==Qt::Checked);
            linMsg->setEnable(enable);
            emit dataChanged(index,index);
            return true;
        }
        if(enumCol == LinMsgColumn::UseUserChecksum)
        {
            bool enable = (value.toInt()==Qt::Checked);
            linMsg->setUseUserChecksum(enable);
            auto &&enableFrame{linMsg->getEnable()};
            linMsg->setEnable(!enableFrame);
            linMsg->setEnable(enableFrame);
            emit dataChanged(index,index);
            return true;
        }
    }
    default:
    {
        break;
    }
    }
    return false;
}

QVariant LinMsgModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if((orientation == Qt::Vertical) && (role == Qt::DisplayRole))
    {
        return (section < m_linPeriodicMsgs.size() ? QString::number(section+1) : "");
    }
    return QAbstractItemModel::headerData(section,orientation,role);
}

void LinMsgModel::addNewRow(int row,bool active)
{
    if(row != m_linPeriodicMsgs.size()) return;

    LinPeriodicMessage *linMsg = new LinPeriodicMessage(m_isMaster,0,m_chnName,false);
    linMsg->setActive(active);
    if(m_linPeriodicMsgs.size()>0)
    {
        LinPeriodicMessage *copyLinMsg{m_linPeriodicMsgs.last()};
        linMsg->setChnName(copyLinMsg->getChnName());
        linMsg->setDelay(copyLinMsg->getDelay());
        linMsg->setTimes(copyLinMsg->getTimes());
        linMsg->setUseUserChecksum(copyLinMsg->isUseUserChecksum());
        linMsg->setChecksumData(copyLinMsg->getChecksumData());
    }
    m_linPeriodicMsgs.append(linMsg);
    emit dataChanged(index(row,0,QModelIndex()),index(row,columnCount()-1,QModelIndex()));
}

void LinMsgModel::copyRow(int row)
{
    if(row<0 || row>=m_linPeriodicMsgs.size()) return;

    beginInsertRows(QModelIndex(),row,row);
    LinPeriodicMessage *lpm = new LinPeriodicMessage(*m_linPeriodicMsgs[row]);
    m_linPeriodicMsgs.insert(row,lpm);
    endInsertRows();
}

QString LinMsgModel::getCurChnName(const QModelIndex &index)
{
    if(!index.isValid()||index.row()>=m_linPeriodicMsgs.size())
        return "";
    return m_linPeriodicMsgs.at(index.row())->getChnName();
}

QString LinMsgModel::getCurMsgName(const QModelIndex &index)
{
    if(!index.isValid()||index.row()>=m_linPeriodicMsgs.size())
        return "";
    auto chnnmae=m_linPeriodicMsgs.at(index.row())->getChnName();
    auto id=m_linPeriodicMsgs.at(index.row())->getId();
    return AppSingleton<DataBaseManager>::instance().getFrameNameByIdVarient(chnnmae,id);
}

void LinMsgModel::refresh()
{
    beginResetModel();
    endResetModel();
}

void LinMsgModel::fillHeaderModel(QStandardItemModel &headerModel)
{
    QList<QStandardItem*> l;
    QStandardItem *rootItem = nullptr;

    rootItem = new QStandardItem(tr("Message Name"));
    headerModel.setItem(0,0,rootItem);

    rootItem = new QStandardItem(tr("Message Parameters"));
    l.clear();
    l.push_back(new QStandardItem(tr("Identifier")));
    rootItem->appendColumn(l);
    l.clear();
    l.push_back(new QStandardItem(tr("Channel")));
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
    l.push_back(new QStandardItem(tr("Delay")));
    rootItem->appendColumn(l);
    l.clear();
    l.push_back(new QStandardItem(tr("Times")));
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
    rootItem = new QStandardItem(tr("Checksum"));
    headerModel.setItem(0,4,rootItem);
    l.clear();
    l.push_back(new QStandardItem(tr("User Defined")));
    rootItem->appendColumn(l);
    l.clear();
    l.push_back(new QStandardItem(tr("Checksum")));
    rootItem->appendColumn(l);

    rootItem = new QStandardItem(tr("Comment"));
    headerModel.setItem(0,5,rootItem);
}
