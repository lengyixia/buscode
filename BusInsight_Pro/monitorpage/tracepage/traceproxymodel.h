#ifndef TRACEPROXYMODEL_H
#define TRACEPROXYMODEL_H

#include <QSortFilterProxyModel>
#include <QSet>
class TraceFilterData;

//trace模型的代理模式，
//主要功能：用于过滤trace中无需显示的内容
class TraceProxyModel : public QSortFilterProxyModel
{
    Q_OBJECT
public:
    TraceProxyModel(TraceFilterData &filterData,QObject *parent = nullptr);
    void setIsFolder(bool b){isFolder=true;}
//    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
//    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    bool hasChildren(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole)const override;
protected:
    bool filterAcceptsRow(int source_row, const QModelIndex &source_parent) const override;

private:
    TraceFilterData &m_filterData;
    bool isFolder=false;
};

#endif // TRACEPROXYMODEL_H
