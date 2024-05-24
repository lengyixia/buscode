#include "tracefoldmodel.h"
#include "busdataframe.h"
#include "traceitem.h"
#include "traceproxymodel.h"
#include <QtMath>
#include "utils.h"

TraceFoldModel::TraceFoldModel(QTreeView *view,TraceProxyModel *prxModel,QObject *parent,bool hasLimit)
    : TraceModel(view,parent,hasLimit)
    , m_prxModel(prxModel)
{
}

void TraceFoldModel::appendData(const std::shared_ptr<BusDataFrame> &dataframe)
{
    m_cacheMap[dataframe->getFrameKey()] = dataframe;
}

QVariant TraceFoldModel::getTimeStamp(const QModelIndex &index, TraceItem *item) const
{
    auto frame = item->getDataFrame();
    qint64 showTime = -1;
    if(m_timeMode == TraceTimeMode::Absoule)
    {
        showTime = frame->absolutTime;
    }
    else if(m_timeMode == TraceTimeMode::Relative)
    {
        showTime = frame->relativeTime;
    }

    if(showTime != -1)
    {
        return QString("%1.%2").arg(showTime/1000000).arg(qAbs(showTime%1000000),6,10,QChar('0'));
    }

    //读取v1版本日志的数据，没有存系统时间，不显示该字段
    if(frame->currentTime==0)
    {
        return QVariant();
    }

    QDateTime curTime = QDateTime::fromMSecsSinceEpoch(frame->currentTime/1000);
    return curTime.toString("yyyy-MM-dd hh:mm:ss.zzz") + QString("%1").arg(frame->currentTime%1000,3,10,QChar('0'));
}

void TraceFoldModel::removeAllData()
{
    TraceModel::removeAllData();
    m_itemMap.clear();
}

void TraceFoldModel::updateUi()
{
    for(auto it = m_cacheMap.begin();it!=m_cacheMap.end();++it)
    {
        const QString rName = it.key();
        const auto dataframe = it.value();

        if(m_itemMap.contains(rName))
        {
            const int row = m_itemMap[rName]->row();
            m_rootItem->changeText(row,dataframe);
            emit dataChanged(index(row,0),index(row,9));
            updateChildItem(index(row,0));
        }
        else
        {
            const int row = m_rootItem->childCount();
            beginInsertRows(QModelIndex(),row,row);
            TraceItem *pItem = new TraceItem(1,dataframe,m_rootItem);
            m_rootItem->appendChild(pItem);
            m_itemMap.insert(rName,pItem);
            endInsertRows();
        }
    }
    m_cacheMap.clear();
}

void TraceFoldModel::updata()
{
    beginResetModel();
    endResetModel();
}

void TraceFoldModel::updateChildItem(const QModelIndex &curModlIdx)
{
//    //首行
//    auto displayProxIdx = m_prxModel->mapFromSource(displaySourceIdx);
//    if(!m_view->isExpanded(displayProxIdx)) return;

//    //数据行
//    auto dataProxIdx = m_prxModel->mapFromSource(index(0,0,displaySourceIdx));
//    bool needExpand = m_view->isExpanded(dataProxIdx);

//    collapsed(displaySourceIdx);
//    expanded(displaySourceIdx);

//    if(needExpand)
//    {
//        expanded(index(0,0,displaySourceIdx));
//    }

    if(!m_view->isExpanded(m_prxModel->mapFromSource(curModlIdx))) return;

    //获取改行
    TraceItem *curItem = static_cast<TraceItem*>(curModlIdx.internalPointer());
    if(curItem->getLevel() != 1) return;
    auto dataframe = curItem->getDataFrame();

    //修改长度行
    TraceItem *lengthItem = curItem->child(0);
    if(!lengthItem) return;

    lengthItem->setData(0,QString("RAW DATA: length = %1").arg(dataframe->rxMsg->dataLeng));
    emit dataChanged(index(0,0,curModlIdx),index(0,0,curModlIdx));

    //修改详细数据行
    auto lengthModelIdx = index(0,0,curModlIdx);
    int detailRowCount = qCeil(static_cast<double>(dataframe->rxMsg->dataLeng) / 16);
    if(lengthItem->childCount() == detailRowCount)
    {
        for(int i=0;i<detailRowCount;++i)
        {
            int startIdx = i * 16;
            int len = qMin(16,dataframe->rxMsg->dataLeng-startIdx);
            TraceItem *detailItem = lengthItem->child(i);
            QByteArray trunk((char*)(dataframe->rxMsg->data+startIdx),len);
            detailItem->setData(0,QString("0x%1: %2").arg(i*16,4,16,QChar('0')).arg(Utils::Base::formatByteArray(&trunk)));
        }
        emit dataChanged(index(0,0,lengthModelIdx),index(detailRowCount,0,lengthModelIdx));
    }
    else//删除后重新添加
    {
        beginRemoveRows(lengthModelIdx,0,lengthItem->childCount()-1);
        lengthItem->removeChilds();
        endRemoveRows();

        beginInsertRows(lengthModelIdx,0,detailRowCount-1);
        for(int i =0;i<detailRowCount;++i)
        {
            int startIdx = i * 16;
            int len = qMin(16,dataframe->rxMsg->dataLeng-startIdx);
            QByteArray trunk((char*)(dataframe->rxMsg->data+startIdx),len);
            QList<QVariant> detaildata;
            detaildata << QString("0x%1: %2").arg(i*16,4,16,QChar('0')).arg(Utils::Base::formatByteArray(&trunk));
            lengthItem->appendChild(new TraceItem(3,detaildata,lengthItem));
        }
        endInsertRows();
    }

    //修改信号行
    int sigRowCount = dataframe->sigMap.size();
    if(curItem->childCount() == sigRowCount+1)
    {
        auto it = dataframe->sigMap.constBegin();
        for(int i =1;i<curItem->childCount();++i,++it)
        {
            QString sigName = it.key();
            QString phyDataStr = buildValueStringStr(it.value());
            QString rawDataStr = Utils::Base::formatNumber(static_cast<quint64>(it->rawValue)) + " " + it->description;

            TraceItem *sigItem = curItem->child(i);
            sigItem->setData(0,sigName);
            sigItem->setData(1,phyDataStr);
            sigItem->setData(2,rawDataStr);
        }
        emit dataChanged(index(1,0,curModlIdx),index(curItem->childCount()-1,1,curModlIdx));
    }
    else//删除后重新添加
    {
        beginRemoveRows(curModlIdx,1,curItem->childCount()-1);
        curItem->removeChilds(1,curItem->childCount()-1);
        endRemoveRows();

        beginInsertRows(curModlIdx,1,sigRowCount);
        for(auto it = dataframe->sigMap.constBegin();it!=dataframe->sigMap.constEnd();++it)
        {
            QList<QVariant> sigdata;
            QString phyDataStr = buildValueStringStr(it.value());
            QString rawDataStr = Utils::Base::formatNumber(static_cast<quint64>(it->rawValue)) + " " + it->description;
            sigdata << it.key() << phyDataStr << rawDataStr;

            TraceItem *sig = new TraceItem(2,sigdata,curItem);
            sig->setType(TraceItem::ItemType::eSignal);
            curItem->appendChild(sig);
        }
        endInsertRows();
    }
}
