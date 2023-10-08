#ifndef ADDNODE_H
#define ADDNODE_H

#include "busnode.h"
#include "channel.h"
class QMenu;

class AddNode : public BusNode
{
    Q_OBJECT
public:
    enum CanNodeType {Predefined,Customized,Replay,Pannel};
    AddNode(Channel::ChannelType type,QWidget *parent = nullptr);

protected:
    void onLeftButtonClicked() override;

signals:
    void addNewNode(CanNodeType type);

private:
    void initCanMenu();
    void initLinMenu();

    QMenu *m_menu = nullptr;
};

#endif // ADDNODE_H
