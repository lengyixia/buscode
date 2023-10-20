#include "cancustomnode.h"
#include <QDebug>
#include <QMdiSubWindow>
#include <QScrollArea>
#include "periodicmessage.h"
#include "nodeconfigurationwindow.h"

CanCustomNode::CanCustomNode(const QString &chnName, QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName("VGM");
}

CanCustomNode::~CanCustomNode()
{
    if(m_nodeConfigureWindow)
    {
        m_nodeConfigureWindow->deleteLater();
    }
}

void CanCustomNode::onLeftButtonDoubleClicked()
{
    QWidget *centerwidget = static_cast<QWidget*>(this->parent());
    //QMdiSubWindow *w = new QMdiSubWindow(centerwidget);
    //w->setWindowFlags(w->windowFlags() & ~Qt::WindowMinMaxButtonsHint);
    if(!m_nodeConfigureWindow)
    {
        m_nodeConfigureWindow = new NodeConfigurationWindow(Channel(Channel::CanChannel,m_chnName),m_periodicMessages,centerwidget);
    }
    m_nodeConfigureWindow->setWindowTitle(this->getName());

    QScrollArea *area = static_cast<QScrollArea*>(centerwidget->parent());
    QSize size = area->size();
    m_nodeConfigureWindow->resize(size * 0.9);
    m_nodeConfigureWindow->move(size.width()*0.05,size.height()*0.05);
    m_nodeConfigureWindow->show();
}
