#include "pdu.h"
namespace Vector {
namespace DBC {

Pdu::Pdu():name(),portName(),triggeringName(),sigGroupNames()
{
    /* nothing to do here */
}

bool Pdu::addSignal(QString triName, PSignal sig)
{
    m_signals.insert(triName, sig);
    return true;
}

Signal* Pdu::findSigByName(QString name)
{
    for(auto sig=m_signals.constBegin();sig!=m_signals.constEnd();sig++)
    {
        if(sig.value()->name==name)
            return sig.value().get();
    }
    return nullptr;
}

}
}
