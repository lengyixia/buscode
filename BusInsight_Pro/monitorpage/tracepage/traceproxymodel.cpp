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

bool TraceProxyModel::filterAcceptsRow(int source_row, const QModelIndex &source_parent) const
{
    //QModelIndex source_index = sourceModel()->index(source_row, this->filterKeyColumn(), source_parent);
    //只过滤一级节点
    if(source_parent == QModelIndex())
    {
        TraceModel *model =  static_cast<TraceModel*>(sourceModel());
        TraceItem *item = model->root()->child(source_row);
        return m_filterData.isNeedShow(item);
    }
    return true;
}
