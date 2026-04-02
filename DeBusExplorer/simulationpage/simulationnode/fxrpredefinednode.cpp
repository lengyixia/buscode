#include "fxrpredefinednode.h"
#include "fxrconfigurationwidget.h"
#include "fxrperiodicmessage.h"
#include "databasemanager.h"
#include "AutosarArxmlHandle.h"
#include <QThread>

FxrPredefinedNode::FxrPredefinedNode(const QString &chnName, const QString &dbNodeName, QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName(dbNodeName);
    if(!dbNodeName.isEmpty()) addPeriodicMessageFromDb(dbNodeName);

    for(int i=0;i<m_fxrperiodicMsgs.size();++i)
    {
        m_fxrperiodicMsgs[i]->setEnable(true);
        QThread::msleep(2);
    }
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
    bool isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,m_chnName));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(m_chnName);
        if(!AutosarArxmlHandle)
            return;
        auto fbEcu=AutosarArxmlHandle->getFlexrayNodeByName(dbNodeName.toUtf8().data());
        if(!fbEcu)
            return;
        QList<QPair<QString,FibexFrameKey>> sortList;
        for(const auto &txFrame:fbEcu->txFrames)
        {
            FibexFrameKey key(txFrame->slotId,txFrame->offset,txFrame->repetation);
            sortList.push_back({txFrame->name.data(),key});
        }
        std::sort(sortList.begin(),sortList.end(),[](const QPair<QString,FibexFrameKey> &l,const QPair<QString,FibexFrameKey> &r){
            return l.first < r.first;
        });
        for(int i = 0;i<sortList.size();++i)
        {
            auto &[fbFrame,key] = sortList[i];
            FxrPeriodicMessage *fpm = new FxrPeriodicMessage(m_chnName,key);
            fpm->setEnable(true);
            m_fxrperiodicMsgs.push_back(fpm);
        }
    }
    else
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

}

void FxrPredefinedNode::setActive(bool b)
{
    active=b;
    for(int i =0;i<m_fxrperiodicMsgs.size();++i)
    {
        m_fxrperiodicMsgs[i]->setActive(active);
    }
}


void FxrPredefinedNode::onLeftButtonDoubleClicked()
{
    if(!m_nodeConfigureWidget)
    {
        m_nodeConfigureWidget = new FxrConfigurationWidget(Channel(FLEXRAY,m_chnName),m_fxrperiodicMsgs,active,true,this);
        m_nodeConfigureWidget->setWindowFlags(m_nodeConfigureWidget->windowFlags() | Qt::Dialog);
        m_nodeConfigureWidget->resize(1100,700);
        m_nodeConfigureWidget->setWindowTitle(this->getName());
    }
    m_nodeConfigureWidget->showNormal();
}

void FxrPredefinedNode::setActiveState(bool active)
{
    setActive(active);
}
