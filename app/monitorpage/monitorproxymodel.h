#ifndef MONITORPROXYMODEL_H
#define MONITORPROXYMODEL_H

#include <QSortFilterProxyModel>
#include <QSet>
class MonitorFilterData;

class MonitorProxyModel : public QSortFilterProxyModel
{
public:
    MonitorProxyModel(MonitorFilterData &filterData,QObject *parent = nullptr);

protected:
    bool filterAcceptsRow(int source_row, const QModelIndex &source_parent) const override;

private:
    MonitorFilterData &m_filterData;
};

#endif // MONITORPROXYMODEL_H
