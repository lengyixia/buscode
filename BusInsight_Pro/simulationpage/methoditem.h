#ifndef METHODITEM_H
#define METHODITEM_H

#include "arxmlfile.h"
#include <QVariant>

class MethodItem
{
public:
    MethodItem(int level, const std::shared_ptr<MethodInfo> &methodPtr, MethodItem *pItem = nullptr);
    MethodItem(int level, const std::shared_ptr<ArgumentData> &argumentPtr, MethodItem *pItem = nullptr);
    MethodItem(int level, const std::shared_ptr<Cpp> &cppPtr, MethodItem *pItem = nullptr);
    MethodItem(int level, MethodItem *pItem = nullptr);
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
    MethodItem *parentItem() { return p_ParentItem; }
    int childCount() { return m_childItems.size(); }
    int row() { return m_row; }
    int getLevel() {return m_Level;}

private:
    int m_Level;
    std::shared_ptr<MethodInfo> m_MethodPtr;
    shared_ptr<ArgumentData> m_ArgumentPtr;
    std::shared_ptr<Cpp> m_CppPtr;
    MethodItem *p_ParentItem = nullptr;
    QList<MethodItem*> m_childItems;
    int m_row = 0;

};

#endif // METHODITEM_H
