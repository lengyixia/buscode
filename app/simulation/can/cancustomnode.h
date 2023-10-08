#ifndef CANCUSTOMNODE_H
#define CANCUSTOMNODE_H

#include "busnode.h"
#include "wizbus_basic.h"
class PeriodicMessage;
class NodeConfigurationWindow;

//can自定义节点
class CanCustomNode : public BusNode
{
public:
    CanCustomNode(const QString &chnName,QWidget *parent = nullptr);

protected:
    void onLeftButtonDoubleClicked() override;

private:
    QString m_chnName;
    QList<PeriodicMessage*> m_periodicMessages;
    NodeConfigurationWindow *m_nodeConfigureWindow = nullptr;
};

#endif // CANCUSTOMNODE_H
