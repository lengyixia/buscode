#ifndef CANCUSTOMNODE_H
#define CANCUSTOMNODE_H

#include "virtualnode.h"
#include "wizbus_basic.h"
class PeriodicMessage;
class NodeConfigurationWindow;

//can自定义节点
class CanCustomNode : public VirtualNode
{
    Q_OBJECT
public:
    CanCustomNode(const QString &chnName,QWidget *parent = nullptr);
    ~CanCustomNode();

    void initDisplayBtn() override {}

protected:
    void onLeftButtonDoubleClicked() override;

private:
    QList<PeriodicMessage*> m_periodicMessages;
    NodeConfigurationWindow *m_nodeConfigureWindow = nullptr;
};

#endif // CANCUSTOMNODE_H
