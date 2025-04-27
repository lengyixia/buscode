#include "methoditem.h"

MethodItem::MethodItem(int level, const std::shared_ptr<MethodInfo> &methodPtr, MethodItem *pItem)
    : m_Level(level)
    , m_MethodPtr(methodPtr)
    , p_ParentItem(pItem)
{

}

MethodItem::MethodItem(int level, const std::shared_ptr<ArgumentData> &argumentPtr, MethodItem *pItem)
    : m_Level(level)
    , m_ArgumentPtr(argumentPtr)
    , p_ParentItem(pItem)
{

}

MethodItem::MethodItem(int level, const std::shared_ptr<Cpp> &cppPtr, MethodItem *pItem)
    : m_Level(level)
    , m_CppPtr(cppPtr)
    , p_ParentItem(pItem)
{

}

MethodItem::MethodItem(int level, MethodItem *pItem)
    : m_Level(level)
    , p_ParentItem(pItem)
{

}

MethodItem::~MethodItem()
{

}

void MethodItem::appendChild(MethodItem *child)
{
    child->m_row  = m_childItems.size();
    m_childItems.append(child);
}


void MethodItem::insertChild(MethodItem *child, int row)
{
    child->m_row  = row;
    m_childItems.insert(row,child);
}

void MethodItem::removeChilds()
{
    qDeleteAll(m_childItems);
    m_childItems.clear();
}

void MethodItem::removeChilds(int position, int count)
{
    if(position < 0 || position + count > m_childItems.size()) return;
    for(int i =0;i<count;++i)
        delete m_childItems.takeAt(position);
}

QVariant MethodItem::data(int column)
{
    switch (m_Level)
    {
    case 1:
    {
        if(column == 0)
        {
            return "Method Name";
        }
        else if(column == 1)
        {
            return m_MethodPtr->shortName.data();
        }
        break;
    }
    case 2:
    {
        if(column == 0)
        {
            return m_ArgumentPtr->shortName.data();
        }
        else if(column == 1)
        {
            if(m_ArgumentPtr->cpp->subElements->size() == 0)
                return 0;
            else
                return m_ArgumentPtr->cpp->shortName.data();
        }
        else if(column == 2)
        {
            return m_ArgumentPtr->direction.data();
        }
        break;
    }
    case 3:
    {
        if(column == 0)
        {
            return m_CppPtr->shortName.data();
        }
        else if(column == 1)
        {
            return 0;
        }
        break;
    }
    }
    return QVariant();
}

void MethodItem::setData(int column, const QVariant &value)
{
    if(column >= 2) return;
    if(m_Level == 1)
    {
        switch (column)
        {
        case 0:
            return;
        case 1:
            // 调用设置数据函数
            return;
        }
    }
    else if(m_Level == 2)
    {
    }
}



