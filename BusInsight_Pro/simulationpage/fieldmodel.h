#ifndef FIELDMODEL_H
#define FIELDMODEL_H

#include <QAbstractItemModel>
#include <QTreeView>
#include "fielditem.h"

class FieldModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    explicit FieldModel(QTreeView *view, QObject *parent = nullptr);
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
    void setViewColumnWidth();
    virtual void appendData(const std::shared_ptr<Cpp> &cppStructure);
    virtual void removeAllData();
    void collapsed(const QModelIndex &index);
    void expanded(const QModelIndex &index);
    void expandAllItems();
    void expandStructure(FieldItem *structItem);
    void expandVector(FieldItem *vectorItem);
    void expandArray(FieldItem *arrayItem);
    void expandVectorStructure(FieldItem *vsItem, int index);
    FieldItem *getRootItem() { return p_RootItem; }
private:
    QStringList m_headerList;
    FieldItem *p_RootItem = nullptr;
    QTreeView *p_TreeView = nullptr;
    QTreeView *m_view;


};

#endif // FIELDMODEL_H
