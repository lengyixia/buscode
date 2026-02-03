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
    ERROR_0x34, FIND_ECU_ERROR, TOP_FILE_MOVE_UP_FORBIDDEN, ENTER_PROGRAM_SESSION_FAIL, ERASE_FAIL, CALC_CRC32_FAIL,
    UNLOCK_FAIL, CALL_FAIL, NOENOUGH_SPACE, ROUTINEID_INVALID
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

struct UnlockParameter
{
    bool calKeyFromDll = true;
    char *calcKeyDllPath = nullptr;
    char *calcKeyVariant = nullptr;
    char *userKey = nullptr;
    int userKeyLength = 0;
    char unlockLevel = 1;
};

struct RoutineId
{
    int id = -1; //id
    char type = 0x01; //操作类型：1启动，2停止
};

struct RoutingIds{
    RoutineId CheckProgrammingPreconditionsId; // 编程条件检查，一般在进入编程会话前
    RoutineId eraseFlashId; // 擦除的ID，-1代表无效
    RoutineId checkCrcId; // 刷完block 校验的Id，-1代表无效
    RoutineId activeSecBootloaderId; //激活二级引导程序的Id
    RoutineId CheckValidApplicationId; //程序有效性检查，一般在所有程序刷完之后
    //后续待添加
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
    uint8_t dlc = 8;
    bool enableBrs = false;
    bool useUserTransParamit = false;
    UserTransParamit userTransParamit;
};

union TransPara
{
    TransPara()
        : docanPara(DoCanPara())
    {

    }
    DoCanPara docanPara;
};

struct DiagParamit{
    TransProtocol protocol;
    TransPara transPara;
    bool enableTesterPresent = false;
    UnlockParameter unlockParameter;
    RoutingIds  routingIdDef;
};

struct UnlockParameterCpp
{
    bool calKeyFromDll = true;
    string calcKeyDllPath;
    string calcKeyVariant;
    vector<char> userKey;
    char unlockLevel = 1;
};

struct DiagParamitCpp
{
    TransProtocol protocol;
    TransPara transPara;
    bool enableTesterPresent = false;
    UnlockParameterCpp unlockParameter;
    RoutingIds routingIdDef;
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

struct UserServiceInFlush
{
    std::vector<UserDefineService> serviceBeforeFlush;
    std::vector<UserDefineService> serviceAfterFlush;
};

typedef void (*debugoutputcb)(DOWNLOADINS,const char*,int);
typedef void (*downloadresultcb)(DOWNLOADINS,int);
}


#endif // VBFDOWNLOADERDEFINE_H
