#include "addnode.h"
#include <QDebug>
#include <QMenu>

AddNode::AddNode(Channel::ChannelType type,QWidget *parent)
    : BusNode(BusNode::VirtualNode,parent)
{
    setName("New");
    setBkPixmap(":/resource/simulation/addnode.png");

    //初始化菜单
    m_menu = new QMenu(this);
    switch (type)
    {
    case Channel::CanChannel:
        initCanMenu();
        break;
    case Channel::LinChannel:
        initLinMenu();
        break;
    default:
        Q_ASSERT(false);
        break;
    }
}

void AddNode::onLeftButtonClicked()
{
    m_menu->exec(QCursor::pos());
}

void AddNode::initCanMenu()
{
    m_menu->addAction("New Pre-defined Node",[&](){
        emit addNewNode(Predefined);
    });
    m_menu->addAction("New Customized Node",[&](){
        emit addNewNode(Customized);
    });
    m_menu->addAction("New Replay Node",[&](){
        emit addNewNode(Replay);
    });
    m_menu->addAction("New Panel Node",[&](){
        emit addNewNode(Pannel);
    });
}

void AddNode::initLinMenu()
{

}
