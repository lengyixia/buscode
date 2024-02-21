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

        FxrPeriodicMessage *fpm = new FxrPeriodicMessage;
        if(fbFrame)
        {
            fpm->setId(fbFrame->m_slotId);
            fpm->setOffset(fbFrame->m_baseCycle);
            fpm->setRepetition(fbFrame->m_cycleRepetition);

            QByteArray rawData(fbFrame->m_fxFrame->m_byteLength,0);
            for(auto pSignal : frame->m_signals)
            {
                double value = 0.0;
                pSignal->getSigCurRawValue(value);
                pSignal->encode((uint8_t *)rawData.data(),value);
            }
            fpm->setMessage(rawData);
        }
        else
        {
            fpm->setId(key.m_slotId);
            fpm->setOffset(key.m_baseCycle);
            fpm->setRepetition(key.m_cycleRepetition);
        }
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
