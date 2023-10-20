#include "monitorproxymodel.h"
#include <QDebug>
#include "monitoritem.h"
#include "monitormodel.h"
#include "monitorfilterdata.h"

MonitorProxyModel::MonitorProxyModel(MonitorFilterData &filterData,QObject *parent)
    : QSortFilterProxyModel(parent)
    , m_filterData(filterData)
{
}

bool MonitorProxyModel::filterAcceptsRow(int source_row, const QModelIndex &source_parent) const
{
    //QModelIndex source_index = sourceModel()->index(source_row, this->filterKeyColumn(), source_parent);
    //只过滤一级节点
    if(source_parent == QModelIndex())
    {
        MonitorModel *model =  static_cast<MonitorModel*>(sourceModel());
        MonitorItem *item = model->root()->child(source_row);
        return m_filterData.isNeddShow(item);
    }
    return true;
}
