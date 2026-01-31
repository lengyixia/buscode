#ifndef VBFDOWNLOADERDEFINE_H
#define VBFDOWNLOADERDEFINE_H
#include <stdint.h>

#include "VbfStruct.h"

namespace VbfDownloadLib {

typedef uint64_t VBFFILEHANDLE;
typedef uint64_t DOWNLOADINS;

enum RESULT
{
    SUCCESS, PARSE_VBF_ERROR, FIND_FILE_ERROR, LIB_INIT_ERROR, BLOCKINDEX_OUTOF_RANGE, OPENCHANNEL_ERROR,
    CONFIG_CHANNEL_ERROR, ERROR_1002, ERROR_2701, CALC_KEY_ERROR, ERROR_2702, USERSERVICE_ERROR, ERROR_36xx,
    ERROR_0x34, FIND_ECU_ERROR, TOP_FILE_MOVE_UP_FORBIDDEN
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
struct UserTransParamit
{
    UserTransParamit()
        : abitBaudrate(0), abitSamplePoint(0.0), dbitBaudrate(0), dbitSamplePoint(0.0)
    {
    }
    int abitBaudrate = 0;
    float abitSamplePoint = 0.0;
    int dbitBaudrate = 0;
    float dbitSamplePoint = 0.0;
};

struct DoCanPara
{
    DoCanPara()
        : requestId(0), responseId(0), enableFPadding(false), framePadding(0),
          enableFcPadding(false), fcPadding(0), diagnoseOnCanfd(false), dlc(0),
          enableBrs(false), useUserTransParamit(false), userTransParamit(UserTransParamit())
    {
    }
    uint8_t requestId = 0;
    uint8_t responseId = 0;
    bool enableFPadding = false;
    uint8_t framePadding = 0;
    bool enableFcPadding = false;
    uint8_t fcPadding = 0;
    bool diagnoseOnCanfd = false;
    uint8_t dlc = 0;
    bool enableBrs = false;
    bool useUserTransParamit = false;
    UserTransParamit userTransParamit;
};

union TransPara
{
    TransProtocol protocol;
    TransPara()
        : docanPara(DoCanPara())
    {

    }
    DoCanPara docanPara;
};

struct DiagParamit{
    const char* calcKeyDllPath;
    const char* loggingDir;
    const char* variantKey;
    TransPara transPara;
};

struct ActiveMessage
{
    int delay = 0;
    int period = 0;
    int type = 0; // 0 std 1 fd
    uint8_t enableBrs = 0;
    int messageId = 0;
    char *data;
    int length;
};

typedef void (*debugoutputcb)(DOWNLOADINS,const char*,int);
typedef void (*downloadresultcb)(DOWNLOADINS,int);
}


#endif // VBFDOWNLOADERDEFINE_H
