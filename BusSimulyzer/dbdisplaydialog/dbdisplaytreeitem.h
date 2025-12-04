#ifndef DBDISPLAYTREEITEM_H
#define DBDISPLAYTREEITEM_H

#include <QStandardItem>
#include "NodeType.h"

class DbDisplayTreeItem : public QStandardItem
{
public:
    explicit DbDisplayTreeItem(const QString &text = "", NodeType itemType = NodeType::Normal);
    virtual int type() const;


private:
    // 默认赋值为-1，表明UserRole中没有存储内容
    NodeType m_nodeType = NodeType::Normal;
};

#endif // DBDISPLAYTREEITEM_H
