#ifndef DEBUSVBFDOWNLOADERLIB_H
#define DEBUSVBFDOWNLOADERLIB_H

#include "DebusVBFDownloaderLib_global.h"
#include "vbfdownloaderdefine.h"
#include <memory>
class VbfDownLoaderManager;
#ifdef __cplusplus
extern "C" {
#endif

int Q_DECL_EXPORT vbfDownloadLibInit();

// 文件操作相关函数，支持添加、删除、移动文件、获取文件信息
int Q_DECL_EXPORT openVbfFile(const char* filePath, VbfDownloadLib::VBFFILEHANDLE* handle);

int Q_DECL_EXPORT closeVbfFile(VbfDownloadLib::VBFFILEHANDLE handle);

int Q_DECL_EXPORT moveVbfFileUp(VbfDownloadLib::VBFFILEHANDLE handle);

int Q_DECL_EXPORT getVbfFileInfo(VbfDownloadLib::VBFFILEHANDLE handle, VbfDownloadLib::VbfFileInfo *VbfFileInfo);

// 对文件刷写之前用户自定义服务相关操作
int Q_DECL_EXPORT addUserServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

int Q_DECL_EXPORT clearUserServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle);

int Q_DECL_EXPORT getUserServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, UserDefineService *buffer, int length, int *realLength);

// 对文件刷写之后用户自定义服务相关操作
int Q_DECL_EXPORT addUserServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

int Q_DECL_EXPORT clearUserServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle);

int Q_DECL_EXPORT getUserServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, UserDefineService *buffer, int length, int *realLength);

// 刷写流程执行前用户自定义服务的相关操作
int Q_DECL_EXPORT addUserServiceBeforeFlush(const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

int Q_DECL_EXPORT clearUserServiceBeforeFlush();

int Q_DECL_EXPORT getUserServiceBeforeFlush(UserDefineService *buffer, int length, int *realLength);

// 刷写流程执行后用户自定义服务的相关操作
int Q_DECL_EXPORT addUserServiceAfterFlush(const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

int Q_DECL_EXPORT clearUserServiceAfterFlush();

int Q_DECL_EXPORT getUserServiceAfterFlush(UserDefineService *buffer, int length, int *realLength);

// uds层参数配置与读取
int Q_DECL_EXPORT setTransParamiter(const VbfDownloadLib::DiagParamit* para);

int Q_DECL_EXPORT getTransParameter(VbfDownloadLib::DiagParamit* para);

//可以创建多个刷程实例
int Q_DECL_EXPORT createDownloadTask(VbfDownloadLib::DOWNLOADINS* instance);

// ECU自定义名称标识一个特定ECU
int Q_DECL_EXPORT setDownloadTaskName(VbfDownloadLib::DOWNLOADINS ins, const char *ecuName);

// 使能ECU
int Q_DECL_EXPORT setDownloadTaskEnable(VbfDownloadLib::DOWNLOADINS ins, bool enable);

int Q_DECL_EXPORT getDownloadTaskEnable(VbfDownloadLib::DOWNLOADINS ins, bool *enable);

int Q_DECL_EXPORT getDownloadTaskName(VbfDownloadLib::DOWNLOADINS ins, char *ecuName, int bufferLength);

int Q_DECL_EXPORT destoryDownloadTask(VbfDownloadLib::DOWNLOADINS ins);

int Q_DECL_EXPORT checkEraseRoutineIdValid();

int Q_DECL_EXPORT checkCalcCrcRoutineIdValid();//检查

int Q_DECL_EXPORT checkActiveBooloaderRoutineIdValid();

// protocol为CAN时，为CAN端口，如果使用Doip协议，为ip地址
int Q_DECL_EXPORT setTransportParams(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::TransProtocol protocol, const char* chn);

int Q_DECL_EXPORT getTransportParams(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::TransProtocol *protocol, char* chn, int bufferLen);
//注册一个回调函数，用于接收下载过程中的一些信息
int Q_DECL_EXPORT setDownloadTaskDebugOutput(VbfDownloadLib::debugoutputcb cb);

//cb 用于在本次下载结束时接收通知，可以为nullptr
int Q_DECL_EXPORT startDownLoadTask(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::downloadresultcb cb);

//查询状态和下载进度
int Q_DECL_EXPORT getDownloadTaskRunState(VbfDownloadLib::DOWNLOADINS ins,int state,int progress);

//取消下载
int Q_DECL_EXPORT stopDownLoadTask(VbfDownloadLib::DOWNLOADINS ins);

// 添加周期

#ifdef __cplusplus
}
#endif


#endif // DEBUSVBFDOWNLOADERLIB_H
