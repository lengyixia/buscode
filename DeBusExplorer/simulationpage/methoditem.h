#ifndef METHODITEM_H
#define METHODITEM_H

#include "ethernetarxmlfile.h"
#include "SomeipItemType.h"
#include <QVariant>


class MethodItem
{
public:
    MethodItem(EthernetEcuSimulationItemType methodItemType, const std::shared_ptr<Cpp> cppPtr, MethodItem *pItem = nullptr);
    MethodItem(EthernetEcuSimulationItemType methodItemType, const std::shared_ptr<MethodInfo> methodPtr, MethodItem *pItem = nullptr);
    MethodItem(EthernetEcuSimulationItemType methodItemType, const std::shared_ptr<ArgumentData> argumentPtr, MethodItem *pItem = nullptr);
    MethodItem(EthernetEcuSimulationItemType methodItemType, MethodItem *pItem = nullptr);
    void appendChild(MethodItem *child);
    void insertChild(MethodItem *child, int row);
    void removeChilds();
    void removeChilds(int position, int cout);
    void popChildItem();
    MethodItem *child(int row) const;
    MethodItem *parentItem() const;
    int childCount() const;

    std::shared_ptr<Cpp> getinternalCppStruct();
    std::shared_ptr<MethodInfo> getinternalMethodInfoPtr();
    std::shared_ptr<ArgumentData> getinternalArgumentDataPtr();
    QVariant getCppStructinternalvalue(std::shared_ptr<Cpp> cppStruct);
    QVariant data(int column);
    void setData(int column, const QVariant &value);
    QString getArxmlFilePath() const;
    void setRow(int row);
    EthernetEcuSimulationItemType getItemtype();
    int row();
private:
    EthernetEcuSimulationItemType m_itemtype{TREE_ROOT};
    QList<MethodItem *> m_childItems;
    int m_row{0};
    std::shared_ptr<Cpp> m_cppStruct{nullptr};
    QString m_itemPath;
    ElementValueType m_datatype; // SOMEIP根节点使用到该type设置ElementValue
    QString m_arxmlfilePath;
    std::shared_ptr<MethodInfo> m_methodInfo{nullptr};
    std::shared_ptr<ArgumentData> m_argumentData{nullptr};
    MethodItem *p_parentItem{nullptr};
    void setCppStructData(const QVariant &data);
};

#endif // METHODITEM_H
