#include "tracemodel.h"
#include "traceitem.h"
#include <QDebug>
#include <QTreeView>
#include <QTimer>
#include "busdataframe.h"
#include "utils.h"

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
}

TraceModel::~TraceModel()
{
    delete m_rootItem;
}

QVariant TraceModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal)
    {
        if(role == Qt::DisplayRole)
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
        return item->data(index.column());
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

//bool TraceModel::hasChildren(const QModelIndex &parent) const
//{
//    if(!parent.isValid()) return false;

//    TraceItem *item = static_cast<TraceItem*>(parent.internalPointer());
//    if(item->getLevel()==1) return true;

//    return item->childCount() > 0;
//}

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

TraceItem *TraceModel::createNewItem(const std::shared_ptr<BusDataFrame> &dataframe)
{
    TraceItem *pItem = new TraceItem(1,dataframe,m_rootItem);
    //长度行
    QList<QVariant> lengthdata;
    lengthdata << QString("RAW DATA: length = %1").arg(dataframe->datalen);
    TraceItem *lengthitem = new TraceItem(2,lengthdata,pItem);
    pItem->appendChild(lengthitem);

    //详细行
    int idx = 0;
    while(idx<dataframe->datalen)
    {
        int len = qMin(16,dataframe->datalen-idx);
        QByteArray trunk = dataframe->data.mid(idx,len);
        QList<QVariant> detaildata;
        detaildata << QString("0x%1: %2").arg(idx/16,4,16,QChar('0')).arg(Utils::Base::formatByteArray(&trunk));
        lengthitem->appendChild(new TraceItem(3,detaildata,lengthitem));
        idx += 16;
    }

    //信号行
    for(auto it = dataframe->sigmap.constBegin();it!=dataframe->sigmap.constEnd();++it)
    {
        QList<QVariant> sigdata;
        QString phyDataStr = buildValueStringStr(it.value());
        QString rawDataStr = Utils::Base::formatNumber(static_cast<quint64>(it->rawValue)) + " " + it->description;
        sigdata << it.key() << phyDataStr << rawDataStr;
        pItem->appendChild(new TraceItem(2,sigdata,pItem));
    }
    return pItem;
}

void TraceModel::appendData(const std::shared_ptr<BusDataFrame> &dataframe)
{
    static const int maxrow = 3000;
    m_rootItem->appendChild(createNewItem(dataframe));

    int count = m_rootItem->childCount();
    if(count>maxrow)
    {
        m_rootItem->removeChilds(0,count-maxrow);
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
