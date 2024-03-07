#include "fxrpredefinednode.h"
#include "fxrconfigurationwidget.h"
#include "fxrperiodicmessage.h"
#include "databasemanager.h"

FxrPredefinedNode::FxrPredefinedNode(const QString &chnName, const QString &dbNodeName, QWidget *parent)
    : VirtualNode(chnName,parent)
{
    setName(dbNodeName);
    if(!dbNodeName.isEmpty()) addPeriodicMessageFromDb(dbNodeName);
}

FxrPredefinedNode::~FxrPredefinedNode()
{
    qDeleteAll(m_fxrperiodicMsgs);
}

void FxrPredefinedNode::addPeriodicMessageFromDb(const QString &dbNodeName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(m_chnName);
    const auto *fbEcu = network->getNodeByName(dbNodeName);
    if(!fbEcu) return;

    const auto *fbChannel = network->getChannelByName();
    for(auto frame : fbEcu->m_outputFrames)
    {
        FibexFrameKey key(frame->m_slotId,frame->m_baseCycle,frame->m_cycleRepetition);
        auto *fbFrame = fbChannel->m_frames.value(key,nullptr);

        FxrPeriodicMessage *fpm = new FxrPeriodicMessage(m_chnName,key,fbFrame);
        fpm->setEnable(true);
        m_fxrperiodicMsgs.push_back(fpm);
    }
}

void FxrPredefinedNode::onLeftButtonDoubleClicked()
{
    if(!m_nodeConfigureWidget)
    {
        m_nodeConfigureWidget = new FxrConfigurationWidget(Channel(Channel::LinChannel,m_chnName),m_fxrperiodicMsgs,false,this);
        m_nodeConfigureWidget->setWindowFlags(m_nodeConfigureWidget->windowFlags() | Qt::Dialog);
        m_nodeConfigureWidget->resize(1100,700);
    }
    m_nodeConfigureWidget->setWindowTitle(this->getName());
    m_nodeConfigureWidget->close(); //为了双击出现
    m_nodeConfigureWidget->show();
}

void FxrPredefinedNode::setActiveState(bool active)
{

}
