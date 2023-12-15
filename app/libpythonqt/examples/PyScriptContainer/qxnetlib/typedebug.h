#ifndef TYPEDEBUG_H
#define TYPEDEBUG_H

#include "frframe.h"

#include <QDebug>

XNL_BEGIN_NAMESPACE

QDebug inline operator<<(QDebug d, const FrFrame &s)
{
    //double v;

    //QDebugStateSaver saver(d);
    d.nospace().noquote() << "FrFrame: ("
      << "id:" << s.m_slotId << ","
      << "bs:" << s.m_baseCycle << ","
      << "re:" << s.m_repetition << ","
      << "cc:" << s.m_cycleCount << ","
      << "dd:" << s.m_data.toHex()
      << ")";

    return d;
}

XNL_END_NAMESPACE

#endif // TYPEDEBUG_H
