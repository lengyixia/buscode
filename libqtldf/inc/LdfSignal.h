#ifndef LDFSIGNAL_H
#define LDFSIGNAL_H

#include "vector_ldf_export.h"
#include "platform.h"
#include "LdfTypes.h"
#include "LdfSigEncodingRule.h"
#include "LdfNode.h"

namespace ASAM {
namespace LDF {

class VECTOR_LDF_EXPORT LdfSignal
{
public:
    LdfSignal() {}
    LdfSignal(const QString &name,
              const quint8 &size,
              const LdfSignalValueType &valueType,
              const QVector<qint16> &initValue,
              LdfNode *publisher,
              const QMap<QString, LdfNode*> &subscribers);
    ~LdfSignal();

    quint8 size() const { return m_size; }
    QString name() const { return m_name; }
    QVector<qint16> defaultValue() const { return m_initValue; }
    QMap<QString, LdfNode*> subscribers() const { return m_subscribers; }

    void setEncodingRule(LdfSigEncodingRule *rule) { m_encodingRule = rule; }

    double rawToPhysicalValue(uint64_t rawValue) const;
    uint64_t physicalToRawValue(double physicalValue) const;
    QString getUnit() const;
    bool getValueDescription(const uint64_t &rawValue, QString &valueDescription) const;
    bool getRawValueByDescription(uint64_t &rawValue, const QString &valueDescription) const;
    QStringList getValueDescriptionTextAll() const;
    double minimumRawValue() const;
    double maximumRawValue() const;
    double minimumPhyValue() const;
    double maximumPhyValue() const;

    void setPhyValue(double phy);
    double getPhyValue()const;

    uint64_t rawValue=0;
private:
    QString m_name;
    quint8 m_size;
    LdfSignalValueType m_valueType;
    QVector<qint16> m_initValue;
    LdfSigEncodingRule *m_encodingRule = nullptr;
    LdfNode *m_publisher = nullptr;
    QMap<QString, LdfNode*> m_subscribers;
};

}
}

#endif // LDFSIGNAL_H
