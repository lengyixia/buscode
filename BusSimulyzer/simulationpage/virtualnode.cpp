#include "virtualnode.h"
#include <QMenu>

VirtualNode::VirtualNode(const QString &chnName, QWidget *parent)
    : BusNode(BusNode::VirtualNode,parent)
    , m_chnName(chnName)
{
    setBkPixmap(":/resource/images/simulationpage/virtualnode.png");

    m_menu = new QMenu(this);
    m_menu->addAction("Configure",this,&VirtualNode::onLeftButtonDoubleClicked);
    enableAction=m_menu->addAction("Disable",this,&VirtualNode::onEnableChanged);
    m_menu->addAction("Delete",this,&VirtualNode::onRemoveTriggered);
}

void VirtualNode::setIsEnable(bool b)
{
    m_enable = b;
    if(m_enable)
    {
        enableAction->setText("Disable");
        setBkPixmap(":/resource/images/simulationpage/virtualnode.png");
    }
    else
    {
        enableAction->setText("Enable");
        setBkPixmap(":/resource/images/simulationpage/virtualnode_disable.png");
    }
    setActiveState(m_enable);
}

void VirtualNode::onRightBUttonClicked()
{
    m_menu->exec(QCursor::pos());
}

void VirtualNode::onEnableChanged()
{
    setIsEnable(!m_enable);
}
