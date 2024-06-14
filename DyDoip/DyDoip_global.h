#ifndef DYDOIP_GLOBAL_H
#define DYDOIP_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(DYDOIP_LIBRARY)
#  define DYDOIP_EXPORT Q_DECL_EXPORT
#else
#  define DYDOIP_EXPORT Q_DECL_IMPORT
#endif

#endif // DYDOIP_GLOBAL_H
