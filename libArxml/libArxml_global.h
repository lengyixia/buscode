#ifndef LIBARXML_GLOBAL_H
#define LIBARXML_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(LIBARXML_LIBRARY)
#  define LIBARXML_EXPORT Q_DECL_EXPORT
#else
#  define LIBARXML_EXPORT Q_DECL_IMPORT
#endif

#endif // LIBARXML_GLOBAL_H
