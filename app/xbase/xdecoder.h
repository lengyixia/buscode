#ifndef XDECODER_H
#define XDECODER_H
/// @date: 2023.08.30 change by name
/// @brief:
#include "xmessage.h"

#include <QSharedPointer>

class XDecoder : public QObject
{
public:
    XDecoder(QObject *parent = nullptr);
    bool decode(QSharedPointer<XMessage> &result, const QByteArray &bs);
};

#endif // XFRAMEDECODER_H
