#include "virtualnode.h"
#include <QMenu>

VirtualNode::VirtualNode(const QString &chnName, QWidget *parent)
    : BusNode(BusNode::VirtualNode,parent)
    , m_chnName(chnName)
{
    setBkPixmap(":/resource/simulation/virtualnode.png");

    m_menu = new QMenu(this);
    m_menu->addAction("Configure",this,&VirtualNode::onLeftButtonDoubleClicked);
    m_menu->addAction("Disable",this,&VirtualNode::onEnableChanged);
    m_menu->addAction("Delete",this,&VirtualNode::onRemoveTriggered);
}

void VirtualNode::onRightBUttonClicked()
{
    m_menu->exec(QCursor::pos());
}

void VirtualNode::onEnableChanged()
{
    QAction *act = static_cast<QAction*>(sender());
    m_enable = !m_enable;
    if(m_enable)
    {
        act->setText("Disable");
        setBkPixmap(":/resource/simulation/virtualnode.png");
    }
    else
    {
        act->setText("Enable");
        setBkPixmap(":/resource/simulation/virtualnode_disable.png");
    }
    setActiveState(m_enable);
}
