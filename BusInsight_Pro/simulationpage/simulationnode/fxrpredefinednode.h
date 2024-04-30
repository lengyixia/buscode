#ifndef FXRPREDEFINEDNODE_H
#define FXRPREDEFINEDNODE_H

#include "virtualnode.h"
class FxrPeriodicMessage;
class FxrConfigurationWidget;

//仿真页面中FlexRay的预定义节点
//主要功能：绘制界面上的预定义节点，保存了节点对应的FlexRay周期性消息的列表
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
