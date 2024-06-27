#ifndef ROOTNODE_H
#define ROOTNODE_H

#include "busnode.h"
#include "devicelinkmanager.h"
class QMenu;

//根节点
//主要功能：显示仿真总线对应的端口
class RootNode : public BusNode
{
    Q_OBJECT
public:
    RootNode(const QString &chnName,Channel::ChannelType ty,QWidget *parent = nullptr);

private:
    void initUi();
    void setConnStatus(bool isconn);

private slots:
    void onBindChnChanged();

private:
    static constexpr QSize m_connlabSize = QSize(32,32);
    QString m_chnName;
    QLabel *m_connectLabel = nullptr;
    Channel::ChannelType chnTp;

};

#endif // ROOTNODE_H
