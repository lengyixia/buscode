#include "tracemodel.h"
#include "traceitem.h"
#include <QDebug>
#include <QTreeView>
#include <QTimer>
#include "busdataframe.h"
#include "utils.h"
#include <QtMath>

static inline QString buildValueStringStr(const SigValueInfo& info)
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

TraceModel::TraceModel(QTreeView *view, QObject *parent, bool hasLimit)
    : QAbstractItemModel(parent)
    , m_hasLimit(hasLimit)
    , m_view(view)
{
    m_headerList << "Time" << "Name" << "Chn" << "ID" << "Frame Type"
                 << "Brs" << "Dir"  << "Data Len" << "Info" << "Data";
    m_rootItem = new TraceItem(0,QList<QVariant>(),nullptr);
    m_view->setContextMenuPolicy(Qt::CustomContextMenu);
    //connect(m_view, &QWidget::customContextMenuRequested, m_view, &MyTreeView::slotCustomContextMenu);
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
        else if(role == Qt::TextAlignmentRole)
        {
            if(section+1 != m_headerList.size())
            {
                return QVariant(Qt::AlignHCenter | Qt::AlignVCenter);
            }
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
        return item->data(index.column());
    }
    else if(role == Qt::TextAlignmentRole)
    {
        if(index.column()+1 != m_headerList.size())
        {
            return QVariant(Qt::AlignHCenter | Qt::AlignVCenter);
        }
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

    if (parentItem == m_rootItem)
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

//设置模型后使用
void TraceModel::setViewColumnWidth()
{
    //设置列宽
    m_view->setColumnWidth(0,100);
    m_view->setColumnWidth(1,70);
    m_view->setColumnWidth(2,80);
    m_view->setColumnWidth(3,65);
    m_view->setColumnWidth(4,110);
    m_view->setColumnWidth(5,50);
    m_view->setColumnWidth(6,40);
    m_view->setColumnWidth(7,75);
    m_view->setColumnWidth(8,80);

}

void TraceModel::setMaxRow(int row)
{
    m_maxRow = row;
}

void TraceModel::appendData(const std::shared_ptr<BusDataFrame> &dataframe)
{
    m_rootItem->appendChild(new TraceItem(1,dataframe,m_rootItem));

    int count = m_rootItem->childCount();
    if(count>m_maxRow)
    {
        m_rootItem->removeChilds(0,count-m_maxRow);
    }
}

void TraceModel::removeAllData()
{
    m_rootItem->removeChilds();
}

void TraceModel::updateUi()
{
    beginResetModel();
    endResetModel();
    m_view->scrollToBottom();
}

void TraceModel::collapsed(const QModelIndex &index)
{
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
    if(curItem->childCount()!=0) return;
    auto dataframe = curItem->getDataFrame();

    //添加长度行
    QList<QVariant> lengthdata;
    lengthdata << QString("RAW DATA: length = %1").arg(dataframe->datalen);
    beginInsertRows(index,0,0);
    TraceItem *lengthitem = new TraceItem(2,lengthdata,curItem);
    curItem->appendChild(lengthitem);
    endInsertRows();

    //添加详细数据行
    const QModelIndex &lengthItemIdx = this->index(0,0,index);
    int detailRowCount = qCeil(static_cast<double>(dataframe->datalen) / 16);
    beginInsertRows(lengthItemIdx,0,detailRowCount-1);
    for(int i =0;i<detailRowCount;++i)
    {
        int startIdx = i * 16;
        int len = qMin(16,dataframe->datalen-startIdx);
        QByteArray trunk = dataframe->data.mid(startIdx,len);
        QList<QVariant> detaildata;
        detaildata << QString("0x%1: %2").arg(startIdx/16,4,16,QChar('0')).arg(Utils::Base::formatByteArray(&trunk));
        lengthitem->appendChild(new TraceItem(3,detaildata,lengthitem));
    }
    endInsertRows();

    //添加信号行
    int sigRowCount = dataframe->sigmap.size();
    if(sigRowCount<=0) return;
    beginInsertRows(index,1,sigRowCount);
    for(auto it = dataframe->sigmap.constBegin();it!=dataframe->sigmap.constEnd();++it)
    {
        QList<QVariant> sigdata;
        QString phyDataStr = buildValueStringStr(it.value());
        QString rawDataStr = Utils::Base::formatNumber(static_cast<quint64>(it->rawValue)) + " " + it->description;
        sigdata << it.key() << phyDataStr << rawDataStr;
        curItem->appendChild(new TraceItem(2,sigdata,curItem));
    }
    endInsertRows();
}
