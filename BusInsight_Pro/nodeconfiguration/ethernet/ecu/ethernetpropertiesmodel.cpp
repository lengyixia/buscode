#include "ethernetpropertiesmodel.h"
#include "ethernetperiodicmessage.h"

EthernetPropertiesModel::EthernetPropertiesModel(const Channel &chn, QList<EthernetPeriodicMessage *> &periodicMessages, QObject *parent)
    : QAbstractTableModel(parent)
    , m_channel(chn)
    , m_periodicMessages(periodicMessages)
{
    fillHeaderModel(m_horizontalHeaderModel);
}

int EthernetPropertiesModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    if(m_activedMsgIdx == -1 || m_activedMsgIdx >= m_periodicMessages.size()) return 0;
    // 通过SDK获取某通道的某个Service的Properties
    bool hasProperties = false;
    return hasProperties ? 6 : 0;
}

int EthernetPropertiesModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return 8;
}

QVariant EthernetPropertiesModel::data(const QModelIndex &index, int role) const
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
    // 根据channel名字获取network实例，如果获取失败，返回QVariant()  待添加
    if(m_activedMsgIdx == -1 || m_periodicMessages.size()<=m_activedMsgIdx) return QVariant();
    if (!index.isValid()) return QVariant();
    int row = index.row();
    int col = index.column();
    // 获取某一个service下的properties，如果当前行数大于等于properties的个数就返回QVariant()
    switch (role)
    {
    case Qt::DisplayRole:
    {
        switch (EthernetPropertiesColumn(col))
        {
        case EthernetPropertiesColumn::Name:
        {
            return QString();
        }
        case EthernetPropertiesColumn::RawValue:
        {
            return QString();
        }
        case EthernetPropertiesColumn::PhyValue:
        {
            return QString();
        }
        case EthernetPropertiesColumn::PhyDescription:
        {
            return QString();
        }
        case EthernetPropertiesColumn::Unit:
        {
            return QString();
        }
        case EthernetPropertiesColumn::Comment:
        {
            return QString();
        }
        default:
        {
            return QVariant();
        }
        }
    }
    case Qt::CheckStateRole:
    {
        switch (EthernetPropertiesColumn(col))
        {
        case EthernetPropertiesColumn::Setter:
        {
            return true;
        }
        case EthernetPropertiesColumn::Getter:
        {
            return true;
        }
        case EthernetPropertiesColumn::Event:
        {
            return true;
        }
        default:
            return false;
        }
    }
    }
    return QVariant();
}

Qt::ItemFlags EthernetPropertiesModel::flags(const QModelIndex &index) const
{
    if(!index.isValid()) return QAbstractItemModel::flags(index);
    Qt::ItemFlags flag = QAbstractItemModel::flags(index);
    QString s = index.sibling(index.row(), 0).data().toString();
    flag = ((s.isEmpty()) ? (flag & (~Qt::ItemIsEditable)) : (flag | Qt::ItemIsEditable));
    switch (EthernetPropertiesColumn(index.column()))
    {
        case EthernetPropertiesColumn::Name:
        case EthernetPropertiesColumn::Unit:
        case EthernetPropertiesColumn::Comment:
        {
            flag &= (~Qt::ItemIsEditable);
            break;
        }
        case EthernetPropertiesColumn::PhyValue:
        {
            flag |= Qt::ItemIsEditable;
            break;
        }
        case EthernetPropertiesColumn::Setter:
        case EthernetPropertiesColumn::Getter:
        case EthernetPropertiesColumn::Event:
        {
            flag &= (~Qt::ItemIsEditable);
            flag |= Qt::ItemIsUserCheckable;
        }
        default:
        {
            break;
        }
    }
    return flag;
}

bool EthernetPropertiesModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid()) return false;
    // 从SDK中获取ArxmlNetWork，如果nullptr则return false
    if(m_activedMsgIdx==-1 || m_periodicMessages.count()<=m_activedMsgIdx) return false;
    // 获取一个通道一个Service的所有Peoperties
    QMap<QString, QString> propertyMap;
    int row = index.row();
    int col = index.column();
    if(propertyMap.count() <= row) return false;

}

QVariant EthernetPropertiesModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if ((orientation == Qt::Vertical) && (role == Qt::DisplayRole))
    {
        return (section < rowCount() ? QString::number(section+1) : "");
    }

    return QAbstractItemModel::headerData(section, orientation, role);
}

void EthernetPropertiesModel::setActivedMsgIdx(int idx)
{
    beginResetModel();
    m_activedMsgIdx = idx;
    endResetModel();
}

int EthernetPropertiesModel::getActivedMsgIdx() const
{
    return m_activedMsgIdx;
}

int EthernetPropertiesModel::getCurrentIdxBySigName(const QString &sigName)
{
    return 0;
}

void EthernetPropertiesModel::setChannel(const Channel &ch)
{
    m_channel=ch;
}

void EthernetPropertiesModel::fillHeaderModel(QStandardItemModel &headerModel)
{
    QStandardItem *rootItem, *cell;
    QList<QStandardItem *> l;

    rootItem = new QStandardItem(tr("Property Name"));
    headerModel.setItem(0, 0, rootItem);

    rootItem = new QStandardItem(tr("Property Parameters"));
    l.clear();
    cell = new QStandardItem(tr("Raw Value"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    l.clear();

    cell = new QStandardItem(tr("Phy Value"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    l.clear();

    cell = new QStandardItem(tr("Phy Value Description"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    l.clear();
    cell = new QStandardItem(tr("Unit"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    l.clear();
    cell = new QStandardItem(tr("Setter"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    l.clear();
    cell = new QStandardItem(tr("Getter"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    l.clear();
    cell = new QStandardItem(tr("Event"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    headerModel.setItem(0, 1, rootItem);

    rootItem = new QStandardItem(tr("Comment"));
    headerModel.setItem(0, 2, rootItem);
}
