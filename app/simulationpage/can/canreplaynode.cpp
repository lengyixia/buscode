#include "canreplaynode.h"

CanReplayNode::CanReplayNode(const QString &chnName, QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName("Replay");
}
