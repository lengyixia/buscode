#ifndef SDEVXCPLIB_GLOBAL_H
#define SDEVXCPLIB_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(SDEV_XCPLIB_LIBRARY)
#  define SDEV_XCPLIB_EXPORT Q_DECL_EXPORT
#else
#  define SDEV_XCPLIB_EXPORT Q_DECL_IMPORT
#endif




#endif // SDEVXCPLIB_GLOBAL_H
