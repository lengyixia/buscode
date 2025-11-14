#ifndef EVENTGROUPITEM_H
#define EVENTGROUPITEM_H

#include <memory>
#include <QList>
#include <QVariant>

class EventGroup;
class Notifier;

class EventGroupItem
{
public:
    EventGroupItem(int level, const std::shared_ptr<EventGroup> &egPtr, EventGroupItem *pItem = nullptr);
    EventGroupItem(int level, const std::shared_ptr<Notifier> &notiPtr, EventGroupItem *pItem = nullptr);

    ~EventGroupItem();

    void appendChild(EventGroupItem *child);
    void insertChild(EventGroupItem *child,int row);
    void removeChilds();
    void removeChilds(int position,int count);
    std::shared_ptr<EventGroup> getEventGroupPtr() { return m_EgPtr; }
    std::shared_ptr<Notifier> getNotifierPtr() { return m_NotiPtr; }
    QVariant data(int column);
    void setData(int column,const QVariant &value);
    EventGroupItem *child(int row) { return m_childItems.value(row); }
    EventGroupItem *parentItem() { return p_ParentItem; }
    int childCount() { return m_childItems.size(); }
    int row() { return m_row; }
    int getLevel() {return m_Level;}

private:
    int m_Level;
    std::shared_ptr<EventGroup> m_EgPtr;
    std::shared_ptr<Notifier> m_NotiPtr;
    EventGroupItem *p_ParentItem;
    QList<EventGroupItem*> m_childItems;
    int m_row;
};

#endif // EVENTGROUPITEM_H
