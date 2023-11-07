#ifndef CANROOTNODE_H
#define CANROOTNODE_H

#include "busnode.h"
class QMenu;

class CanRootNode : public BusNode
{
public:
    CanRootNode(const QString &chnName,QWidget *parent = nullptr);

private:
    void initUi();
    void setConnStatus(bool isconn);

private slots:
    void onBindNewChannel(const QString &rname,const QString &vname);
    void onUnbindNewChannel(const QString &rname,const QString &vname);
    void onGraphicBtnClicked();

private:
    static constexpr QSize m_connlabSize = QSize(40,40);
    QString m_chnName;
    QLabel *m_connectLabel = nullptr;

    //QMenu *m_dataMenu = nullptr;先实现一个
};

#endif // CANROOTNODE_H
