#include "fxrsigmodel.h"
#include "fxrperiodicmessage.h"
#include "databasemanager.h"

#include "arxmllib.h"
#include "arxmlhandle.h"

FxrSigModel::FxrSigModel(const QString &chnName, QList<FxrPeriodicMessage *> &fxrPeriodicMsgs, QObject *parent)
    : QAbstractTableModel(parent)
    , m_activedMsgIdx(-1)
    , m_chnName(chnName)
    , m_fxrPeriodicMsgs(fxrPeriodicMsgs)
{
    fillHeaderModel(m_horizontalHeaderModel);
}

int FxrSigModel::rowCount(const QModelIndex &parent) const
{
    if(m_activedMsgIdx == -1 || m_fxrPeriodicMsgs.size() <= m_activedMsgIdx) return 0;
    FxrPeriodicMessage *msg = m_fxrPeriodicMsgs[m_activedMsgIdx];
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::FxrChannel,msg->getChnName()));
    if(isArxml)
    {
        auto arxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayArxmlHandle(msg->getChnName());
        if(arxmlHandle)
        {
            auto fbFrame=arxmlHandle->getFbFrame(msg->getId(),msg->getOffset(),msg->getRepetition());
            if(fbFrame)
            {
                int count=0;
                for(const auto &pdu:fbFrame->containPdus)
                {
                    count+=pdu->containSignals.size();
                }
                return count;
            }
        }
    }
    else
    {
        FibexFrameKey key(msg->getId(),msg->getOffset(),msg->getRepetition());
        auto fbFrame = AppSingleton<DataBaseManager>::instance().getFbFrame(m_chnName,key);
        if(!fbFrame) return 0;

        return fbFrame->m_signals.count();
    }
    return 0;
}

int FxrSigModel::columnCount(const QModelIndex &parent) const
{
    return 6;
}

QVariant FxrSigModel::data(const QModelIndex &index, int role) const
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
    if(role != Qt::DisplayRole) return QVariant();

    if(m_activedMsgIdx == -1 || m_fxrPeriodicMsgs.size()<=m_activedMsgIdx) return QVariant();
    if(!index.isValid()) return QVariant();
    const int curRow = index.row();
    const int curCol = index.column();
    FxrPeriodicMessage *msg = m_fxrPeriodicMsgs[m_activedMsgIdx];
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::FxrChannel,msg->getChnName()));
    if(isArxml)
    {
        auto arxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayArxmlHandle(msg->getChnName());
        if(arxmlHandle)
        {
            auto fbFrame=arxmlHandle->getFbFrame(msg->getId(),msg->getOffset(),msg->getRepetition());
            AutosarSignalPtr objSignal=nullptr;
            if(fbFrame)
            {
                int count=0;
                for(const auto &pdu:fbFrame->containPdus)
                {
                    for(const auto &signal:pdu->containSignals)
                    {
                        if(index.row()==count)
                        {
                            objSignal=signal;
                            break;
                        }
                        count++;
                    }
                }
            }
            if(!objSignal)
                return QVariant();
            switch (FxrSigColumn(curCol))
            {
                case FxrSigColumn::Name:
                {
                    return objSignal->name.data();
                    break;
                }
                case FxrSigColumn::RawValue:
                {
                auto pduPtr=objSignal->belongPdu.lock();
                if(pduPtr)
                {
                    auto tmpByteArray=msg->getMessage();
                    std::vector<uint8_t> tmpData=pduPtr->decodeDataFromFrameData(std::vector<uint8_t>(tmpByteArray.data(),tmpByteArray.data()+tmpByteArray.size()));
                    return objSignal->decodeRawFromPduData(tmpData.data(),tmpData.size());
                }
                break;
                }
                case FxrSigColumn::PhyValue:
                {
                auto pduPtr=objSignal->belongPdu.lock();
                if(pduPtr)
                {
                    auto tmpByteArray=msg->getMessage();
                    std::vector<uint8_t> tmpData=pduPtr->decodeDataFromFrameData(std::vector<uint8_t>(tmpByteArray.data(),tmpByteArray.data()+tmpByteArray.size()));
                    return objSignal->convertRawToPhysical(objSignal->decodeRawFromPduData(tmpData.data(),tmpData.size()));
                }
                break;
                }
                case FxrSigColumn::PhyDescription:
                {
                auto pduPtr=objSignal->belongPdu.lock();
                qDebug()<<"aaaaaaaaaa";
                if(pduPtr)
                {
                    qDebug()<<"bbbbbbbbb";
                    auto tmpByteArray=msg->getMessage();
                    std::vector<uint8_t> tmpData=pduPtr->decodeDataFromFrameData(std::vector<uint8_t>(tmpByteArray.data(),tmpByteArray.data()+tmpByteArray.size()));
                    qint64 rawValue = objSignal->decodeRawFromPduData(tmpData.data(),tmpData.size());
                    QString description = objSignal->getSignalDescriptionValue(rawValue).data();
                    qDebug()<<"ccccccccc";
                    if(description.isEmpty())
                    {
                        return objSignal->convertRawToPhysical(rawValue);
                    }
                    else
                    {
                        return QString("[")+QString::number(rawValue)+QString("]")+description;
                    }
                }
                    break;
                }
                case FxrSigColumn::Unit:
                {
                    QString unit = objSignal->getUnit().data();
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
                    if(unit.isEmpty())
                        return "-";
                    return unit;
                    break;
                }
                case FxrSigColumn::Comment:
                {
                    QString s = QString("Value Range: %1 ~ %2").arg(objSignal->minimumPhyValue()).arg(objSignal->maximumPhyValue());
                    return s;
                    break;
                }
                default:
                {
                    break;
                }
            }
        }
    }
    else
    {
        FibexFrameKey key(msg->getId(),msg->getOffset(),msg->getRepetition());
        auto fbFrame = AppSingleton<DataBaseManager>::instance().getFbFrame(m_chnName,key);
        if(!fbFrame) return QVariant();

        if(fbFrame->m_signals.size()<=curRow) return QVariant();
        auto values = fbFrame->m_signals.values();
        std::sort(values.begin(),values.end(),[](ASAM::FIBEX::FBSignal *lhs,ASAM::FIBEX::FBSignal *rhs){
            return lhs->name() < rhs->name();
        });
        auto fbSig = values[curRow];

        switch (FxrSigColumn(curCol))
        {
            case FxrSigColumn::Name:
            {
                return fbSig->name();
                break;
            }
            case FxrSigColumn::RawValue:
            {
                return fbSig->decode((uint8_t*)msg->getMessage().data());
                break;
            }
            case FxrSigColumn::PhyValue:
            {
                return fbSig->decode((uint8_t*)msg->getMessage().data());
                break;
            }
            case FxrSigColumn::PhyDescription:
            {
                qint64 rawValue = fbSig->decode((uint8_t*)msg->getMessage().data());
                QString description = fbSig->getValueDescriptionText(rawValue);
                if(description.isEmpty())
                {
                    return fbSig->rawToPhysicalValue(rawValue);
                }
                else
                {
                    return QString("[")+QString::number(rawValue)+QString("]")+description;
                }
                break;
            }
            case FxrSigColumn::Unit:
            {
                QString unit = fbSig->m_unit;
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
                break;
            }
            case FxrSigColumn::Comment:
            {
                QString s = QString("Value Range: %1 ~ %2").arg(fbSig->minimumPhyValue()).arg(fbSig->maximumPhyValue());
                return s;
                break;
            }
            default:
            {
                break;
            }
        }
    }

    return QVariant();
}

Qt::ItemFlags FxrSigModel::flags(const QModelIndex &index) const
{
    if(!index.isValid()) return QAbstractItemModel::flags(index);
    Qt::ItemFlags flag = QAbstractItemModel::flags(index);
    QString s = index.sibling(index.row(), 0).data().toString();
    flag = ((s.isEmpty()) ? (flag & (~Qt::ItemIsEditable)) : (flag | Qt::ItemIsEditable));

    switch (FxrSigColumn(index.column())) {
        case FxrSigColumn::Name:
        case FxrSigColumn::Unit:
        case FxrSigColumn::Comment:
        {
            flag &= (~Qt::ItemIsEditable);
            break;
        }
        case FxrSigColumn::PhyValue:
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

bool FxrSigModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid()) return false;
    if(m_activedMsgIdx<0 || m_activedMsgIdx>=m_fxrPeriodicMsgs.size()) return false;
    FxrPeriodicMessage *fpm = m_fxrPeriodicMsgs[m_activedMsgIdx];
    const int curRow = index.row();
    const int curCol = index.column();
    QString chnName = fpm->getChnName();
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::FxrChannel,fpm->getChnName()));
    if(isArxml)
    {
        auto arxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayArxmlHandle(chnName);

        if(!arxmlHandle)
            return false;
        auto fbFrame=arxmlHandle->getFbFrame(fpm->getId(),fpm->getOffset(),fpm->getRepetition());
        if(!fbFrame)
            return false;
        int count=0;
        AutosarSignalPtr objSignal=nullptr;
        for(const auto &pdu:fbFrame->containPdus)
        {
            for(const auto &signal:pdu->containSignals)
            {
                if(count==curRow)
                {
                    objSignal=signal;
                    break;
                }
                count++;
            }
        }
        if(!objSignal)
            return false;
        switch (FxrSigColumn(curCol))
        {
            case FxrSigColumn::RawValue:
            {
                bool ok;
                double r = value.toDouble(&ok);
                if(!ok) return false;
                QByteArray ba = fpm->getMessage();
                auto pduPtr=objSignal->belongPdu.lock();
                if(pduPtr)
                {
                    std::vector<uint8_t> tmpData=pduPtr->decodeDataFromFrameData(std::vector<uint8_t>(ba.data(),ba.data()+ba.size()));
                    objSignal->encodeRawToPduData(tmpData.data(),tmpData.size(),r);
                    pduPtr->encodeDataToFrameData(tmpData,(uint8_t*)ba.data(),ba.size());
                }
                fpm->setMessage(ba);
                emit dataChanged(index, index);
                return true;
                break;
            }
            case FxrSigColumn::PhyValue:
            {
                bool ok;
                double r = value.toDouble(&ok);
                if(!ok) return false;
                double rawValue = objSignal->convertPhysicalToRaw(r);

                QByteArray ba = fpm->getMessage();
                auto pduPtr=objSignal->belongPdu.lock();
                if(pduPtr)
                {
                    std::vector<uint8_t> tmpData=pduPtr->decodeDataFromFrameData(std::vector<uint8_t>(ba.data(),ba.data()+ba.size()));
                    objSignal->encodeRawToPduData((uint8_t*)tmpData.data(),tmpData.size(),rawValue);
                    pduPtr->encodeDataToFrameData(tmpData,(uint8_t *)ba.data(),ba.size());
                }
                fpm->setMessage(ba);
                emit dataChanged(index, index);
                return true;
                break;
            }
                case FxrSigColumn::PhyDescription:
                {
                    bool ok;
                    double r = value.toDouble(&ok);
                    if(!ok) return false;
                    double rawValue = objSignal->convertPhysicalToRaw(r);

                    QByteArray ba = fpm->getMessage();
                    auto pduPtr=objSignal->belongPdu.lock();
                    if(pduPtr)
                    {
                        std::vector<uint8_t> tmpData=pduPtr->decodeDataFromFrameData(std::vector<uint8_t>(ba.data(),ba.data()+ba.size()));
                        objSignal->encodeRawToPduData((uint8_t*)tmpData.data(),tmpData.size(),rawValue);
                        pduPtr->encodeDataToFrameData(tmpData,(uint8_t *)ba.data(),ba.size());
                    }
                    fpm->setMessage(ba);
                    emit dataChanged(index, index);
                    return true;
                    break;
                }
            default:
            {
                break;
            }
        }
    }
    else
    {
        FibexFrameKey key(fpm->getId(),fpm->getOffset(),fpm->getRepetition());
        auto fbFrame = AppSingleton<DataBaseManager>::instance().getFbFrame(chnName,key);
        if(!fbFrame) return false;

        auto sigMap = fbFrame->m_signals;
        if(sigMap.count()<curRow) return false;
        auto values = fbFrame->m_signals.values();
        std::sort(values.begin(),values.end(),[](ASAM::FIBEX::FBSignal *lhs,ASAM::FIBEX::FBSignal *rhs){
            return lhs->name() < rhs->name();
        });
        auto curSig = values[curRow];
        switch (FxrSigColumn(curCol))
        {
            case FxrSigColumn::RawValue:
            {
                bool ok;
                double r = value.toDouble(&ok);
                if(!ok) return false;
                QByteArray ba = fpm->getMessage();
                curSig->encode((uint8_t*)ba.data(),r);
                fpm->setMessage(ba);
                emit dataChanged(index, index);
                return true;
                break;
            }
            case FxrSigColumn::PhyValue:
            {
                bool ok;
                double r = value.toDouble(&ok);
                if(!ok) return false;
                double rawValue = curSig->physicalToRawValue(r);

                QByteArray ba = fpm->getMessage();
                curSig->encode((uint8_t*)ba.data(),rawValue);
                fpm->setMessage(ba);
                emit dataChanged(index, index);
                return true;
                break;
            }
                case FxrSigColumn::PhyDescription:
                {
                    bool ok;
                    double r = value.toDouble(&ok);
                    if(!ok) return false;
                    double rawValue = curSig->physicalToRawValue(r);

                    QByteArray ba = fpm->getMessage();
                    curSig->encode((uint8_t*)ba.data(),rawValue);
                    fpm->setMessage(ba);
                    emit dataChanged(index, index);
                    return true;
                    break;
                }
            default:
            {
                break;
            }
        }
    }

    return false;
}

QVariant FxrSigModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if ((orientation == Qt::Vertical) && (role == Qt::DisplayRole)) {
        return (section < rowCount() ? QString::number(section+1) : "");
    }
    return QAbstractItemModel::headerData(section, orientation, role);
}

void FxrSigModel::setActivedMsgIdx(int idx)
{
    beginResetModel();
    m_activedMsgIdx = idx;
    endResetModel();
}

int FxrSigModel::getActivedMsgIdx() const
{
    return m_activedMsgIdx;
}

int FxrSigModel::getCurrentIdxBySigName(const QString &sigName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(m_chnName);
    if(!network) return -1;

    auto [fbSignal,fbFrame] = network->findSignalAndFrameByName(sigName);
    if(fbSignal == nullptr || fbFrame == nullptr) return -1;
    auto values = fbFrame->m_signals.values();
        std::sort(values.begin(),values.end(),[](ASAM::FIBEX::FBSignal *lhs,ASAM::FIBEX::FBSignal *rhs){
        return lhs->name() < rhs->name();
    });

    for(int i =0;i<values.size();++i)
    {
        if(values[i]->name() == sigName)
        {
            return i;
        }
    }
    return -1;
}

void FxrSigModel::fillHeaderModel(QStandardItemModel &headerModel)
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

QHash<QString, ASAM::FIBEX::FBSignal*> FxrSigModel::getFibexSignalMap(ASAM::FIBEX::Fibex *network,const QString &signalName) const
{
    ASAM::FIBEX::FBSignal *pMessage = network->findSignalByName(signalName);
    return pMessage ? pMessage->m_fbSignalGroup->m_signals : QHash<QString,ASAM::FIBEX::FBSignal*>();
}
