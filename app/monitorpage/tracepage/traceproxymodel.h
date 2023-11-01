#ifndef TRACEPROXYMODEL_H
#define TRACEPROXYMODEL_H

#include <QSortFilterProxyModel>
#include <QSet>
class TraceFilterData;

class TraceProxyModel : public QSortFilterProxyModel
{
public:
    TraceProxyModel(TraceFilterData &filterData,QObject *parent = nullptr);

protected:
    bool filterAcceptsRow(int source_row, const QModelIndex &source_parent) const override;

private:
    TraceFilterData &m_filterData;
};

#endif // TRACEPROXYMODEL_H
