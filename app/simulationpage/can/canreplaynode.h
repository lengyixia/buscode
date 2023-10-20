#ifndef CANREPLAYNODE_H
#define CANREPLAYNODE_H

#include "virtualnode.h"

class CanReplayNode : public VirtualNode
{
    Q_OBJECT
public:
    CanReplayNode(const QString &chnName,QWidget *parent = nullptr);
};

#endif // CANREPLAYNODE_H
