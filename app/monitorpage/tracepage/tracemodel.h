#ifndef TRACEMODEL_H
#define TRACEMODEL_H

#include <QAbstractItemModel>
class TraceItem;
class QTreeView;

class TraceModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    TraceModel(QTreeView *view,QObject *parent = nullptr,bool hasLimit = false);
    ~TraceModel();

    QVariant headerData(int section, Qt::Orientation orientation,int role = Qt::DisplayRole) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QModelIndex index(int row, int column,const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &index) const override;
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    bool hasChildren(const QModelIndex &parent = QModelIndex()) const override;
    TraceItem *root() {return m_rootItem;}

    void setViewColumnWidth();
    void appendData(const QList<QVariant> &data);
    void removeAllData();
    void updateUi();

private:
    bool m_hasLimit = false;
    QTreeView *m_view = nullptr;
    QStringList m_headerList;
    TraceItem *m_rootItem = nullptr;

    QList<TraceItem*> m_testcache;
};

#endif // TRACEMODEL_H
