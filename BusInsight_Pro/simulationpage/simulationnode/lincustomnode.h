#ifndef LINCUSTOMNODE_H
#define LINCUSTOMNODE_H

#include "virtualnode.h"
#include "linperiodicmessage.h"
class LinConfigurationWidget;

class LinCustomNode : public VirtualNode
{
    Q_OBJECT
public:
    explicit LinCustomNode(const QString &chnName,QWidget *parent = nullptr);
    ~LinCustomNode();
    QStringList getMessageData();
    void setMessageDatas(const QStringList &list);

    void initDisplayBtn() override {}

protected:
    void onLeftButtonDoubleClicked() override;
    void setActiveState(bool active) override;

private:
    QList<LinPeriodicMessage*> m_linperiodicMsgs;
    LinConfigurationWidget *m_nodeConfigureWidget = nullptr;
};

#endif // LINCUSTOMNODE_H
