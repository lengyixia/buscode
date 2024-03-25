#include "LdfSignal.h"

namespace ASAM {
namespace LDF {

LdfSignal::LdfSignal(const QString &name,
                     const quint8 &size,
                     const LdfSignalValueType &valueType,
                     const QVector<qint16> &initValue,
                     LdfNode *publisher,
                     const QMap<QString, LdfNode*> &subscribers)
    : m_name(name),
      m_size(size),
      m_valueType(valueType),
      m_initValue(initValue),
      m_publisher(publisher),
      m_subscribers(subscribers)
{

}

double LdfSignal::rawToPhysicalValue(uint64_t rawValue) const
{
    if (m_encodingRule == nullptr) {
        return 0;
    }

    return m_encodingRule->rawToPhysicalValue(rawValue);
}

uint64_t LdfSignal::physicalToRawValue(double physicalValue) const
{
    if (m_encodingRule == nullptr) {
        return 0;
    }

    return m_encodingRule->physicalToRawValue(physicalValue);
}

QString LdfSignal::getUnit() const
{
    if (m_encodingRule == nullptr) {
        return "";
    }

    return m_encodingRule->getUnit();
}

bool LdfSignal::getValueDescription(const uint64_t &rawValue, QString &valueDescription) const
{
    if (m_encodingRule == nullptr) {
        return false;
    }

    if (m_encodingRule->logicalValues().contains(static_cast<quint32>(rawValue))) {
        valueDescription = m_encodingRule->logicalValues().value(static_cast<quint32>(rawValue));
        return true;
    }

    return false;
}

bool LdfSignal::getRawValueByDescription(uint64_t &rawValue, const QString &valueDescription) const
{
    if (m_encodingRule == nullptr) {
        return false;
    }

    QMap<quint32, QString> descriptions = m_encodingRule->logicalValues();

    for (auto it = descriptions.begin(); it != descriptions.end(); it++) {
        if (it.value() == valueDescription) {
            rawValue = it.key();
            return true;
        }
    }

    return false;
}

double LdfSignal::minimumRawValue() const
{
    if (m_encodingRule == nullptr) {
        return 0;
    }

    /// @date: 2024.03.25 change by mahg
    /// @brief:修改最大最小值获取方法
    // return m_encodingRule->minimumRawValue();
    return 0;
}

double LdfSignal::maximumRawValue() const
{
    /// @date: 2024.03.25 change by mahg
    /// @brief:修改最大最小值获取方法
    // if (m_encodingRule == nullptr) {
    //     return 0;
    // }
    // return m_encodingRule->maximumRawValue();
    //改为
    return (2^m_size)-1;

}

double LdfSignal::minimumPhyValue() const
{
    if (m_encodingRule == nullptr) {
        return 0;
    }

    return m_encodingRule->minimumPhyValue();
}

double LdfSignal::maximumPhyValue() const
{
    if (m_encodingRule == nullptr) {
        return 0;
    }

    return m_encodingRule->maximumPhyValue();
}

QStringList LdfSignal::getValueDescriptionTextAll() const
{
    if (m_encodingRule == nullptr) {
        return QStringList();
    }

    QStringList descriptions({});
    QMap<quint32, QString> logicalValues = m_encodingRule->logicalValues();
    for (auto value : logicalValues) {
        descriptions.append(value);
    }

    return descriptions;
}

}
}


