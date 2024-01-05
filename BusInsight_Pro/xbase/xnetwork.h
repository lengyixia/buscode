#ifndef XNETWORK_H
#define XNETWORK_H
/// @date: 2023.08.30 change by name
/// @brief:
#include <qglobal.h>
#include "xcommdefine.h"

class XNetwork
{
public:
    static const constexpr quint8 NETHDR_BITPOS_TIMESTAMP  = 0;
    static const constexpr quint8 NETHDR_BITPOS_TXRX       = 1;
    static const constexpr quint8 NETHDR_BITPOS_COMMAND    = 2;

    /*!
     * \brief The Type enum
     *
     * We use each bit to indicate a network type, so that we can merge them
     * when filtering
     *
     */
    enum class Type : quint8 {
        eInvalid            = 0,
        eDevice             ,
        eCAN                ,
        eLIN                ,
        eISOTP              ,
        eEthernet           ,
        eFlexray            ,
        eAny                = 0xFE,
        eOther              = 0xFF
    };

    /*!
     * \brief The ProtocolId enum
     *
     * These ids should be defined same as spxlnetwork.h
     */
    enum class ProtocolId : quint8 {
        eConfiguration      = PROTOCOL_ID_CONFIGURATION,
        eCAN1               = PROTOCOL_ID_CAN1,
        eCAN2               = PROTOCOL_ID_CAN2,
        eLIN1               = PROTOCOL_ID_LIN1,
        eLIN2               = PROTOCOL_ID_LIN2,
        eISOTP1             = PROTOCOL_ID_ISO15765_CAN1,
        eISOTP2             = PROTOCOL_ID_ISO15765_CAN2,
        eCANFD1             = PROTOCOL_ID_CAN1_FD,
        eCANFD2             = PROTOCOL_ID_CAN2_FD,
        eAny                = 0xFE,         // Never actually set as m_type, but used as flag for filtering
        eInvalid            = 0xFF
    };

    XNetwork() { setValue(ProtocolId::eInvalid); }
    XNetwork(quint8 netHeader) { setValue(netHeader); }
    XNetwork(ProtocolId pid) { setValue(pid); }
    ProtocolId getProtocolId() const { return m_pid; }
    bool isTx() const { return m_isTx; }
    void setTx(bool isTx) { m_isTx = isTx; }
    bool isCommand() const { return m_isCommand; }
    void setCommand(bool isCommand) { m_isCommand = isCommand; }
    bool isTimesStampIncluded() const { return m_isTimeStampIncluded; }
    void setTimeStampIncluded(bool isTsIncluded) { m_isTimeStampIncluded = isTsIncluded; }
    Type getType() const { return m_type; }
    void setType(Type type) { m_type = type; }
    quint8 getBus() const { return (m_bus < 0)?0:static_cast<quint8>(m_bus); }

    bool isCanFd() const
    {
        return ((static_cast<quint8>(m_pid) == PROTOCOL_ID_CAN1_FD)
                ||(static_cast<quint8>(m_pid) == PROTOCOL_ID_CAN2_FD));
    }

    static int getBusByProtocolId(quint8 pid);
    static quint8 getProtocolIdByBus(int bus);
    static QString getDescriptionByProtocolId(quint8 pid);
    static QString getDescriptionByBus(int bus);


    static Type getTypeOfProtocolId(ProtocolId pid) {
        switch(pid) {
            case ProtocolId::eConfiguration:
                return Type::eDevice;
            case ProtocolId::eCAN1:
            case ProtocolId::eCAN2:
            case ProtocolId::eCANFD1:
            case ProtocolId::eCANFD2:
                return Type::eCAN;
            case ProtocolId::eISOTP1:
            case ProtocolId::eISOTP2:
                return Type::eISOTP;
            case ProtocolId::eLIN1:
            case ProtocolId::eLIN2:
                return Type::eLIN;
            case ProtocolId::eInvalid:
            case ProtocolId::eAny:
                return Type::eInvalid;
            default:
                return Type::eOther;
        }
    }

private:
    ProtocolId m_pid; // Always use setValue so that m_value and m_type stay in sync
    bool m_isTx                 = false;
    bool m_isCommand            = false;
    bool m_isTimeStampIncluded  = false;
    Type m_type;
    int m_bus;

    void setValue(quint8 netHeader) {
        m_pid = static_cast<ProtocolId>(netHeader & PROTOCOL_ID_MASK);
        m_isTimeStampIncluded = IS_BIT_SET(netHeader, NETHDR_BITPOS_TIMESTAMP);
        m_isTx = IS_BIT_SET(netHeader, NETHDR_BITPOS_TXRX);
        m_isCommand = IS_BIT_SET(netHeader, NETHDR_BITPOS_COMMAND);
        m_type  = getTypeOfProtocolId(m_pid);
        m_bus   = XNetwork::getBusByProtocolId(static_cast<quint8>(m_pid));
    }

    void setValue(ProtocolId pid) {
        m_pid = pid;
        m_isTimeStampIncluded = false;
        m_isTx = true;
        m_isCommand = false;
        m_type  = getTypeOfProtocolId(m_pid);
        m_bus   = XNetwork::getBusByProtocolId(static_cast<quint8>(m_pid));
    }
};

#endif // XNETWORK_H
