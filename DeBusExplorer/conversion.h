#ifndef CONVERSION_H
#define CONVERSION_H

#include "Debus_Common.h"
#include <QVariant>
#include <QList>
#include <memory>
#include "binlog.h"
class BusDataFrame;

quint8 dataSize2Dlc(quint8 datasize);
quint8 dlc2DataSize(quint8 dlc);

qint64 getTimestampFromTSP(TSP tsp);

#endif // CONVERSION_H
