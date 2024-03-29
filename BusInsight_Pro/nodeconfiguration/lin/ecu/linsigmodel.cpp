#include "linsigmodel.h"
#include "linperiodicmessage.h"
#include "databasemanager.h"

LinSigModel::LinSigModel(const QString &chnName, QList<LinPeriodicMessage *> &linPeriodicMsgs, QObject *parent)
    : QAbstractTableModel(parent)
    , m_chnName(chnName)
    , m_linPeriodicMsgs(linPeriodicMsgs)
{
    fillHeaderModel(m_horizontalHeaderModel);
}

int LinSigModel::rowCount(const QModelIndex &parent) const
{
    if(m_activedMsgIdx == -1 || m_linPeriodicMsgs.size() <= m_activedMsgIdx) return 0;
    quint8 id = m_linPeriodicMsgs.at(m_activedMsgIdx)->getId();
    auto pMessage = AppSingleton<DataBaseManager>::instance().getLdfFrame(m_chnName,id);
    if(!pMessage) return 0;

    return pMessage->mySignals().count();
}

int LinSigModel::columnCount(const QModelIndex &parent) const
{
    return 6;
}

QVariant LinSigModel::data(const QModelIndex &index, int role) const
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

    if(m_activedMsgIdx == -1 || m_linPeriodicMsgs.size()<=m_activedMsgIdx) return QVariant();
    if(!index.isValid()) return QVariant();
    LinPeriodicMessage *linMsg = m_linPeriodicMsgs[m_activedMsgIdx];
    auto pMessage = AppSingleton<DataBaseManager>::instance().getLdfFrame(m_chnName,linMsg->getId());
    if(!pMessage) return QVariant();

    const int curRow = index.row();
    const int curCol = index.column();

    auto mySignals = pMessage->mySignals();
    if(mySignals.count() <= curRow) return QVariant();
    auto ldfSig = (mySignals.begin() + curRow)->signal;
    if(role != Qt::DisplayRole) return QVariant();
    switch (LinSigColumn(curCol))
    {
        case LinSigColumn::Name:
        {
            return ldfSig->name();
        }
        case LinSigColumn::RawValue:
        {
            QByteArray ba = linMsg->getMessage();
            return pMessage->decode((uint8_t*)ba.data(),ldfSig->name());
        }
        case LinSigColumn::PhyValue:
        {
            QByteArray ba = linMsg->getMessage();
            uint64_t rawValue = pMessage->decode((uint8_t*)ba.data(),ldfSig->name());
            return ldfSig->rawToPhysicalValue(rawValue);
        }
        case LinSigColumn::SymbolicValue:
        {
            QByteArray ba = linMsg->getMessage();
            uint64_t rawValue = pMessage->decode((uint8_t*)ba.data(),ldfSig->name());
            QString s;
            ldfSig->getValueDescription(rawValue,s);
            return s.isEmpty() ? "-" : s;
        }
        case LinSigColumn::Unit:
        {
            QString unit = ldfSig->getUnit();
            if(unit.size() == 3) {
                QChar *p = unit.data();
                if((!((p[0] >='a' && p[0] <= 'z') || (p[0] >='A' && p[0] <= 'Z'))) &&
                        (!((p[1] >='a' && p[1] <= 'z') || (p[1] >='A' && p[1] <= 'Z')))) {

                    if(p[2] == 'C')
                        return ("°C");
                    else if(p[2] == 'F')
                        return ("°F");
                }
            }
            return unit;
        }
        case LinSigColumn::Comment:
        {
            QString s = QString("Value Range: %1 ~ %2").arg(ldfSig->minimumPhyValue()).arg(ldfSig->maximumPhyValue());
            return s;
        }
        default:
        {
            break;
        }
    }
    return QVariant();
}

Qt::ItemFlags LinSigModel::flags(const QModelIndex &index) const
{
    if(!index.isValid()) return QAbstractItemModel::flags(index);
    Qt::ItemFlags flag = QAbstractItemModel::flags(index);
    QString s = index.sibling(index.row(), 0).data().toString();
    flag = ((s.isEmpty()) ? (flag & (~Qt::ItemIsEditable)) : (flag | Qt::ItemIsEditable));

    switch (LinSigColumn(index.column())) {
        case LinSigColumn::Name:
        case LinSigColumn::Unit:
        case LinSigColumn::Comment:
        {
            flag &= (~Qt::ItemIsEditable);
            break;
        }
        default:
        {
            break;
        }
    }
    return flag;
}

bool LinSigModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if(m_activedMsgIdx == -1 || m_linPeriodicMsgs.size()<=m_activedMsgIdx) return false;
    if(!index.isValid()) return false;
    LinPeriodicMessage *linMsg = m_linPeriodicMsgs[m_activedMsgIdx];
    auto pMessage = AppSingleton<DataBaseManager>::instance().getLdfFrame(m_chnName,linMsg->getId());
    if(!pMessage) return false;

    const int curRow = index.row();
    const int curCol = index.column();

    auto mySignals = pMessage->mySignals();
    if(mySignals.count() <= curRow) return false;
    auto ldfSig = (mySignals.begin() + curRow)->signal;
    switch (LinSigColumn(curCol))
    {
        case LinSigColumn::RawValue:
        {
            bool ok;
            double r = value.toDouble(&ok);
            if(!ok) return false;
            QByteArray ba = linMsg->getMessage();
            pMessage->encode((uint8_t*)ba.data(),r,ldfSig->name());
            linMsg->setMessage(ba);
            emit dataChanged(index,index);
            return true;
        }
        case LinSigColumn::PhyValue:
        {
            bool ok;
            double p = value.toDouble(&ok);
            if(!ok) return false;
            double r = ldfSig->physicalToRawValue(p);
            QByteArray ba = linMsg->getMessage();
            pMessage->encode((uint8_t*)ba.data(),r,ldfSig->name());
            linMsg->setMessage(ba);
            emit dataChanged(index,index);
            return true;
        }
        case LinSigColumn::SymbolicValue:
        {
            quint64 r = 0;
            if(ldfSig->getRawValueByDescription(r,value.toString()))
            {
                QByteArray ba = linMsg->getMessage();
                pMessage->encode((uint8_t*)ba.data(),r,ldfSig->name());
                linMsg->setMessage(ba);
                emit dataChanged(index,index);
                return true;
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

QVariant LinSigModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if ((orientation == Qt::Vertical) && (role == Qt::DisplayRole)) {
        return (section < rowCount() ? QString::number(section+1) : "");
    }
    return QAbstractItemModel::headerData(section, orientation, role);
}

void LinSigModel::setActivedMsgIdx(int idx)
{
    beginResetModel();
    m_activedMsgIdx = idx;
    endResetModel();
}

int LinSigModel::getActivedMsgIdx() const
{
    return m_activedMsgIdx;
}

int LinSigModel::getCurrentIdxBySigName(const QString &sigName)
{
    quint8 id = m_linPeriodicMsgs.at(m_activedMsgIdx)->getId();
    auto frame = AppSingleton<DataBaseManager>::instance().getLdfFrame(m_chnName,id);
    if(!frame) return -1;
    auto sigMap = frame->mySignals();
    int idx = 0;
    for(auto it = sigMap.cbegin();it!=sigMap.cend();++it)
    {
        if(it->signal->name() == sigName)
        {
            return idx;
        }
        ++idx;
    }
    return -1;
}

void LinSigModel::fillHeaderModel(QStandardItemModel &headerModel)
{
    QStandardItem *rootItem, *cell;
    QList<QStandardItem *> l;

    rootItem = new QStandardItem(tr("Signal Name"));
    headerModel.setItem(0, 0, rootItem);

    rootItem = new QStandardItem(tr("Signal Parameters"));
    l.clear();
    cell = new QStandardItem(tr("Raw Value"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    l.clear();
    cell = new QStandardItem(tr("Phy Value"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    l.clear();
    cell = new QStandardItem(tr("Symbolic Value"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    l.clear();
    cell = new QStandardItem(tr("Unit"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    headerModel.setItem(0, 1, rootItem);
    rootItem = new QStandardItem(tr("Comment"));
    headerModel.setItem(0, 2, rootItem);
}
