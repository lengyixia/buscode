#include "netwrokdisplaytree.h"
#include "projectobject.h"
#include <QDebug>

NetWrokDisplayTree::NetWrokDisplayTree(QWidget *parent)
    : QTreeWidget(parent)
{
    setFixedWidth(200);

    //创建节点
    //m_canItem = new QTreeWidgetItem(this);
    //m_linItem = new QTreeWidgetItem(this);
    //m_flxItem = new QTreeWidgetItem(this);
    //m_ethItem = new QTreeWidgetItem(this);

    //设置名字
    QTreeWidgetItem *headeritem = this->headerItem();
    headeritem->setText(0,"NetWorks");
    //m_canItem->setText(0,"CAN NetWorks");
    //m_linItem->setText(0,"LIN NetWorks");
    //m_flxItem->setText(0,"Flexray NetWorks");
    //m_ethItem->setText(0,"Ethernet NetWorks");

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
    if(num == 0)
    {
        if(!m_canItem) return;
        this->removeItemWidget(m_canItem,0);
        delete m_canItem;
        m_canItem = nullptr;
        return;
    }

    if(!m_canItem)
    {
        m_canItem = new QTreeWidgetItem(this,QStringList()<<"CAN NetWorks");
    }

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
}

void NetWrokDisplayTree::onLinNumChange(int num)
{

}
