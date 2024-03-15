#ifndef FRAME_DATA_H
#define FRAME_DATA_H

#include <QTime>
#include <QDebug>
#include <QMutex>
/// @date: 2023.08.30 change by name
/// @brief:
class XBusFrame;

struct SigValueInfo {
    double rawValue;
    double phyValue;
    double maxRawValue;
    double minRawValue;
    QString valueString;
    QString unit;
    QString valueDescription;
    QString description; // signal description
};

class FrameData
{
public:
    FrameData() = default;
    FrameData(const QByteArray &f)
        : ts(), chn(), message_id(), name(), dir(), dataLen(), error()
        , format()
        , sigs()
        , data(f)
        , m_completeCode(0),FrameFlag(0)
    {

    }
    ~FrameData()
    {

    }
    FrameData(const FrameData &f)
    {
        ts = f.ts;
        chn = f.chn;
        message_id = f.message_id;
        name = f.name;
        dir = f.dir;
        dataLen = f.dataLen;
        error = f.error;
        format = f.format;
        sigs = f.sigs;
        data = f.data;
        refCount = f.refCount;
        m_isMultiTxNodes = f.m_isMultiTxNodes;
        m_completeCode = f.m_completeCode;
        m_bfPtr = f.m_bfPtr;
    }
    int modifyCount(int type)
    {
        int ret;

        refLock.lock();
        refCount += type;
        ret = refCount;
        refLock.unlock();

        return ret;
    }

    qint32 rid;
    QString ts, chn, message_id, name, dir, dataLen, error;
    QString format,brs;
    QMap<QString, SigValueInfo> sigs;
    QByteArray data;
    int refCount = 0;
    bool m_isMultiTxNodes = false;
    QMutex refLock;
    quint8 m_completeCode;
    QSharedPointer<XBusFrame> m_bfPtr;
    quint64 m_timestamp;
    quint8 bus;

    /// @date: 2023.03.10 change by mahg
    /// @brief: 标识这帧名称是PDU名还是Frame名
    quint32 FrameFlag;
};

typedef QSharedPointer<FrameData> FrameDataPtr;
Q_DECLARE_METATYPE(FrameData);
Q_DECLARE_METATYPE(FrameDataPtr);


class FrameDataWrapper {
public:
    FrameDataWrapper()
        : m_fdPtr(nullptr)
        , m_isRx(true)
    {

    }

    FrameDataWrapper(QSharedPointer<FrameData> &fdPtr, bool isRx = true)
        : m_fdPtr(fdPtr)
        , m_isRx(isRx)
    {
    }

    ~FrameDataWrapper()
    {
    }

    QSharedPointer<FrameData> m_fdPtr;
    bool m_isRx;
};

Q_DECLARE_METATYPE(FrameDataWrapper);

#endif
