#ifndef VBFDOWNLOADERDEFINE_H
#define VBFDOWNLOADERDEFINE_H
#include <stdint.h>

#include "VbfStruct.h"

namespace VbfDownloadLib {

typedef uint64_t VBFFILEHANDLE;
typedef uint64_t DOWNLOADINS;

enum RESULT
{
    SUCCESS, PARSE_VBF_ERROR, FIND_FILE_ERROR
};

// 提供给用户，参数依次是 文件路径 文件信息 刷写前
struct VbfFileInfo{
    char *vbfPath;
    VBF vbfInfo;
    UserDefineService *beforeFlush = nullptr;
    uint8_t sizeBeforeFlush = 0;
    UserDefineService *afterFlush = nullptr;
    uint8_t sizeAfterFlush = 0;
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
}


#endif // VBFDOWNLOADERDEFINE_H
