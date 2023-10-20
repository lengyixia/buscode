#ifndef LDFTYPES_H
#define LDFTYPES_H

namespace ASAM {
namespace LDF {

enum class LdfSignalValueType {
    eScalarValue,
    eArrayValue
};

enum class LdfSignalValueEncodeType {
    eDefaultEncodeType,
    eLogicalValue,
    ePhysicalRange,
    eBcdValue,
    eAsciiValue
};

enum class LdfNodeType {
    eMasterNode,
    eSlaveNode
};

enum class LdfFrameType {
    eUnconditionalFrame,
    eEventTriggeredFrame,
    eSporadicFrame,
    eDiagnosticFrame
};

}
}

#endif // LDFTYPES_H
