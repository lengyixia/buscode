#include "simulationarea.h"
#include <QDebug>
#include <QLabel>
#include <QResizeEvent>
#include <QMessageBox>

#include "canpredefinednode.h"

#include "dbobjselectdialog.h"
#include "databasemanager.h"
#include "appsingleton.h"
#include "can/ecu_vgm/canconfigurationwidget.h"
#include "projectobject.h"

SimulationArea::SimulationArea(const Channel &channel, QWidget *parent)
    : QScrollArea(parent)
    , m_channel(channel)
{
    this->setFrameShape(QScrollArea::NoFrame);

    //计算页面最少需要的大小(一个添加节点、一个根节点、一个线条)
    int lineWidth = m_reserveLength * 2 + BusNode::m_normNodeSize.width();
    int w = m_leftMargin + lineWidth + BusNode::m_rootNodeSize.width();
    int h = (BusNode::m_labHeight + BusNode::m_normNodeSize.height() + BusNode::m_lineSize.height()) * 2 + m_lineHeight;
    m_needSize = QSize(w,h);

    //初始化中心窗口
    m_centerWidget = new QWidget;
    this->setWidget(m_centerWidget);

    //初始化线条和节点
    m_lineLabel = new QLabel(m_centerWidget);
    m_lineLabel->setFixedSize(lineWidth,m_lineHeight);
    m_lineLabel->setFixedWidth(lineWidth);
    m_lineLabel->setStyleSheet("background-color:\"blue\"");
    m_rootNode = new CanRootNode(m_channel.name,m_centerWidget);
    AddNode *addNode = new AddNode(m_centerWidget);
    connect(addNode,&AddNode::addEcuNode,this,&SimulationArea::onAddEcuNode);
    m_virtualNodeList.push_back(addNode);
//    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
//    connect(this,&SimulationArea::signalSelect,&obj,&ProjectObject::signalSelect);
}

CanPredefinedNode *SimulationArea::addEmptyCanEcuNode(const QString &name)
{
    CanPredefinedNode *vnode = new CanPredefinedNode(m_channel.name,"",m_centerWidget);
    vnode->setName(name);
    vnode->initDisplayBtn();
    connect(vnode,&VirtualNode::removeThisNode,[this,vnode](){
        delVirtualNode(vnode);
    });
    addVirtualNode(vnode);
    return vnode;
}

void SimulationArea::addVirtualNode(BusNode *virtualNode)
{
    int idx = m_virtualNodeList.size() -1;
    m_virtualNodeList.insert(idx,virtualNode);

    int addlen = BusNode::m_normNodeSize.width() + m_nodeMargin;
    m_lineLabel->setFixedWidth(m_lineLabel->width() + addlen);
    m_needSize += QSize(addlen,0);
    updateNodePos(this->size());
}

void SimulationArea::delVirtualNode(BusNode *virtualNode)
{
    m_virtualNodeList.removeOne(virtualNode);
    virtualNode->deleteLater();

    int dellen = BusNode::m_normNodeSize.width() + m_nodeMargin;
    m_lineLabel->setFixedWidth(m_lineLabel->width() - dellen);
    m_needSize -= QSize(dellen,0);
    updateNodePos(this->size());
}

void SimulationArea::addRealNode(BusNode *realNode)
{

}

void SimulationArea::onAddEcuNode()
{
    VirtualNode *vnode = nullptr;
    switch(m_channel.type)
    {
        case Channel::CanChannel:
        {
            QString dbnodename = getDbNodeName();
            if(dbnodename.isEmpty()) return;
            vnode = new CanPredefinedNode(m_channel.name,dbnodename,m_centerWidget);

            auto canNode = dynamic_cast<CanPredefinedNode*>(vnode);
            if (canNode) {
                // 转换成功，调用 CanPredefinedNode 的成员函数
                connect(canNode->getCanConfigurationWidget(),&CanConfigurationWidget::signalSelect,this,&SimulationArea::signalSelect);
                qDebug()<<"here";
            } else {
                // 转换失败
                qDebug()<<"error";
                // ...
            }
            break;
        }
        default:
        {
            break;
        }
    }
    Q_ASSERT(vnode);
    vnode->initDisplayBtn();
    connect(vnode,&VirtualNode::removeThisNode,[this,vnode](){
        delVirtualNode(vnode);
    });
    addVirtualNode(vnode);
}

void SimulationArea::signalSelect(const QString &, const QString &)
{
    qDebug()<<"simulation test";
}

void SimulationArea::resizeEvent(QResizeEvent *event)
{
    updateNodePos(event->size());
    return QScrollArea::resizeEvent(event);
}

//传入值为SimulationArea的大小
void SimulationArea::updateNodePos(const QSize &size)
{
    int w = qMax(m_needSize.width(),size.width());
    int h = qMax(m_needSize.height(),size.height());

    QWidget *centerWidget = this->takeWidget();
    Q_ASSERT(m_centerWidget == centerWidget);
    centerWidget->resize(w,h);
    updateCenterWidget();
    this->setWidget(centerWidget);
}

void SimulationArea::updateCenterWidget()
{
    const int lineTop = (m_centerWidget->height() - m_lineLabel->height())/2;
    const int lineBottom = lineTop + m_lineLabel->height();
    const int lineLeft = m_leftMargin;
    const int lineRight = lineLeft + m_lineLabel->width();
    const int rootTop = lineTop - (m_rootNode->height() - m_lineLabel->height())/2;

    //线条
    m_lineLabel->move(lineLeft,lineTop);

    //根节点
    m_rootNode->move(lineRight,rootTop);

    //虚拟节点
    int x = lineLeft + m_reserveLength;
    int y = lineTop - BusNode::m_labHeight - BusNode::m_normNodeSize.height() - BusNode::m_lineSize.height();
    for(int i =0;i<m_virtualNodeList.size();++i)
    {
        m_virtualNodeList.at(i)->move(x,y);
        x += BusNode::m_normNodeSize.width() + m_nodeMargin;
    }

    //真实节点
    x = lineLeft + m_reserveLength;
    y = lineBottom;
    for(int i =0;i<m_realNodeList.size();++i)
    {
        m_realNodeList.at(i)->move(x,y);
        x += BusNode::m_normNodeSize.width() + m_nodeMargin;
    }
}

QString SimulationArea::getDbNodeName()
{
    QString pickname;
    if(!AppSingleton<DataBaseManager>::instance().isLoadDatabase(m_channel))
    {
        QMessageBox::information(this,"Tips","No DBC file loaded");
        return pickname;
    }
    if(!dbcNodeSelDialog)
    {
        dbcNodeSelDialog = new DbcNodeSelectDialog(m_channel,this);
    }
    if(dbcNodeSelDialog->customExec())
    {
        dbcNodeSelDialog->getSelectedNode(pickname);
    }
    return pickname;
}
