#include "netwrokdisplaytree.h"
#include "projectobject.h"
#include "appsingleton.h"
#include <QDebug>
#include <QHeaderView>

NetWrokDisplayTree::NetWrokDisplayTree(Channel::ChannelType type,QWidget *parent)
    : QTreeWidget(parent)
{
    setMaximumWidth(200);
    header()->hide();
    setRootIsDecorated(false);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    if(type == Channel::CanChannel)
    {
        m_rootItem = new QTreeWidgetItem(this,QStringList()<<tr("CAN NetWorks"));
        connect(&obj,&ProjectObject::canNumChange,this,&NetWrokDisplayTree::onCanNumChange);
        onCanNumChange(obj.getChannelNum(Channel::CanChannel));
    }
    else if(type == Channel::LinChannel)
    {
        m_rootItem = new QTreeWidgetItem(this,QStringList()<<tr("LIN NetWorks"));
        connect(&obj,&ProjectObject::linNumChange,this,&NetWrokDisplayTree::onLinNumChange);
        onLinNumChange(obj.getChannelNum(Channel::LinChannel));
    }
    else if(type == Channel::FxrChannel)
    {
        m_rootItem = new QTreeWidgetItem(this,QStringList()<<tr("FlexRay NetWorks"));
        connect(&obj,&ProjectObject::fxrNumChange,this,&NetWrokDisplayTree::onFxrNumChange);
        onFxrNumChange(obj.getChannelNum(Channel::FxrChannel));
    }
    else if(type == Channel::EthChannel)
    {
        m_rootItem = new QTreeWidgetItem(this,QStringList()<<tr("Ethernet NetWorks"));
        connect(&obj,&ProjectObject::ethNumChange,this,&NetWrokDisplayTree::onEthNumChange);
        onEthNumChange(obj.getChannelNum(Channel::EthChannel));
    }
    else
    {
        Q_ASSERT(false);
    }
    connect(this,&NetWrokDisplayTree::itemClicked,this,&NetWrokDisplayTree::onItemClicked);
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
