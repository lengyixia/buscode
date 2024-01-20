#ifndef LINSCHEDULENODE_H
#define LINSCHEDULENODE_H

#include "virtualnode.h"
class LinScheduleDialog;

class LinScheduleNode : public VirtualNode
{
    Q_OBJECT
public:
    LinScheduleNode(const QString &chnName,QWidget *parent = nullptr);

    void initDisplayBtn() override{};

protected:
    void onLeftButtonDoubleClicked() override;
    void setActiveState(bool active) override;

private:
    LinScheduleDialog *m_linScheduleDialog = nullptr;
};

#endif // LINSCHEDULENODE_H
