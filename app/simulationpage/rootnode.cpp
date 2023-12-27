#include "rootnode.h"
#include <QDebug>
#include <QLabel>
#include <QComboBox>
#include "projectobject.h"
#include "connobject.h"
#include <QTimer>

RootNode::RootNode(const QString &chnName, QWidget *parent)
    : BusNode(BusNode::RootNode,parent)
    , m_chnName(chnName)
{
    setName(chnName);
    initUi();
}

void RootNode::initUi()
{
    //连接的图标
    QLabel *connbk = new QLabel(this);
    connbk->resize(m_connlabSize);
    connbk->setStyleSheet(QString("border-radius:%1;background:white").arg(m_connlabSize.width()/2));
    connbk->move((this->width()-connbk->width())/2,
                 (this->height()-connbk->height())/2);

    m_connectLabel = new QLabel(connbk);
    m_connectLabel->resize(m_connlabSize);
    //m_connectLabel->setPixmap(QPixmap(":/resource/simulation/lab_errconn.png").scaled(m_connlabSize));
    const QString rname = AppSingleton<ConnObject>::instance().getRealName(m_chnName);
    setConnStatus(!rname.isEmpty());

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::bindNewChannel,this,&RootNode::onBindNewChannel);
    connect(&obj,&ProjectObject::unbindNewChannel,this,&RootNode::onUnbindNewChannel);
}

void RootNode::setConnStatus(bool isconn)
{
    if(isconn) m_connectLabel->setPixmap(QPixmap(":/resource/simulation/lab_norconn.png").scaled(m_connlabSize));
    else m_connectLabel->setPixmap(QPixmap(":/resource/simulation/lab_errconn.png").scaled(m_connlabSize));
}

void RootNode::onBindNewChannel(const QString &rname, const QString &vname)
{
    if(vname == m_chnName) setConnStatus(true);
}

void RootNode::onUnbindNewChannel(const QString &rname, const QString &vname)
{
    if(vname == m_chnName) setConnStatus(false);
}
