#ifndef DYDOIP_GLOBAL_H
#define DYDOIP_GLOBAL_H

#ifndef Q_DECL_EXPORT
#  define Q_DECL_EXPORT     __declspec(dllexport)
#  define Q_DECL_IMPORT     __declspec(dllimport)
#endif

#ifdef DYDOIP_LIBRARY
#  define DYDOIP_EXPORT Q_DECL_EXPORT
#else
#  define DYDOIP_EXPORT Q_DECL_IMPORT
#endif

typedef struct tagVehicleInfo{
    char VIN[128];
    char EID[128];
    char GID[128];
    int logicAddr;
    char ecuIpAddr[128];
    int ecuPort;
}VehicleInfo;

#endif // DYDOIP_GLOBAL_H
