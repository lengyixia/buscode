#ifndef FIELDITEM_H
#define FIELDITEM_H

#include <QString>
#include <QMap>
#include <QList>
#include <memory>
#include <QVariant>
#include "arxmlfile.h"

class FieldInfo;

enum FieldItemType
{
    STRUCTURE_ROOT,
    TYPEREFERENCE_ROOT,
    VECTOR_ROOT,
    ARRAY_ROOT,
    STRING_ROOT,
    STRUCTURE_ELE,
    STRUCTURE_VECTORELE,
    STRUCTURE_ARRAYELE,
    STRUCTURE_STRUCTELE,
    VECTOR_STRUCTURE,
    VECTOR_ELE1ST,
    VECTOR_ELE2ST,
    ARRAY_ELE1ST,
    ARRAY_ELE2ST,
    TREE_ROOT,
    EMPTY_ELE,
    TYPEREFERENCE_ELE
};

class FieldItem
{
public:
    FieldItem(int level, FieldItemType type, const std::shared_ptr<Cpp> &cppPtr, FieldCategory categry, FieldItem *pItem = nullptr);
    FieldItem(int level, FieldItemType type, const std::shared_ptr<SubElement> &subElePtr, FieldCategory categry, FieldItem *pItem = nullptr);
    FieldItem(int level, FieldItemType type, const QList<QVariant> &data, FieldItem *pItem = nullptr);
    ~FieldItem();

    void appendChild(FieldItem *child);
    void insertChild(FieldItem *child,int row);
    void removeChilds();
    void removeChilds(int position,int count);
    std::shared_ptr<Cpp> getCppStructure() { return m_CppPtr; }
    QVariant data(int column);
    void setData(int column,const QVariant &value);
    FieldItem *child(int row) { return m_childItems.value(row); }
    FieldItem *parentItem() { return p_ParentItem; }
    int childCount() { return m_childItems.size(); }
    int row() { return m_row; }
    int getLevel() {return m_Level;}
    FieldItemType getItemType() { return m_ItemType; }
    FieldCategory getCategory() { return m_Categry; }
    std::shared_ptr<SubElement> getSubElement() { return m_SubElePtr; }

private:
    int m_Level;
    std::shared_ptr<Cpp> m_CppPtr;
    std::shared_ptr<SubElement> m_SubElePtr;
    QList<QVariant> m_Data;
    FieldItem *p_ParentItem = nullptr;
    QList<FieldItem*> m_childItems;
    int m_row = 0;
    FieldItemType m_ItemType;
    FieldCategory m_Categry;



};

#endif // FIELDITEM_H
