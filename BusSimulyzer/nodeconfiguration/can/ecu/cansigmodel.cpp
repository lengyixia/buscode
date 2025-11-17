#include "cansigmodel.h"
#include "canperiodicmessage.h"
#include <math.h>
#include "DBCHelper.h"
#include "appsingleton.h"
#include "databasemanager.h"
#include "lasaLog.h"
#include "autosararxmllib.h"
#include "AutosarArxmlHandle.h"

CanSigModel::CanSigModel(const Channel &chn, QList<CanPeriodicMessage*> &periodicMessages, QObject *parent)
    : QAbstractTableModel(parent)
    , m_channel(chn)
    , m_periodicMessages(periodicMessages)
{
    fillHeaderModel(m_horizontalHeaderModel);
}

int CanSigModel::rowCount(const QModelIndex &parent) const
{
    if(m_activedMsgIdx == -1 || m_periodicMessages.size() <= m_activedMsgIdx) return 0;
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::CanChannel,m_periodicMessages[m_activedMsgIdx]->getChnName()));
    if(isArxml)
    {
        int count=0;
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(m_periodicMessages[m_activedMsgIdx]->getChnName());
        if(AutosarArxmlHandle)
        {
            auto canFrame=AutosarArxmlHandle->getCanFrameById(m_periodicMessages[m_activedMsgIdx]->getId());
            if(canFrame)
            {
                auto containedPdus=canFrame->containPdus;
                AutosarPduPtr objPdu=nullptr;
                for(const auto &pdu:containedPdus)
                {
                    count+=pdu->containSignals.size();
                }
            }
        }
        return count;
    }
    else
    {
        DataBaseManager &obj = AppSingleton<DataBaseManager>::instance();
        auto network = obj.getDbcNetwork(m_channel.name);
        return network ? getDbcSignalMap(network).count() : 0;
    }
    return 0;
}

int CanSigModel::columnCount(const QModelIndex &parent) const
{
    return 6;
}

QVariant CanSigModel::data(const QModelIndex &index, int role) const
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

    DataBaseManager &obj = AppSingleton<DataBaseManager>::instance();

    if(m_activedMsgIdx == -1 || m_periodicMessages.size()<=m_activedMsgIdx) return QVariant();
    if (!index.isValid()) return QVariant();

    int row = index.row();
    int col = index.column();

    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::CanChannel,m_periodicMessages[m_activedMsgIdx]->getChnName()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(m_periodicMessages[m_activedMsgIdx]->getChnName());
        auto canFrame=AutosarArxmlHandle->getCanFrameById(m_periodicMessages[m_activedMsgIdx]->getId());
        if(canFrame)
        {
            auto containedPdus=canFrame->containPdus;
            AutosarSignalPtr objSignal=nullptr;
            int count=0;
            for(const auto &pdu:containedPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    if(count==index.row())
                        objSignal=signal;
                    count++;
                }
            }
            if(!objSignal)
                return QVariant();
            switch (role)
            {
                case Qt::DisplayRole:
                {
                    switch (CanSigColumn(col))
                    {
                        case CanSigColumn::Name:
                        {
                            return objSignal->name.data();
                        }
                        case CanSigColumn::RawValue:
                        {
                            double p = 0;
                            auto pduPtr=objSignal->belongPdu.lock();
                            if(pduPtr)
                            {
                                auto tmpData=pduPtr->decodeDataFromFrameData(std::vector<uint8_t>(m_periodicMessages.at(m_activedMsgIdx)->getMessageRef().data(),m_periodicMessages.at(m_activedMsgIdx)->getMessageRef().data()+m_periodicMessages.at(m_activedMsgIdx)->getMessageRef().size()));
                                p=objSignal->decodeRawFromPduData(tmpData.data(),tmpData.size());
                            }
                            return static_cast<quint64>(llround(p));
                        }
                        case CanSigColumn::PhyValue:
                        {
                            double p = 0;
                            auto pduPtr=objSignal->belongPdu.lock();
                            if(pduPtr)
                            {
                                auto tmpData=pduPtr->decodeDataFromFrameData(std::vector<uint8_t>(m_periodicMessages.at(m_activedMsgIdx)->getMessageRef().data(),m_periodicMessages.at(m_activedMsgIdx)->getMessageRef().data()+m_periodicMessages.at(m_activedMsgIdx)->getMessageRef().size()));
                                p=objSignal->decodeRawFromPduData(tmpData.data(),tmpData.size());
                                p=objSignal->convertRawToPhysical(p);
                            }
                            return p;
                        }
                        case CanSigColumn::PhyDescription:
                        {
                            double p = 0;
                            auto pduPtr=objSignal->belongPdu.lock();
                            if(pduPtr)
                            {
                                auto tmpData=pduPtr->decodeDataFromFrameData(std::vector<uint8_t>(m_periodicMessages.at(m_activedMsgIdx)->getMessageRef().data(),m_periodicMessages.at(m_activedMsgIdx)->getMessageRef().data()+m_periodicMessages.at(m_activedMsgIdx)->getMessageRef().size()));
                                p=objSignal->decodeRawFromPduData(tmpData.data(),tmpData.size());
                                p=objSignal->convertRawToPhysical(p);
                            }
                            QString s = objSignal->getSignalDescriptionValue(p).data();
                            if(s.isEmpty()) return p;
                            return QString("[")+QString::number(p)+QString("]")+s;
                        }
                        case CanSigColumn::Unit:
                        {
                            return objSignal->getUnit().data();
                        }
                        case CanSigColumn::Comment:
                        {
                            QString s = QString("Value Range: %1 ~ %2").arg(objSignal->minimumPhyValue()).arg(objSignal->maximumPhyValue());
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
        }
    }
    else
    {
        auto network = obj.getDbcNetwork(m_channel.name);
        if(!network) return QVariant();
        QMap<QString,Vector::DBC::PSignal> sigmap = getDbcSignalMap(network);
        if(sigmap.count() <= row) return QVariant();
        //sigmap.first().name;
        auto it = sigmap.begin() + row;
        switch (role)
        {
            case Qt::DisplayRole:
            {
                switch (CanSigColumn(col))
                {
                    case CanSigColumn::Name:
                    {
                        return it.value()->name;
                    }
                    case CanSigColumn::RawValue:
                    {
                        double p = 0;
                        it.value()->processAsDouble((uint8_t*)m_periodicMessages.at(m_activedMsgIdx)->getMessageRef().data(),p);
                        double r = it.value()->physicalToRawValue(p);
                        return static_cast<quint64>(llround(r));
                    }
                    case CanSigColumn::PhyValue:
                    {
                        double p = 0;
                        it.value()->processAsDouble((uint8_t*)m_periodicMessages.at(m_activedMsgIdx)->getMessageRef().data(),p);
                        return p;
                    }
                    case CanSigColumn::PhyDescription:
                    {
                        double p = 0;
                        it.value()->processAsDouble((uint8_t*)m_periodicMessages.at(m_activedMsgIdx)->getMessageRef().data(),p);
                        quint32 r = static_cast<quint64>(llround(it.value()->physicalToRawValue(p)));
                        QString s = DBCHelper::getSignalDescriptionValue(it.value().get(),r);
                        if(s.isEmpty()) return p;
                        return QString("[")+QString::number(r)+QString("]")+s;
                    }
                    case CanSigColumn::Unit:
                    {
                        QString unit = it.value()->unit;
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
                    case CanSigColumn::Comment:
                    {
                        QString s = QString("Value Range: %1 ~ %2").arg(it.value()->minimumPhyValue()).arg(it.value()->maximumPhyValue());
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
    }

    return QVariant();
}

Qt::ItemFlags CanSigModel::flags(const QModelIndex &index) const
{
    if(!index.isValid()) return QAbstractItemModel::flags(index);
    Qt::ItemFlags flag = QAbstractItemModel::flags(index);
    QString s = index.sibling(index.row(), 0).data().toString();
    flag = ((s.isEmpty()) ? (flag & (~Qt::ItemIsEditable)) : (flag | Qt::ItemIsEditable));

    switch (CanSigColumn(index.column())) {
        case CanSigColumn::Name:
        case CanSigColumn::Unit:
        case CanSigColumn::Comment:
        {
            flag &= (~Qt::ItemIsEditable);
            break;
        }
        case CanSigColumn::PhyValue:
        {
            flag |= Qt::ItemIsEditable;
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

    if(m_activedMsgIdx==-1 || m_periodicMessages.count()<=m_activedMsgIdx) return false;

    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::CanChannel,m_periodicMessages[m_activedMsgIdx]->getChnName()));
    auto message=m_periodicMessages[m_activedMsgIdx];
    if(isArxml)
    {
        auto AutosarArxmlHandle=obj.getCanAutosarArxmlHandle(message->getChnName());
        if(!AutosarArxmlHandle)
            return false;
        AutosarSignalPtr objSignal=nullptr;
        auto frame=AutosarArxmlHandle->getCanFrameById(message->getId());
        if(!frame)
            return false;
        int count=0;
        for(const auto &pdu:frame->containPdus)
        {
            for(const auto &signal:pdu->containSignals)
            {
                if(count==index.row())
                    objSignal=signal;
                count++;
            }
        }
        if(!objSignal)
            return false;
        int col = index.column();
        switch (CanSigColumn(col))
        {
        case CanSigColumn::RawValue:
        {
            bool ok;
            double r = value.toDouble(&ok);
            if(!ok)
            {
                return false;
            }
            auto pduPtr=objSignal->belongPdu.lock();
            if(!pduPtr)
                return false;
            auto &bjFrame=m_periodicMessages.at(m_activedMsgIdx)->getMessageRef();
            auto tmpData=pduPtr->decodeDataFromFrameData(std::vector<uint8_t>(bjFrame.data(),bjFrame.data()+bjFrame.size()));
            objSignal->encodeRawToPduData(tmpData.data(),tmpData.size(),r);
            pduPtr->encodeDataToFrameData(tmpData,(uint8_t*)bjFrame.data(),bjFrame.size());
            emit dataChanged(index,index);
            return true;
        }
        case CanSigColumn::PhyValue:
        case CanSigColumn::PhyDescription:
        {
            bool ok = false;
            double valueNum = value.toDouble(&ok);
            if(!ok) return false;
            auto pduPtr=objSignal->belongPdu.lock();
            if(!pduPtr)
                return false;
            double rawValue = 0;
            auto &bjFrame=m_periodicMessages.at(m_activedMsgIdx)->getMessageRef();
            rawValue = objSignal->convertPhysicalToRaw(valueNum);
            auto tmpData=pduPtr->decodeDataFromFrameData(std::vector<uint8_t>(bjFrame.data(),bjFrame.data()+bjFrame.size()));
            objSignal->encodeRawToPduData(tmpData.data(),tmpData.size(),rawValue);
            pduPtr->encodeDataToFrameData(tmpData,(uint8_t*)bjFrame.data(),bjFrame.size());
            emit dataChanged(index, index);
            return true;
        }
        default:
            break;
        }
    }
    else
    {
        auto network = obj.getDbcNetwork(m_channel.name);
        if(!network) return false;
        QMap<QString,Vector::DBC::PSignal> sigmap = getDbcSignalMap(network);
        int row = index.row();
        int col = index.column();
        if(sigmap.count()<=row) return false;

        auto it = sigmap.begin() + row;
        switch (CanSigColumn(col))
        {
        case CanSigColumn::RawValue:
        {
            bool ok;
            double r = value.toDouble(&ok);
            if(!ok)
            {
                return false;
            }
            it.value()->encode((uint8_t*)m_periodicMessages.at(m_activedMsgIdx)->getMessageRef().data(),r);
            emit dataChanged(index,index);
            return true;
        }
        case CanSigColumn::PhyValue:
        case CanSigColumn::PhyDescription:
        {
            bool ok = false;
            double valueNum = value.toDouble(&ok);
            if(!ok) return false;
            double rawValue = 0;
            rawValue = it.value()->physicalToRawValue(valueNum);
            it.value()->encode((uint8_t*)m_periodicMessages.at(m_activedMsgIdx)->getMessageRef().data(),rawValue);
            emit dataChanged(index, index);
            return true;
        }
        default:
            break;
        }
    }
    return false;
}

QVariant CanSigModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if ((orientation == Qt::Vertical) && (role == Qt::DisplayRole)) {
        return (section < rowCount() ? QString::number(section+1) : "");
    }

    return QAbstractItemModel::headerData(section, orientation, role);
}

void CanSigModel::setActivedMsgIdx(int idx)
{
    beginResetModel();
    m_activedMsgIdx = idx;
    endResetModel();
}

int CanSigModel::getActivedMsgIdx() const
{
    return m_activedMsgIdx;
}

int CanSigModel::getCurrentIdxBySigName(const QString &sigName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(m_channel.name);
    if(!network) return -1;

    auto sigMap = getDbcSignalMap(network);
    int i = 0;
    for(auto it = sigMap.cbegin();it!=sigMap.cend();++it,++i)
    {
        if(it.key()==sigName)
        {
            return i;
            break;
        }
    }
    return -1;
}

void CanSigModel::setChannel(const Channel &ch)
{
    m_channel=ch;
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

    cell = new QStandardItem(tr("Phy Value Description"));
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

QMap<QString,Vector::DBC::PSignal> CanSigModel::getDbcSignalMap(Vector::DBC::Network *network) const
{
    quint32 id = m_periodicMessages.at(m_activedMsgIdx)->getId();
    Vector::DBC::Message *pMessage = network->findMsgByID(id);
    return pMessage ? pMessage->m_signals : QMap<QString,Vector::DBC::PSignal>();
}
