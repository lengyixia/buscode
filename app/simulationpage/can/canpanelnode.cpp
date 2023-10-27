#include "canpanelnode.h"
#include <QMdiSubWindow>
#include "paneldialog.h"
#include <QScrollArea>

CanPannelNode::CanPannelNode(const QString &chnName, QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName("Pannel");
}

CanPannelNode::~CanPannelNode()
{
    if(m_canPannelWindow)
    {
        m_canPannelWindow->deleteLater();
    }
}

void CanPannelNode::onLeftButtonDoubleClicked()
{
    QWidget *centerwidget = static_cast<QWidget*>(this->parent());
    //QMdiSubWindow *w = new QMdiSubWindow(centerwidget);
    //w->setWindowFlags(w->windowFlags() & ~Qt::WindowMinMaxButtonsHint);
    if(!m_canPannelWindow)
    {
        m_canPannelWindow = new QMdiSubWindow(centerwidget);
        m_canPannelWindow->setWindowFlags(m_canPannelWindow->windowFlags() & ~Qt::WindowMinMaxButtonsHint);
        m_canPannelWindow->setWidget(new PanelDialog(Channel(Channel::CanChannel,m_chnName)));
    }
    m_canPannelWindow->setWindowTitle(this->getName());

    QScrollArea *area = static_cast<QScrollArea*>(centerwidget->parent());
    QSize size = area->size();
    m_canPannelWindow->resize(size * 0.9);
    m_canPannelWindow->move(size.width()*0.05,size.height()*0.05);
    m_canPannelWindow->show();
    m_canPannelWindow->widget()->show();
}
