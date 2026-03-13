 #include "tracefoldmodel.h"
#include "busdataframe.h"
#include "traceitem.h"
#include "traceproxymodel.h"
#include <QtMath>
#include "utils.h"
#include "diagnosewindow.h"
#include "DiagnosticParser.h"
#include "someiphelp.h"
#include "Debus_ETHERNET.h"
#include "Debus_Someip.h"
#include "SomeipRawDataParsed.h"
#include "etharxmlserviceinfo.h"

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

void TraceFoldModel::appendData(const std::shared_ptr<SomeIpRawData> ethRawData)
{
    QString dataKey=ethRawData->getRemoteIpStr()+":"+QString::number(ethRawData->getRemotePort());
    m_cacheSomeIpMap[dataKey]=ethRawData;
}

QVariant TraceFoldModel::getTimeStamp(const QModelIndex &index, TraceItem *item) const
{
    auto frame = item->getDataFrame();
    auto doipFrame=item->getDoipDataFrame();
    auto someipFrame=item->getSomeipDataFrame();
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
    else if(someipFrame)
    {
        if(m_timeMode == TraceTimeMode::Absoule)
        {
            return QString("%1.%2").arg(someipFrame->absoluteTime/1000000).arg(someipFrame->absoluteTime%1000000,6,10,QChar('0'));
        }
        else if(m_timeMode == TraceTimeMode::Relative)
        {
            return QString("%1.%2").arg(someipFrame->relativeTime/1000000).arg(qAbs(someipFrame->relativeTime%1000000),6,10,QChar('0'));
        }
        QDateTime curTime = QDateTime::fromMSecsSinceEpoch(someipFrame->getTimeStamp()/1000);
        return curTime.toString("yyyy-MM-dd hh:mm:ss.zzz") + QString("%1").arg(someipFrame->getTimeStamp()%1000,3,10,QChar('0'));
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
    for(auto it=m_cacheSomeIpMap.begin();it!=m_cacheSomeIpMap.end();++it)
    {
        const QString dataKey=it.key();
        const auto someipDataFrame=it.value();
        if(m_itemMap.contains(dataKey))
        {
            const int row=m_itemMap[dataKey]->row();
            m_rootItem->changeText(row,someipDataFrame);
            emit dataChanged(index(row,0),index(row,9));
            updateChildItem(index(row,0));
        }
        else
        {
            const int row=m_rootItem->childCount();
            beginInsertRows(QModelIndex(),row,row);
            TraceItem *pItem = new TraceItem(1,someipDataFrame,m_rootItem);
            m_rootItem->appendChild(pItem);
            m_itemMap.insert(dataKey,pItem);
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
        auto someipData=curItem->getSomeipDataFrame();
        if(dataframe)
        {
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
                    QByteArray trunk((char*)(dataframe->rxMsg->data.normalLenData+startIdx),len);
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
                    QByteArray trunk((char*)(dataframe->rxMsg->data.normalLenData+startIdx),len);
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
        if(someipData)
        {
            int extendRows=curItem->childCount();
            beginRemoveRows(curModlIdx,0,extendRows-1);
            curItem->removeChilds();
            endRemoveRows();
            SomeIpRawDataParsedVec parseResultVec;
            int ret=parseSomeIpRawData((c_int8_t*)someipData->m_pethRawData->data,someipData->getDataLen(),parseResultVec);
            if(ret)
                return;
            // 首先判断报文是否是SD报文
            if(someipData->m_pethRawData->isSomeIpSd)
            {
                for(auto &parseResult:parseResultVec)
                {
                    // head
                    QList<QVariant> headData;
                    headData<<QString("SOME/IP Protocol (Service ID: %1, Method ID: %2, Length: %3)").arg(Utils::Base::formatHexNum(parseResult->head.serviceId))
                                                                                                     .arg(Utils::Base::formatHexNum(parseResult->head.methodId))
                                                                                                     .arg(parseResult->head.len);
                    beginInsertRows(curModlIdx,0,0);
                    TraceItem *headItem = new TraceItem(2,headData,curItem);
                    curItem->appendChild(headItem);
                    endInsertRows();
                    // 为head节点添加子节点
                    QList<QVariant> headSubData;
                    headSubData<<QString("Service ID: %1").arg(Utils::Base::formatHexNum(parseResult->head.serviceId));
                    QModelIndex headIndex=indexFromItem(headItem);
                    if(!headIndex.isValid())
                        return;
                    beginInsertRows(headIndex,0,0);
                    TraceItem *idItem = new TraceItem(3,headSubData,headItem);
                    headItem->appendChild(idItem);
                    endInsertRows();

                    headSubData.clear();
                    headSubData<<QString("Method ID: %1").arg(Utils::Base::formatHexNum(parseResult->head.methodId));
                    beginInsertRows(headIndex,1,1);
                    TraceItem *metodIdItem = new TraceItem(3,headSubData,headItem);
                    headItem->appendChild(metodIdItem);
                    endInsertRows();

                    headSubData.clear();
                    headSubData<<QString("Length: %1").arg(parseResult->head.len);
                    beginInsertRows(headIndex,2,2);
                    TraceItem *lengthItem = new TraceItem(3,headSubData,headItem);
                    headItem->appendChild(lengthItem);
                    endInsertRows();

                    headSubData.clear();
                    headSubData<<QString("Client ID: %1").arg(Utils::Base::formatHexNum(parseResult->head.clientId));
                    beginInsertRows(headIndex,3,3);
                    TraceItem *clientIdItem = new TraceItem(3,headSubData,headItem);
                    headItem->appendChild(clientIdItem);
                    endInsertRows();

                    headSubData.clear();
                    headSubData<<QString("Session ID: %1").arg(Utils::Base::formatHexNum(parseResult->head.sessionId));
                    beginInsertRows(headIndex,4,4);
                    TraceItem *sessionIdItem = new TraceItem(3,headSubData,headItem);
                    headItem->appendChild(sessionIdItem);
                    endInsertRows();

                    headSubData.clear();
                    headSubData<<QString("SOME/IP Version: %1").arg(Utils::Base::formatHexNum(parseResult->head.protocolVersion));
                    beginInsertRows(headIndex,5,5);
                    TraceItem *versionItem = new TraceItem(3,headSubData,headItem);
                    headItem->appendChild(versionItem);
                    endInsertRows();

                    headSubData.clear();
                    headSubData<<QString("Interface Version: %1").arg(Utils::Base::formatHexNum(parseResult->head.interfaceVersion));
                    beginInsertRows(headIndex,6,6);
                    TraceItem *infaceVersionItem = new TraceItem(3,headSubData,headItem);
                    headItem->appendChild(infaceVersionItem);
                    endInsertRows();

                    headSubData.clear();
                    headSubData<<QString("Message Type: %1 (%2)").arg(Utils::Base::formatHexNum(parseResult->head.messageType)).arg(someIpMsgTypeConvertToStr(parseResult->head.messageType));
                    beginInsertRows(headIndex,7,7);
                    TraceItem *messageTpItem = new TraceItem(3,headSubData,headItem);
                    headItem->appendChild(messageTpItem);
                    endInsertRows();

                    QModelIndex messageTpIndex=indexFromItem(messageTpItem);
                    headSubData.clear();
                    headSubData<<QString(".%1.. .... = Message Type Ack Flag: %2").arg(parseResult->head.messageType&0x40)
                                 .arg(parseResult->head.messageType&0x40?"True":"False");
                    beginInsertRows(messageTpIndex,0,0);
                    TraceItem *msTypeSub1=new TraceItem(3,headSubData,messageTpItem);
                    messageTpItem->appendChild(msTypeSub1);
                    endInsertRows();

                    headSubData.clear();
                    headSubData<<QString("..%1. .... = Message Type Tp Flag: %2").arg(parseResult->head.messageType&0x20)
                                 .arg(parseResult->head.messageType&0x20?"True":"False");
                    beginInsertRows(messageTpIndex,1,1);
                    TraceItem *msTypeSub2=new TraceItem(3,headSubData,messageTpItem);
                    messageTpItem->appendChild(msTypeSub2);
                    endInsertRows();

                    headSubData.clear();
                    headSubData<<QString("Return Code: %1").arg(Utils::Base::formatHexNum(parseResult->head.returnCode));
                    beginInsertRows(headIndex,8,8);
                    TraceItem *returnCodeItem = new TraceItem(3,headSubData,headItem);
                    headItem->appendChild(returnCodeItem);
                    endInsertRows();

                    QList<QVariant> serviceProtcolData;
                    serviceProtcolData<<QString("SOME/IP Service Discovery Protocol");
                    beginInsertRows(curModlIdx,1,1);
                    TraceItem *serviceProtocolItem=new TraceItem(2,serviceProtcolData,curItem);
                    curItem->appendChild(serviceProtocolItem);
                    endInsertRows();

                    QList<QVariant> protoSubData;
                    QString flagStr;
                    flagStr+=QString("Flags: %1").arg(Utils::Base::formatHexNum(parseResult->sdData.flags.flagByte));
                    bool rebootFlag=false,unicastFlag=false,iniEventFlag=false;
                    if(parseResult->sdData.flags.flagByte&0x80)
                    {
                        flagStr+=", Reboot Flag";
                        rebootFlag=true;
                    }
                    if(parseResult->sdData.flags.flagByte&0x40)
                    {
                        flagStr+=", Unicast Flag";
                        unicastFlag=true;
                    }
                    if(parseResult->sdData.flags.flagByte&0x20)
                    {
                        flagStr+=", Explict Initial Events Flag";
                        iniEventFlag=true;
                    }
                    protoSubData<<flagStr;
                    QModelIndex protoIndex=indexFromItem(serviceProtocolItem);
                    beginInsertRows(protoIndex,0,0);
                    TraceItem *flagItem=new TraceItem(3,protoSubData,serviceProtocolItem);
                    serviceProtocolItem->appendChild(flagItem);
                    endInsertRows();

                    QModelIndex flagIndex=indexFromItem(flagItem);
                    QList<QVariant> flagSubData;
                    if(rebootFlag)
                        flagSubData<<"1... .... = Reboot Flag: Session ID did not roll over since last reboot";
                    else
                        flagSubData<<"0... .... = Reboot Flag: Session ID rolled over since last reboot";
                    beginInsertRows(flagIndex,0,0);
                    TraceItem *rebootItem=new TraceItem(4,flagSubData,flagItem);
                    flagItem->appendChild(rebootItem);
                    endInsertRows();

                    flagSubData.clear();
                    if(unicastFlag)
                        flagSubData<<".1.. .... = Unicast Flag: Unicast messages support";
                    else
                        flagSubData<<".0.. .... = Unicast Flag: No unicast messages support";
                    beginInsertRows(flagIndex,1,1);
                    TraceItem *unicastItem=new TraceItem(4,flagSubData,flagItem);
                    flagItem->appendChild(unicastItem);
                    endInsertRows();

                    flagSubData.clear();
                    if(iniEventFlag)
                        flagSubData<<"..1. .... = Explicit Initial Events Flag: Explicit Initial Event control supported";
                    else
                        flagSubData<<"..0. .... = Explicit Initial Events Flag: Explicit Initial Event control not supported";
                    beginInsertRows(flagIndex,2,2);
                    TraceItem *iniItem=new TraceItem(4,flagSubData,flagItem);
                    flagItem->appendChild(iniItem);
                    endInsertRows();

                    protoSubData.clear();
                    protoSubData<<QString("Length of Entries Array: %1").arg(parseResult->sdData.entriesLenth);
                    beginInsertRows(protoIndex,1,1);
                    TraceItem *entryLengthItem=new TraceItem(3,protoSubData,serviceProtocolItem);
                    serviceProtocolItem->appendChild(entryLengthItem);
                    endInsertRows();

                    protoSubData.clear();
                    protoSubData<<"Entries Array";
                    beginInsertRows(protoIndex,2,2);
                    TraceItem *entryHeadItem=new TraceItem(3,protoSubData,serviceProtocolItem);
                    serviceProtocolItem->appendChild(entryHeadItem);
                    endInsertRows();
                    auto entriesArray=parseResult->sdData.SdEntries;
                    int entrysIndex=0;
                    for(auto &entry:entriesArray)
                    {
                        QList<QVariant> entryData;
                        auto entryType=entry->type;
                        QString entryTypeStr;
                        if(entryType==FINDSERVICE)
                            entryTypeStr="Find Service Entry";
                        else if(entryType==OFFERSERVICE)
                            entryTypeStr="Offer Service Entry";
                        else if(entryType==SUBSCRIBE_EVENTGROUP)
                            entryTypeStr="Subscribe EventGroup Entry";
                        else if(entryType==SUBSCRIBE_ACK)
                            entryTypeStr="Subscribe EventGroup Ack Entry";

                        QString optionDescrip;
                        if(entry->optionRefer.numberOfOpts.numberOfOpt.numberOfOpt1==0&&entry->optionRefer.numberOfOpts.numberOfOpt.numberOfOpt2==0)
                        {
                            optionDescrip="None";
                        }
                        if(entry->optionRefer.numberOfOpts.numberOfOpt.numberOfOpt1!=0&&entry->optionRefer.numberOfOpts.numberOfOpt.numberOfOpt2==0)
                        {
                            optionDescrip=QString("%1-%2").arg(entry->optionRefer.option1index).arg(entry->optionRefer.option1index+entry->optionRefer.numberOfOpts.numberOfOpt.numberOfOpt1-1);
                        }
                        if(entry->optionRefer.numberOfOpts.numberOfOpt.numberOfOpt1==0&&entry->optionRefer.numberOfOpts.numberOfOpt.numberOfOpt2!=0)
                        {
                            optionDescrip=QString("%1-%2").arg(entry->optionRefer.option2index).arg(entry->optionRefer.option2index+entry->optionRefer.numberOfOpts.numberOfOpt.numberOfOpt2-1);
                        }
                        if(entry->optionRefer.numberOfOpts.numberOfOpt.numberOfOpt1!=0&&entry->optionRefer.numberOfOpts.numberOfOpt.numberOfOpt2!=0)
                        {
                            optionDescrip=QString("%1-%2 %3-%4").arg(entry->optionRefer.option1index).arg(entry->optionRefer.option1index+entry->optionRefer.numberOfOpts.numberOfOpt.numberOfOpt1-1)
                                    .arg(entry->optionRefer.option2index).arg(entry->optionRefer.option2index+entry->optionRefer.numberOfOpts.numberOfOpt.numberOfOpt2-1);
                        }
                        entryData<<QString("%1 (Service ID %2, Instance ID %3, Version %4, Options: %5)")
                                   .arg(entryTypeStr)
                                   .arg(Utils::Base::formatHexNum(entry->serviceId))
                                   .arg(Utils::Base::formatHexNum(entry->instanceId))
                                   .arg(entry->majorVersion)
                                   .arg(optionDescrip);
                        QModelIndex entryHeadModel=indexFromItem(entryHeadItem);
                        beginInsertRows(entryHeadModel,entrysIndex,entrysIndex);
                        TraceItem *entryItem=new TraceItem(4,entryData,entryHeadItem);
                        entryHeadItem->appendChild(entryItem);
                        endInsertRows();

                        entryData.clear();
                        entryData<<QString("Type: %1 (%2)").arg(Utils::Base::formatHexNum(entryType)).arg(entryTypeStr);
                        QModelIndex entryIndex=indexFromItem(entryItem);
                        beginInsertRows(entryIndex,0,0);
                        TraceItem* entryTypeItem=new TraceItem(5,entryData,entryItem);
                        entryItem->appendChild(entryTypeItem);
                        endInsertRows();

                        entryData.clear();
                        entryData<<QString("Index 1: %1").arg(Utils::Base::formatHexNumDigtal(entry->optionRefer.option1index,2));
                        beginInsertRows(entryIndex,1,1);
                        TraceItem* index1Item=new TraceItem(5,entryData,entryItem);
                        entryItem->appendChild(index1Item);
                        endInsertRows();

                        entryData.clear();
                        entryData<<QString("Index 2: %1").arg(Utils::Base::formatHexNumDigtal(entry->optionRefer.option2index,2));
                        beginInsertRows(entryIndex,2,2);
                        TraceItem* index2Item=new TraceItem(5,entryData,entryItem);
                        entryItem->appendChild(index2Item);
                        endInsertRows();

                        entryData.clear();
                        entryData<<QString("%1 .... = Number of Opts 1: %2").arg(Utils::Base::formatHexNumNo0x(entry->optionRefer.numberOfOpts.numberOfOpt.numberOfOpt1,4))
                                   .arg(Utils::Base::formatHexNumDigtal(entry->optionRefer.numberOfOpts.numberOfOpt.numberOfOpt1,1));
                        beginInsertRows(entryIndex,3,3);
                        TraceItem* opt1Item=new TraceItem(5,entryData,entryItem);
                        entryItem->appendChild(opt1Item);
                        endInsertRows();

                        entryData.clear();
                        entryData<<QString(".... %1 = Number of Opts 1: %2").arg(Utils::Base::formatHexNumNo0x(entry->optionRefer.numberOfOpts.numberOfOpt.numberOfOpt2,4))
                                   .arg(Utils::Base::formatHexNumDigtal(entry->optionRefer.numberOfOpts.numberOfOpt.numberOfOpt2,1));
                        beginInsertRows(entryIndex,4,4);
                        TraceItem* opt2Item=new TraceItem(5,entryData,entryItem);
                        entryItem->appendChild(opt2Item);
                        endInsertRows();

                        entryData.clear();
                        entryData<<QString("[Options referenced: %1]").arg(optionDescrip);
                        beginInsertRows(entryIndex,5,5);
                        TraceItem* optReferItem=new TraceItem(5,entryData,entryItem);
                        entryItem->appendChild(optReferItem);
                        endInsertRows();

                        entryData.clear();
                        entryData<<QString("Service ID: %1 (%2)").arg(Utils::Base::formatHexNumDigtal(entry->serviceId,4))
                                   .arg(AppSingleton<ArxmlServiceInfo>::instance().getServiceNameByServiceId(entry->serviceId).isEmpty()?"Unknow":AppSingleton<ArxmlServiceInfo>::instance().getServiceNameByServiceId(entry->serviceId));
                        beginInsertRows(entryIndex,6,6);
                        TraceItem* serviceIdItem=new TraceItem(5,entryData,entryItem);
                        entryItem->appendChild(serviceIdItem);
                        endInsertRows();

                        entryData.clear();
                        entryData<<QString("Instance ID: %1").arg(Utils::Base::formatHexNumDigtal(entry->instanceId,4));
                        beginInsertRows(entryIndex,7,7);
                        TraceItem* instanceIdItem=new TraceItem(5,entryData,entryItem);
                        entryItem->appendChild(instanceIdItem);
                        endInsertRows();

                        entryData.clear();
                        entryData<<QString("Major Version: %1").arg(entry->majorVersion);
                        beginInsertRows(entryIndex,8,8);
                        TraceItem *majorVersionItem=new TraceItem(5,entryData,entryItem);
                        entryItem->appendChild(majorVersionItem);
                        endInsertRows();

                        entryData.clear();
                        entryData<<QString("TTL: %1").arg(entry->ttlTime.ttlInt);
                        beginInsertRows(entryIndex,9,9);
                        TraceItem *ttlItem=new TraceItem(5,entryData,entryItem);
                        entryItem->appendChild(ttlItem);
                        endInsertRows();

                        if(entryType==OFFERSERVICE)
                        {
                            entryData.clear();
                            entryData<<QString("Minor Version: %1").arg(dynamic_cast<ProvideServiceEntryInfo*>(entry.get())->minVersion);
                            beginInsertRows(entryIndex,10,10);
                            TraceItem *minorVersionItem=new TraceItem(5,entryData,entryItem);
                            entryItem->appendChild(minorVersionItem);
                            endInsertRows();
                        }
                        else if(entryType==FINDSERVICE)
                        {
                            entryData.clear();
                            entryData<<QString("Minor Version: %1").arg(dynamic_cast<RequiredServiceEventEntryInfo*>(entry.get())->minVersion);
                            beginInsertRows(entryIndex,10,10);
                            TraceItem *minorVersionItem=new TraceItem(5,entryData,entryItem);
                            entryItem->appendChild(minorVersionItem);
                            endInsertRows();
                        }
                        entrysIndex++;
                    }

                    // option array
                    protoSubData.clear();
                    protoSubData<<QString("Length of Options Array: %1").arg(parseResult->sdData.optionLenth);
                    beginInsertRows(protoIndex,3,3);
                    TraceItem *opLengthItem=new TraceItem(3,protoSubData,serviceProtocolItem);
                    serviceProtocolItem->appendChild(opLengthItem);
                    endInsertRows();

                    protoSubData.clear();
                    protoSubData<<"Options Array";
                    beginInsertRows(protoIndex,4,4);
                    TraceItem *optionHeadItem=new TraceItem(3,protoSubData,serviceProtocolItem);
                    serviceProtocolItem->appendChild(optionHeadItem);
                    endInsertRows();
                    QModelIndex optionHeadIndex=indexFromItem(optionHeadItem);

                    auto optionsArray=parseResult->sdData.SdOptions;
                    int opIndex=0;
                    for(auto &option:optionsArray)
                    {
                        auto optionType=option->type;
                        switch (optionType)
                        {
                        case ConfigOption_Tp:
                        {
                            QList<QVariant> optionData;
                            QString optionStr;
                            optionStr+=QString("%1: Configuration Option").arg(opIndex);
                            auto configOption=static_cast<ConfigrationOption*>(option.get());
                            optionData<<QString("Configuration Option ");
                            QString configDataStr;
                            for(auto &configData:configOption->configData)
                                configDataStr=configDataStr+configData.data()+",";
                            if(!configDataStr.isEmpty())
                            {
                                configDataStr=configDataStr.left(configDataStr.size()-1);
                                optionStr=optionStr+QString("%1").arg(configDataStr);
                            }
                            optionData<<optionStr;
                            beginInsertRows(optionHeadIndex,opIndex,opIndex);
                            TraceItem *optionItem=new TraceItem(4,optionData,optionHeadItem);
                            optionHeadItem->appendChild(optionItem);
                            endInsertRows();

                            break;
                        }
                        case LoadBalenceOption_Tp:
                        {
                            QList<QVariant> optionData;
                            QString optionStr;
                            auto ldBalOption=static_cast<LoadBalencingOption*>(option.get());
                            optionStr+=QString("%1: Load Balancing Option(weight: %2, priority: %3)").arg(opIndex++)
                                    .arg(ldBalOption->weight)
                                    .arg(ldBalOption->priority);
                            optionData<<optionStr;
                            beginInsertRows(optionHeadIndex,opIndex,opIndex);
                            TraceItem *optionItem=new TraceItem(4,optionData,optionHeadItem);
                            optionHeadItem->appendChild(optionItem);
                            endInsertRows();

                            QModelIndex optionIndex=indexFromItem(optionItem);

                            optionData.clear();
                            optionData<<QString("Weight: %1").arg(ldBalOption->weight);
                            beginInsertRows(optionIndex,0,0);
                            TraceItem *weightItem=new TraceItem(5,optionData,optionItem);
                            optionItem->appendChild(weightItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Priority: %1").arg(ldBalOption->priority);
                            beginInsertRows(optionIndex,1,1);
                            TraceItem *priorityItem=new TraceItem(5,optionData,optionItem);
                            optionItem->appendChild(priorityItem);
                            endInsertRows();
                            break;
                        }
                        case Ipv4EndPointOption_Tp:
                        {
                            QList<QVariant> optionData;
                            QString optionStr;
                            auto ipv4Option=static_cast<Ipv4EndPointOption*>(option.get());
                            optionStr+=QString("%1: IPv4 Endpoint Option (%2:%3 (%4))").arg(opIndex)
                                    .arg(uint32ToIpString(ipv4Option->ipV4Addr))
                                    .arg(ipv4Option->portNumber)
                                    .arg(ipv4Option->L4Protocol==0x6?"TCP":"UDP");
                            optionData<<optionStr;
                            beginInsertRows(optionHeadIndex,opIndex,opIndex);
                            TraceItem *ipv4Item=new TraceItem(4,optionData,optionHeadItem);
                            optionHeadItem->appendChild(ipv4Item);
                            endInsertRows();

                            QModelIndex ipv4Index=indexFromItem(ipv4Item);
                            optionData.clear();
                            optionData<<QString("Length: %1").arg(ipv4Option->len);
                            beginInsertRows(ipv4Index,0,0);
                            TraceItem *lengthItem=new TraceItem(5,optionData,ipv4Item);
                            ipv4Item->appendChild(lengthItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Type: %1").arg((int)ipv4Option->type);
                            beginInsertRows(ipv4Index,1,1);
                            TraceItem *typeItem=new TraceItem(5,optionData,ipv4Item);
                            ipv4Item->appendChild(typeItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Reserved: %1").arg(Utils::Base::formatHexNumNo0x(ipv4Option->reserved));
                            beginInsertRows(ipv4Index,2,2);
                            TraceItem *reservedItem=new TraceItem(5,optionData,ipv4Item);
                            ipv4Item->appendChild(reservedItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("IPv4 Address: %1").arg(uint32ToIpString(ipv4Option->ipV4Addr));
                            beginInsertRows(ipv4Index,3,3);
                            TraceItem *ipAddressItem=new TraceItem(5,optionData,ipv4Item);
                            ipv4Item->appendChild(ipAddressItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Reserved 2: %1").arg(Utils::Base::formatHexNumNo0x(ipv4Option->reserved2));
                            beginInsertRows(ipv4Index,4,4);
                            TraceItem *reserved2Item=new TraceItem(5,optionData,ipv4Item);
                            ipv4Item->appendChild(reserved2Item);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Protocol: %1 (%2)").arg(ipv4Option->L4Protocol).arg(ipv4Option->L4Protocol==0x6?"TCP":"UDP");
                            beginInsertRows(ipv4Index,5,5);
                            TraceItem *protocolItem=new TraceItem(5,optionData,ipv4Item);
                            ipv4Item->appendChild(protocolItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Port: %1").arg(ipv4Option->portNumber);
                            beginInsertRows(ipv4Index,6,6);
                            TraceItem *portNumberItem=new TraceItem(5,optionData,ipv4Item);
                            ipv4Item->appendChild(portNumberItem);
                            endInsertRows();
                            break;
                        }
                        case Ipv6EndPointOption_Tp:
                        {
                            QList<QVariant> optionData;
                            QString optionStr;
                            auto ipv6Option=static_cast<Ipv6EndPointOption*>(option.get());
                            optionStr+=QString("%1: IPv6 Endpoint Option (%2:%3 (%4))").arg(opIndex)
                                    .arg(ipv6Option->ipv6Addr.data())
                                    .arg(ipv6Option->portNumber)
                                    .arg(ipv6Option->L6Protocol==0x6?"TCP":"UDP");
                            optionData<<optionStr;
                            beginInsertRows(optionHeadIndex,opIndex,opIndex);
                            TraceItem *ipv6Item=new TraceItem(4,optionData,optionHeadItem);
                            optionHeadItem->appendChild(ipv6Item);
                            endInsertRows();

                            QModelIndex ipv6Index=indexFromItem(ipv6Item);
                            optionData.clear();
                            optionData<<QString("Length: %1").arg(ipv6Option->len);
                            beginInsertRows(ipv6Index,0,0);
                            TraceItem *lengthItem=new TraceItem(5,optionData,ipv6Item);
                            ipv6Item->appendChild(lengthItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Type: %1").arg((int)ipv6Option->type);
                            beginInsertRows(ipv6Index,1,1);
                            TraceItem *typeItem=new TraceItem(5,optionData,ipv6Item);
                            ipv6Item->appendChild(typeItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Reserved: %1").arg(Utils::Base::formatHexNumNo0x(ipv6Option->reserved));
                            beginInsertRows(ipv6Index,2,2);
                            TraceItem *reservedItem=new TraceItem(5,optionData,ipv6Item);
                            ipv6Item->appendChild(reservedItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("IPv6 Address: %1").arg(ipv6Option->ipv6Addr.data());
                            beginInsertRows(ipv6Index,3,3);
                            TraceItem *ipAddressItem=new TraceItem(5,optionData,ipv6Item);
                            ipv6Item->appendChild(ipAddressItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Reserved 2: %1").arg(Utils::Base::formatHexNumNo0x(ipv6Option->reserved2));
                            beginInsertRows(ipv6Index,4,4);
                            TraceItem *reserved2Item=new TraceItem(5,optionData,ipv6Item);
                            ipv6Item->appendChild(reserved2Item);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Protocol: %1 (%2)").arg(ipv6Option->L6Protocol).arg(ipv6Option->L6Protocol==0x6?"TCP":"UDP");
                            beginInsertRows(ipv6Index,5,5);
                            TraceItem *protocolItem=new TraceItem(5,optionData,ipv6Item);
                            ipv6Item->appendChild(protocolItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Port: %1").arg(ipv6Option->portNumber);
                            beginInsertRows(ipv6Index,6,6);
                            TraceItem *portNumberItem=new TraceItem(5,optionData,ipv6Item);
                            ipv6Item->appendChild(portNumberItem);
                            endInsertRows();
                            break;
                        }
                        case Ipv4MultiEndPointOption_Tp:
                        {
                            QList<QVariant> optionData;
                            QString optionStr;
                            auto multiIpv4=static_cast<MulticastIpv4Option*>(option.get());
                            optionStr+=QString("%1: IPv4 Multi Endpoint Option (%2:%3 (%4))").arg(opIndex)
                                    .arg(uint32ToIpString(multiIpv4->multiAddr))
                                    .arg(multiIpv4->portNumber)
                                    .arg(multiIpv4->L4Protocol==0x6?"TCP":"UDP");
                            optionData<<optionStr;
                            beginInsertRows(optionHeadIndex,opIndex,opIndex);
                            TraceItem *mutliIpv4Item=new TraceItem(4,optionData,optionHeadItem);
                            optionHeadItem->appendChild(mutliIpv4Item);
                            endInsertRows();

                            QModelIndex mutliIpv4Index=indexFromItem(mutliIpv4Item);
                            optionData.clear();
                            optionData<<QString("IPv4 Address: %1").arg(uint32ToIpString(multiIpv4->multiAddr));
                            beginInsertRows(mutliIpv4Index,0,0);
                            TraceItem *ipItem=new TraceItem(5,optionData,mutliIpv4Item);
                            mutliIpv4Item->appendChild(ipItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Protocol: %1 (%2)").arg(multiIpv4->L4Protocol).arg(multiIpv4->L4Protocol==0x6?"TCP":"UDP");
                            beginInsertRows(mutliIpv4Index,1,1);
                            TraceItem *protocolItem=new TraceItem(5,optionData,mutliIpv4Item);
                            mutliIpv4Item->appendChild(protocolItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Port: %1").arg(multiIpv4->portNumber);
                            beginInsertRows(mutliIpv4Index,2,2);
                            TraceItem *portItem=new TraceItem(5,optionData,mutliIpv4Item);
                            mutliIpv4Item->appendChild(portItem);
                            endInsertRows();
                            break;
                        }
                        case Ipv6MultiEndPointOption_Tp:
                        {
                            QList<QVariant> optionData;
                            QString optionStr;
                            auto multiIpv6=static_cast<MulticastIpv6Option*>(option.get());
                            optionStr+=QString("%1: IPv6 Multi Endpoint Option (%2:%3 (%4))").arg(opIndex)
                                    .arg(multiIpv6->ipv6MultiAddr.data())
                                    .arg(multiIpv6->portNumber)
                                    .arg(multiIpv6->L6Protocol==0x6?"TCP":"UDP");
                            optionData<<optionStr;
                            beginInsertRows(optionHeadIndex,opIndex,opIndex);
                            TraceItem *mutliIpv6Item=new TraceItem(4,optionData,optionHeadItem);
                            optionHeadItem->appendChild(mutliIpv6Item);
                            endInsertRows();

                            QModelIndex mutliIpv6Index=indexFromItem(mutliIpv6Item);
                            optionData.clear();
                            optionData<<QString("IPv6 Address: %1").arg(multiIpv6->ipv6MultiAddr.data());
                            beginInsertRows(mutliIpv6Index,0,0);
                            TraceItem *ipItem=new TraceItem(5,optionData,mutliIpv6Item);
                            mutliIpv6Item->appendChild(ipItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Protocol: %1 (%2)").arg(multiIpv6->L6Protocol).arg(multiIpv6->L6Protocol==0x6?"TCP":"UDP");
                            beginInsertRows(mutliIpv6Index,1,1);
                            TraceItem *protocolItem=new TraceItem(5,optionData,mutliIpv6Item);
                            mutliIpv6Item->appendChild(protocolItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Port: %1").arg(multiIpv6->portNumber);
                            beginInsertRows(mutliIpv6Index,2,2);
                            TraceItem *portItem=new TraceItem(5,optionData,mutliIpv6Item);
                            mutliIpv6Item->appendChild(portItem);
                            endInsertRows();
                            break;
                        }
                        case Ipv4SdEndPointOption_Tp:
                        {
                            auto sdIpv4=static_cast<Ipv4EndpointSdOption*>(option.get());
                            QList<QVariant> optionData;
                            QString optionStr;
                            optionStr+=QString("%1: IPv4 SD Endpoint Option (%2:%3 (%4))").arg(opIndex)
                                    .arg(uint32ToIpString(sdIpv4->ipV4Addr))
                                    .arg(sdIpv4->portNumber)
                                    .arg(sdIpv4->L4Protocol==0x6?"TCP":"UDP");
                            optionData<<optionStr;
                            beginInsertRows(optionHeadIndex,opIndex,opIndex);
                            TraceItem *ipv4Item=new TraceItem(4,optionData,optionHeadItem);
                            optionHeadItem->appendChild(ipv4Item);
                            endInsertRows();

                            QModelIndex ipv4Index=indexFromItem(ipv4Item);
                            optionData.clear();
                            optionData<<QString("Length: %1").arg(sdIpv4->len);
                            beginInsertRows(ipv4Index,0,0);
                            TraceItem *lengthItem=new TraceItem(5,optionData,ipv4Item);
                            ipv4Item->appendChild(lengthItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Type: %1").arg((int)sdIpv4->type);
                            beginInsertRows(ipv4Index,1,1);
                            TraceItem *typeItem=new TraceItem(5,optionData,ipv4Item);
                            ipv4Item->appendChild(typeItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Reserved: %1").arg(Utils::Base::formatHexNumNo0x(sdIpv4->reserved));
                            beginInsertRows(ipv4Index,2,2);
                            TraceItem *reservedItem=new TraceItem(5,optionData,ipv4Item);
                            ipv4Item->appendChild(reservedItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("IPv4 Address: %1").arg(uint32ToIpString(sdIpv4->ipV4Addr));
                            beginInsertRows(ipv4Index,3,3);
                            TraceItem *ipAddressItem=new TraceItem(5,optionData,ipv4Item);
                            ipv4Item->appendChild(ipAddressItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Reserved 2: %1").arg(Utils::Base::formatHexNumNo0x(sdIpv4->reserved2));
                            beginInsertRows(ipv4Index,4,4);
                            TraceItem *reserved2Item=new TraceItem(5,optionData,ipv4Item);
                            ipv4Item->appendChild(reserved2Item);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Protocol: %1 (%2)").arg(sdIpv4->L4Protocol).arg(sdIpv4->L4Protocol==0x6?"TCP":"UDP");
                            beginInsertRows(ipv4Index,5,5);
                            TraceItem *protocolItem=new TraceItem(5,optionData,ipv4Item);
                            ipv4Item->appendChild(protocolItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Port: %1").arg(sdIpv4->portNumber);
                            beginInsertRows(ipv4Index,6,6);
                            TraceItem *portNumberItem=new TraceItem(5,optionData,ipv4Item);
                            ipv4Item->appendChild(portNumberItem);
                            endInsertRows();
                            break;
                        }
                        case Ipv6SdEndPointOption_Tp:
                        {
                            QList<QVariant> optionData;
                            QString optionStr;
                            auto ipv6Option=static_cast<Ipv6EndpointSdOption*>(option.get());
                            optionStr+=QString("%1: IPv6 SD Endpoint Option (%2:%3 (%4))").arg(opIndex)
                                    .arg(ipv6Option->ipv6Addr.data())
                                    .arg(ipv6Option->portNumber)
                                    .arg(ipv6Option->L6Protocol==0x6?"TCP":"UDP");
                            optionData<<optionStr;
                            beginInsertRows(optionHeadIndex,opIndex,opIndex);
                            TraceItem *ipv6Item=new TraceItem(4,optionData,optionHeadItem);
                            optionHeadItem->appendChild(ipv6Item);
                            endInsertRows();

                            QModelIndex ipv6Index=indexFromItem(ipv6Item);
                            optionData.clear();
                            optionData<<QString("Length: %1").arg(ipv6Option->len);
                            beginInsertRows(ipv6Index,0,0);
                            TraceItem *lengthItem=new TraceItem(5,optionData,ipv6Item);
                            ipv6Item->appendChild(lengthItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Type: %1").arg((int)ipv6Option->type);
                            beginInsertRows(ipv6Index,1,1);
                            TraceItem *typeItem=new TraceItem(5,optionData,ipv6Item);
                            ipv6Item->appendChild(typeItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Reserved: %1").arg(Utils::Base::formatHexNumNo0x(ipv6Option->reserved));
                            beginInsertRows(ipv6Index,2,2);
                            TraceItem *reservedItem=new TraceItem(5,optionData,ipv6Item);
                            ipv6Item->appendChild(reservedItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("IPv6 Address: %1").arg(ipv6Option->ipv6Addr.data());
                            beginInsertRows(ipv6Index,3,3);
                            TraceItem *ipAddressItem=new TraceItem(5,optionData,ipv6Item);
                            ipv6Item->appendChild(ipAddressItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Reserved 2: %1").arg(Utils::Base::formatHexNumNo0x(ipv6Option->reserved2));
                            beginInsertRows(ipv6Index,4,4);
                            TraceItem *reserved2Item=new TraceItem(5,optionData,ipv6Item);
                            ipv6Item->appendChild(reserved2Item);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Protocol: %1 (%2)").arg(ipv6Option->L6Protocol).arg(ipv6Option->L6Protocol==0x6?"TCP":"UDP");
                            beginInsertRows(ipv6Index,5,5);
                            TraceItem *protocolItem=new TraceItem(5,optionData,ipv6Item);
                            ipv6Item->appendChild(protocolItem);
                            endInsertRows();

                            optionData.clear();
                            optionData<<QString("Port: %1").arg(ipv6Option->portNumber);
                            beginInsertRows(ipv6Index,6,6);
                            TraceItem *portNumberItem=new TraceItem(5,optionData,ipv6Item);
                            ipv6Item->appendChild(portNumberItem);
                            endInsertRows();
                            break;
                        }
                        }
                        opIndex++;
                    }

                }
            }
            else
            {
                for(auto &parseResult:parseResultVec)
                {
                    QList<QVariant> headData;
                    headData<<QString("SOME/IP Protocol (Service ID: %1, Method ID: %2, Length: %3)").arg(Utils::Base::formatHexNumDigtal(parseResult->head.serviceId,4))
                              .arg(Utils::Base::formatHexNumDigtal(parseResult->head.methodId,4))
                              .arg(parseResult->head.len);

                    beginInsertRows(curModlIdx,0,0);
                    TraceItem *headItem = new TraceItem(2,headData,curItem);
                    curItem->appendChild(headItem);
                    endInsertRows();

                    QModelIndex headIndex=indexFromItem(headItem);
                    headData.clear();
                    headData<<QString("Service ID: %1 (%2)").arg(Utils::Base::formatHexNumDigtal(parseResult->head.serviceId,4))
                              .arg(AppSingleton<ArxmlServiceInfo>::instance().getServiceNameByServiceId(parseResult->head.serviceId).isEmpty()?"Unknow":AppSingleton<ArxmlServiceInfo>::instance().getServiceNameByServiceId(parseResult->head.serviceId));
                    beginInsertRows(headIndex,0,0);
                    TraceItem *serviceIdItem=new TraceItem(3,headData,headItem);
                    headItem->appendChild(serviceIdItem);
                    endInsertRows();

                    headData.clear();
                    uint16_t tmpMethodId=parseResult->head.methodId;
                    QString methodIdStr=QString("Method ID: %1").arg(Utils::Base::formatHexNumDigtal(parseResult->head.methodId,4));
                    QString methodInfo;
                    if(parseResult->head.messageType==NOTIFYCATION)
                    {
                        tmpMethodId&=0x7fff;
                        methodInfo=AppSingleton<ArxmlServiceInfo>::instance().getFieldNameByNotifierId(parseResult->head.serviceId,tmpMethodId);
                    }
                    else
                    {
                        methodInfo=AppSingleton<ArxmlServiceInfo>::instance().getMethodNameByMethodId(parseResult->head.serviceId,parseResult->head.methodId);
                        if(methodInfo.isEmpty())
                        {
                            methodInfo=AppSingleton<ArxmlServiceInfo>::instance().getFieldNameByGettingSettingId(parseResult->head.serviceId,parseResult->head.methodId);
                        }
                    }
                    if(!methodInfo.isEmpty())
                    {
                        methodIdStr+=QString(" (%1)").arg(methodInfo);
                    }
                    headData<<methodIdStr;
                    beginInsertRows(headIndex,1,1);
                    TraceItem *methodIdItem=new TraceItem(3,headData,headItem);
                    headItem->appendChild(methodIdItem);
                    endInsertRows();

                    headData.clear();
                    headData<<QString("Length: %1").arg(parseResult->head.len);
                    beginInsertRows(headIndex,2,2);
                    TraceItem *lengthItem=new TraceItem(3,headData,headItem);
                    headItem->appendChild(lengthItem);
                    endInsertRows();

                    headData.clear();
                    headData<<QString("Client ID: %1").arg(Utils::Base::formatHexNumDigtal(parseResult->head.clientId,4));
                    beginInsertRows(headIndex,3,3);
                    TraceItem *cliIdItem=new TraceItem(3,headData,headItem);
                    headItem->appendChild(cliIdItem);
                    endInsertRows();

                    headData.clear();
                    headData<<QString("Session ID: %1").arg(Utils::Base::formatHexNumDigtal(parseResult->head.sessionId,4));
                    beginInsertRows(headIndex,4,4);
                    TraceItem *sessionIdItem=new TraceItem(3,headData,headItem);
                    headItem->appendChild(sessionIdItem);
                    endInsertRows();

                    headData.clear();
                    headData<<QString("SOME/IP Version: %1").arg(Utils::Base::formatHexNumDigtal(parseResult->head.protocolVersion));
                    beginInsertRows(headIndex,5,5);
                    TraceItem *versionItem=new TraceItem(3,headData,headItem);
                    headItem->appendChild(versionItem);
                    endInsertRows();

                    headData.clear();
                    headData<<QString("Interface Version: %1").arg(Utils::Base::formatHexNumDigtal(parseResult->head.interfaceVersion));
                    beginInsertRows(headIndex,6,6);
                    TraceItem *interfaceItem=new TraceItem(3,headData,headItem);
                    headItem->appendChild(interfaceItem);
                    endInsertRows();

                    headData.clear();
                    headData<<QString("Message Type: %1").arg(Utils::Base::formatHexNumDigtal(parseResult->head.messageType))
                              .arg(someIpMsgTypeConvertToStr(parseResult->head.messageType));
                    beginInsertRows(headIndex,7,7);
                    TraceItem *msTypeItem=new TraceItem(3,headData,headItem);
                    headItem->appendChild(msTypeItem);
                    endInsertRows();

                    QModelIndex msTypeIndex=indexFromItem(msTypeItem);
                    headData.clear();
                    headData<<QString(".%1.. .... = Message Type Ack Flag: %2").arg(parseResult->head.messageType&0x40)
                              .arg(parseResult->head.messageType&0x40?"True":"False");
                    beginInsertRows(msTypeIndex,0,0);
                    TraceItem *msTypeSub1=new TraceItem(3,headData,msTypeItem);
                    msTypeItem->appendChild(msTypeSub1);
                    endInsertRows();

                    headData.clear();
                    headData<<QString("..%1. .... = Message Type Tp Flag: %2").arg(parseResult->head.messageType&0x20)
                              .arg(parseResult->head.messageType&0x20?"True":"False");
                    beginInsertRows(msTypeIndex,1,1);
                    TraceItem *msTypeSub2=new TraceItem(3,headData,msTypeItem);
                    msTypeItem->appendChild(msTypeSub2);
                    endInsertRows();

                    headData.clear();
                    headData<<QString("Return Code: %1 (%2)").arg(Utils::Base::formatHexNumDigtal(parseResult->head.returnCode))
                              .arg(someIpReturnCodeConvertToStr(SomeIpReturnCode(parseResult->head.returnCode)));
                    beginInsertRows(headIndex,8,8);
                    TraceItem *returnItem=new TraceItem(3,headData,headItem);
                    headItem->appendChild(returnItem);
                    endInsertRows();

                    headData.clear();
                    headData<<QString("Payload: %1").arg(QString(QByteArray(parseResult->msgData.data(),parseResult->msgData.size()).toHex().toLower()));
                    beginInsertRows(headIndex,9,9);
                    TraceItem *payLoadItem=new TraceItem(3,headData,headItem);
                    headItem->appendChild(payLoadItem);
                    endInsertRows();
                }
            }
        }

    }
    else
    {
        // 对诊断数据进行解析
        DiagnosticData diagnosticData;
        int extendRows=curItem->childCount();
        beginRemoveRows(curModlIdx,0,extendRows-1);
        curItem->removeChilds();
        endRemoveRows();
        auto dataframe=curItem->getDataFrame();
        auto doipDataFrame=curItem->getDoipDataFrame();
        if(dataframe)
        {
            diagnosticData.m_rawData.resize(dataframe->rxMsg->dataLeng);
            memcpy(diagnosticData.m_rawData.data(),dataframe->rxMsg->data.normalLenData,dataframe->rxMsg->dataLeng);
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
