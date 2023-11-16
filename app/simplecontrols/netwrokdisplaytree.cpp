#include "netwrokdisplaytree.h"
#include "projectobject.h"
#include <QDebug>
#include <QHeaderView>

NetWrokDisplayTree::NetWrokDisplayTree(QWidget *parent)
    : QTreeWidget(parent)
{
    setMaximumWidth(200);

    //创建节点
    m_canItem = new QTreeWidgetItem(this,QStringList()<<"CAN NetWorks");
    //m_linItem = new QTreeWidgetItem(this);
    //m_flxItem = new QTreeWidgetItem(this);
    //m_ethItem = new QTreeWidgetItem(this);

    this->header()->hide();
    this->setRootIsDecorated(false);

    connect(this,&NetWrokDisplayTree::itemClicked,this,&NetWrokDisplayTree::onItemClicked);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&NetWrokDisplayTree::onCanNumChange);

    //初始化数量
    onCanNumChange(obj.getChannelNum(Channel::CanChannel));
}

void NetWrokDisplayTree::onItemClicked(QTreeWidgetItem *item, int column)
{
    if(column!=0) return;
    if(item->parent())
    {
        int idx = indexOfTopLevelItem(item->parent());
        int row = item->text(0).split("-").at(1).toInt() - 1;
        emit customItemClicked(Channel::ChannelType(idx),row);
    }
}

void NetWrokDisplayTree::onCanNumChange(int num)
{
    int row = m_canItem->childCount();
    if(num >= row)
    {
        for(int i =row;i<num;++i)
        {
            QString itemname = QString("CAN-%1").arg(i+1);
            new QTreeWidgetItem(m_canItem,QStringList()<<itemname);
        }
    }
    else
    {
        while((row = m_canItem->childCount()) != num)
        {
            QTreeWidgetItem *childitem = m_canItem->takeChild(row-1);
            m_canItem->removeChild(childitem);
            delete  childitem;
        }
    }

    this->expandAll();
}

void NetWrokDisplayTree::onLinNumChange(int num)
{

}
