#ifndef FIELDITEM_H
#define FIELDITEM_H
#include <QObject>
#include <QString>
#include <QMap>
#include <QList>
#include <memory>
#include <QVariant>
#include "arxmlfile.h"
#include "SomeipItemType.h"


class FieldItem: public QObject
{
    Q_OBJECT
public:
    FieldItem(SomeipItemType type, const std::shared_ptr<Cpp> &cppPtr, FieldCategory categry, FieldItem *pItem = nullptr);
    FieldItem(SomeipItemType type, const std::shared_ptr<SubElement> &subElePtr, FieldCategory categry, FieldItem *pItem = nullptr);
    FieldItem(SomeipItemType type, const std::shared_ptr<Cpp> &cppPtr, FieldCategory categry, const std::shared_ptr<FieldInfo> &fieldInfo, FieldItem *pItem = nullptr);
    FieldItem(SomeipItemType type, const std::shared_ptr<SubElement> &subElePtr, FieldCategory categry, const std::shared_ptr<FieldInfo> &fieldInfo, FieldItem *pItem = nullptr);
    FieldItem(SomeipItemType type, const std::shared_ptr<Cpp> &cppPtr, FieldItem *pItem = nullptr);
    FieldItem(SomeipItemType type, const std::shared_ptr<SubElement> &subElePtr, FieldItem *pItem = nullptr);
    FieldItem(SomeipItemType type, const std::shared_ptr<Cpp> &cppPtr, const std::shared_ptr<FieldInfo> &fieldInfo, FieldItem *pItem = nullptr);
    FieldItem(SomeipItemType type, FieldItem *pItem = nullptr);
    FieldItem(SomeipItemType type, const std::shared_ptr<SubElement> &subElePtr, const FieldRawDataType &rawData, FieldItem *pItem = nullptr);
    FieldItem(SomeipItemType type, const std::shared_ptr<Cpp> &cppPtr, const std::shared_ptr<FieldInfo> &fieldInfo, const FieldRawDataType &rawData, FieldItem *pItem = nullptr);
    FieldItem(SomeipItemType type, const std::shared_ptr<Cpp> &cppPtr, const FieldRawDataType &rawData, FieldItem *pItem = nullptr);
    ~FieldItem();

    void appendChild(FieldItem *child);
    void insertChild(FieldItem *child,int row);
    void removeChilds();
    void removeChilds(int position,int count);
    void resetChilds(int count);
    std::shared_ptr<Cpp> getCppStructure() { return m_CppPtr; }
    QVariant data(int column);
    void setData(int column,const QVariant &value);
    FieldItem *child(int row) { return m_childItems.at(row); }
    FieldItem *child(int row) const { return m_childItems.at(row); }
    FieldItem *parentItem() { return p_ParentItem; }
    int childCount() const { return m_childItems.size(); }
    int row() { return m_row; }
    SomeipItemType getItemType() { return m_ItemType; }
    FieldCategory getCategory() { return m_Categry; }
    std::shared_ptr<SubElement> getSubElement() { return m_SubElePtr; }
    std::shared_ptr<FieldInfo> getFieldInfo() { return m_fieldInfo; }
    void setDataExt(const std::shared_ptr<Cpp> &cppPtr);
    void setDataExt(const std::shared_ptr<Cpp> &cppPtr, const QVariant &value);
    void setDataExt(const QVariant &value);
    int getVectorSize();
    QVariant getDataExt(const std::shared_ptr<Cpp> &cppPtr);
    FieldRawDataType getFieldRawData() const { return m_FieldRawData; }
    QList<FieldItem*> getChildItems() { return m_childItems; }
    void setItemSize(int size);
    void getRawData(FieldRawDataType &rawData);
    int getRawDataInStructure(FieldItem *item, FieldRawDataType &rawData);
    int getRawDataInTypeReference(FieldItem *item, FieldRawDataType &rawData);
    int getRawDataInVector(FieldItem *item, FieldRawDataType &rawData);
    int getRawDataInArray(FieldItem *item, FieldRawDataType &rawData);
    int getRawDataInString(FieldItem *item, FieldRawDataType &rawData);
    QVariant valueConvert();
    QString valueConvertString();
    QString getTypeStr(Type type);
private:
    SomeipItemType m_ItemType;
    std::shared_ptr<Cpp> m_CppPtr;
    std::shared_ptr<SubElement> m_SubElePtr;
    FieldCategory m_Categry;
    std::shared_ptr<FieldInfo> m_fieldInfo;
    FieldItem *p_ParentItem = nullptr;
    QList<FieldItem*> m_childItems;
    FieldRawDataType m_FieldRawData;
    int m_row = 0;
    int m_ItemSize = 0;
    int m_VectorSize = 0;
signals:
    void updateVectorItem();
};

#endif // FIELDITEM_H
