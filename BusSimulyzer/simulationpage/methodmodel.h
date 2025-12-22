#ifndef METHODMODEL_H
#define METHODMODEL_H

#include <QAbstractItemModel>
#include <QTreeView>
#include "methoditem.h"

class MethodModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    explicit MethodModel(QTreeView *treeview, QObject *parent = nullptr);
    QVariant headerData(int section, Qt::Orientation orientation,int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;
    QVariant data(const QModelIndex &index, int role) const override;
    QModelIndex index(int row, int column,const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &index) const override;
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    bool hasChildren(const QModelIndex &parent = QModelIndex()) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    virtual void appendData(const QString &arxmlPath, const QString &methodName);
    virtual void removeAllData();
    void constructArgumentItem(MethodItem *argumentItem);
    void setEditEnable(bool flag);
    void updateUi();


private:
    MethodItem *p_RootItem{nullptr};
    QList<MethodItem *> m_inArgumentList;
    // 对于客户端远程调用
    QList<MethodItem *> m_outArgumentList;
    void constructChildrenNodes(MethodItem *parentItem);
    QStringList m_headerList;
    bool m_editEnable = true;
    QTreeView *p_belongTreeview{nullptr};

signals:
    void updateVectorData();
};

#endif // METHODMODEL_H
