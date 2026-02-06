#ifndef VBFDOWNLOADERDEFINE_H
#define VBFDOWNLOADERDEFINE_H
#include <stdint.h>

#include "VbfStruct.h"
#include <functional>

namespace DyUdsDownloadLib {

typedef uint64_t ProgrammingFileHandle;
typedef uint64_t ProgrammingInstance;

enum RESULT
{
    SUCCESS, PARSE_VBF_ERROR, FIND_FILE_ERROR, LIB_INIT_ERROR, BLOCKINDEX_OUTOF_RANGE, OPENCHANNEL_ERROR,
    CONFIG_CHANNEL_ERROR, ERROR_1002, ERROR_2701, CALC_KEY_ERROR, ERROR_2702, USERSERVICE_ERROR, ERROR_36xx,
    ERROR_0x34, FIND_ECU_ERROR, TOP_FILE_MOVE_UP_FORBIDDEN, ENTER_PROGRAM_SESSION_FAIL, ERASE_FAIL, CALC_CRC32_FAIL,
    UNLOCK_FAIL, CALL_FAIL, NOENOUGH_SPACE, EREASE_ROUTINEID_INVALID,CRC_ROUTINEID_INVALID,ACTIVE_BOOTLOADER_ROUTINEID_INVALID, ERROR_0x37, DOWNLOAD_ISRUNNING,

    USER_STOP_OWNLOAD_TASK,


    //DOIP
    INVALID_ECU_IP_ADDR = 401,
};

// 提供给用户，参数依次是 文件路径 文件信息 刷写前
struct DownloadFileInfo {
    char *filePath;
    VBF programFileInfo;
    UserDefineService *beforeFlush;
    uint8_t sizeBeforeFlush;
    UserDefineService *afterFlush;
    uint8_t sizeAfterFlush;
};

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
    int abitBaudrate;
    float abitSamplePoint;
    int dbitBaudrate;
    float dbitSamplePoint;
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
    uint8_t requestId;
    uint8_t responseId;
    bool enableFPadding;
    uint8_t framePadding;
    bool enableFcPadding;
    uint8_t fcPadding;
    bool diagnoseOnCanfd;
    uint8_t dlc;
    bool enableBrs;
    bool useUserTransParamit;
    UserTransParamit userTransParamit;
};

struct DoIpPara{
    uint8_t routineActiveType;
    uint8_t disableroutineActive; //为1时不需要路由激活
    int8_t interfaceIp[128]; //使用的接口ip
    int8_t ecuIpAddress[128];//目标ECU的ip地址
    uint16_t ecuDoipPort;//目标ECU的doip端口，一般为13400
    uint16_t sourceAddr;
    uint16_t targetAddr;
};

union TransPara
{
    DoCanPara docanPara;
    DoIpPara dopIpPara;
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

enum ProgramState{
    BEFORE_PROGRAM,
    PROGRAMMING,
    AFTER_PROFRAMMING
};

struct ProgramRunState{
    ProgramState state;
    int error;
    char* errorInfo;
};

struct NoticeInformation{
    char* name;
    ProgramRunState runstate;
};

struct ProgramRunStateCpp{
    ProgramState state;
    int error;
    string errorInfo;
    int progress;
};

struct NoticeInformationCpp{
    string name;
    ProgramRunStateCpp runstate;
};

typedef void (*DonwLoadProgressCB)(int progress);
typedef void (*ProgrammingNotifyCb)(const NoticeInformation* info);

using DownloadProgressFunc = std::function<void(int)>;
using ProgrammingNotifyFunc = std::function<void(const NoticeInformation*)>;
}


#endif // VBFDOWNLOADERDEFINE_H
