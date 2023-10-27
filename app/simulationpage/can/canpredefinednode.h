#ifndef CANPREDEFINEDNODE_H
#define CANPREDEFINEDNODE_H

#include "virtualnode.h"
class PeriodicMessage;
class NodeConfigurationWindow;

//can预定义节点
class CanPredefinedNode : public VirtualNode
{
    Q_OBJECT
public:
    CanPredefinedNode(const QString &chnName,const QString &dbNodeName,QWidget *parent = nullptr);
    ~CanPredefinedNode();

    void initDisplayBtn() override {}
    void addPeriodicMessageFromDb(const QString &dbNodeName);

protected:
    void onLeftButtonDoubleClicked() override;

private:
    QList<PeriodicMessage*> m_periodicMessages;
    NodeConfigurationWindow *m_nodeConfigureWindow = nullptr;
};

#endif // CANPREDEFINEDNODE_H
