#include "addnode.h"
#include <QDebug>
#include <QMenu>

AddNode::AddNode(QWidget *parent)
    : BusNode(BusNode::VirtualNode,parent)
{
    setName("New");
    setBkPixmap(":/resource/simulation/addnode.png");
}

void AddNode::onLeftButtonClicked()
{
    emit addEcuNode();
}

