#ifndef ARXMLLIB_GLOBAL_H
#define ARXMLLIB_GLOBAL_H

#include <QtCore/qglobal.h>

#ifndef Q_DECL_EXPORT
#if defined(__WIN32__)
#  define Q_DECL_EXPORT     __declspec(dllexport)
#  define Q_DECL_IMPORT     __declspec(dllimport)
#elif defined(__linux__)
#    define Q_DECL_EXPORT     __attribute__((visibility("default")))
#    define Q_DECL_IMPORT     __attribute__((visibility("default")))
#endif
#endif

#if defined(LIBARXML_LIBRARY)
#  define LIBARXML_EXPORT Q_DECL_EXPORT
#else
#  define LIBARXML_EXPORT Q_DECL_IMPORT
#endif

#endif // ARXMLLIB_GLOBAL_H
