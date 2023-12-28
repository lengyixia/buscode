#include "virtualnode.h"
#include <QMenu>

VirtualNode::VirtualNode(const QString &chnName, QWidget *parent)
    : BusNode(BusNode::VirtualNode,parent)
    , m_chnName(chnName)
{
    setBkPixmap(":/resource/simulation/virtualnode.png");

    m_menu = new QMenu(this);
    m_menu->addAction("Configure",this,&VirtualNode::onLeftButtonDoubleClicked);
    //m_menu->addAction("Rename",this,&VirtualNode::onRenameTriggered);
    m_menu->addAction("Delete",this,&VirtualNode::onRemoveTriggered);
}

void VirtualNode::onRightBUttonClicked()
{
    m_menu->exec(QCursor::pos());
}
