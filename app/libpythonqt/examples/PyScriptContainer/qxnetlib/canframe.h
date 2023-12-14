#ifndef CANFRAME_H
#define CANFRAME_H

#include "netframe.h"

XNL_BEGIN_NAMESPACE

static const constexpr quint8 CANHDR_BITPOS_REMOTE  = 5;
static const constexpr quint8 CANHDR_BITPOS_ERROR   = 6;
static const constexpr quint8 CANHDR_BITPOS_29BIT   = 7;

class CanFrame : public NetFrame
{
public:
    CanFrame();
    ~CanFrame();

    quint32 id() const {return m_id;}
    void setId(quint32 id) {m_id = id;}
    quint8 dlc() const {return m_dlc;}


    quint32 m_id;
    quint8 m_dlc;
    bool m_isExtended = false;
    bool m_isRemote = false;
    bool m_isFlexibleDataRate = false;
    bool m_isCompleteCodeIncluded = true;
    quint8 m_completeCode;

//    friend class XCanPacket;
};

XNL_END_NAMESPACE

#endif // CANFRAME_H
