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
    explicit NetWrokDisplayTree(Channel::ChannelType type,QWidget *parent = nullptr);

signals:
    void customItemClicked(int row);

private:
    void setRowItemCount(int count,const QString &prefix);

private slots:
    void onItemClicked(QTreeWidgetItem *item, int column);
    void onCanNumChange(int num);
    void onLinNumChange(int num);
    void onFxrNumChange(int num);
    void onEthNumChange(int num);

private:
    QTreeWidgetItem *m_rootItem = nullptr;
};

#endif // NETWROKDISPLAYTREE_H
