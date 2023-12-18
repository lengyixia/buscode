#ifndef CANPREDEFINEDNODE_H
#define CANPREDEFINEDNODE_H

#include "virtualnode.h"
class PeriodicMessage;
class CanConfigurationWidget;

//can预定义节点
class CanPredefinedNode : public VirtualNode
{
    Q_OBJECT
public:
    CanPredefinedNode(const QString &chnName,const QString &dbNodeName,QWidget *parent = nullptr);
    ~CanPredefinedNode();
    QList<QString> getMessageData();
    void setMessageDatas(const QList<QString> &list);

    void initDisplayBtn() override {}
    void addPeriodicMessageFromDb(const QString &dbNodeName);

    CanConfigurationWidget *getCanConfigurationWidget();

protected:
    void onLeftButtonDoubleClicked() override;

private:
    QList<PeriodicMessage*> m_periodicMessages;
    CanConfigurationWidget *m_nodeConfigureWidget = nullptr;
};

#endif // CANPREDEFINEDNODE_H
