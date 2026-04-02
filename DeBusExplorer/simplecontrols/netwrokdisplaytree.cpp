#include "netwrokdisplaytree.h"
#include "projectobject.h"
#include "appsingleton.h"
#include <QDebug>
#include <QHeaderView>

NetWrokDisplayTree::NetWrokDisplayTree(ChannelType type,QWidget *parent)
    : QTreeWidget(parent)
{
    setMaximumWidth(200);
    header()->hide();
    setRootIsDecorated(false);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    if(type == CAN)
    {
        m_rootItem = new QTreeWidgetItem(this,QStringList()<<tr("CAN NetWorks"));
//        connect(&obj,&ProjectObject::canNumChange,this,&NetWrokDisplayTree::onCanNumChange);
//        onCanNumChange(obj.getChannelNum(CAN));
    }
    else if(type == LIN)
    {
        m_rootItem = new QTreeWidgetItem(this,QStringList()<<tr("LIN NetWorks"));
//        connect(&obj,&ProjectObject::linNumChange,this,&NetWrokDisplayTree::onLinNumChange);
//        onLinNumChange(obj.getChannelNum(LIN));
    }
    else if(type == FLEXRAY)
    {
        m_rootItem = new QTreeWidgetItem(this,QStringList()<<tr("FlexRay NetWorks"));
//        connect(&obj,&ProjectObject::fxrNumChange,this,&NetWrokDisplayTree::onFxrNumChange);
//        onFxrNumChange(obj.getChannelNum(FLEXRAY));
    }
    else if(type == ETHERNET)
    {
        m_rootItem = new QTreeWidgetItem(this,QStringList()<<tr("Ethernet NetWorks"));
//        connect(&obj,&ProjectObject::ethNumChange,this,&NetWrokDisplayTree::onEthNumChange);
//        onEthNumChange(obj.getChannelNum(ETHERNET));
    }
    else
    {
        Q_ASSERT(false);
    }
    connect(this,&NetWrokDisplayTree::itemClicked,this,&NetWrokDisplayTree::onItemClicked);
}

void NetWrokDisplayTree::addChannelItem(const QString &channelName)
{
    auto item = new QTreeWidgetItem(QStringList() << channelName);
    item->setData(0, Qt::UserRole + 1, 1);
    m_rootItem->addChild(item);
    this->expandAll();
}

void NetWrokDisplayTree::removeChannelItem(const QString &channelName)
{
    auto childCount = m_rootItem->childCount();
    for (int i = 0; i < childCount; i++)
    {
        auto item = m_rootItem->child(i);
        if (item && item->text(0) == channelName)
        {
            m_rootItem->removeChild(item);
            delete item;
            break;
        }

    }
}

void NetWrokDisplayTree::clearChannelItem()
{
    auto childList = m_rootItem->takeChildren();
    for (const auto &childItem: childList)
    {
        delete childItem;
    }
}

void NetWrokDisplayTree::setRowItemCount(int count, const QString &prefix)
{
    int row = m_rootItem->childCount();
    if(count >= row)
    {
        for(int i =row;i<count;++i)
        {
            QString itemname = QString("%1-%2").arg(prefix).arg(i+1);
            new QTreeWidgetItem(m_rootItem,QStringList()<<itemname);
        }
    }
    else
    {
        while((row = m_rootItem->childCount()) != count)
        {
            QTreeWidgetItem *childitem = m_rootItem->takeChild(row-1);
            m_rootItem->removeChild(childitem);
            delete  childitem;
        }
    }
    this->expandAll();
}

void NetWrokDisplayTree::onItemClicked(QTreeWidgetItem *item, int column)
{
    if(column!=0) return;
    if(item->parent())
    {
        int row = item->text(0).split("-").at(1).toInt() - 1;
        emit customItemClicked(row);
    }
}

void NetWrokDisplayTree::onCanNumChange(int num)
{
    setRowItemCount(num,"CAN");
}

void NetWrokDisplayTree::onLinNumChange(int num)
{
    setRowItemCount(num,"LIN");
}

void NetWrokDisplayTree::onFxrNumChange(int num)
{
    setRowItemCount(num,"FlexRay");
}

void NetWrokDisplayTree::onEthNumChange(int num)
{
    setRowItemCount(num,"Ethernet");
}
