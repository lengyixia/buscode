#ifndef EVENTGROUPMODEL_H
#define EVENTGROUPMODEL_H

#include <QAbstractItemModel>
#include <QTreeView>

class EventGroupItem;
class EventGroup;

class EventGroupModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    explicit EventGroupModel(QTreeView *view, QObject *parent = nullptr);
    QVariant headerData(int section, Qt::Orientation orientation,int role = Qt::DisplayRole) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QModelIndex index(int row, int column,const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &index) const override;
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    bool hasChildren(const QModelIndex &parent = QModelIndex()) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    EventGroupItem *root() {return p_RootItem;}
    void setViewColumnWidth();
    virtual void appendData(const std::shared_ptr<EventGroup> &eventStructure);
    virtual void removeAllData();
    void collapsed(const QModelIndex &index);
    void expanded(const QModelIndex &index);
    void expandAllItems();
    void updateUi();

private:
    QStringList m_headerList;
    EventGroupItem *p_RootItem = nullptr;
    QTreeView *p_TreeView = nullptr;
    QTreeView *m_view;

};

#endif // EVENTGROUPMODEL_H
