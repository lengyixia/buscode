#ifndef LINPREDEFINEDNODE_H
#define LINPREDEFINEDNODE_H

#include "virtualnode.h"

class LinPredefinedNode : public VirtualNode
{
    Q_OBJECT
public:
    LinPredefinedNode(const QString &chnName,const QString &dbNodeName,QWidget *parent = nullptr);
    ~LinPredefinedNode();

    void initDisplayBtn() override {}
    void addPeriodicMessageFromDb(const QString &dbNodeName);
};

#endif // LINPREDEFINEDNODE_H
