#ifndef MONITORMODEL_H
#define MONITORMODEL_H

#include <QAbstractItemModel>
class MonitorItem;
class MonitorRow;
class QTreeView;

class MonitorModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    MonitorModel(QTreeView *view,QObject *parent = nullptr);
    ~MonitorModel();

    QVariant headerData(int section, Qt::Orientation orientation,int role = Qt::DisplayRole) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QModelIndex index(int row, int column,const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &index) const override;
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;

    MonitorItem *itemFromIndex(const QModelIndex &index);
    MonitorItem *root();

    void appendData(MonitorRow *data);
    void updateUi();

private:
    QTreeView *m_view = nullptr;

    QStringList m_headerList;
    MonitorItem *m_rootItem = nullptr;
};

#endif // MONITORMODEL_H
