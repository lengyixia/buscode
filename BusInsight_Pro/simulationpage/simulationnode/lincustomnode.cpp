#include "lincustomnode.h"
#include "linconfigurationwidget.h"

LinCustomNode::LinCustomNode(const QString &chnName,QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName("Custom");
    m_nodeConfigureWidget = new LinConfigurationWidget(Channel(Channel::LinChannel,m_chnName),m_linperiodicMsgs,false,true,this);
    m_nodeConfigureWidget->setWindowFlags(m_nodeConfigureWidget->windowFlags() | Qt::Dialog);
    m_nodeConfigureWidget->resize(1000,700);
    m_nodeConfigureWidget->setWindowTitle(this->getName());
}

LinCustomNode::~LinCustomNode()
{
    qDeleteAll(m_linperiodicMsgs);
}

void LinCustomNode::onLeftButtonDoubleClicked()
{
    m_nodeConfigureWidget->close();
    m_nodeConfigureWidget->show();
}

void LinCustomNode::setActiveState(bool active)
{
    m_nodeConfigureWidget->setActive(active);
}
