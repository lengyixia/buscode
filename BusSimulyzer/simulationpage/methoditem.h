#ifndef METHODITEM_H
#define METHODITEM_H

#include "ethernetarxmlfile.h"
#include "SomeipItemType.h"
#include <QVariant>


class MethodItem
{
public:
    MethodItem(EthernetEcuSimulationItemType methodItemType, const std::shared_ptr<MethodInfo> &methodPtr, MethodItem *pItem = nullptr);
    MethodItem(EthernetEcuSimulationItemType methodItemType, const std::shared_ptr<Cpp> &cppPtr, const QString &argumenName, MethodItem *pItem = nullptr);
    MethodItem(EthernetEcuSimulationItemType methodItemType, const std::shared_ptr<Cpp> &cppPtr, MethodItem *pItem = nullptr);
    MethodItem(EthernetEcuSimulationItemType methodItemType, const std::shared_ptr<Cpp> &cppPtr, const FieldRawDataType &rawData, MethodItem *pItem = nullptr);
    MethodItem(EthernetEcuSimulationItemType methodItemType, MethodItem *pItem = nullptr);
    ~MethodItem();

    void appendChild(MethodItem *child);
    void insertChild(MethodItem *child,int row);
    void removeChilds();
    void removeChilds(int position,int count);
    std::shared_ptr<MethodInfo> getMethodInfoPtr() { return m_MethodPtr; }
    std::shared_ptr<ArgumentData> getArgumentDataPtr() { return m_ArgumentPtr; }
    std::shared_ptr<Cpp> getCppPtr() { return m_CppPtr; }
    QVariant data(int column);
    void setData(int column,const QVariant &value);
    MethodItem *child(int row) { return m_childItems.value(row); }
    MethodItem *parentItem() const { return p_ParentItem; }
    int childCount() { return m_childItems.size(); }
    int row() { return m_row; }
    EthernetEcuSimulationItemType getItemType() { return m_methodItemType; }
    FieldRawDataType getFieldRawData() const;

    QVariant getDataExt(const std::shared_ptr<Cpp> &cppPtr);
    QList<MethodItem*> getChildItems() { return m_childItems; }

    void popChildItem();
    void getRawData(FieldRawDataType &rawData);
private:
    EthernetEcuSimulationItemType m_methodItemType;
    std::shared_ptr<MethodInfo> m_MethodPtr;
    std::shared_ptr<ArgumentData> m_ArgumentPtr;
    std::shared_ptr<Cpp> m_CppPtr;
    MethodItem *p_ParentItem = nullptr;
    QList<MethodItem*> m_childItems;
    QString m_argumentName;
    int m_row = 0;
    std::vector<char> m_MethodRawData;

    QVariant valueConvert();
    QString valueConvertString();
    QString getTypeStr(DataType type);
    void setDataExt(const std::shared_ptr<Cpp> &cppPtr);
    void setDataExt(const std::shared_ptr<Cpp> &cppPtr, const QVariant &value);
    void setDataExt(const QVariant &value);
    int getRawDataInStructure(MethodItem *item, FieldRawDataType &rawData);
    int getRawDataInTypeReference(MethodItem *item, FieldRawDataType &rawData);
    int getRawDataInVector(MethodItem *item, FieldRawDataType &rawData);
    int getRawDataInArray(MethodItem *item, FieldRawDataType &rawData);
    int getRawDataInString(MethodItem *item, FieldRawDataType &rawData);
};

#endif // METHODITEM_H
