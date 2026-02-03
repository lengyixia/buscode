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
//可以打开多个文件，如果没移动文件时，按照打开的顺序刷写

int Q_DECL_EXPORT openVbfFile(const char* filePath, VbfDownloadLib::VBFFILEHANDLE* handle);

int Q_DECL_EXPORT closeVbfFile(VbfDownloadLib::VBFFILEHANDLE handle);

//当打开多个vbf文件时，把一个VBF文件前移，影响文件刷写的顺序
int Q_DECL_EXPORT moveVbfFileUp(VbfDownloadLib::VBFFILEHANDLE handle);

int Q_DECL_EXPORT getVbfFileInfo(VbfDownloadLib::VBFFILEHANDLE handle, VbfDownloadLib::VbfFileInfo *VbfFileInfo);

// 文件刷写前要执行用户自定义服务
int Q_DECL_EXPORT addUserServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

// 清除文件刷写前要执行用户自定义服务
int Q_DECL_EXPORT clearUserServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle);

// 查询文件刷写前要执行用户自定义服务
int Q_DECL_EXPORT getUserServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, UserDefineService *buffer, int length, int *realLength);

// 文件刷写后要执行用户自定义服务
int Q_DECL_EXPORT addUserServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

// 清除文件刷写后要执行用户自定义服务
int Q_DECL_EXPORT clearUserServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle);

// 查询文件刷写后要执行用户自定义服务
int Q_DECL_EXPORT getUserServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, UserDefineService *buffer, int length, int *realLength);

// 刷写流程执行前要执行的用户自定义服务
int Q_DECL_EXPORT addUserServiceBeforeFlush(const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

// 清除刷写流程执行前要执行的用户自定义服务
int Q_DECL_EXPORT clearUserServiceBeforeFlush();

// 查询刷写流程执行前要执行的用户自定义服务
int Q_DECL_EXPORT getUserServiceBeforeFlush(UserDefineService *buffer, int length, int *realLength);

// 刷写流程执行后要执行的用户自定义服务
int Q_DECL_EXPORT addUserServiceAfterFlush(const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

// 清除刷写流程执行后要执行的用户自定义服务
int Q_DECL_EXPORT clearUserServiceAfterFlush();

// 查询刷写流程执行后要执行的用户自定义服务
int Q_DECL_EXPORT getUserServiceAfterFlush(UserDefineService *buffer, int length, int *realLength);
int Q_DECL_EXPORT setTransParamiter(const VbfDownloadLib::DiagParamit* para);
int Q_DECL_EXPORT getTransParameter(VbfDownloadLib::DiagParamit* para);

//可以创建多个刷程实例
int Q_DECL_EXPORT creatDownLoadIns(VbfDownloadLib::DOWNLOADINS* ins);

int Q_DECL_EXPORT setEcuName(VbfDownloadLib::DOWNLOADINS ins, const char *ecuName);

int Q_DECL_EXPORT setEnableEcu(VbfDownloadLib::DOWNLOADINS ins, bool enable);

int Q_DECL_EXPORT getEcuEnable(VbfDownloadLib::DOWNLOADINS ins, bool *enable);

int Q_DECL_EXPORT getEcuName(VbfDownloadLib::DOWNLOADINS ins, char *ecuName, int bufferLength);

int Q_DECL_EXPORT removeDownLoadIns(VbfDownloadLib::DOWNLOADINS ins);

int Q_DECL_EXPORT checkEraseRoutineIdValid();

int Q_DECL_EXPORT checkCalcCrcRoutineIdValid();//检查

int Q_DECL_EXPORT checkActiveBooloaderRoutineIdValid();

// protocol为CAN时，为CAN端口，如果使用Doip协议，为ip地址
int Q_DECL_EXPORT setDownLoadInsTransPort(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::TransProtocol protocol, const char* chn);

int Q_DECL_EXPORT getDownLoadInsTransPort(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::TransProtocol *protocol, char* chn, int bufferLen);
//注册一个回调函数，用于接收下载过程中的一些信息
int Q_DECL_EXPORT setInsDebugOutput(VbfDownloadLib::debugoutputcb cb);

//cb 用于在本次下载结束时接收通知，可以为nullptr
int Q_DECL_EXPORT startDownLoad(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::downloadresultcb cb);

//查询状态和下载进度
int Q_DECL_EXPORT getDownLoadIns(VbfDownloadLib::DOWNLOADINS ins,int state,int progress);

//取消下载
int Q_DECL_EXPORT abortDownLoad(VbfDownloadLib::DOWNLOADINS ins);

// 添加周期

#ifdef __cplusplus
}
#endif


#endif // DEBUSVBFDOWNLOADERLIB_H
