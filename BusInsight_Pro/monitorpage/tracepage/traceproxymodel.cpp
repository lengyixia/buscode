#include "traceproxymodel.h"
#include <QDebug>
#include "traceitem.h"
#include "tracemodel.h"
#include "tracefilterdata.h"

TraceProxyModel::TraceProxyModel(TraceFilterData &filterData,QObject *parent)
    : QSortFilterProxyModel(parent)
    , m_filterData(filterData)
{
}

//int TraceProxyModel::columnCount(const QModelIndex &parent) const
//{
//    QModelIndex source_parent = mapToSource(parent);
//    return sourceModel()->columnCount(source_parent.sibling(source_parent.row(),0));
//}

//int TraceProxyModel::rowCount(const QModelIndex &parent) const
//{
//    if (parent.isValid() && parent.column() != 0) return 0;

//    QModelIndex source_parent = mapToSource(parent);
//    return sourceModel()->rowCount(source_parent.sibling(source_parent.row(),0));
//}

bool TraceProxyModel::hasChildren(const QModelIndex &parent) const
{
    if (parent.isValid() && parent.column()!=0) return false;

    QModelIndex source_parent = mapToSource(parent);
    return sourceModel()->hasChildren(source_parent.sibling(source_parent.row(),0));
}

QVariant TraceProxyModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid()||role!=Qt::DisplayRole)
        return QVariant();
    if(isFolder) //折叠模式不处理
        return QSortFilterProxyModel::data(index,role);

    //非折叠模式
    TraceModel* md=static_cast<TraceModel*>(sourceModel());
    QModelIndex sourceIndex = mapToSource(index);
    if(md->timeMode()==TraceTimeMode::Relative)
    {
        const int col = sourceIndex.column();
        TraceItem *item = static_cast<TraceItem*>(sourceIndex.internalPointer());
        if(col == TraceColumn::TIME_COL && item->getLevel() == 1)
        {
           //找上一行的时间
            auto upindex=index.siblingAtRow(index.row()-1);
           if(upindex.isValid())
            {
              QModelIndex upsourceIndex = mapToSource(upindex);
              QVariant thisdata=md->data(sourceIndex,role);
              QVariant updata=md->data(upsourceIndex,role);
              int ts=thisdata.toUInt()-updata.toUInt();
              return QString("%1.%2").arg(ts/1000000).arg(qAbs(ts%1000000),6,10,QChar('0'));
            }
           else
               return QString("-");
        }
    }

    return md->data(sourceIndex, role);
}

bool TraceProxyModel::filterAcceptsRow(int source_row, const QModelIndex &source_parent) const
{
    //QModelIndex source_index = sourceModel()->index(source_row, this->filterKeyColumn(), source_parent);
    //只过滤一级节点
    if(source_parent == QModelIndex())
    {
        TraceModel *model =  static_cast<TraceModel*>(sourceModel());
        TraceItem *item = model->root()->child(source_row);
        if(item->getDoipDataFrame())
            return true;
        if(item->getSomeipDataFrame())
            return true;
        return m_filterData.isNeedShow(item);
    }
    return true;
}
