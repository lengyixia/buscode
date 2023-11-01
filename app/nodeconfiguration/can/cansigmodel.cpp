#include "cansigmodel.h"
#include "periodicmessage.h"
#include <math.h>
#include "inc/DBCHelper.h"
#include "appsingleton.h"

CanSigModel::CanSigModel(const Channel &chn, QList<PeriodicMessage *> &periodicMessages, QObject *parent)
    : QAbstractTableModel(parent)
    , m_channel(chn)
    , m_periodicMessages(periodicMessages)
{
    fillHeaderModel(m_horizontalHeaderModel);
}

int CanSigModel::rowCount(const QModelIndex &parent) const
{
    if(m_activedMsgIdx == -1 || m_periodicMessages.size() <= m_activedMsgIdx) return 0;
    DataBaseManager &obj = AppSingleton<DataBaseManager>::instance();
    auto network = obj.getDbcNetwork(m_channel.name);
    return network ? getDbcSignalRef(network).count() : 0;
}

int CanSigModel::columnCount(const QModelIndex &parent) const
{
    return 5;
}

QVariant CanSigModel::data(const QModelIndex &index, int role) const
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
    DataBaseManager &obj = AppSingleton<DataBaseManager>::instance();
    auto network = obj.getDbcNetwork(m_channel.name);
    if(!network) return QVariant();

    if(m_activedMsgIdx == -1 || m_periodicMessages.size()<=m_activedMsgIdx) return QVariant();
    if (!index.isValid()) return QVariant();

    int row = index.row();
    int col = index.column();

    QMap<QString,Vector::DBC::Signal> sigmap = getDbcSignalRef(network);
    if(sigmap.count() <= row) return QVariant();
    //sigmap.first().name;
    auto it = sigmap.begin() + row;
    switch (role)
    {
        case Qt::TextAlignmentRole:
            return QVariant(Qt::AlignLeft | Qt::AlignVCenter);
        case Qt::DisplayRole:
        {
            switch (CanSigCol(col))
            {
                case CanSigCol::Name:
                {
                    return it->name;
                }
                case CanSigCol::RawValue:
                {
                    double p = 0;
                    it->processAsDouble((uint8_t*)m_periodicMessages.at(m_activedMsgIdx)->getData().data(),p);
                    double r = it->physicalToRawValue(p);
                    return static_cast<quint64>(llround(r));
                }
                case CanSigCol::PhyValue:
                {
                    double p = 0;
                    it->processAsDouble((uint8_t*)m_periodicMessages.at(m_activedMsgIdx)->getData().data(),p);
                    QString s = DBCHelper::getSignalDescriptionValue(&(it.value()),p);
                    if(s.isEmpty()) return p;
                    return s;
                }
                case CanSigCol::Unit:
                {
                    QString unit = it->unit;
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
                case CanSigCol::Commont:
                {
                    QString s = QString("Value Range: %1 ~ %2").arg(it->minimumPhyValue()).arg(it->maximumPhyValue());
                    return s;
                }
                default:
                    break;
            }
            break;
        }
        default:
            break;
    }
    return QVariant();
}

Qt::ItemFlags CanSigModel::flags(const QModelIndex &index) const
{
    if(!index.isValid()) return QAbstractItemModel::flags(index);
    Qt::ItemFlags flag = QAbstractItemModel::flags(index);
    QString s = index.sibling(index.row(), 0).data().toString();
    flag = ((s.isEmpty()) ? (flag & (~Qt::ItemIsEditable)) : (flag | Qt::ItemIsEditable));

    switch (CanSigCol(index.column())) {
        case CanSigCol::Name:
        case CanSigCol::Define:
        case CanSigCol::Unit:
        {
            flag &= (~Qt::ItemIsEditable);
            break;
        }
        case CanSigCol::Enable:
        {
            //flag |= Qt::ItemIsUserCheckable;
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

bool CanSigModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid()) return false;
    DataBaseManager &obj = AppSingleton<DataBaseManager>::instance();
    auto network = obj.getDbcNetwork(m_channel.name);
    if(!network) return false;
    if(m_activedMsgIdx==-1 || m_periodicMessages.count()<=m_activedMsgIdx) return false;

    QMap<QString,Vector::DBC::Signal> sigmap = getDbcSignalRef(obj.getDbcHandle(m_channel.name)->network());
    int row = index.row();
    int col = index.column();
    if(sigmap.count()<=row) return false;

    auto it = sigmap.begin() + row;
    switch (CanSigCol(col))
    {
    case CanSigCol::RawValue:
    {
        bool ok;
        double r = value.toDouble(&ok);
        if(!ok) return false;
        it->encode((uint8_t*)m_periodicMessages.at(m_activedMsgIdx)->getDataRef().data(),r);
        emit dataChanged(index,index);
        return true;
    }
    case CanSigCol::PhyValue:
    {
//        it->m_phyValue = value.toDouble();
//        it->m_rawValue = it->physicalToRawValue(it->m_phyValue);

        //test
        bool ok;
        double p = value.toDouble(&ok);
        if(!ok) return false;
        double r = it->physicalToRawValue(p);
        it->encode((uint8_t*)m_periodicMessages.at(m_activedMsgIdx)->getDataRef().data(),r);
        emit dataChanged(index, index);
        return true;
    }
    default:
        break;
    }
    return false;
}

QVariant CanSigModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if ((orientation == Qt::Vertical) && (role == Qt::DisplayRole)) {
        return (section < m_periodicMessages.size() ? QString::number(section+1) : "");
    }

    return QAbstractItemModel::headerData(section, orientation, role);
}

void CanSigModel::setActivedMsgIdx(int idx)
{
    beginResetModel();
    m_activedMsgIdx = idx;
    endResetModel();
}

void CanSigModel::fillHeaderModel(QStandardItemModel &headerModel)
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
    cell = new QStandardItem(tr("Unit"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    headerModel.setItem(0, 1, rootItem);

    rootItem = new QStandardItem(tr("Comment"));
    headerModel.setItem(0, 2, rootItem);
}

QMap<QString,Vector::DBC::Signal> CanSigModel::getDbcSignalRef(Vector::DBC::Network *network) const
{
    quint32 id = m_periodicMessages.at(m_activedMsgIdx)->getId();
    Vector::DBC::Message *pMessage = network->findMsgByID(id);
    return pMessage ? pMessage->m_signals : QMap<QString,Vector::DBC::Signal>();
}
