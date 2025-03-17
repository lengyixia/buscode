#include "tracesomeipmodel.h"
#include <QScrollBar>
#include <QDateTime>

TraceSomeipModel::TraceSomeipModel(QObject *parent)
    : QAbstractItemModel(parent)
{
    m_HeadList << "Time" << "Chn" << "Ports" << "VLAN" << "Dir" << "Protocol" << "Sender Node" << "Receive Node"
               << "Source Address" << "Destination Address" << "Source Port" << "Destination Port" << "Name" << "Data";
    p_rootItem = new SomeipTraceItem(0, QList<QVariant>(), nullptr);

    connect(m_view->verticalScrollBar(), &QScrollBar::sliderReleased, this, [this]() {
        QScrollBar *scrollBar = m_view->verticalScrollBar();
        isSliderInBottom=scrollBar->value() == scrollBar->maximum();
    });

    connect(m_view->verticalScrollBar(), &QScrollBar::sliderPressed, this, [this]() {
        isSliderInBottom=false;
    });
}

TraceSomeipModel::~TraceSomeipModel()
{
    delete p_rootItem;
}

QVariant TraceSomeipModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal)
    {
        if(role == Qt::DisplayRole && section >= 0 && section < m_HeadList.size())
        {
            return m_HeadList.at(section);
        }
    }
    return QVariant();
}

QVariant TraceSomeipModel::data(const QModelIndex &index, int role) const
{
    if(!index.isValid()) return QVariant();
    SomeipTraceItem *item = static_cast<SomeipTraceItem*>(index.internalPointer());
    if (role == Qt::DisplayRole)
    {
        const int col = index.column();
        if(col == SomeipTraceColumn::TIME_COL && item->getLevel() == 1)
        {
            return getTimeStamp(index,item);
        }
        return item->data(col);
    }
    return QVariant();

}

QModelIndex TraceSomeipModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!hasIndex(row, column, parent))
        return QModelIndex();
    SomeipTraceItem *parentItem;

    if (!parent.isValid())
        parentItem = p_rootItem;
    else
        parentItem = static_cast<SomeipTraceItem*>(parent.internalPointer());

    SomeipTraceItem *childItem = parentItem->child(row);
    if (childItem)
        return createIndex(row, column, childItem);
    else
        return QModelIndex();
}

QModelIndex TraceSomeipModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return QModelIndex();

    SomeipTraceItem *childItem = static_cast<SomeipTraceItem*>(index.internalPointer());
    SomeipTraceItem *parentItem = childItem->parentItem();

    if (parentItem == p_rootItem || parentItem == nullptr)
        return QModelIndex();

    return createIndex(parentItem->row(), 0, parentItem);
}

int TraceSomeipModel::rowCount(const QModelIndex &parent) const
{
    SomeipTraceItem *parentItem;
    if (parent.column() > 0)
        return 0;

    if (!parent.isValid())
        parentItem = p_rootItem;
    else
        parentItem = static_cast<SomeipTraceItem*>(parent.internalPointer());

    return parentItem->childCount();
}

int TraceSomeipModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_HeadList.size();
}

bool TraceSomeipModel::hasChildren(const QModelIndex &parent) const
{
    if(!parent.isValid()) return true;

    SomeipTraceItem *item = static_cast<SomeipTraceItem*>(parent.internalPointer());
    return item->getLevel() == 1 || item->childCount() > 0;
}

QVariant TraceSomeipModel::getTimeStamp(const QModelIndex &index, SomeipTraceItem *item) const
{
    if(!index.isValid()) return QVariant();
    auto frame = item->getDataFrame();
    qint64 showTime = -1;
    if(m_timeMode == TraceTimeMode::Absoule)
    {
//        showTime = frame->absolutTime;
    }
    else if(m_timeMode == TraceTimeMode::Relative)
    {
        /// @date: 2024.05.16 change by jyq
        /// @brief:非折叠模式下，相对时间为trace中下一帧较上一帧得时间。
        quint64 tsPrev = 0;
        QModelIndex prevIndex = index.sibling(index.row()-1, index.column());
        if (prevIndex.isValid()) {
            SomeipTraceItem *prevItem = static_cast<SomeipTraceItem*>(prevIndex.internalPointer());
//            tsPrev = prevItem->getDataFrame()->absolutTime;
//            showTime = frame->absolutTime - tsPrev;
        }else{
            showTime = 0;
        }
    }

    if(showTime != -1)
    {
        return QString("%1.%2").arg(showTime/1000000).arg(qAbs(showTime%1000000),6,10,QChar('0'));
    }

    //读取v1版本日志的数据，没有存系统时间，不显示该字段
//    if(frame->currentTime==0)
//    {
//        return QVariant();
//    }

//    QDateTime curTime = QDateTime::fromMSecsSinceEpoch(frame->currentTime/1000);
    //    return curTime.toString("yyyy-MM-dd hh:mm:ss.zzz") + QString("%1").arg(frame->currentTime%1000,3,10,QChar('0'));
}

void TraceSomeipModel::setViewColumnWidth()
{
    for(int i =0;i<m_HeadList.size();++i)
    {
        m_view->setColumnWidth(i,80);
    }
}

void TraceSomeipModel::setMaxRow(int row)
{
    m_maxRow = row;
}

void TraceSomeipModel::appendData(const std::shared_ptr<EthernetDataFrame> &dataframe)
{
    if (isSliderInBottom||p_rootItem->childCount()<m_maxRow)
    {
//        m_lastSearchText.clear();
        p_rootItem->appendChild(new SomeipTraceItem(1,dataframe,p_rootItem));

    }
    else
    {
        return;
    }
}

void TraceSomeipModel::removeExcessData()
{
    int count = p_rootItem->childCount();
    if(count>m_maxRow)
    {
        p_rootItem->removeChilds(0,count-m_maxRow);
    }
}

void TraceSomeipModel::removeAllData()
{
    beginResetModel();
//    m_lastSearchText.clear();
    p_rootItem->removeChilds();
    endResetModel();
}

void TraceSomeipModel::updateUi()
{
    QScrollBar *scrollBar = m_view->verticalScrollBar();
    int scrollPosition = scrollBar->value();
    int maxScroll = scrollBar->maximum();

    bool atBottom = (scrollPosition == maxScroll);

    beginResetModel();
    endResetModel();

    if (atBottom)
    {
        m_view->scrollToBottom();
    }
    else
    {
        scrollBar->setMaximum(p_rootItem->childCount());
    }
}

void TraceSomeipModel::collapsed(const QModelIndex &index)
{
//    m_lastSearchText.clear();
    //获取该行
    SomeipTraceItem *curItem = static_cast<SomeipTraceItem*>(index.internalPointer());
    if(curItem->getLevel() != 1) return;

    beginRemoveRows(index,0,curItem->childCount()-1);
    curItem->removeChilds();
    endRemoveRows();
}

void TraceSomeipModel::expanded(const QModelIndex &index)
{
//    m_lastSearchText.clear();
    //获取该行
    SomeipTraceItem *curItem = static_cast<SomeipTraceItem*>(index.internalPointer());
    if(curItem->getLevel() != 1) return;
    if(curItem->childCount() != 0) return;
    auto dataframe = curItem->getDataFrame();

    //添加长度行
    QList<QVariant> lengthdata;
//    lengthdata << QString("RAW DATA: length = %1").arg(dataframe->rxMsg->dataLeng);
    beginInsertRows(index,0,0);
    SomeipTraceItem *lengthitem = new SomeipTraceItem(2,lengthdata,curItem);
    curItem->appendChild(lengthitem);
    endInsertRows();

    //添加详细数据行
    const QModelIndex &lengthItemIdx = this->index(0,0,index);
//    int detailRowCount = qCeil(static_cast<double>(dataframe->rxMsg->dataLeng) / 16);
//    beginInsertRows(lengthItemIdx,0,detailRowCount-1);
//    for(int i =0;i<detailRowCount;++i)
//    {
//        int startIdx = i * 16;
//        int len = qMin(16,dataframe->rxMsg->dataLeng-startIdx);
//        QByteArray trunk((char*)(dataframe->rxMsg->data+startIdx),len);
//        QList<QVariant> detaildata;
//        detaildata << QString("0x%1: %2").arg(i*16,4,16,QChar('0')).arg(Utils::Base::formatByteArray(&trunk));
//        lengthitem->appendChild(new TraceItem(3,detaildata,lengthitem));
//    }
    endInsertRows();

    //添加信号行
//    auto& mp=dataframe->getSigMap();
//    int sigRowCount = mp.size();
//    if(sigRowCount<=0) return;
//    beginInsertRows(index,1,sigRowCount);
//    for(auto it =mp.constBegin();it!=mp.constEnd();++it)
//    {
//        QList<QVariant> sigdata;
//        QString phyDataStr = buildValueStringStr(it.value());
//        QString rawDataStr = Utils::Base::formatNumber(static_cast<quint64>(it->rawValue)) + " " + it->description;
//        sigdata << it.key() << phyDataStr << rawDataStr;

//        TraceItem *sig = new TraceItem(2,sigdata,curItem);
//        sig->setType(TraceItem::ItemType::eSignal);
//        curItem->appendChild(sig);
//    }
    //    endInsertRows();
}

void TraceSomeipModel::expandAllItems()
{
    int rowCount = this->rowCount();
    QModelIndex index = this->index(0, 0);
    for(int row = 0; row < rowCount; ++row)
    {
        QModelIndex Index = index.sibling(row,0);
        if (Index.isValid()) // 如果父项无效，即没有父项
        {
            expanded(Index); // 展开该行
            this->updateUi();
            rowCount = this->rowCount(); // 重新获取 rowCount
        }
    }
}
