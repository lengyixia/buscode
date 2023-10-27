#ifndef MONITORMODEL_H
#define MONITORMODEL_H

#include <QAbstractItemModel>
class MonitorItem;
class QTreeView;

class MonitorModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    MonitorModel(QTreeView *view,QObject *parent = nullptr,bool hasLimit = false);
    ~MonitorModel();

    QVariant headerData(int section, Qt::Orientation orientation,int role = Qt::DisplayRole) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QModelIndex index(int row, int column,const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &index) const override;
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    //bool hasChildren(const QModelIndex &parent = QModelIndex()) const override;
    MonitorItem *root() {return m_rootItem;}

    void setViewColumnWidth();
    void appendData(const QList<QVariant> &data);
    void removeAllData();
    void updateUi();

private:
    bool m_hasLimit = false;
    QTreeView *m_view = nullptr;
    QStringList m_headerList;
    MonitorItem *m_rootItem = nullptr;

    QList<MonitorItem*> m_testcache;
};

#endif // MONITORMODEL_H
