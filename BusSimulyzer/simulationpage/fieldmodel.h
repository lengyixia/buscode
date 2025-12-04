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
    void resetItemChilds(const QModelIndex &index, int count);
    void setViewColumnWidth();
    virtual void appendData(const std::shared_ptr<FieldInfo> &fieldInfo);
    virtual void appendData(const std::shared_ptr<FieldInfo> &fieldInfo, FieldRawDataType rawData, bool &errorFlag);
    virtual void removeAllData();
    void expanded(const QModelIndex &index);
    void expandedExt(const QModelIndex &index, FieldRawDataType &rawData, bool &errorFlag);
    void expandAllItems();
    void expandAllItemsExt(FieldRawDataType &rawData, bool &errorFlag);
    void expandStructure(FieldItem *structItem);
    int expandVectorExt(FieldItem *vectorItem, FieldRawDataType &rawData, bool &errorFlag);
    void expandVector(FieldItem *vectorItem);
    int expandStructureExt(FieldItem *structItem, FieldRawDataType &rawData, bool &errorFlag);
    void expandArray(FieldItem *arrayItem);
    int expandArrayExt(FieldItem *arrayItem, FieldRawDataType &rawData, bool &errorFlag);
    FieldItem *getRootItem() { return p_RootItem; }
    int getLenByType(DataType type);
    bool setTypeReferenceData(std::shared_ptr<Cpp> cpp, FieldRawDataType &rawData, FieldRawDataType &retData);
    bool setStringData(FieldRawDataType &rawData, FieldRawDataType &retData);
    int getTypeSize(FieldRawDataType &rawData);

    /// @date: 2025.04.29 change by Wtf
    /// @brief: 专为Panel中SomeIp显示界面使用
    void makePanelSomeIpMessgaeItem(const QString &fileName, const QString &InstanceName);
    void updateUi();

private:
    QStringList m_headerList;
    FieldItem *p_RootItem = nullptr;
    QTreeView *p_TreeView = nullptr;
    QTreeView *m_view;

signals:
    void updateVectorData();


};

#endif // FIELDMODEL_H
