#include "FXSignalGroupType.h"
#include "FBSignalGroup.h"

namespace ASAM {
namespace FIBEX {

FBSignalGroup::FBSignalGroup()
{
    /* nothing to do here */
}

FBSignalGroup::~FBSignalGroup()
{
    m_signals.clear();
    /// @date: 2023.11.15 change by mahg
    /// @brief:m_updateBitPosition 内存泄漏
    if(m_updateBitPosition)
    {
        delete m_updateBitPosition;
        m_updateBitPosition=nullptr;
    }
}

QString FBSignalGroup::name() const
{
    return m_fxSignalGroup?m_fxSignalGroup->m_shortName:QString();
}

} // FIBEX
} // ASAM
