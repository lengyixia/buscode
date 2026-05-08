#ifndef UDSDOWNLOADERDEFINE_H
#define UDSDOWNLOADERDEFINE_H
#include <stdint.h>

#include "VbfStruct.h"
#include <functional>

namespace DyUdsDownloadLib {

typedef uint64_t ProgrammingFileHandle;
typedef uint64_t ProgrammingInstance;

enum RESULT
{
    SUCCESS = 0,
    PARSE_VBF_ERROR,
    FIND_FILE_ERROR,
    LIB_INIT_ERROR,
    BLOCKINDEX_OUTOF_RANGE,
    OPENCHANNEL_ERROR = 5,
    PORT_NAME_INVALID,
    PORT_MULTI_USED,
    CONFIG_CHANNEL_PARAMIT_ERROR = 8,
    ERROR_ENTER_DOWNLOAD_SESSION,
    ERROR_REQUEST_UNLOCK_KEY = 10,
    CALC_KEY_ERROR,
    ERROR_UNLOCK_FAIL,
    USERSERVICE_ERROR,
    ERROR_36xx,
    ERROR_0x34 = 15,
    FIND_ECU_ERROR,
    TOP_FILE_MOVE_UP_FORBIDDEN,
    ENTER_PROGRAM_SESSION_FAIL,
    ERASE_FAIL,
    CALC_CRC32_FAIL = 20,
    UNLOCK_FAIL,
    CALL_FAIL,
    NOENOUGH_SPACE,
    EREASE_ROUTINEID_INVALID,
    CRC_ROUTINEID_INVALID = 25,
    ACTIVE_BOOTLOADER_ROUTINEID_INVALID,
    ERROR_0x37,
    DOWNLOAD_ISRUNNING,

    USER_STOP_DOWNLOAD_TASK,
    CHECK_PROGRAM_ID_ERROR = 30,
    ENTER_DEFAULT_SESSION_ERROR,
    CONFIG_DIAGNOSE_PARAMIT_ERROR,
    START_AUTO_TESTER_PRESENT_ERROR,
    CHECK_VALID_APPLICATIONID_ERROR,
    ENTER_EXTENDED_SESSION_FAIL = 35,

    NO_FILE_TO_BE_DOWNLOAD,
    NO_INFO_TOBE_READ,

    //DOIP
    INVALID_ECU_IP_ADDR = 401,
};

// 提供给用户，参数依次是 文件路径 文件信息 刷写前
struct DownloadFileInfo {
    char *filePath;
    FileInfo programFileInfo;
    UserDefineService *beforeFlush;
    uint8_t sizeBeforeFlush;
    UserDefineService *afterFlush;
    uint8_t sizeAfterFlush;
};

struct FilePgmParamit{
    int delayBeforeFlash; //在开始刷此文件前需等待的时间
    bool needReEnterProSession; //是否需要重新进入编程会话
    char reserved[7];  //保留
};


enum TransProtocol{
  TransByDoCan,
  TransByDoIp
};

struct UserTransParamit
{
    int abitBaudrate=500000;
    float abitSamplePoint=85.0;
    int dbitBaudrate=2000000;
    float dbitSamplePoint=85.0;
};

struct UnlockParameter
{
    bool calKeyFromDll = true;
    char unlockLevel = 1;
    uint16_t delayAfterSession = 500;//在进入编程会话后解锁前需要等待的时间
    char calcKeyDllPath[128];
    char calcKeyVariant[64];
    char calcKeyIOption[64];
    char userKey[32];
    int userKeyLength = 0;
    char reserved[16];      //保留，待扩充
};

struct RoutineId
{
    int id = -1; //id
    char type = 0x01; //操作类型：1启动，2停止
    char reserved[3];//保留，用于字节对齐
};

struct RoutingIds{
    RoutineId CheckProgrammingPreconditionsId; // 编程条件检查，一般在进入编程会话前
    RoutineId eraseFlashId; // 擦除的ID，-1代表无效
    RoutineId checkCrcId; // 刷完block 校验的Id，-1代表无效
    RoutineId activeSecBootloaderId; //激活二级引导程序的Id
    RoutineId CheckValidApplicationId; //程序有效性检查，一般在所有程序刷完之后
    //保留，扩展用
    RoutineId reserved[8];
};
//4字节对齐
struct DoCanPara
{
    bool enableFPadding;
    uint8_t framePadding;
    bool enableFcPadding;
    uint8_t fcPadding;
    bool diagnoseOnCanfd;
    uint8_t dlc;
    bool enableBrs;
    bool useUserTransParamit;
    uint32_t requestId;
    uint32_t responseId;
    UserTransParamit userTransParamit;
};

//总共136字节，2字节对齐
struct DoIpPara{
    uint8_t routineActiveType;
    uint8_t disableroutineActive; //为1时不需要路由激活
    uint16_t ecuDoipPort;//目标ECU的doip端口，一般为13400
    uint16_t sourceAddr;
    uint16_t targetAddr;
    int8_t interfaceIp[128]; //使用的接口ip
};

//136字节：4字节对齐
union TransPara
{
    TransPara():docanPara{true,0x0,true,0x0,false,8,false,false,0x783,0x78b,UserTransParamit{}}
    {}
    DoCanPara docanPara;
    DoIpPara dopIpPara;
};

//588字节
struct DiagParamit{
    TransPara transPara; //136字节
    bool enableTesterPresent = false; //1字节
    char reserved[3]; //保留，用于字节对齐 //3字节
    UnlockParameter unlockParameter; //312字节 /4字节对齐
    RoutingIds  routingIdDef;   //104字节 /4字节对齐
    char reserved2[32]; //保留，扩展用
};

//编译时验证结构体大小
#define TO_STRING(x) #x
static_assert(sizeof(DiagParamit) == 588,
              "size of DiagParamit：" TO_STRING(sizeof(DiagParamit)));

struct UnlockParameterCpp
{
    bool calKeyFromDll = true;
    char unlockLevel = 1;
    uint16_t delayAfterSession = 500;//在进入编程会话后解锁前需要等待的时间
    string calcKeyDllPath;
    string calcKeyVariant;
    string calcOption;
    vector<char> userKey;
};

struct DiagParamitCpp
{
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
    TASK_NOT_START=0,//未开始
    TASK_RESTART=TASK_NOT_START,//任务重新开始
    BEFORE_PROGRAM=1,  //执行下载前的服务
    PROGRAMMING=2,     //下载中
    AFTER_PROGRAMMING=3, //执行下载后的服务
    PROGRAME_BREAK=4, //下载因错误中断（或人工取消）
    PROGRAME_SUCCESS=5    //下载成功
};

struct ProgramRunState{
    ProgramState state;
    int error;
    const char* errorInfo;
};

struct NoticeInformation{
    char* name;
    ProgramRunState runstate;
};

struct ProgramRunStateCpp{
    ProgramState state = ProgramState::TASK_NOT_START;
    int error=0;
    string errorInfo;
    int progress=0;
};

struct NoticeInformationCpp{
    string name;
    ProgramRunStateCpp runstate;
};

struct UserDefinedServiceInfo{
    char name[32];
    char serviceId;
    char reqData[32];
    int reqDataLen;
    char checkedRespData[32];
    int checkedRespDataLen;
};

typedef void (*DonwLoadProgressCB)(int progress);
typedef void (*ProgrammingNotifyCb)(const NoticeInformation* info);

using DownloadProgressFunc = std::function<void(int)>;
using ProgrammingNotifyFunc = std::function<void(const NoticeInformation*)>;
}


#endif // UDSDOWNLOADERDEFINE_H
