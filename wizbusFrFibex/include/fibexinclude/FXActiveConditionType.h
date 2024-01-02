#pragma once

#include "platform.h"
#include "asam_fibex_export.h"

#include "FXSystemTrigger.h"

namespace ASAM {
namespace FIBEX {

/**
 * @brief complexType ACTIVE-CONDITION-TYPE
 *
 * For reusability active conditions content model is specified using a type definition.
 */
class ASAM_FIBEX_EXPORT FXActiveConditionType
{
    //无泄漏
public:
    FXActiveConditionType();
    ~FXActiveConditionType();

    /** load from XML DOM element */
    void load(const QDomElement &element);

    /** element SYSTEM-TRIGGER */
    QList<FXSystemTrigger> m_systemTriggerList;
};

} // FIBEX
} // ASAM
