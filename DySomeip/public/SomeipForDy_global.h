#ifndef SOMEIPFORDY_GLOBAL_H
#define SOMEIPFORDY_GLOBAL_H

#  ifdef __WIN32__
#    define Q_DECL_EXPORT     __declspec(dllexport)
#    define Q_DECL_IMPORT     __declspec(dllimport)
#  elif __linux__
#    define Q_DECL_EXPORT     __attribute__((visibility("default")))
#    define Q_DECL_IMPORT     __attribute__((visibility("default")))
#    define Q_DECL_HIDDEN     __attribute__((visibility("hidden")))
#  endif

#if defined(SOMEIPFORDY_LIBRARY)
#define SOMEIPFORDY_EXPORT Q_DECL_EXPORT
#else
#define SOMEIPFORDY_EXPORT Q_DECL_IMPORT
#endif

#endif // SOMEIPFORDY_GLOBAL_H
