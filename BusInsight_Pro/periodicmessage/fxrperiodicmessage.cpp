#include "fxrperiodicmessage.h"
#include "wizbus_flexray.h"

FxrPeriodicMessage::FxrPeriodicMessage(quint16 id, quint8 offset, quint8 repetition, QString chnName, quint8 sync, bool nf, bool pp, QByteArray message, bool enable, quint8 txFlag)
    : m_id(id)
    , m_offset(offset)
    , m_repetition(repetition)
    , m_chnName(chnName)
    , m_sync(sync)
    , m_nf(nf)
    , m_pp(pp)
    , m_message(message)
    , m_enable(enable)
    , m_txFlag(txFlag)
{
}

void FxrPeriodicMessage::setMessageLen(int len)
{
    const int msgSize = m_message.size();
    if(len > msgSize)
    {
        QByteArray tmp(len - msgSize,0);
        m_message.append(tmp);
    }
    else
    {
        m_message.truncate(len);
    }
}

void FxrPeriodicMessage::setBitData(int column, quint8 data)
{
    if(m_message.size()<=column || column<0) return;
    m_message[column] = data;
}
