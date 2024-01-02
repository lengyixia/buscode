#ifndef LDFSIGENCODINGRULE_H
#define LDFSIGENCODINGRULE_H

#include "vector_ldf_export.h"
#include "platform.h"
#include "LdfTypes.h"

namespace ASAM {
namespace LDF {

struct PhysicalValue {
    quint32 minValue;
    quint32 maxValue;
    double scale;
    double offset;
    QString textInfo;
};

class VECTOR_LDF_EXPORT LdfSigEncodingRule
{
public:
    LdfSigEncodingRule();
    LdfSigEncodingRule(const QString &name);
    ~LdfSigEncodingRule();

    QList<PhysicalValue> physicalValues() const { return m_physicalValues; }
    QMap<quint32, QString> logicalValues() const { return m_logicalValues; }

    void setLogicalValue(const QMap<quint32, QString> &logicalValues) { m_logicalValues = logicalValues; }
    void setPhysicalValue(const QList<PhysicalValue> &physicalValues) { m_physicalValues = physicalValues; }
    void setEncoingType(const LdfSignalValueEncodeType &encodingType) { m_encodingType = encodingType; }

    double rawToPhysicalValue(uint64_t rawValue) const;
    uint64_t physicalToRawValue(double physicalValue) const;
    QString getUnit() const;
    bool getTextValue(uint8_t *raw, QString &valueString, QString &valueDescription);

    void initializeExtremum();
    double minimumRawValue() { return m_minimumRawValue; }
    double maximumRawValue() { return m_maximumRawValue; }
    double minimumPhyValue() { return m_minimumPhyValue; }
    double maximumPhyValue() { return m_maximumPhyValue; }

private:
    QString m_name;

    // actully, m_encodingType just indicate if this rule is bcd or ascii
    LdfSignalValueEncodeType m_encodingType = LdfSignalValueEncodeType::eDefaultEncodeType;
    QMap<quint32, QString> m_logicalValues;
    QList<PhysicalValue> m_physicalValues;

    double m_minimumRawValue = 0.0;
    double m_maximumRawValue = 0.0;
    double m_minimumPhyValue = 0.0;
    double m_maximumPhyValue = 0.0;
};

}
}

#endif // LDFSIGENCODINGRULE_H
