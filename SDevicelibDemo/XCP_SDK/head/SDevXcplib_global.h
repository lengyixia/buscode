#ifndef SDEVXCPLIB_GLOBAL_H
#define SDEVXCPLIB_GLOBAL_H

#ifndef Q_DECL_EXPORT
#if defined(_WIN32)
#  define Q_DECL_EXPORT     __declspec(dllexport)
#  define Q_DECL_IMPORT     __declspec(dllimport)
#elif defined(__linux__)
#    define Q_DECL_EXPORT     __attribute__((visibility("default")))
#    define Q_DECL_IMPORT     __attribute__((visibility("default")))
#endif
#endif


#if defined(SDEV_XCPLIB_LIBRARY)
#  define SDEV_XCPLIB_EXPORT Q_DECL_EXPORT
#else
#  define SDEV_XCPLIB_EXPORT Q_DECL_IMPORT
#endif




#endif // SDEVXCPLIB_GLOBAL_H
