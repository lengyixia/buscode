#include "misc.h"

namespace appsk {
namespace utils {

quint64 byteArray2Ux(const QByteArray &ba, int len)
{
    quint64 v = 0;
    for (quint8 j = 0; j < len; j++) {
        v += ((ba.at(j)&0xFFULL)<<((len-j-1)*8));
    }
    return v;
}

QByteArray ux2ByteArray(quint64 v, int len)
{
    QByteArray ba(len, 0);
    for (quint8 j = 0; j < len; j++) {
        ba[j] = (v >> ((len-j-1)*8))&0xFF;
    }
    return ba;
}

double byteArray2Double(const QByteArray &ba)
{
    quint64 v = byteArray2Ux(ba, sizeof(quint64));
    return *reinterpret_cast<double *>(&v);
}

QByteArray double2ByteArray(double b)
{
    quint64 v = *reinterpret_cast<quint64 *>(&b);
    return ux2ByteArray(v, sizeof(v));
}

QByteArray hexString2ByteArray(const QString &s)
{
    QString tmpStr = s;
    tmpStr.simplified().remove(' ');
    return QByteArray::fromHex(s.toLatin1());
}

quint64 bcd2Dec(const QByteArray &bcd)
{
    uint64_t dec = 0;

    for(int i = 0; i < bcd.count(); i++) {
        dec *= 10;
        dec += (bcd.at(i) >> 4) & 0x0F;
        dec *= 10;
        dec += bcd.at(i) & 0x0F;
    }

    return dec;
}

QByteArray dec2Bcd(quint64 dec)
{
    int tmp;
    QByteArray ba;

    while(dec > 0) {
        tmp = dec % 100;
        char c = ((tmp / 10) << 4) + ((tmp % 10) & 0x0F);
        ba.append(c);
        dec /= 100;
    }

    QByteArray reverse;
    reverse.reserve(ba.size());
    for(int i = ba.size()-1; i >= 0; --i)
        reverse.append(ba.at(i));
    return reverse;
}

}
}
