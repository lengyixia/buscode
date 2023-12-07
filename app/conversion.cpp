#include "conversion.h"
#include "connobject.h"
#include "utils.h"

quint8 dataSize2Dlc(quint8 dataSize)
{
    switch(dataSize)
    {
        case 0 ... 8: return dataSize;
        case 12: return 9;
        case 16: return 10;
        case 20: return 11;
        case 24: return 12;
        case 32: return 13;
        case 48: return 14;
        case 64: return 15;
        default: break;
    }
    return 0;
}

quint8 dlc2DataSize(quint8 dlc)
{
    switch(dlc)
    {
        case 0 ... 8: return dlc;
        case 9: return 12;
        case 10: return 16;
        case 11: return 20;
        case 12: return 24;
        case 13: return 32;
        case 14: return 48;
        case 15: return 64;
        default: break;
    }
    return 0;
}

quint64 getTimestampFromTSP(TSP tsp)
{
    quint64 sec = tsp.time_t;
    quint64 ms = tsp.millisecond;
    quint64 us = tsp.microsecond;
    quint64 timestamp =  sec * 1000000000 + ms * 1000000 + us * 1000;
    //目前us和ms是反的
    //quint64 timestamp =  sec * 1000000000 + us * 1000000 + ms * 1000;
    return timestamp;
}

QList<QVariant> getCanRowFromRx(const std::shared_ptr<RxDataMessage> &msg)
{
    quint64 time = getTimestampFromTSP(msg->m_timestamp.stamp);
    QString signame = "";
    QString chnname = AppSingleton<ConnObject>::instance().getVirualName(QString((char*)msg->PortName));
    QString id = Utils::Base::formatHexNum(msg->m_Id.canId);
    QString frametype = msg->option.CanOption.option & 0x80 ? "CAN FD" : "CAN STD";
    QString isBrs = msg->option.CanOption.option & 0x40 ? "YES" : "NO";
    QString dir = msg->isTx ? "Tx" : "Rx";
    int datalen = msg->dataLeng;
    QString info = QString("0x%1").arg(msg->m_errCode.errCode,2,16,QChar('0'));
    QByteArray data = QByteArray((char*)msg->data,datalen).toHex(' ');

    QList<QVariant> row;
    row << time << signame << chnname << id << frametype
        << isBrs << dir << datalen << info << data;
    return row;
}
