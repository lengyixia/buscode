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
    qDebug()<<"data:"<<data.toHex(' ').toUpper();
    DiagnosticData diagnosticData{data,dataframe->getProtocol(),dataframe->getId(),QString{},QString{},QString{},false,QByteArray{}};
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
    qDebug() << "index: "<< index;
//    m_lastSearchText.clear();
    //获取该行
    TraceItem *curItem = static_cast<TraceItem*>(index.internalPointer());
    if(curItem->getLevel() != 1) return;
    if(curItem->childCount() != 0) return;
    if(!curItem->isDiagnoseItem())
    {
        auto dataframe = curItem->getDataFrame();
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
            subFunctionData<<QString("Sub Functiuon : %1").arg(diagnosticData.m_subfunction);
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
            logicTargetData<<QString("Source Address : %1").arg(diagnosticData.m_doipLogicTargetAddress.toHex().data());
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
            return (uint64_t)doipFrame->time.stamp.time_t*1000000+(uint64_t)doipFrame->time.stamp.millisecond*1000+doipFrame->time.stamp.microsecond;
        }
        QDateTime curTime = QDateTime::fromMSecsSinceEpoch((uint64_t)doipFrame->time.stamp.time_t*1000+doipFrame->time.stamp.millisecond);
        return curTime.toString("yyyy-MM-dd hh:mm:ss.zzz") + QString("%1").arg(doipFrame->time.stamp.microsecond,3,10,QChar('0'));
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
        qDebug() << "recursivelySearching";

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
