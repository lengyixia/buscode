#include "dbdisplaytreeitem.h"

DbDisplayTreeItem::DbDisplayTreeItem(const QString &text, NodeType itemType) : QStandardItem(text), m_nodeType(itemType)
{

}

int DbDisplayTreeItem::type() const
{
    return m_nodeType;
}
