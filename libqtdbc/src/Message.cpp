#include "Message.h"

namespace Vector {
namespace DBC {

Message::Message() :
    id(0),
    name(),
    frameSize(0),
    transmitter(),
    m_signals(),
    transmitters(),
    signalGroups(),
    comment(),
    attributeValues()
{
    /* nothing to do here */
}

Signal *Message::findSignalByName(QString name) const
{
    auto it = m_signals.find(name);
    if (it != m_signals.end())
        return it.value().get();

    return NULL;
}

bool Message::addSignal(PSignal sig)
{
    m_signals.insert(sig->name, sig);
    return true;
}

bool Message::addPdu(PPdu pdu)
{
    m_pdus.insert(pdu->triggeringName, pdu);
    return true;
}

}
}
