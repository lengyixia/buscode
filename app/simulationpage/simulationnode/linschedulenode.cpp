#include "linschedulenode.h"
#include "linscheduledialog.h"
#include "databasemanager.h"

LinScheduleNode::LinScheduleNode(const QString &chnName, QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName("Schedule Table");
}

void LinScheduleNode::onLeftButtonDoubleClicked()
{
    if(!m_linScheduleDialog)
    {
        m_linScheduleDialog = new LinScheduleDialog(m_chnName,this);
        m_linScheduleDialog->setWindowTitle("Schedule Table");
        m_linScheduleDialog->resize(1000,700);
    }
    m_linScheduleDialog->close();
    m_linScheduleDialog->show();
}
