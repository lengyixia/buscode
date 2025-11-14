#include "simulationarea.h"
#include <QDebug>
#include <QLabel>
#include <QResizeEvent>
#include <QMenu>

#include "addnode.h"
#include "canpredefinednode.h"
#include "linpredefinednode.h"
#include "lincustomnode.h"
#include "linschedulenode.h"
#include "fxrpredefinednode.h"
#include "appsingleton.h"
#include "canconfigurationwidget.h"
#include "projectobject.h"
#include "appmessagebox.h"
#include "nodedisplaydialog.h"
#include "projectsavehelper.h"
#include "mainwindow.h"

extern bool isChinese;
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
    m_rootNode = new RootNode(m_channel.name,channel.type,m_centerWidget);
    AddNode *addNode = new AddNode(m_centerWidget);
    connect(addNode,&AddNode::addNodeClicked,this,&SimulationArea::onAddNodeClicked);
    m_virtualNodeList.push_back(addNode);
}

QList<BusNode *> SimulationArea::getVirtualNode()
{
    auto ret = m_virtualNodeList;
    ret.pop_back();
    return ret;
}

CanPredefinedNode *SimulationArea::addEmptyCanEcuNode(const QString &name)
{
    CanPredefinedNode *vnode = new CanPredefinedNode(m_channel.name,"",m_centerWidget);
    vnode->setName(name);
    vnode->initDisplayBtn();
    vnode->getCanConfigurationWidget()->setWindowTitle(name);
    connect(vnode,&VirtualNode::removeThisNode,[this,vnode](){
        delVirtualNode(vnode);
    });
    addVirtualNode(vnode);
    return vnode;
}

VirtualNode *SimulationArea::addLinNode(const QString &type, const QString &name, const QStringList dataRows)
{
    VirtualNode *vNode = nullptr;
    if(type == "Ecu")
    {
        LinPredefinedNode *pn = new LinPredefinedNode(m_channel.name,"",m_centerWidget);
        pn->setName(name);
        pn->setMessageDatas(dataRows);
        pn->setNodeConfigureWidgetName(name);
        vNode = pn;
    }
    else if(type == "Custom")
    {
        LinCustomNode *cn = new LinCustomNode(m_channel.name,m_centerWidget);
        cn->setMessageDatas(dataRows);
        vNode = cn;
    }
    else if(type == "Schedule")
    {
        vNode = new LinScheduleNode(m_channel.name,m_centerWidget);
    }
    Q_ASSERT(vNode);
    vNode->initDisplayBtn();
    connect(vNode,&VirtualNode::removeThisNode,[this,vNode](){
        delVirtualNode(vNode);
    });
    addVirtualNode(vNode);

    return vNode;
}

FxrPredefinedNode *SimulationArea::addFxrNode(const QString &name, const QStringList dataRows)
{
    FxrPredefinedNode *vNode = new FxrPredefinedNode(m_channel.name,"",m_centerWidget);
    vNode->setName(name);
    vNode->setMessageDatas(dataRows);
    vNode->initDisplayBtn();
    vNode->setNodeConfigureWidgetName(name);
    connect(vNode,&VirtualNode::removeThisNode,[this,vNode](){
        delVirtualNode(vNode);
    });
    addVirtualNode(vNode);
    return vNode;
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
    QString title = "Delete Node";
    QString content = "Node will be deleted.Continue?";
    ButtonNames btnNames;
    if(isChinese)
    {
        title = "删除节点";
        content = "节点将删除，是否继续？";
        btnNames<<qMakePair(QString("确定"),ButtonValue::Yes)<<qMakePair(QString("取消"),ButtonValue::Cacel);
    }
    else
        btnNames<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("Cancel"),ButtonValue::Cacel);

    auto ret = AppMessageBox::warning(this,title,content,btnNames);
    if(ret != ButtonValue::Yes) return;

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

void SimulationArea::onAddNodeClicked()
{
    VirtualNode *vnode = nullptr;
    switch(m_channel.type)
    {
    case Channel::CanChannel:
    {
        vnode = createCanNode();
        break;
    }
    case Channel::LinChannel:
    {
        vnode = createLinNode();
        break;
    }
    case Channel::FxrChannel:
    {
        vnode = createFxrNode();
        break;
    }
    default:
    {
        break;
    }
    }
    if(!vnode) return;
    vnode->initDisplayBtn();
    connect(vnode,&VirtualNode::removeThisNode,[this,vnode](){
        delVirtualNode(vnode);
    });
    addVirtualNode(vnode);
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

VirtualNode *SimulationArea::createCanNode()
{
    QString dbNodeName = getDbNodeName();
    if(dbNodeName.isEmpty()) return nullptr;
    return new CanPredefinedNode(m_channel.name,dbNodeName,m_centerWidget);
}

VirtualNode *SimulationArea::createLinNode()
{
    QMenu menu(this);
    QAction *ecuAct = menu.addAction("New Ecu Slave Node");
    QAction *cusAct = menu.addAction("New Custom Slave Node");
    QAction *tabAct = menu.addAction("New Schedule Table Node");
    QAction *choose = menu.exec(QCursor::pos());

    if(choose == ecuAct)
    {
        QString dbNodeName = getDbNodeName();
        if(dbNodeName.isEmpty()) return nullptr;
        return new LinPredefinedNode(m_channel.name,dbNodeName,m_centerWidget);
    }
    else if(choose == cusAct)
    {
        return new LinCustomNode(m_channel.name,m_centerWidget);
    }
    else if(choose == tabAct)
    {
        auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(m_channel.name);
        if(!network)
        {
            ButtonNames list;
            list<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("No"),ButtonValue::No);
            ButtonValue ret = AppMessageBox::information(this,tr("Tip"),tr("You should load a database before using this feature.Do you want to load database file?"),list);
            if(ret==ButtonValue::Yes)
            {
                AppSingleton<ProjectSaveHelper>::instance().getMainwindow()->quickShowDbWindow();
            }
            return nullptr;
        }
        return new LinScheduleNode(m_channel.name,m_centerWidget);
    }
    return nullptr;
}

VirtualNode *SimulationArea::createFxrNode()
{
    QString dbNodeName = getDbNodeName();
    if(dbNodeName.isEmpty()) return nullptr;
    return new FxrPredefinedNode(m_channel.name,dbNodeName,m_centerWidget);
}

QString SimulationArea::getDbNodeName()
{
    return AppSingleton<NodeDisplayDialog>::instance().getNodeName(m_channel);
}

QString SimulationArea::getChannelName() const
{
    return m_channel.name;
}

QString SimulationArea::addNodeFromDb(const QString &nodeNameInDb,const QString &linNodeType)
{
    VirtualNode *vNode = nullptr;
    auto &dbManager{AppSingleton<DataBaseManager>::instance()};
    if(m_channel.type==Channel::ChannelType::CanChannel)
    {
        auto network{dbManager.getDbcNetwork(m_channel.name)};
        QList<quint32> idList = DataBaseManager::getIdByDbNodeName(network,nodeNameInDb);
        if(idList.isEmpty())
            return QString{"There no %1 node in %2."}.arg(nodeNameInDb).arg(dbManager.getDbFilePath(m_channel.name));
        vNode=new CanPredefinedNode(m_channel.name,nodeNameInDb,m_centerWidget);
    }
    else if(m_channel.type==Channel::ChannelType::LinChannel)
    {
        auto network = dbManager.getLdfNetwork(m_channel.name);
        if(nullptr==network)
        {
            return QString{m_channel.name+" has no database."};
        }
        auto &&idList{DataBaseManager::getIdByDbNodeName(network,nodeNameInDb)};
        if(idList.isEmpty())
            return QString{"There no %1 node in %2."}.arg(nodeNameInDb).arg(dbManager.getDbFilePath(m_channel.name));
        if(linNodeType=="slave")
        {
            vNode=new LinPredefinedNode(m_channel.name,nodeNameInDb,m_centerWidget);
        }
        else if(linNodeType=="schedule")
        {
            vNode=new LinScheduleNode(m_channel.name,m_centerWidget);
        }
    }
    if(nullptr==vNode)
        return "Not supported bus type";
    vNode->initDisplayBtn();
    connect(vNode,&VirtualNode::removeThisNode,[this,vNode](){
        delVirtualNode(vNode);
    });
    addVirtualNode(vNode);
    return "success";
}
