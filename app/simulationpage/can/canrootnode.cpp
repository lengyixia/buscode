#include "canrootnode.h"
#include <QDebug>
#include <QLabel>
#include "projectobject.h"
#include "connobject.h"
#include "tristatebutton.h"

CanRootNode::CanRootNode(const QString &chnName, QWidget *parent)
    : BusNode(BusNode::RootNode,parent)
    , m_chnName(chnName)
{
    setName(chnName);
    initUi();
}

void CanRootNode::initUi()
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
    connect(&obj,&ProjectObject::bindNewChannel,this,&CanRootNode::onBindNewChannel);
    connect(&obj,&ProjectObject::unbindNewChannel,this,&CanRootNode::onUnbindNewChannel);

    //graphic window和data window等按钮的菜单
    //QMenu *

    const QSize btnsize(34,34);
    int x = 0,y = 0;
    //Graphic Window的Btn
    TriStateButton *graphicBtn = new TriStateButton(":/resource/simulation/btn_graphic.png",btnsize,m_centerWidget);
    graphicBtn->setToolTip("Graphic Window");
    x = (BusNode::m_rootNodeSize.width() - graphicBtn->width())/2;
    y = BusNode::m_rootNodeSize.height() - graphicBtn->height() - 20;
    graphicBtn->move(x,y);
    connect(graphicBtn,&QPushButton::clicked,this,&CanRootNode::onGraphicBtnClicked);
}

void CanRootNode::setConnStatus(bool isconn)
{
    if(isconn) m_connectLabel->setPixmap(QPixmap(":/resource/simulation/lab_norconn.png").scaled(m_connlabSize));
    else m_connectLabel->setPixmap(QPixmap(":/resource/simulation/lab_errconn.png").scaled(m_connlabSize));
}

void CanRootNode::onBindNewChannel(const QString &rname, const QString &vname)
{
    if(vname == m_chnName) setConnStatus(true);
}

void CanRootNode::onUnbindNewChannel(const QString &rname, const QString &vname)
{
    if(vname == m_chnName) setConnStatus(false);
}

void CanRootNode::onGraphicBtnClicked()
{

}
