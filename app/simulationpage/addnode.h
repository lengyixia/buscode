#ifndef ADDNODE_H
#define ADDNODE_H

#include "busnode.h"
#include "channel.h"
class QMenu;

class AddNode : public BusNode
{
    Q_OBJECT
public:
    AddNode(QWidget *parent = nullptr);

protected:
    void onLeftButtonClicked() override;

signals:
    void addNodeClicked();
};

#endif // ADDNODE_H
