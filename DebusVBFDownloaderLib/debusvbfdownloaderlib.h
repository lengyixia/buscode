#ifndef DEBUSVBFDOWNLOADERLIB_H
#define DEBUSVBFDOWNLOADERLIB_H

#include "DebusVBFDownloaderLib_global.h"
#include "vbfdownloaderdefine.h"
#include <memory>
class VbfDownLoaderManager;
#ifdef __cplusplus
extern "C" {
#endif

int Q_DECL_EXPORT DyDownloadLibInit();

// 文件操作相关函数，支持添加、删除、移动文件、获取文件信息
int Q_DECL_EXPORT openPgmFile(const char* filePath, DyUdsDownloadLib::ProgrammingFileHandle* handle);

int Q_DECL_EXPORT closePgmFile(DyUdsDownloadLib::ProgrammingFileHandle handle);

int Q_DECL_EXPORT movePgmFileUp(DyUdsDownloadLib::ProgrammingFileHandle handle);

int Q_DECL_EXPORT getPgmFileInfo(DyUdsDownloadLib::ProgrammingFileHandle handle, DyUdsDownloadLib::VbfFileInfo *VbfFileInfo);

// 对文件刷写之前用户自定义服务相关操作
int Q_DECL_EXPORT addServiceRunBeforeThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle, const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

int Q_DECL_EXPORT clearServiceRunBeforeThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle);

int Q_DECL_EXPORT getServiceRunBeforeThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle, UserDefineService *buffer, int length, int *realLength);

// 对文件刷写之后用户自定义服务相关操作
int Q_DECL_EXPORT addServiceRunAfterThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle, const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

int Q_DECL_EXPORT clearServiceRunAfterThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle);

int Q_DECL_EXPORT getServiceRunAfterThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle, UserDefineService *buffer, int length, int *realLength);

// 刷写流程执行前用户自定义服务的相关操作
int Q_DECL_EXPORT addServiceRunBeforeProgramming(const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

int Q_DECL_EXPORT clearServiceRunBeforeProgramming();

int Q_DECL_EXPORT getServiceRunBeforeProgramming(UserDefineService *buffer, int length, int *realLength);

// 刷写流程执行后用户自定义服务的相关操作
int Q_DECL_EXPORT addServiceRunAfterProgramming(const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

int Q_DECL_EXPORT clearServiceRunAfterProgramming();

int Q_DECL_EXPORT getServiceRunAfterProgramming(UserDefineService *buffer, int length, int *realLength);

// uds层参数配置与读取
int Q_DECL_EXPORT setTransParamiter(const DyUdsDownloadLib::DiagParamit* para);

int Q_DECL_EXPORT getTransParameter(DyUdsDownloadLib::DiagParamit* para);

//可以创建多个刷程实例
int Q_DECL_EXPORT createDownloadTask(DyUdsDownloadLib::ProgrammingInstance* instance);

// ECU自定义名称标识一个特定ECU
int Q_DECL_EXPORT setDownloadTaskName(DyUdsDownloadLib::ProgrammingInstance ins, const char *ecuName);

// 使能ECU
int Q_DECL_EXPORT setDownloadTaskEnable(DyUdsDownloadLib::ProgrammingInstance ins, bool enable);

int Q_DECL_EXPORT getDownloadTaskEnable(DyUdsDownloadLib::ProgrammingInstance ins, bool *enable);

int Q_DECL_EXPORT getDownloadTaskName(DyUdsDownloadLib::ProgrammingInstance ins, char *ecuName, int bufferLength);

int Q_DECL_EXPORT destoryDownloadTask(DyUdsDownloadLib::ProgrammingInstance ins);

int Q_DECL_EXPORT checkEraseRoutineIdValid();

int Q_DECL_EXPORT checkCalcCrcRoutineIdValid();//检查

int Q_DECL_EXPORT checkActiveBooloaderRoutineIdValid();

// protocol为CAN时，为CAN端口，如果使用Doip协议，为ip地址
int Q_DECL_EXPORT setTransportParams(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::TransProtocol protocol, const char* chn);

int Q_DECL_EXPORT getTransportParams(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::TransProtocol *protocol, char* chn, int bufferLen);

//cb 用于在本次下载结束时接收通知，可以为nullptr
int Q_DECL_EXPORT startDownLoadTask(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::ProgrammingNotifyCb cb,DonwLoadProgressCB progressCb=nullptr);

//查询状态和下载进度
int Q_DECL_EXPORT getDownloadTaskRunState(DyUdsDownloadLib::ProgrammingInstance ins,int* state,int* err,int* progress);

//取消下载
int Q_DECL_EXPORT stopDownLoadTask(DyUdsDownloadLib::ProgrammingInstance ins);

// 添加周期

#ifdef __cplusplus
}
#endif


#endif // DEBUSVBFDOWNLOADERLIB_H
