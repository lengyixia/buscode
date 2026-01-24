#ifndef VBFDOWNLOADERDEFINE_H
#define VBFDOWNLOADERDEFINE_H
#include <stdint.h>

typedef uint64_t VBFFILEHANDLE;
typedef uint64_t DOWNLOADINS;

struct VbfFileInfo{
    char* nm;
};

enum TransProtocol{
  TransByDoCan,
  TransByDoIp
};

enum DownLoadState{
    NotStart,
    DownLoading,
    Finished,
    AbortWithError,
    AbortByUser,
};

struct DiagParamit{
    const char* calcKeyDllPath;
    union{
        struct{
            bool diagnoseOnCanfd;
            uint8_t dlc;
            bool useUserTransParamit;
            struct{
                int abitBaudrate;
                float abitSamplePoint;
                int dbitBaudrate;
                float dbitSamplePoint;
            }userTransParamit;






        }DoCanPara;
        struct{

        }DoIpPara;
    }transPara;
};

typedef void (*debugoutputcb)(DOWNLOADINS,const char*,int);
typedef void (*downloadresultcb)(DOWNLOADINS,int);

#endif // VBFDOWNLOADERDEFINE_H
