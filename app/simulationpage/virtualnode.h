#ifndef VIRTUALNODE_H
#define VIRTUALNODE_H

#include "busnode.h"
class QMenu;

class VirtualNode : public BusNode
{
    Q_OBJECT
public:
    VirtualNode(const QString &chnName, QWidget *parent = nullptr);

    virtual void initDisplayBtn() = 0;

signals:
    void removeThisNode();

protected slots:
    void onRightBUttonClicked() override;

    //virtual void onRenameTriggered() {}
    void onRemoveTriggered() {emit removeThisNode();}

protected:
    QMenu *m_menu = nullptr;
    QString m_chnName;
};

#endif // VIRTUALNODE_H
