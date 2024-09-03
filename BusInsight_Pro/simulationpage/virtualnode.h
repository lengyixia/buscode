#ifndef VIRTUALNODE_H
#define VIRTUALNODE_H

#include "busnode.h"
class QMenu;

//对应着总线上方的节点
//主要功能：实现了右键、双击等功能
class VirtualNode : public BusNode
{
    Q_OBJECT
public:
    VirtualNode(const QString &chnName, QWidget *parent = nullptr);

    virtual void initDisplayBtn() = 0;
    bool getIsEnable()const{return m_enable;}

    void setIsEnable(bool b);
signals:
    void enableChanged(bool en);
    void removeThisNode();

protected slots:
    void onRightBUttonClicked() override;
    void onEnableChanged();
    void onRemoveTriggered() {emit removeThisNode();}

protected:
    virtual void setActiveState(bool active) = 0;

    QMenu *m_menu = nullptr;
    QString m_chnName;
    bool m_enable = true;
    QAction* enableAction=nullptr;
};

#endif // VIRTUALNODE_H
