#ifndef ADDNODE_H
#define ADDNODE_H

#include "busnode.h"
#include "channel.h"
class QMenu;

//仿真页面中的添加节点
//主要功能：点击时发出一个新号，执行对应的添加节点的功能
class AddNode : public BusNode
{
    Q_OBJECT
public:
    AddNode(QWidget *parent = nullptr);

protected:
    void onLeftButtonClicked() override;

signals:
    void addNodeClicked();
};

#endif // ADDNODE_H
