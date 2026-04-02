#ifndef LINCUSTOMNODE_H
#define LINCUSTOMNODE_H

#include "virtualnode.h"
#include "linperiodicmessage.h"
class LinConfigurationWidget;

//仿真页面中LIN的自定义节点
//主要功能：绘制界面上的自定义节点，保存了用户配置自定义的slave消息
class LinCustomNode : public VirtualNode
{
    Q_OBJECT
public:
    explicit LinCustomNode(const QString &chnName,QWidget *parent = nullptr);
    ~LinCustomNode();
    QStringList getMessageData();
    void setMessageDatas(const QStringList &list);

    void initDisplayBtn() override {}
    void setActive(bool b);

protected:
    void onLeftButtonDoubleClicked() override;
    void setActiveState(bool active) override;

private:
    QList<LinPeriodicMessage*> m_linperiodicMsgs;
    LinConfigurationWidget *m_nodeConfigureWidget = nullptr;
    bool active=true;
};

#endif // LINCUSTOMNODE_H
