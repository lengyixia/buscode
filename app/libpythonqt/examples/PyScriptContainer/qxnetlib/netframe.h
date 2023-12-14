#ifndef NETFRAME_H
#define NETFRAME_H

#include "network.h"

#include <QByteArray>
#include <QSharedPointer>

XNL_BEGIN_NAMESPACE

class NetFrame
{
public:
    virtual ~NetFrame() = default;

    const QByteArray &data() const { return m_data; }
	void setData(const QByteArray &data) { m_data = data; }

    Network m_net;
    QByteArray m_data;

    quint64 m_timestamp;
    bool m_isCompleteCodeIncluded = true;
    quint8 m_completeCode;
};

typedef QSharedPointer<NetFrame> NetFramePointer;

XNL_END_NAMESPACE

#endif // NETFRAME_H
