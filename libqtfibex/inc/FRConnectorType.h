#pragma once

#include "platform.h"
#include "asam_fibex_export.h"

#include "FXConnectorType.h"

namespace ASAM {
namespace FIBEX {

class FXFibex;

/**
 * @brief complexType CONNECTOR-TYPE
 */
class ASAM_FIBEX_EXPORT FRConnectorType : public FXConnectorType
{
    //无泄漏
public:
    FXFibex *m_fibex = nullptr;

public:
    FRConnectorType(FXFibex *fibex = nullptr);
    FRConnectorType(const FRConnectorType& other)=delete;
    ~FRConnectorType();
    /** load from XML DOM element */
    void load(const QDomElement &element);

    /** element WAKE-UP-CHANNEL */
    bool m_wakeUpChannel;
};

} // FIBEX
} // ASAM
