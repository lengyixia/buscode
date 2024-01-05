#ifndef XMESSAGE_H
#define XMESSAGE_H
/// @date: 2023.08.30 change by name
/// @brief:
#include <QByteArray>
#include <QSharedPointer>

#include "xnetwork.h"

class XMessage
{
public:
    virtual ~XMessage() = default;

    const QByteArray &data() const { return m_data; }
	void setData(const QByteArray &data) { m_data = data; }

	XNetwork m_net;
    QByteArray m_data;
};

typedef QSharedPointer<XMessage> XMessagePointer;
#endif // XFRAME_H
