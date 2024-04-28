#ifndef LINPREDEFINEDNODE_H
#define LINPREDEFINEDNODE_H

#include "virtualnode.h"
#include "linperiodicmessage.h"
class LinConfigurationWidget;

//仿真页面中LIN的预定义节点
//主要功能：绘制界面上的预定义节点，保存了节点对应的LIN的Slave消息列表
class LinPredefinedNode : public VirtualNode
{
    Q_OBJECT
public:
    LinPredefinedNode(const QString &chnName,const QString &dbNodeName,QWidget *parent = nullptr);
    ~LinPredefinedNode();
    QStringList getMessageData();
    void setMessageDatas(const QStringList &list);

    void initDisplayBtn() override {}
    void addPeriodicMessageFromDb(const QString &dbNodeName);
    void setNodeConfigureWidgetName(const QString& name);

protected:
    void onLeftButtonDoubleClicked() override;
    void setActiveState(bool active) override;

private:
    QList<LinPeriodicMessage*> m_linperiodicMsgs;
    LinConfigurationWidget *m_nodeConfigureWidget = nullptr;
};

#endif // LINPREDEFINEDNODE_H
