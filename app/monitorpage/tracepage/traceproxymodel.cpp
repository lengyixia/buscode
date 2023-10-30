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

bool TraceProxyModel::filterAcceptsRow(int source_row, const QModelIndex &source_parent) const
{
    //QModelIndex source_index = sourceModel()->index(source_row, this->filterKeyColumn(), source_parent);
    //只过滤一级节点
    if(source_parent == QModelIndex())
    {
        TraceModel *model =  static_cast<TraceModel*>(sourceModel());
        TraceItem *item = model->root()->child(source_row);
        return m_filterData.isNeddShow(item);
    }
    return true;
}
