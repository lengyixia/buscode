#ifndef LIBQTLDF_GLOBAL_H
#define LIBQTLDF_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(LIBQTLDF_LIBRARY)
#  define LIBQTLDF_EXPORT Q_DECL_EXPORT
#else
#  define LIBQTLDF_EXPORT Q_DECL_IMPORT
#endif

#endif // LIBQTLDF_GLOBAL_H
