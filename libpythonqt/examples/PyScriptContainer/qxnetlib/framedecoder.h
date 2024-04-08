#ifndef FRAMEDECODER_H
#define FRAMEDECODER_H

#include "netframe.h"

#include <QSharedPointer>

XNL_BEGIN_NAMESPACE

class FrameDecoder : public QObject
{
    Q_OBJECT
public:
    FrameDecoder(QObject *parent = nullptr);
    bool decode(QSharedPointer<NetFrame> &result, const QByteArray &bs);
};

XNL_END_NAMESPACE

#endif // FRAMEDECODER_H
