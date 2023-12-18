#include "linpredefinednode.h"

LinPredefinedNode::LinPredefinedNode(const QString &chnName, const QString &dbNodeName, QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName(dbNodeName);
    if(!dbNodeName.isEmpty()) addPeriodicMessageFromDb(dbNodeName);
}

LinPredefinedNode::~LinPredefinedNode()
{

}

void LinPredefinedNode::addPeriodicMessageFromDb(const QString &dbNodeName)
{

}
