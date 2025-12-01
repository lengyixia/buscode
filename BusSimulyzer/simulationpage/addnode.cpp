#include "addnode.h"
#include <QDebug>
#include <QMenu>

AddNode::AddNode(QWidget *parent)
    : BusNode(BusNode::VirtualNode,parent)
{
    setName("New Node");
    setBkPixmap(":/resource/images/simulationpage/addnode.png");
}

void AddNode::onLeftButtonClicked()
{
    emit addNodeClicked();
}

