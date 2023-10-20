#include "busnode.h"
#include <QDebug>
#include <QLabel>
#include "nodedisplaywidget.h"

BusNode::BusNode(BusNode::BusNodeType bnType, QWidget *parent)
    : QWidget(parent)
{
    lower();
    m_nameLabel = new QLabel(this);
    m_nameLabel->setStyleSheet("color:red;font-size:15pt;");
    m_nameLabel->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
    m_centerWidget = new NodeDisplayWidget("",this);
    m_lineLabel = new QLabel(this);

    connect(m_centerWidget,&NodeDisplayWidget::leftButtonClicked,this,&BusNode::onLeftButtonClicked);
    connect(m_centerWidget,&NodeDisplayWidget::rightButtonClicked,this,&BusNode::onRightBUttonClicked);
    connect(m_centerWidget,&NodeDisplayWidget::leftButtonDoubleClicked,this,&BusNode::onLeftButtonDoubleClicked);

    switch(bnType)
    {
    case RootNode:
        initRootNode();
        break;
    case VirtualNode:
        initVirtualNode();
        break;
    case RealNode:
        initRealNode();
        break;
    default:
        Q_ASSERT(false);
        break;
    }
    show();
}

BusNode::~BusNode()
{
    qDebug() << __func__;
}

void BusNode::setName(const QString &name)
{
    m_nameLabel->setText(name);
}

QString BusNode::getName()
{
    return m_nameLabel->text();
}

void BusNode::setBkPixmap(const QString &bkPixPath)
{
    m_centerWidget->setBkPixmap(bkPixPath);
}

void BusNode::initRootNode()
{
    int w = m_normNodeSize.width();
    int h = m_labHeight + m_rootNodeSize.height() + m_labHeight;
    resize(w,h);
    m_nameLabel->setGeometry(0,0,w,m_labHeight);
    m_centerWidget->setGeometry(0,m_labHeight,w,m_rootNodeSize.height());
    m_lineLabel->setGeometry(0,m_labHeight+m_rootNodeSize.height(),w,m_labHeight);
    m_centerWidget->setBkPixmap(":/resource/simulation/rootnode.png");
}

void BusNode::initVirtualNode()
{
    int w = m_normNodeSize.width();
    int h = m_labHeight + m_normNodeSize.height() + m_lineSize.height();
    resize(w,h);
    m_nameLabel->setGeometry(0,0,w,m_labHeight);
    m_centerWidget->setGeometry(0,m_labHeight,w,m_normNodeSize.height());
    m_lineLabel->setGeometry((w-m_lineSize.width())/2,m_labHeight+m_normNodeSize.height(),m_lineSize.width(),m_lineSize.height());
    m_centerWidget->setBkPixmap(":/resource/simulation/virtualnode.png");
    m_lineLabel->setStyleSheet("background-color:red");
}

void BusNode::initRealNode()
{
    int w = m_normNodeSize.width();
    int h = m_labHeight + m_normNodeSize.height() + m_lineSize.height();
    resize(w,h);
    m_lineLabel->setGeometry((w-m_lineSize.width())/2,0,m_lineSize.width(),m_lineSize.height());
    m_centerWidget->setGeometry(0,m_lineSize.height(),w,m_normNodeSize.height());
    m_nameLabel->setGeometry(0,m_lineSize.height()+m_normNodeSize.height(),w,m_labHeight);
    m_centerWidget->setBkPixmap(":/resource/simulation/realnode.png");
    m_lineLabel->setStyleSheet("background-color:blue");
}
