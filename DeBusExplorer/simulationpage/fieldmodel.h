#ifndef FIELDMODEL_H
#define FIELDMODEL_H

#include <QAbstractItemModel>
#include <QTreeView>
#include "fielditem.h"

class FieldModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    explicit FieldModel(QTreeView *treeview, QObject *parent = nullptr);
    QVariant headerData(int section, Qt::Orientation orientation,int role = Qt::DisplayRole) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    QModelIndex index(int row, int column,const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &index) const override;
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    bool hasChildren(const QModelIndex &parent = QModelIndex()) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    FieldItem *root() {return p_RootItem;}
    void resetItemChilds(const QModelIndex &index, int count);
    void setViewColumnWidth();
    virtual void appendData(const QString &arxmlPath, const QString &fieldName);
    virtual void removeAllData();
    void updateUi();

private:
    QStringList m_headerList;
    FieldItem *p_RootItem = nullptr;
    QTreeView *p_belongTreeview{nullptr};
    void constructChildrenNodes(FieldItem *parentItem);


};

#endif // FIELDMODEL_H
