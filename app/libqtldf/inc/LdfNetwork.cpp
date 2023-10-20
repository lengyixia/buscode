#include "LdfNetwork.h"
#include <QDebug>

namespace ASAM {
namespace LDF {

LdfNetwork::LdfNetwork()
{

}

LdfNetwork::~LdfNetwork()
{

}

QList<LdfFrame*> LdfNetwork::getTxFramesForNode(const QString &nodeName)
{
    QList<LdfFrame*> txframes;

    for (auto frame : m_frames) {
        if (frame->isTxFrameForNode(nodeName)) {
            txframes.append(frame);
        }
    }

    return txframes;
}

QList<LdfFrame*> LdfNetwork::getRxFramesForNode(const QString &nodeName)
{
    QList<LdfFrame*> rxframes;

    for (auto frame : m_frames) {
        if (frame->isRxFrameForNode(nodeName)) {
            rxframes.append(frame);
        }
    }

    return rxframes;
}

LdfFrame* LdfNetwork::getFrameByName(const QString &name) const
{
    for (auto frame : m_frames) {
        if (frame->name() == name)
            return frame;
    }

    return nullptr;
}

EventTriggeredFrame* LdfNetwork::getEventTriggeredFrameByName(const QString &name)
{
    for (auto frame : m_eventTriggeredFrames) {
        if (frame->name() == name) {
            return frame;
        }
    }

    return nullptr;
}

}
}

