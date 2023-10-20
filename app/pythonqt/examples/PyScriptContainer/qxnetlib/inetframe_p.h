#ifndef INETFRAME_P_H
#define INETFRAME_P_H

#include "inetframe.h"
#include "inetdb.h"

ICB_BEGIN_NAMESPACE

class INetFramePrivate
{
    Q_DECLARE_PUBLIC(INetFrame)
public:
    enum FrameType {
        UnknownFrame		= 0x0,
        DataFrame			= 0x1,
        ErrorFrame			= 0x2,
        RemoteRequestFrame	= 0x3,
        InvalidFrame		= 0x4
    };

    INetFramePrivate(INetDb *db, INetFrame *parent);
    INetFramePrivate(INetDb *db, INetFrame *parent, const QByteArray &pdu, int parseFlag);
    INetFramePrivate(INetDb *db, INetFrame *parent, quint32 id, const QByteArray &data, int bus);
    virtual ~INetFramePrivate();
    INetFramePrivate &operator=(const INetFramePrivate &other);

    int parseCanFrame(const QByteArray &pdu, int offset, bool isCompleteCodeInc = true);
    int parseLinFrame(const QByteArray &pdu, int offset, bool isCompleteCodeInc = true, bool isChecksumInc = true);
    void setLINId(quint8 id);
    int getCANMsgCycleTime() const;

    static int getBusTypeIndex(quint8 value);
    static quint8 getBusTypeValue(int index);
    static QString getBusTypeDescriptionByValue(quint8 value);
    static QString getBusTypeDescriptionByIndex(int index);
    static QStringList getBusTypeDescriptions();
    static QByteArray buildHeader(quint32 id, int bus = 0, bool tm = false, bool rx = false, FrameType type = DataFrame);
    static QByteArray packFrame(const QByteArray &data);
    static quint8 linCalculateChecksum(const QByteArray &data, quint8 id, bool isParityInc);

    INetFrame * const q_ptr;
    INetDb *m_db = NULL;

    // header information
    quint8 m_protocolId;
    quint8 m_isCommand:1;	// is CAN command
    quint8 m_isTxFrame:1;
    quint8 m_isTimeStampInc:1;
    quint8 m_isValidFrame:1;
    quint8 m_bus:4;

    union {
        quint8 cmdId;

        struct CANInfo {
            // frame properties
            quint8 isExtendedFrame:1;
            quint8 version:5;
            quint8 isValidFrameId:1;
            quint8 isFlexibleDataRate:1;

            // frame content
            quint32 id:29; // acts as container for error codes too
            quint8 	type:3; // max of 8 frame types
        } canInfo;

        struct LINInfo {
            // frame properties

            // frame content
            quint8  id:6;
            quint8 	parity:2;
            quint8  cksum;
        } linInfo;
    } m_u;

    quint8 m_reserved[3];
    QByteArray m_data; // msg data, no include header and tailer
    quint8 m_completeCode;
    quint64 m_timestamp;
};

ICB_END_NAMESPACE

#endif // INETFRAME_P_H
