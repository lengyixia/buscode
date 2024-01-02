#pragma once

#include "platform.h"
#include "asam_fibex_export.h"
#include "FibexTypes.h"
#include "FibexKey.h"
#include "FBEcu.h"
#include <QDebug>

namespace ASAM {
namespace FIBEX {

class FBFrame;
class FBPdu;
class FRChannelType;

class ASAM_FIBEX_EXPORT FBFrameTriggering
{
public:
    FBFrameTriggering() {}
    ~FBFrameTriggering() {m_frames.clear();}

    QHash<QString, FBFrame*> m_frames;
};
class ASAM_FIBEX_EXPORT FBPduTriggering
{
public:
    FBPduTriggering() {}
    ~FBPduTriggering() {m_pdus.clear();}

    QHash<QString, FBPdu*> m_pdus;
};

class ASAM_FIBEX_EXPORT FBChannel
{
public:
    FBChannel();
    ~FBChannel();

    QString name() const;

    const FRChannelType *m_frChannel = nullptr;

    //REF
    QHash<QString, FBEcu*> m_ecus;
    QHash<FibexFrameKey, FBFrame*> m_frames;
    QMultiHash<qint32, FBFrame*> m_slotFrames;

    //CHILD
    QHash<QString, FBFrameTriggering*> m_frameTriggerings;
    QHash<QString, FBPduTriggering*> m_pduTriggerings;
};

QDebug inline operator<<(QDebug d, const FBChannel &o)
{
    QDebugStateSaver saver(d);
    d.nospace().noquote() << "FBChannel: ("
      << "name:"        << o.name() << ","
      << "ecuCount:"   << o.m_ecus.count() << ","
      << "frmCount:"   << (int)o.m_frames.count()
      << ")";

    return d;
}

} // FIBEX
} // ASAM
