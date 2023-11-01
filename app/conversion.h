#ifndef CONVERSION_H
#define CONVERSION_H

#include "wizbus_basic.h"
#include <QVariant>
#include <QList>
#include <memory>

quint8 dataSize2Dlc(quint8 datasize);
quint8 dlc2DataSize(quint8 dlc);

quint64 getTimestampFromTSP(TSP tsp);

QList<QVariant> getCanRowFromRx(const std::shared_ptr<RxDataMessage> &msg);

#endif // CONVERSION_H
