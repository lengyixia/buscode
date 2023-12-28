#ifndef ROOTNODE_H
#define ROOTNODE_H

#include "busnode.h"
class QMenu;

class RootNode : public BusNode
{
    Q_OBJECT
public:
    RootNode(const QString &chnName,QWidget *parent = nullptr);

private:
    void initUi();
    void setConnStatus(bool isconn);

private slots:
    void onBindNewChannel(const QString &rname,const QString &vname);
    void onUnbindNewChannel(const QString &rname,const QString &vname);

private:
    static constexpr QSize m_connlabSize = QSize(32,32);
    QString m_chnName;
    QLabel *m_connectLabel = nullptr;
};

#endif // ROOTNODE_H
