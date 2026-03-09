#ifndef CONFIGSIGNAL_H
#define CONFIGSIGNAL_H

#include <QString>

class ConfigSignal
{
public:
    ConfigSignal();
    void setIsBigEndian(bool isBigEndian);
    bool getIsBigEndian();

    void setValueType(quint8 valueType);
    quint8 getValueType();

    void setFactor(double factor);
    double getFactor();

    void setOffset(double offset);
    double getOffset();

    void setSignalLength(quint16 sigLen);
    quint16 getSignalLength();

    void setStartbit(quint16 startBit);
    quint16 getStartbit();

    void setInitValue(quint32 initValue);
    quint32 getInitValue();

    void setSignalName(const QString &signalName);
    QString getSignalName();

    void setIOType(int ioType);
    int getIOType();

    void setStartPosition(int startPostion);
    int getStartPosition();

    void setEndPosition(int endPosition);
    int getEndPosition();

private:
    quint8 m_byteOrder; // 0: littleEndian 1: bigEndian
    quint8 m_valueType; // 还未知都显示, 暂时都显示INT
    double m_factor;
    double m_offset;
    quint16 m_sigLen;
    quint16 m_startBit;
    quint32 m_initValue;
    QString m_signalName;

    // IOMapping信息
    int m_ioType;
    int m_startPosition = 0;
    int m_stopPosition = 0;
};

#endif // CONFIGSIGNAL_H
