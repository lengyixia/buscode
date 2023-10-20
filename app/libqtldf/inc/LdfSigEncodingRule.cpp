#include "LdfSigEncodingRule.h"

namespace ASAM {
namespace LDF {

LdfSigEncodingRule::LdfSigEncodingRule()
{

}

LdfSigEncodingRule::~LdfSigEncodingRule()
{

}

LdfSigEncodingRule::LdfSigEncodingRule(const QString &name)
    : m_name(name)
{

}

double LdfSigEncodingRule::rawToPhysicalValue(uint64_t rawValue) const
{
    //because the map between raw value and physical value is not consecutive, maybe discrete
    //so need to judge separately

    double phyValue = 0.0;

    if (m_encodingType == LdfSignalValueEncodeType::eAsciiValue) {
        return static_cast<double>(rawValue);
    } else if (m_encodingType == LdfSignalValueEncodeType::eBcdValue) {
        //TODO: need to complete
        return phyValue;
    }

    if (m_logicalValues.contains(rawValue)) {
        return rawValue;
    }

    for (auto &phyValueInfo : m_physicalValues) {
        if (rawValue >= phyValueInfo.minValue && rawValue <= phyValueInfo.maxValue) {
            phyValue = static_cast<double>(rawValue) * phyValueInfo.scale + phyValueInfo.offset;
            break;
        }
    }

    return phyValue;
}

uint64_t LdfSigEncodingRule::physicalToRawValue(double physicalValue) const
{
    uint64_t rawValue = 0;

    if (m_encodingType == LdfSignalValueEncodeType::eAsciiValue) {
        return static_cast<uint64_t>(physicalValue);
    } else if (m_encodingType == LdfSignalValueEncodeType::eBcdValue) {
        //TODO: need to complete
        return rawValue;
    }

    if (m_logicalValues.contains(static_cast<unsigned int>(physicalValue))) {
        return static_cast<uint64_t>(physicalValue);
    }

    for (auto &phyValueInfo : m_physicalValues) {
        double maxPhysicalValue = static_cast<double>(phyValueInfo.maxValue) * phyValueInfo.scale + phyValueInfo.offset;
        double minPhysicalValue = static_cast<double>(phyValueInfo.minValue) * phyValueInfo.scale + phyValueInfo.offset;
        if (physicalValue < maxPhysicalValue + 0.000001 && physicalValue > minPhysicalValue - 0.000001) {
            return static_cast<uint64_t>((physicalValue - phyValueInfo.offset) / phyValueInfo.scale);
        }
    }

    return rawValue;
}

QString LdfSigEncodingRule::getUnit() const
{
    for (auto &phyValue : m_physicalValues) {
        if (!phyValue.textInfo.isEmpty()) {
            return phyValue.textInfo;
        }
    }

    return "-";
}

void LdfSigEncodingRule::initializeExtremum()
{
    // TODO:ignore bcd and ascii now, need to complete later
    double minimumRawValue = 0.0;
    double maximumRawValue = 0.0;
    double minimumPhyValue = 0.0;
    double maximumPhyValue = 0.0;

    for (auto physicalValue : m_physicalValues) {
        maximumRawValue = std::max(maximumRawValue, static_cast<double>(physicalValue.maxValue));
        minimumRawValue = std::min(minimumRawValue, static_cast<double>(physicalValue.minValue));
        maximumPhyValue = std::max(maximumPhyValue, physicalValue.maxValue * physicalValue.scale + physicalValue.offset);
        minimumPhyValue = std::min(minimumPhyValue, physicalValue.minValue * physicalValue.scale + physicalValue.offset);
    }

    if (m_logicalValues.size() > 0) {
        maximumRawValue = std::max(maximumRawValue, static_cast<double>(m_logicalValues.end().key()));
        minimumRawValue = std::min(minimumRawValue, static_cast<double>(m_logicalValues.begin().key()));
        maximumPhyValue = std::max(maximumPhyValue, static_cast<double>(m_logicalValues.end().key()));
        minimumPhyValue = std::min(minimumPhyValue, static_cast<double>(m_logicalValues.begin().key()));
    }

    m_minimumRawValue = minimumRawValue;
    m_maximumRawValue = maximumRawValue;
    m_minimumPhyValue = minimumPhyValue;
    m_maximumPhyValue = maximumPhyValue;
}

}
}


