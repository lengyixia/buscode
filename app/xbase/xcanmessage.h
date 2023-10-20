#ifndef XCANMESSAGE_H
#define XCANMESSAGE_H
/// @date: 2023.08.30 change by name
/// @brief:
#include "xmessage.h"

class XCanPacket;

class XCanMessage : public XMessage
{
public:
    XCanMessage();
    ~XCanMessage();

    quint32 id() const {return m_id;}
    void setId(quint32 id) {m_id = id;}
    quint8 dlc() const {return m_dlc;}

private:
    quint32 m_id;
    quint8 m_dlc;
    bool m_isExtended = false;
    bool m_isRemote = false;
    bool m_isFlexibleDataRate = false;
    bool m_isCompleteCodeIncluded = true;
    quint8 m_completeCode;

    friend class XCanPacket;
};

#endif // XCANMESSAGE_H
