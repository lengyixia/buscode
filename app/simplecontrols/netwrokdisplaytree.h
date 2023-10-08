#ifndef NETWROKDISPLAYTREE_H
#define NETWROKDISPLAYTREE_H

#include <QTreeWidget>
#include "channel.h"
class QTreeWidgetItem;

//用于展示可用网络节点的树控件
class NetWrokDisplayTree : public QTreeWidget
{
    Q_OBJECT
public:
    explicit NetWrokDisplayTree(QWidget *parent = nullptr);

signals:
    void customItemClicked(Channel::ChannelType type,int row);

private slots:
    void onItemClicked(QTreeWidgetItem *item, int column);
    void onCanNumChange(int num);
    void onLinNumChange(int num);

private:
    QTreeWidgetItem *m_canItem = nullptr;
    QTreeWidgetItem *m_linItem = nullptr;
    //QTreeWidgetItem *m_flxItem = nullptr;
    //QTreeWidgetItem *m_ethItem = nullptr;
};

#endif // NETWROKDISPLAYTREE_H
