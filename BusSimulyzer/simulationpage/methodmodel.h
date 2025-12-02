#ifndef METHODMODEL_H
#define METHODMODEL_H

#include <QAbstractItemModel>
#include <QTreeView>
#include "methoditem.h"

class MethodModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    explicit MethodModel(QTreeView *view, QObject *parent = nullptr);
    QVariant headerData(int section, Qt::Orientation orientation,int role = Qt::DisplayRole) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QModelIndex index(int row, int column,const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &index) const override;
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    bool hasChildren(const QModelIndex &parent = QModelIndex()) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    MethodItem *root() {return p_RootItem;}
    void setViewColumnWidth();
    virtual void appendData(const std::shared_ptr<MethodInfo> &methodInfo);
    virtual void removeAllData();
    void fillInputNode();
    void fillInputNodeByData(FieldRawDataType &rawData);
    void fillOutputNodeByData(FieldRawDataType &rawData);
    void expanded(const QModelIndex &index);
    void expandAllItems();
    void updateUi();
    bool setData(const QModelIndex &index, const QVariant &value, int role) override;
    void resetItemChilds(const QModelIndex &index, int count);
    void expandAllItemsExt(FieldRawDataType &rawData);
    void expanded(const QModelIndex &index, FieldRawDataType &rawData);
    void getParameterInData(FieldRawDataType &rawData);
    QList<FieldRawDataType> getParameterInDataList();
    void getParameterOutData(FieldRawDataType &rawData);
    MethodItem *getRootItem() { return p_RootItem; }
    QList<MethodItem*> getMethodItemInList() { return m_argItemInList; }
    void setEditEnable(bool editStatus);

private:
    QStringList m_headerList;
    MethodItem *p_RootItem = nullptr;
    QTreeView *p_TreeView = nullptr;
    QTreeView *m_view;
    QList<MethodItem*> m_argItemInList;
    QList<MethodItem*> m_argItemOutList;
    bool m_editEnable = true;

    void expandMethodArgumentItem(MethodItem *methodItem);
    void expandMethodArgumentItemExt(MethodItem *argumentItem, FieldRawDataType &rawData);
    void expandMethodVectorItem(MethodItem *methodItem);
    int expandMethodVectorItemExt(MethodItem *methodItem, FieldRawDataType &rawData);
    void expandMethodStructureItem(MethodItem *methodItem);
    int expandMethodStructureItemExt(MethodItem *methodItem, FieldRawDataType &rawData);
    void expandMethodArrayItem(MethodItem *methodItem);
    int expandMethodArrayItemExt(MethodItem *methodItem, FieldRawDataType &rawData);
    bool parseDataSize(FieldRawDataType &rawData, int &size);

    bool setTypeReferenceData(std::shared_ptr<Cpp> cpp, FieldRawDataType &rawData, FieldRawDataType &retData);

    int getLenByType(DataType type);
signals:
    void updateVectorData();
};

#endif // METHODMODEL_H
