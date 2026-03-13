#ifndef SIGNALEMITER_H
#define SIGNALEMITER_H

#include <QObject>
#include "Debus_Types.h"

class SignalEmiter : public QObject
{
    Q_OBJECT
public:
    explicit SignalEmiter(QObject *parent = nullptr);

signals:
    void dioStateChanged(c_uint64_t timeStmp, const QList<DeBusDevice::tagDIOValue> &value);
    void aiStateChanged(c_uint64_t timeStmp, const QList<DeBusDevice::tagAIValue> &value);
    void aoStateChanged(c_uint64_t timeStmp, const QList<DeBusDevice::tagAOValue> &value);
    void signalStateChanged(c_uint64_t timeStmp, const QList<DeBusDevice::SigValue> &value);
};

#endif // SIGNALEMITER_H
