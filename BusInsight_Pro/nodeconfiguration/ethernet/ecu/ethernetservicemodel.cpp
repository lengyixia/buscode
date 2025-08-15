#include "ethernetservicemodel.h"

#include "ethernetperiodicmessage.h"
#include "ethernetconfigurationwidget.h"
#include "utils.h"

EthernetServiceModel::EthernetServiceModel(QList<EthernetPeriodicMessage *> &periodicMessages,EthernetConfigurationWidget* pethWindow,QObject *parent)
    : QAbstractTableModel(parent)
    , m_periodicMessages(periodicMessages)
    , p_ethernetWindow(pethWindow)
{
    fillHeaderModel(m_horizontalHeaderModel);
}

int EthernetServiceModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return 256;
}

int EthernetServiceModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return 7;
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
                case EthernetServiceColumn::InstanceName:
                    return msgdata->getInstanceName();
                case EthernetServiceColumn::ServiceId:
                    return msgdata->getServiceId();
                case EthernetServiceColumn::InstanceId:
                    return msgdata->getInstanceId();
                case EthernetServiceColumn::PortNumber:
                    return  msgdata->getPortNumber();
                case EthernetServiceColumn::SdAddress:
                    return msgdata->getSdAddress();
                case EthernetServiceColumn::ProtocolVersion:
                    return msgdata->getProtocolVersion();
                case EthernetServiceColumn::WorkMode:
                {
                    auto workMode = msgdata->getInstanceWorkMode();
                    return workMode == EthernertWorkMode::CLIENT ? "Client" : "Server";
                }
                default:
                    break;
            }
            break;
        }
    }
    return QVariant();
}

bool EthernetServiceModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid())
        return false;
    int row=index.row();
    int col=index.column();
    if(m_periodicMessages.size()<=row) return false;

    EthernetPeriodicMessage *msgdata=m_periodicMessages[row];
    EthernetServiceColumn ethMsgCol=EthernetServiceColumn(col);
    if(ethMsgCol!=EthernetServiceColumn::WorkMode)
        return false;
    if(!p_ethernetWindow)
        return false;
    QString roleStr=value.toString();
    QString fileName=msgdata->getFileName();
    QString instanceName=msgdata->getInstanceName();
    if(roleStr=="Client")
    {
        p_ethernetWindow->switchToClient(fileName,instanceName);
        qDebug()<<"Client";
    }
    else
    {
        p_ethernetWindow->switchToServer(fileName,instanceName);
        qDebug()<<"Server";
    }
    return true;
}

Qt::ItemFlags EthernetServiceModel::flags(const QModelIndex &index) const
{
    if (!index.isValid()) return QAbstractItemModel::flags(index);

    Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    if(EthernetServiceColumn(index.column())==EthernetServiceColumn::WorkMode)
        return flags|Qt::ItemIsEditable;
    return flags & (~Qt::ItemIsEditable);
}

QVariant EthernetServiceModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if ((orientation == Qt::Vertical) && (role == Qt::DisplayRole)) {
        return (section < m_periodicMessages.size() ? QString::number(section+1) : "");
    }

    return QAbstractItemModel::headerData(section, orientation, role);
}

QString EthernetServiceModel::getInstanceName(const QModelIndex &index)
{
    if(!index.isValid()) return "";
    int row = index.row();
    if(row >= m_periodicMessages.size()) return "";
    EthernetPeriodicMessage *msgdata = m_periodicMessages[row];
    if(msgdata == nullptr) return "";
    return msgdata->getInstanceName();
}

QString EthernetServiceModel::getFileName(const QModelIndex &index)
{
    if(!index.isValid()) return "";
    int row = index.row();
    if(row >= m_periodicMessages.size()) return "";
    EthernetPeriodicMessage *msgdata = m_periodicMessages[row];
    if(msgdata == nullptr) return "";
    return msgdata->getFileName();
}

void EthernetServiceModel::addNewRow(int row)
{
    if(row != m_periodicMessages.size()) return;

    EthernetPeriodicMessage *cpm = new EthernetPeriodicMessage;
    m_periodicMessages.append(cpm);
    emit dataChanged(index(row,0,QModelIndex()),index(row,columnCount()-1,QModelIndex()));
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

    rootItem = new QStandardItem(tr("Instance Name"));
    headerModel.setItem(0, 0, rootItem);

    rootItem = new QStandardItem(tr("Instance Parameters"));

    l.clear();
    cell = new QStandardItem(tr("Service Id"));
    l.push_back(cell);
    rootItem->appendColumn(l);

    l.clear();
    cell = new QStandardItem(tr("Instance Id"));
    l.push_back(cell);
    rootItem->appendColumn(l);

    l.clear();
    cell = new QStandardItem(tr("Sd Address"));
    l.push_back(cell);
    rootItem->appendColumn(l);

    l.clear();
    cell = new QStandardItem(tr("Port Number"));
    l.push_back(cell);
    rootItem->appendColumn(l);

    l.clear();
    cell = new QStandardItem(tr("Protocol Version"));
    l.push_back(cell);
    rootItem->appendColumn(l);

    l.clear();
    cell = new QStandardItem(tr("Instance Role"));
    l.push_back(cell);
    rootItem->appendColumn(l);
    headerModel.setItem(0, 1, rootItem);
}
