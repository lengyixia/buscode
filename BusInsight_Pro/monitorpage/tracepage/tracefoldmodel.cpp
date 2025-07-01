#include "tracefoldmodel.h"
#include "busdataframe.h"
#include "traceitem.h"
#include "traceproxymodel.h"
#include <QtMath>
#include "utils.h"
#include "diagnosewindow.h"
#include "DiagnosticParser.h"

TraceFoldModel::TraceFoldModel(QTreeView *view,TraceProxyModel *prxModel,QObject *parent,bool hasLimit)
    : TraceModel(view,parent,hasLimit)
    , m_prxModel(prxModel)
{
}

void TraceFoldModel::appendData(const std::shared_ptr<BusDataFrame> &dataframe)
{
    m_cacheMap[dataframe->getFrameKey()] = dataframe;
}

void TraceFoldModel::appendData(const std::shared_ptr<DgDoIpData> &dataframe)
{
    QString ip=dataframe->srcIp.isEmpty()?dataframe->destIp:dataframe->srcIp;
    m_cacheDoipMap[ip]=dataframe;
}

QVariant TraceFoldModel::getTimeStamp(const QModelIndex &index, TraceItem *item) const
{
    auto frame = item->getDataFrame();
    auto doipFrame=item->getDoipDataFrame();
    if(frame)
    {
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
    else if(doipFrame)
    {
        if(m_timeMode == TraceTimeMode::Absoule)
        {
            return QString("%1.%2").arg(doipFrame->absoluteTime/1000000).arg(doipFrame->absoluteTime%1000000,6,10,QChar('0'));
        }
        else if(m_timeMode == TraceTimeMode::Relative)
        {
            return QString("%1.%2").arg(doipFrame->relativeTime/1000000).arg(qAbs(doipFrame->relativeTime%1000000),6,10,QChar('0'));
        }
        QDateTime curTime = QDateTime::fromMSecsSinceEpoch((uint64_t)doipFrame->time.stamp.time_t*1000+doipFrame->time.stamp.millisecond);
        return curTime.toString("yyyy-MM-dd hh:mm:ss.zzz") + QString("%1").arg(doipFrame->time.stamp.microsecond,3,10,QChar('0'));
    }
    return QVariant();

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
    for(auto it=m_cacheDoipMap.begin();it!=m_cacheDoipMap.end();++it)
    {
        const QString ipAddress=it.key();
        const auto doipDataFrame=it.value();
        if(m_itemMap.contains(ipAddress))
        {
            const int row=m_itemMap[ipAddress]->row();
            m_rootItem->changeText(row,doipDataFrame);
            emit dataChanged(index(row,0),index(row,9));
            updateChildItem(index(row,0));
        }
        else
        {
            const int row=m_rootItem->childCount();
            beginInsertRows(QModelIndex(),row,row);
            TraceItem *pItem = new TraceItem(1,doipDataFrame,m_rootItem);
            m_rootItem->appendChild(pItem);
            m_itemMap.insert(ipAddress,pItem);
            endInsertRows();
        }
    }
    m_cacheMap.clear();
    m_cacheDoipMap.clear();
}

void TraceFoldModel::updata()
{
    beginResetModel();
    endResetModel();
}

void TraceFoldModel::updateChildItem(const QModelIndex &curModlIdx)
{
    if(!m_view->isExpanded(m_prxModel->mapFromSource(curModlIdx))) return;

    //获取改行
    TraceItem *curItem = static_cast<TraceItem*>(curModlIdx.internalPointer());
    if(curItem->getLevel() != 1) return;
    if(!curItem->isDiagnoseItem())
    {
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
        auto& mp=dataframe->getSigMap();
        int sigRowCount = mp.size();
        if(curItem->childCount() == sigRowCount+1)
        {
            auto it = mp.constBegin();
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
            for(auto it = mp.constBegin();it!=mp.constEnd();++it)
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
    else
    {
        // 对诊断数据进行解析
        DiagnosticData diagnosticData;
        int extendRows=curItem->childCount();
        beginInsertRows(curModlIdx,0,extendRows-1);
        curItem->removeChilds();
        endInsertRows();
        auto dataframe=curItem->getDataFrame();
        auto doipDataFrame=curItem->getDoipDataFrame();
        if(dataframe)
        {
            diagnosticData.m_rawData.resize(dataframe->rxMsg->dataLeng);
            memcpy(diagnosticData.m_rawData.data(),dataframe->rxMsg->data,dataframe->rxMsg->dataLeng);
            diagnosticData.m_protocol=dataframe->rxMsg->protocol;
        }
        else if(doipDataFrame)
        {
            diagnosticData.m_rawData.resize(doipDataFrame->rawData.size());
            memcpy(diagnosticData.m_rawData.data(),doipDataFrame->rawData.data(),diagnosticData.m_rawData.size());
            diagnosticData.m_protocol=BusETHERNET;
        }
        else
        {
            return;
        }
        bool parseResult=DiagnosticParser::parse(diagnosticData);
        if(parseResult==false)
            return;
        // 诊断消息展开格式：服务名称  子服务名称  帧类型
        // 显示诊断消息的帧类型
        if(!diagnosticData.m_frameType.isEmpty())
        {
            QList<QVariant> frameTypeData;
            frameTypeData<<QString("Frame Type : %1").arg(diagnosticData.m_frameType);
            beginInsertRows(curModlIdx,0,0);
            TraceItem *lengthitem = new TraceItem(2,frameTypeData,curItem);
            curItem->appendChild(lengthitem);
            endInsertRows();
        }
        if(!diagnosticData.m_service.isEmpty())
        {
            QList<QVariant> serviceData;
            serviceData<<QString("Service : %1").arg(diagnosticData.m_service);
            beginInsertRows(curModlIdx,1,1);
            TraceItem *serviceItem = new TraceItem(2,serviceData,curItem);
            curItem->appendChild(serviceItem);
            endInsertRows();
        }
        if(!diagnosticData.m_subfunction.isEmpty())
        {
            QList<QVariant> subFunctionData;
            if(!diagnosticData.m_isRequst&&!diagnosticData.m_isPositiveAck)
            {
                subFunctionData<<QString("Negative Ack Code : %1").arg(diagnosticData.m_subfunction);
            }
            else
            {
                subFunctionData<<QString("Sub Functiuon : %1").arg(diagnosticData.m_subfunction);
            }
            beginInsertRows(curModlIdx,2,2);
            TraceItem *subFunctionItem = new TraceItem(2,subFunctionData,curItem);
            curItem->appendChild(subFunctionItem);
            endInsertRows();
        }
        if(!diagnosticData.m_doipLogicSourceAddress.isEmpty())
        {
            QList<QVariant> logicSourceData;
            logicSourceData<<QString("Source Address : %1").arg(diagnosticData.m_doipLogicSourceAddress.toHex().data());
            beginInsertRows(curModlIdx,3,3);
            TraceItem *sourceAddressItem = new TraceItem(2,logicSourceData,curItem);
            curItem->appendChild(sourceAddressItem);
            endInsertRows();
        }
        if(!diagnosticData.m_doipLogicTargetAddress.isEmpty())
        {
            QList<QVariant> logicTargetData;
            logicTargetData<<QString("Target Address : %1").arg(diagnosticData.m_doipLogicTargetAddress.toHex().data());
            beginInsertRows(curModlIdx,4,4);
            TraceItem *targetAddressItem = new TraceItem(2,logicTargetData,curItem);
            curItem->appendChild(targetAddressItem);
            endInsertRows();
        }
        // nad信息仅lin诊断消息会存在该字段
        if(!diagnosticData.m_nad.isEmpty())
        {
            QList<QVariant> nadData;
            nadData<<QString("Source Address : %1").arg(diagnosticData.m_nad.toHex().data());
            beginInsertRows(curModlIdx,5,5);
            TraceItem *nadItem = new TraceItem(2,nadData,curItem);
            curItem->appendChild(nadItem);
            endInsertRows();
        }
        if(!diagnosticData.m_otherData.isEmpty())
        {
            QList<QVariant> otherData;
            otherData<<QString("Other Data : %1").arg(diagnosticData.m_otherData.toHex(' ').toUpper().toStdString().data());
            beginInsertRows(curModlIdx,6,6);
            TraceItem *otherDataItem = new TraceItem(2,otherData,curItem);
            curItem->appendChild(otherDataItem);
            endInsertRows();
        }
    }

}
