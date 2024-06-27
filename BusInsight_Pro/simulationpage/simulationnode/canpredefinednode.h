#ifndef CANPREDEFINEDNODE_H
#define CANPREDEFINEDNODE_H

#include "virtualnode.h"
#include "channel.h"
class CanPeriodicMessage;
class CanConfigurationWidget;

typedef QList<CanPeriodicMessage*> MsgList;

//仿真页面中CAN的预定义节点
//主要功能：绘制界面上的预定义节点，保存了节点对应的CAN周期性消息的列表
class CanPredefinedNode : public VirtualNode
{
    Q_OBJECT
public:
    CanPredefinedNode(const QString &chnName,const QString &dbNodeName,QWidget *parent = nullptr);
    ~CanPredefinedNode();
    QList<QString> getMessageData();
    void setMessageDatas(const QList<QString> &list);

    void initDisplayBtn() override {}
    void addPeriodicMessageFromDb(const QString &dbNodeName);

    CanConfigurationWidget *getCanConfigurationWidget();

protected:
    void onLeftButtonDoubleClicked() override;
    void setActiveState(bool active) override;

private:
    MsgList m_msgList;
    CanConfigurationWidget *m_nodeConfigureWidget = nullptr;
};

#endif // CANPREDEFINEDNODE_H
