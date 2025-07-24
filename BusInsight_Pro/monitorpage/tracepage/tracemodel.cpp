#include "tracemodel.h"
#include "traceitem.h"
#include <QDebug>
#include <QTreeView>
#include <QQueue>
#include <QTimer>
#include "busdataframe.h"
#include "utils.h"
#include "DiagnosticParser.h"
#include "diagnosewindow.h"
#include <QtMath>
#include <QScrollBar>
#include "someiphelp.h"
#include "dysomeip.h"
#include "SomeipRawDataParsed.h"
#include "arxmlserviceinfo.h"


TraceModel::TraceModel(QTreeView *view, QObject *parent, bool hasLimit)
    : QAbstractItemModel(parent)
    , m_hasLimit(hasLimit)
    , m_view(view)
    , m_timeMode(TraceTimeMode::Absoule)
{
    m_headerList << tr("Time") << tr("Name") << tr("Chn") << tr("ID") << tr("Cycle") << tr("Frame Type")
                 << tr("Brs") << tr("Dir")  << tr("Data Len")<<tr("Checksum") << tr("Error Info") << tr("Data");
    m_rootItem = new TraceItem( 0,QList<QVariant>(),nullptr);

    //进度条释放鼠标事件
    connect(m_view->verticalScrollBar(), &QScrollBar::sliderReleased, this, [this]() {
        QScrollBar *scrollBar = m_view->verticalScrollBar();
        isSliderInBottom=scrollBar->value() == scrollBar->maximum();
    });
    //进度条按下鼠标事件
    connect(m_view->verticalScrollBar(), &QScrollBar::sliderPressed, this, [this]() {
        isSliderInBottom=false;
    });

}

TraceModel::~TraceModel()
{
    delete m_rootItem;
}

QVariant TraceModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal)
    {
        if(role == Qt::DisplayRole && section >= 0 && section < m_headerList.size())
        {
            return m_headerList.at(section);
        }
    }
    return QVariant();
}

QVariant TraceModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    TraceItem *item = static_cast<TraceItem*>(index.internalPointer());
    if (role == Qt::DisplayRole)
    {
        const int col = index.column();
        if(col == TraceColumn::TIME_COL && item->getLevel() == 1)
        {
            return getTimeStamp(index,item);
        }
        return item->data(col);
    }
    return QVariant();
}

QModelIndex TraceModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!hasIndex(row, column, parent))
        return QModelIndex();

    TraceItem *parentItem;

    if (!parent.isValid())
        parentItem = m_rootItem;
    else
        parentItem = static_cast<TraceItem*>(parent.internalPointer());

    TraceItem *childItem = parentItem->child(row);
    if (childItem)
        return createIndex(row, column, childItem);
    else
        return QModelIndex();
}

QModelIndex TraceModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return QModelIndex();

    TraceItem *childItem = static_cast<TraceItem*>(index.internalPointer());
    TraceItem *parentItem = childItem->parentItem();

    if (parentItem == m_rootItem || parentItem == nullptr)
        return QModelIndex();

    return createIndex(parentItem->row(), 0, parentItem);
}

int TraceModel::rowCount(const QModelIndex &parent) const
{
    TraceItem *parentItem;
    if (parent.column() > 0)
        return 0;

    if (!parent.isValid())
        parentItem = m_rootItem;
    else
        parentItem = static_cast<TraceItem*>(parent.internalPointer());

    return parentItem->childCount();
}

int TraceModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_headerList.size();
}

bool TraceModel::hasChildren(const QModelIndex &parent) const
{
    if(!parent.isValid()) return true;

    TraceItem *item = static_cast<TraceItem*>(parent.internalPointer());
    return item->getLevel() == 1 || item->childCount() > 0;
}

QString TraceModel::buildValueStringStr(const SigValueInfo &info)
{
    if (!info.valueDescription.isEmpty()) {
        return info.valueDescription;
    }

    if (info.unit == '-') {
        return info.valueString;
    } else {
        return info.valueString + " " + info.unit;
    }
}

//设置模型后使用
void TraceModel::setViewColumnWidth()
{
    //设置列宽
//    QVector<int> widths = {
//      100,70,80,76,46,110,50,40,75,80
//    };
    for(int i =0;i<m_headerList.size();++i)
    {
        m_view->setColumnWidth(i,80);
    }
}

void TraceModel::setMaxRow(int row)
{
    m_maxRow = row;
}

void TraceModel::appendData(const std::shared_ptr<BusDataFrame> &dataframe)
{
    QByteArray data((char*)dataframe->rxMsg->data,dataframe->rxMsg->dataLeng);

    DiagnosticData diagnosticData{data,dataframe->getProtocol(),dataframe->getId(),QString{},QString{},QString{},false,QByteArray{}};
    DiagnosticParser::parse(diagnosticData);
    diagnosticData.print();
    /// @date: 2024.06.28 change by jyq
    /// @brief:鼠标滚轮上滑下拉相应操作
    ///
    if (isSliderInBottom||m_rootItem->childCount()<m_maxRow)
    {
        m_lastSearchText.clear();
        m_rootItem->appendChild(new TraceItem(1,dataframe,m_rootItem));

    }else
    {
        return;
    }
}

void TraceModel::appendData(const std::shared_ptr<DgDoIpData> &dataframe)
{

    QByteArray data((char*)dataframe->rawData.data(),dataframe->rawData.length());
    qDebug()<<"data:"<<data.toHex(' ').toUpper();
    DiagnosticData diagnosticData{data,PROTOCOL::BusETHERNET,0,QString{},QString{},QString{},false,QByteArray{}};
    DiagnosticParser::parse(diagnosticData);
    qDebug()<<"diagnosticData.m_frameType:"<<diagnosticData.m_frameType
           <<"diagnosticData.m_service:"<<diagnosticData.m_service
          <<"diagnosticData.m_subfunction:"<<diagnosticData.m_subfunction
         <<" is request:"<<diagnosticData.m_isRequst
        <<" m_otherData"<<diagnosticData.m_otherData.toHex()
       <<" sa:"<<diagnosticData.m_doipLogicSourceAddress.toHex()
      <<" ta:"<<diagnosticData.m_doipLogicTargetAddress.toHex()
     <<" nad:"<<diagnosticData.m_nad.toHex()
    <<"can ta:"<<Qt::hex<<diagnosticData.m_frameId<<Qt::dec;

    if (isSliderInBottom||m_rootItem->childCount()<m_maxRow)
    {
        m_lastSearchText.clear();
        m_rootItem->appendChild(new TraceItem(1,dataframe,m_rootItem));

    }else
    {
        return;
    }
}

void TraceModel::appendData(const std::shared_ptr<SomeIpRawData> ethRawData)
{
    if (isSliderInBottom||m_rootItem->childCount()<m_maxRow)
    {
        m_lastSearchText.clear();
        m_rootItem->appendChild(new TraceItem(1,ethRawData,m_rootItem));
    }
    else
    {
        return;
    }
}

void TraceModel::removeExcessData()
{
    int count = m_rootItem->childCount();
    if(count>m_maxRow)
    {
        m_rootItem->removeChilds(0,count-m_maxRow);
    }
}

void TraceModel::removeAllData()
{
    beginResetModel();
    m_lastSearchText.clear();
    m_rootItem->removeChilds();
    endResetModel();
}

void TraceModel::updateUi()
{
    /// @date: 2024.08.17 change by mahg
    /// @brief:功能优化，当不在最下边，但是条数没达到最大时，继续增加条目，但是页面保持不变，进度条自动移动
//    /// @date: 2024.08.07 change by mahg
//    /// @brief:当进度条不在最下边时，停止刷新页面，防止没法展开信号
//    if(!isSliderInBottom)
//        return;
    /// @date: 2024.06.21 change by jyq
    /// @brief:鼠标滚轮上滑下拉相应操作
    QScrollBar *scrollBar = m_view->verticalScrollBar();
    int scrollPosition = scrollBar->value();
    int maxScroll = scrollBar->maximum();

    bool atBottom = (scrollPosition == maxScroll);

    beginResetModel();
    endResetModel();

    // 只有当视图在底部时才自动滚动到底部
    if (atBottom)
    {
        m_view->scrollToBottom();
    }
    else
    {
        /// @date: 2024.08.17 change by mahg
        /// @brief:滚动条自动移动，保持页面不变
        scrollBar->setMaximum(m_rootItem->childCount());
//        scrollBar->setValue(scrollPosition);
    }
}

void TraceModel::collapsed(const QModelIndex &index)
{
    m_lastSearchText.clear();
    //获取该行
    TraceItem *curItem = static_cast<TraceItem*>(index.internalPointer());
    if(curItem->getLevel() != 1) return;

    beginRemoveRows(index,0,curItem->childCount()-1);
    curItem->removeChilds();
    endRemoveRows();
}

void TraceModel::expanded(const QModelIndex &index)
{
    //获取该行
    TraceItem *curItem = static_cast<TraceItem*>(index.internalPointer());
    if(curItem->getLevel() != 1) return;
    if(curItem->childCount() != 0) return;
    if(!curItem->isDiagnoseItem())
    {
        auto dataframe = curItem->getDataFrame();
        auto someIpFrame=curItem->getSomeipDataFrame();
        if(dataframe)
        {
            //添加长度行
            QList<QVariant> lengthdata;
            lengthdata << QString("RAW DATA: length = %1").arg(dataframe->rxMsg->dataLeng);
            beginInsertRows(index,0,0);
            TraceItem *lengthitem = new TraceItem(2,lengthdata,curItem);
            curItem->appendChild(lengthitem);
            endInsertRows();
            //添加详细数据行
            const QModelIndex &lengthItemIdx = this->index(0,0,index);
            int detailRowCount = qCeil(static_cast<double>(dataframe->rxMsg->dataLeng) / 16);
            beginInsertRows(lengthItemIdx,0,detailRowCount-1);
            for(int i =0;i<detailRowCount;++i)
            {
                int startIdx = i * 16;
                int len = qMin(16,dataframe->rxMsg->dataLeng-startIdx);
                QByteArray trunk((char*)(dataframe->rxMsg->data+startIdx),len);
                QList<QVariant> detaildata;
                detaildata << QString("0x%1: %2").arg(i*16,4,16,QChar('0')).arg(Utils::Base::formatByteArray(&trunk));
                lengthitem->appendChild(new TraceItem(3,detaildata,lengthitem));
            }
            endInsertRows();
            //添加信号行
            auto& mp=dataframe->getSigMap();
            int sigRowCount = mp.size();
            if(sigRowCount<=0) return;
            beginInsertRows(index,1,sigRowCount);
            for(auto it =mp.constBegin();it!=mp.constEnd();++it)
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
        if(someIpFrame)
        {
            SomeIpRawDataParsedVec parseResultVec;
            int ret=parseSomeIpRawData((wb_int8_t*)someIpFrame->m_pethRawData->data,someIpFrame->getDataLen(),parseResultVec);
            if(ret)
                return;
            // 首先判断报文是否是SD报文
            if(someIpFrame->m_pethRawData->isSomeIpSd)
            {
                for(auto &parseResult:parseResultVec)
                {
                    // head
                    QList<QVariant> headData;
                    headData<<QString("SOME/IP Protocol (Service ID: %1, Method ID: %2, Length: %3)").arg(Utils::Base::formatHexNumDigtal(parseResult->head.serviceId,4))
                                                                                                     .arg(Utils::Base::formatHexNumDigtal(parseResult->head.methodId,4))
                                                                                                     .arg(parseResult->head.len);
                    beginInsertRows(index,0,0);
                    TraceItem *headItem = new TraceItem(2,headData,curItem);
                    curItem->appendChild(headItem);
                    endInsertRows();
                    // 为head节点添加子节点
                    QList<QVariant> headSubData;
                    headSubData<<QString("Service ID: %1").arg(Utils::Base::formatHexNumDigtal(parseResult->head.serviceId,4));
                    QModelIndex headIndex=indexFromItem(headItem);
                    if(!headIndex.isValid())
                        return;
                    beginInsertRows(headIndex,0,0);
                    TraceItem *idItem = new TraceItem(3,headSubData,headItem);
                    headItem->appendChild(idItem);
                    endInsertRows();

                    headSubData.clear();
                    headSubData<<QString("Method ID: %1").arg(Utils::Base::formatHexNumDigtal(parseResult->head.methodId,4));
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
                    headSubData<<QString("Client ID: %1").arg(Utils::Base::formatHexNumDigtal(parseResult->head.clientId,4));
                    beginInsertRows(headIndex,3,3);
                    TraceItem *clientIdItem = new TraceItem(3,headSubData,headItem);
                    headItem->appendChild(clientIdItem);
                    endInsertRows();

                    headSubData.clear();
                    headSubData<<QString("Session ID: %1").arg(Utils::Base::formatHexNumDigtal(parseResult->head.sessionId,4));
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
                    TraceItem *msTypeSub1=new TraceItem(4,headSubData,messageTpItem);
                    messageTpItem->appendChild(msTypeSub1);
                    endInsertRows();

                    headSubData.clear();
                    headSubData<<QString("..%1. .... = Message Type Tp Flag: %2").arg(parseResult->head.messageType&0x20)
                                 .arg(parseResult->head.messageType&0x20?"True":"False");
                    beginInsertRows(messageTpIndex,1,1);
                    TraceItem *msTypeSub2=new TraceItem(4,headSubData,messageTpItem);
                    messageTpItem->appendChild(msTypeSub2);
                    endInsertRows();

                    headSubData.clear();
                    headSubData<<QString("Return Code: %1 (%2)").arg(Utils::Base::formatHexNum(parseResult->head.returnCode))
                                 .arg(someIpReturnCodeConvertToStr((SomeIpReturnCode)parseResult->head.returnCode));
                    beginInsertRows(headIndex,8,8);
                    TraceItem *returnCodeItem = new TraceItem(3,headSubData,headItem);
                    headItem->appendChild(returnCodeItem);
                    endInsertRows();

                    QList<QVariant> serviceProtcolData;
                    serviceProtcolData<<QString("SOME/IP Service Discovery Protocol");
                    beginInsertRows(index,1,1);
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
                            entryTypeStr="Find Service";
                        else if(entryType==OFFERSERVICE)
                            entryTypeStr="Offer Service";
                        else if(entryType==SUBSCRIBE_EVENTGROUP)
                            entryTypeStr="Subscribe EventGroup";
                        else if(entryType==SUBSCRIBE_ACK)
                            entryTypeStr="Subscribe EventGroup Ack";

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
                        entryData<<QString("%1 Entry (Service ID %2, Instance ID %3, Version %4, Options: %5)")
                                   .arg(entryTypeStr)
                                   .arg(Utils::Base::formatHexNumDigtal(entry->serviceId,4))
                                   .arg(Utils::Base::formatHexNumDigtal(entry->instanceId,4))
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
                        QString serviceName=AppSingleton<ArxmlServiceInfo>::instance().getServiceNameByServiceId(entry->serviceId);
                        if(serviceName.isEmpty())
                        {
                            entryData<<QString("Service ID: %1").arg(Utils::Base::formatHexNumDigtal(entry->serviceId,4));
                        }
                        else
                        {
                            entryData<<QString("Service ID: %1 (%2)").arg(Utils::Base::formatHexNumDigtal(entry->serviceId,4))
                                       .arg(serviceName);
                        }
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

                    beginInsertRows(index,0,0);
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
                    TraceItem *msTypeSub1=new TraceItem(4,headData,msTypeItem);
                    msTypeItem->appendChild(msTypeSub1);
                    endInsertRows();

                    headData.clear();
                    headData<<QString("..%1. .... = Message Type Tp Flag: %2").arg(parseResult->head.messageType&0x20)
                              .arg(parseResult->head.messageType&0x20?"True":"False");
                    beginInsertRows(msTypeIndex,1,1);
                    TraceItem *msTypeSub2=new TraceItem(4,headData,msTypeItem);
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
            beginInsertRows(index,0,0);
            TraceItem *lengthitem = new TraceItem(2,frameTypeData,curItem);
            curItem->appendChild(lengthitem);
            endInsertRows();
        }
        if(!diagnosticData.m_service.isEmpty())
        {
            QList<QVariant> serviceData;
            serviceData<<QString("Service : %1").arg(diagnosticData.m_service);
            beginInsertRows(index,1,1);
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
            beginInsertRows(index,2,2);
            TraceItem *subFunctionItem = new TraceItem(2,subFunctionData,curItem);
            curItem->appendChild(subFunctionItem);
            endInsertRows();
        }
        if(!diagnosticData.m_doipLogicSourceAddress.isEmpty())
        {
            QList<QVariant> logicSourceData;
            logicSourceData<<QString("Source Address : %1").arg(diagnosticData.m_doipLogicSourceAddress.toHex().data());
            beginInsertRows(index,3,3);
            TraceItem *sourceAddressItem = new TraceItem(2,logicSourceData,curItem);
            curItem->appendChild(sourceAddressItem);
            endInsertRows();
        }
        if(!diagnosticData.m_doipLogicTargetAddress.isEmpty())
        {
            QList<QVariant> logicTargetData;
            logicTargetData<<QString("Target Address : %1").arg(diagnosticData.m_doipLogicTargetAddress.toHex().data());
            beginInsertRows(index,4,4);
            TraceItem *targetAddressItem = new TraceItem(2,logicTargetData,curItem);
            curItem->appendChild(targetAddressItem);
            endInsertRows();
        }
        // nad信息仅lin诊断消息会存在该字段
        if(!diagnosticData.m_nad.isEmpty())
        {
            QList<QVariant> nadData;
            nadData<<QString("Source Address : %1").arg(diagnosticData.m_nad.toHex().data());
            beginInsertRows(index,5,5);
            TraceItem *nadItem = new TraceItem(2,nadData,curItem);
            curItem->appendChild(nadItem);
            endInsertRows();
        }
        if(!diagnosticData.m_otherData.isEmpty())
        {
            QList<QVariant> otherData;
            otherData<<QString("Other Data : %1").arg(diagnosticData.m_otherData.toHex(' ').toUpper().toStdString().data());
            beginInsertRows(index,6,6);
            TraceItem *otherDataItem = new TraceItem(2,otherData,curItem);
            curItem->appendChild(otherDataItem);
            endInsertRows();
        }
        // 添加uds服务行
        QList<QVariant> lengthdata;
//        lengthdata<<QString("Frame Type: %1").arg()
        // 添加zlx
        // 如果流控帧显示maxblock
        //
    }

}

void TraceModel::expandAllItems()
{
    int rowCount = this->rowCount();
    QModelIndex index = this->index(0, 0);
    for(int row = 0; row < rowCount; ++row)
    {
        QModelIndex Index = index.sibling(row,0);
        if (Index.isValid()) // 如果父项无效，即没有父项
        {
            qDebug() << "expanded index : "<<Index;
            expanded(Index); // 展开该行
            this->updateUi();
            rowCount = this->rowCount(); // 重新获取 rowCount
        }
    }
}

QVariant TraceModel::getTimeStamp(const QModelIndex &index,TraceItem *item) const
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
            /// @date: 2024.05.16 change by jyq
            /// @brief:非折叠模式下，相对时间为trace中下一帧较上一帧得时间。
            /// @date: 2025.05.29 change by mahg
            /// @brief:当有过滤时，应该显示过滤后的上下2行相差的时间
        //     quint64 tsPrev = 0;
        //     QModelIndex prevIndex = index.sibling(index.row()-1, index.column());
        //     if (prevIndex.isValid()) {
        //         TraceItem *prevItem = static_cast<TraceItem*>(prevIndex.internalPointer());
        //         tsPrev = prevItem->getDataFrame()->absolutTime;
        //         showTime = frame->absolutTime - tsPrev;
        //     }else{
        //         showTime = 0;
        //     }
            //改为 直接返回时间，在代理  model中处理此情形
            return frame->absolutTime;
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
            return doipFrame->absoluteTime;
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
            return someipFrame->absoluteTime;
        }
        uint64_t timeStamp=someipFrame->getTimeStamp();
        QDateTime curTime = QDateTime::fromMSecsSinceEpoch(timeStamp/1000);
        return curTime.toString("yyyy-MM-dd hh:mm:ss.zzz") + QString("%1").arg(timeStamp%1000,3,10,QChar('0'));
    }
    return QVariant();
}

QModelIndex TraceModel::searchText(const QString &text,bool findNext)
{
    if(text.isEmpty()) return QModelIndex();


    if(text != m_lastSearchText)
    {
        //展开所有匹配text的item。（jyq）
        findMatcherItem(QModelIndex(), text);

        m_lastSearchText = text;
        m_modelIndexList.clear();
        m_curShowIndex = -1;

        recursivelySearching(this,this->index(0,0).parent(),text,m_modelIndexList);
    }

    if(m_modelIndexList.size() == 0)
        return QModelIndex();

    if(m_curShowIndex==-1) findNext = true;
    if (findNext) {
        m_curShowIndex = (m_curShowIndex + 1) % m_modelIndexList.size();
    } else {
        m_curShowIndex = (m_curShowIndex - 1 + m_modelIndexList.size()) % m_modelIndexList.size();
    }

    return m_modelIndexList[m_curShowIndex];
}

void TraceModel::setSliderPosition(bool b)
{
    isSliderInBottom=b;
}

bool TraceModel::isOverMax() const
{
    return m_rootItem->childCount()>=m_maxRow;
}

QModelIndex TraceModel::indexFromItem(const TraceItem *item) const
{
    if (!item) return QModelIndex();
        return findItemInTree(item, QModelIndex());  // 从根节点开始查找
}

void TraceModel::continueAppendData(bool)
{
    m_view->scrollToBottom();
}

void TraceModel::recursivelySearching(QAbstractItemModel *model, const QModelIndex &parent, const QString &text, QModelIndexList &result)
{
    int rowCount = model->rowCount(parent);
    int colCount = model->columnCount(parent);

    for (int row = 0; row < rowCount; ++row)
    {
        for (int col = 0; col < colCount; ++col)
        {
            QModelIndex index = model->index(row, col, parent);
            if (model->data(index).toString().contains(text, Qt::CaseInsensitive))
            {
                result.push_back(index);
            }
            recursivelySearching(model, index, text,result); // Recurse on the child items
        }
    }
}

bool TraceModel::findMatcherItem(const QModelIndex &start,const QVariant &value)
{
    QString text=value.toString();
    QModelIndex pare = parent(start);
    QModelIndex useIdex = this->index(0,0);
    if(!useIdex.isValid())
        return false;

    int rowFrom = useIdex.row();
    int rowTo = rowCount(pare);

    for (int r = rowFrom; r < rowTo; ++r) {

        useIdex=index(r, 0, pare); //第0列
        if(!useIdex.isValid())
            break;
        auto itm = static_cast<TraceItem *>(useIdex.internalPointer());

        //hard code search by signal name
        //maybe conflict with recursive search
        auto f = itm->getDataFrame();
        if (f != nullptr) {
            //为了查找方便，展开所有项
//            auto str=f->sigMap.keys().join(',');
//            if(str.contains(text,Qt::CaseInsensitive)&&itm->childCount()==0)
//            {
                expanded(useIdex);  //展开
                qDebug()<<"expand"<<useIdex;
//            }
        }
    }
    return false;
}

QModelIndex TraceModel::findItemInTree(const TraceItem *item, const QModelIndex &parent) const
{
    int rows = rowCount(parent);
        for (int row = 0; row < rows; ++row) {
            // 创建当前行的索引
            QModelIndex index = this->index(row, 0, parent);

            // 获取该索引对应的 TraceItem
            TraceItem* currentItem = static_cast<TraceItem*>(index.internalPointer());

            if (currentItem == item) {
                return index;  // 找到匹配项，返回索引
            }

            // 如果有子节点，递归查找
            if (hasChildren(index)) {
                QModelIndex childIndex = findItemInTree(item, index);
                if (childIndex.isValid()) {
                    return childIndex;  // 在子节点中找到匹配项
                }
            }
        }

        return QModelIndex();  // 未找到匹配项
}
