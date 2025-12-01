#include "rootnode.h"
#include <QDebug>
#include <QLabel>
#include <QComboBox>

#include <QTimer>

RootNode::RootNode(const QString &chnName, ChannelType ty, QWidget *parent)
    : BusNode(BusNode::RootNode,parent)
    , m_chnName(chnName),chnTp(ty)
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
    const QString rname = AppSingleton<DeviceLinkManager>::instance().getRealName(m_chnName);
    setConnStatus(!rname.isEmpty());

    DeviceLinkManager &obj = AppSingleton<DeviceLinkManager>::instance();
    connect(&obj,&DeviceLinkManager::bindChnChanged,this,&RootNode::onBindChnChanged);
}

void RootNode::setConnStatus(bool isconn)
{
    if(isconn) m_connectLabel->setPixmap(QPixmap(":/resource/images/simulationpage/lab_norconn.png").scaled(m_connlabSize));
    else m_connectLabel->setPixmap(QPixmap(":/resource/images/simulationpage/lab_errconn.png").scaled(m_connlabSize));
}

void RootNode::onBindChnChanged()
{
    QString rName = AppSingleton<DeviceLinkManager>::instance().getRealName(m_chnName);
    setConnStatus(AppSingleton<DeviceLinkManager>::instance().checkRealPortValid(chnTp,rName));
}
