#ifndef QXNETLIB_GLOBAL_H
#define QXNETLIB_GLOBAL_H

#include <QtCore/qglobal.h>

#ifdef QXNETLIB_STATIC
#   define XNLSHARED_EXPORT
#else
#if defined(XNL_LIBRARY)
#  define XNLSHARED_EXPORT Q_DECL_EXPORT
#else
#  define XNLSHARED_EXPORT Q_DECL_IMPORT
#endif
#endif

# define XNL_BEGIN_NAMESPACE namespace XNL_NAMESPACE {
# define XNL_END_NAMESPACE }

#endif // QXNETLIB_GLOBAL_H
