#ifndef FRFRAME_H
#define FRFRAME_H

#include "netframe.h"

XNL_BEGIN_NAMESPACE

class FrFrame : public NetFrame
{
public:
    static const quint16 FR_INDICATOR_MASK  = 0x00F8;
    static const quint8 FR_CHANNEL_MASK     = 0x03;
    static const quint8 FR_CYCLEOFFSET_MAX  = 64;
    static const quint8 FR_DATALENGTH_MAX   = 254;

    enum FrConstants {
        FR_BIT_TXMODE       = 2,
    };

    enum class FrFlagBitPos : quint8 {
        eStartup            = 3,
        eSync,
        eNullFrame,
        ePayloadPreamble,
        eReserved
    };
    enum class FrFrameFlag : quint16 {
        eStartup            = (0x0001 << static_cast<int>(FrFlagBitPos::eStartup)),
        eSync               = (0x0001 << static_cast<int>(FrFlagBitPos::eSync)),
        eNullFrame          = (0x0001 << static_cast<int>(FrFlagBitPos::eNullFrame)),
        ePayloadPreamble    = (0x0001 << static_cast<int>(FrFlagBitPos::ePayloadPreamble)),
        eReserved           = (0x0001 << static_cast<int>(FrFlagBitPos::eReserved))
    };

    enum class FrChannel : quint8 {
        eChannelB   = 0x01,
        eChannelA   = 0x02,
        eChannelAB  = 0x03
    };
    enum class FrTxMode : quint8 {
        eEvent,
        eCyclic
    };

public:
    FrFrame();
    ~FrFrame();

    bool isFlagSet(FrFrameFlag f)
    {
        if (f == FrFrameFlag::eNullFrame) {
            return !(m_flags & static_cast<quint16>(f));
        } else {
            return (m_flags & static_cast<quint16>(f));
        }
    }

    void setFlag(FrFrameFlag f)
    {
        quint16 nfMask = ~static_cast<quint16>(f);
        if (f == FrFrameFlag::eNullFrame) {
            m_flags &= nfMask;
        } else {
            m_flags |= nfMask;
        }
    }

public:
    quint16 m_flags;
    quint16 m_slotId;
    quint8 m_baseCycle;
    quint8 m_repetition;
    quint8 m_cycleCount;
    quint8 m_channel;
    quint8 m_txMode;
};

XNL_END_NAMESPACE

#endif // FRFRAME_H
