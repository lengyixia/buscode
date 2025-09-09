#include "fxrpredefinednode.h"
#include "fxrconfigurationwidget.h"
#include "fxrperiodicmessage.h"
#include "databasemanager.h"

FxrPredefinedNode::FxrPredefinedNode(const QString &chnName, const QString &dbNodeName, QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName(dbNodeName);
    if(!dbNodeName.isEmpty()) addPeriodicMessageFromDb(dbNodeName);

    m_nodeConfigureWidget = new FxrConfigurationWidget(Channel(Channel::FxrChannel,m_chnName),m_fxrperiodicMsgs,true,this);
    m_nodeConfigureWidget->setWindowFlags(m_nodeConfigureWidget->windowFlags() | Qt::Dialog);
    m_nodeConfigureWidget->resize(1100,700);
    m_nodeConfigureWidget->setWindowTitle(this->getName());

    m_nodeConfigureWidget->startAll();
}

FxrPredefinedNode::~FxrPredefinedNode()
{
    qDeleteAll(m_fxrperiodicMsgs);
}

QStringList FxrPredefinedNode::getMessageData()
{
    QStringList msgList;
    for(int i =0;i<m_fxrperiodicMsgs.size();++i)
    {
        msgList << m_fxrperiodicMsgs[i]->toString();
    }
    return msgList;
}

void FxrPredefinedNode::setMessageDatas(const QStringList &list)
{
    for(int i =0;i<list.size();++i)
    {
        FxrPeriodicMessage *msg = new FxrPeriodicMessage;
        msg->setFromString(list[i]);
        m_fxrperiodicMsgs.append(msg);
    }
}

void FxrPredefinedNode::addPeriodicMessageFromDb(const QString &dbNodeName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(m_chnName);
    const auto *fbEcu = network->getNodeByName(dbNodeName);
    if(!fbEcu) return;

    //排序
    QList<QPair<ASAM::FIBEX::FBFrame*,FibexFrameKey>> sortList;
    const auto *fbChannel = network->getChannelByName();
    for(auto frame : fbEcu->m_outputFrames)
    {
        FibexFrameKey key(frame->m_slotId,frame->m_baseCycle,frame->m_cycleRepetition);
        ASAM::FIBEX::FBFrame *fbFrame = fbChannel->m_frames.value(key,nullptr);

        if(fbFrame) sortList.push_back(qMakePair(fbFrame,key));
    }
    std::sort(sortList.begin(),sortList.end(),[](const QPair<ASAM::FIBEX::FBFrame*,FibexFrameKey> &l,const QPair<ASAM::FIBEX::FBFrame*,FibexFrameKey> &r){
        return l.first->name() < r.first->name();
    });

    //创建
    for(int i = 0;i<sortList.size();++i)
    {
        auto &[fbFrame,key] = sortList[i];
        FxrPeriodicMessage *fpm = new FxrPeriodicMessage(m_chnName,key);
        fpm->setEnable(true);
        m_fxrperiodicMsgs.push_back(fpm);
    }
    }

                void FxrPredefinedNode::setNodeConfigureWidgetName(const QString &nodeConfigureWidgetName)
        {
            m_nodeConfigureWidget->setWindowTitle(nodeConfigureWidgetName);
        }

void FxrPredefinedNode::onLeftButtonDoubleClicked()
{
    m_nodeConfigureWidget->close();
    m_nodeConfigureWidget->show();
}

void FxrPredefinedNode::setActiveState(bool active)
{
    m_nodeConfigureWidget->setActive(active);
}
