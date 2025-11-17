#ifndef LIBETHARXML_GLOBAL_H
#define LIBETHARXML_GLOBAL_H

#ifndef Q_DECL_EXPORT
#if defined(__WIN32__)
#  define Q_DECL_EXPORT     __declspec(dllexport)
#  define Q_DECL_IMPORT     __declspec(dllimport)
#elif defined(__linux__)
#    define Q_DECL_EXPORT     __attribute__((visibility("default")))
#    define Q_DECL_IMPORT     __attribute__((visibility("default")))
#endif
#endif

#if defined(ETHERNET_ARXML_LIBRARY)
#  define ETHERNET_ARXML_EXPORT Q_DECL_EXPORT
#else
#  define ETHERNET_ARXML_EXPORT Q_DECL_IMPORT
#endif

#endif // LIBETHARXML_GLOBAL_H
