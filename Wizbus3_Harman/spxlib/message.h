#ifndef MESSAGE_H
#define MESSAGE_H

#include "network.h"

#include <stdint.h>
#include <vector>

namespace sapa {

class MessageKey {
public:
    MessageKey(){};
    MessageKey(uint32_t slotId, uint8_t baseCycle = 0, uint8_t repetiiton = 0)
        :m_slotId(slotId),m_baseCycle(baseCycle), m_repetition(repetiiton){}
public:
    uint32_t m_slotId;
    uint8_t m_baseCycle;
    uint8_t m_repetition;
    Network m_net;
    bool operator==(const MessageKey &messageKey) {
        switch(m_net.getProtocol()) {
            case Network::BUS_PROTOCOL_CAN:
            case Network::BUS_PROTOCOL_CANFD:
            case Network::BUS_PROTOCOL_LIN: {
                if (m_slotId == messageKey.m_slotId)
                return true;
                else return false;
                break;
            }
            case Network::BUS_PROTOCOL_FR: {
                if (m_slotId == messageKey.m_slotId
                    && m_baseCycle == messageKey.m_baseCycle
                    && m_repetition == messageKey.m_repetition) {
                    return true;
                } else return false;
                break;
            }
            default:
                return false;
                break;
        }
    }
};

class Message {
public:
    enum CompleteCodeId {
        eCompleteCode_TXOK      = 0x08,
        eCompleteCode_RXOK      = 0x10
    };
    virtual ~Message() = default;
    bool isTxFrame() const {return m_network.isTx();}
    bool isCommand() const {return m_network.isCommand();}
    bool isCompleteCodeAppended() const {return m_isCompleteCodeAppended;}
    bool isTimeStampAppended() const {return m_network.isTimeStampAppended();}

    Network m_network;  // has extracted the raw header
    std::vector<uint8_t> m_data; // only start from the message data
    uint64_t m_timestamp{0}; // micro seconds

    MessageKey m_msgKey;
    // device commands has no complete code, only data streams have
    bool m_isCompleteCodeAppended{true};
    uint8_t m_completeCode;

};



}

#endif // MESSAGE_H
