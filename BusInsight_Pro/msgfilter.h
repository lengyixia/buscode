#ifndef MSGFILTER_H
#define MSGFILTER_H

#include <QObject>
/// @date: 2023.08.30 change by name
/// @brief:
class MsgFilter
{
public:
    enum FilterType {
        BlockFilter  = 0,   // default
        PassFilter,
    };

    MsgFilter();
    FilterType activedFilter() const {return m_activedFilter;}
    void setActivedFilter(FilterType t) {m_activedFilter = t;}
    bool isPassFilterActived() const {return (m_activedFilter == PassFilter);}
    void setPassFilterActive(bool isTrue)
    {
        m_activedFilter = isTrue ? PassFilter : BlockFilter;
    }
    bool isPassed(quint64 key);
    const QVector<quint64> &passFilters() const {return m_passFilters;}
    const QVector<quint64> &blockFilters() const {return m_blockFilters;}
    void appendPassFilter(quint64 key);
    void removePassFilter(quint64 key);
    void clearPassFilter();
    void appendBlockFilter(quint64 key);
    void removeBlockFilter(quint64 key);
    void clearBlockFilter();

private:
    FilterType m_activedFilter;
    QVector<quint64> m_passFilters;
    QVector<quint64> m_blockFilters;
};

#endif // MSGFILTER_H
