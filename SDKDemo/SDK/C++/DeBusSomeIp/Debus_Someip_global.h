#ifndef DEBUS_SOMEIP_GLOBAL_H
#define DEBUS_SOMEIP_GLOBAL_H

#  ifdef _WIN32
#    define Q_DECL_EXPORT     __declspec(dllexport)
#    define Q_DECL_IMPORT     __declspec(dllimport)
#  elif __linux__
#    define Q_DECL_EXPORT     __attribute__((visibility("default")))
#    define Q_DECL_IMPORT     __attribute__((visibility("default")))
#    define Q_DECL_HIDDEN     __attribute__((visibility("hidden")))
#  endif

#if defined(SDEVSOMEIP_LIBRARY)
#define SDEVSOMEIP_EXPORT Q_DECL_EXPORT
#else
#define SDEVSOMEIP_EXPORT Q_DECL_IMPORT
#endif

#endif // DEBUS_SOMEIP_GLOBAL_H
