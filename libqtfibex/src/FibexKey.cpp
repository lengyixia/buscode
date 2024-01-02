#include "FibexKey.h"

FibexFrameKey::FibexFrameKey()
    : m_slotId(0), m_baseCycle(0), m_cycleRepetition(1)
{

}

FibexFrameKey::~FibexFrameKey()
{

}

FibexFrameKey::FibexFrameKey(const FibexFrameKey &other):m_slotId(other.m_slotId),
    m_baseCycle(other.m_baseCycle),m_cycleRepetition(other.m_cycleRepetition)
{

}

FibexFrameKey::FibexFrameKey(qint32 slotId, qint16 baseCycle, qint16 cycleRepetition)
    : m_slotId(slotId)
    , m_baseCycle(baseCycle)
    , m_cycleRepetition(cycleRepetition)
{

}
