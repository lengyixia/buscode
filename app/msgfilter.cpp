#include "msgfilter.h"
/// @date: 2023.08.30 change by name
/// @brief:
/**
 * @brief The MsgFilter class, this class is changed from TVFilter class
 * because TVFilter is deeply binded with tracemodel, we can't use TVFilter
 * in other place such as script module directly
 *
 * - m_activedFilter == PassFilter
 *
 * m_blockFilters is no used
 *
 * default hide all frames. present when frame id in m_passFilters
 *
 * - m_activedFilter == BlockFilter
 *
 * m_passFilters is not used
 *
 * default present all frames. hide only frame id in m_blockFilters
 */

MsgFilter::MsgFilter() : m_activedFilter(BlockFilter)
{

}

bool MsgFilter::isPassed(quint64 key)
{
    if (isPassFilterActived()) {
        // default block, pass only id in m_passFilters
        if (m_passFilters.contains(key)) {
            return true;
        }
    } else {
        // default pass, block only id in m_blockFilters
        if (!m_blockFilters.contains(key)) {
            return true;
        }
    }

    return false;
}

void MsgFilter::appendPassFilter(quint64 key)
{
    if (!m_passFilters.contains(key)) {
        m_passFilters.append(key);
    }
}

void MsgFilter::removePassFilter(quint64 key)
{
    m_passFilters.removeAll(key);
}

void MsgFilter::clearPassFilter()
{
    m_passFilters.clear();
}

void MsgFilter::appendBlockFilter(quint64 key)
{
    if (!m_blockFilters.contains(key)) {
        m_blockFilters.append(key);
    }
}

void MsgFilter::removeBlockFilter(quint64 key)
{
    m_blockFilters.removeAll(key);
}

void MsgFilter::clearBlockFilter()
{
    m_blockFilters.clear();
}
