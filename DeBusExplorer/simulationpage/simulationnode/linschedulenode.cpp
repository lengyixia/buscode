#include "linschedulenode.h"
#include "linscheduledialog.h"

LinScheduleNode::LinScheduleNode(const QString &chnName, QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName("Schedule Table");
    m_linScheduleDialog = new LinScheduleDialog(m_chnName,this);
    m_linScheduleDialog->setWindowTitle("Schedule Table");
    m_linScheduleDialog->resize(500,400);
    m_linScheduleDialog->startAll();
}

void LinScheduleNode::setActive(bool b)
{
    active=b;
}

void LinScheduleNode::onLeftButtonDoubleClicked()
{
    m_linScheduleDialog->close();
    m_linScheduleDialog->show();
}

void LinScheduleNode::setActiveState(bool active)
{
    m_linScheduleDialog->setActive(active);
}
