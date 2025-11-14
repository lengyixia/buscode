#ifndef DYXCPLIB_GLOBAL_H
#define DYXCPLIB_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(DYXCPLIB_LIBRARY)
#  define DYXCPLIB_EXPORT Q_DECL_EXPORT
#else
#  define DYXCPLIB_EXPORT Q_DECL_IMPORT
#endif




#endif // DYXCPLIB_GLOBAL_H
