#ifndef CANPANNELNODE_H
#define CANPANNELNODE_H

#include "virtualnode.h"
class QMdiSubWindow;

class CanPannelNode : public VirtualNode
{
    Q_OBJECT
public:
    CanPannelNode(const QString &chnName,QWidget *parent = nullptr);
    ~CanPannelNode();

    void initDisplayBtn() override {}

protected:
    void onLeftButtonDoubleClicked() override;

private:
    QMdiSubWindow *m_canPannelWindow = nullptr;
};

#endif // CANPANNELNODE_H
