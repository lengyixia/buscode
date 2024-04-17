#ifndef FXRPREDEFINEDNODE_H
#define FXRPREDEFINEDNODE_H

#include "virtualnode.h"
class FxrPeriodicMessage;
class FxrConfigurationWidget;

//FlexRay预定义节点
class FxrPredefinedNode : public VirtualNode
{
    Q_OBJECT
public:
    FxrPredefinedNode(const QString &chnName,const QString &dbNodeName,QWidget *parent = nullptr);
    ~FxrPredefinedNode();
    QStringList getMessageData();
    void setMessageDatas(const QStringList &list);

    void initDisplayBtn() override {}
    void addPeriodicMessageFromDb(const QString &dbNodeName);
    void setNodeConfigureWidgetName(const QString& nodeConfigureWidgetName);

protected:
    void onLeftButtonDoubleClicked() override;
    void setActiveState(bool active) override;

private:
    QList<FxrPeriodicMessage*> m_fxrperiodicMsgs;
    FxrConfigurationWidget *m_nodeConfigureWidget = nullptr;
};

#endif // FXRPREDEFINEDNODE_H
