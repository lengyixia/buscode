#ifndef LINSCHEDULENODE_H
#define LINSCHEDULENODE_H

#include "virtualnode.h"
class LinScheduleDialog;

//仿真页面中LIN的时间表节点
//主要功能：绘制界面上的时间表节点，保存了节点对应的LIN的Master消息列表
class LinScheduleNode : public VirtualNode
{
    Q_OBJECT
public:
    LinScheduleNode(const QString &chnName,QWidget *parent = nullptr);

    void initDisplayBtn() override{};
    void setActive(bool b);

protected:
    void onLeftButtonDoubleClicked() override;
    void setActiveState(bool active) override;

private:
    LinScheduleDialog *m_linScheduleDialog = nullptr;
    bool active=true;
};

#endif // LINSCHEDULENODE_H
