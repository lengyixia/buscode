#ifndef DEBUSUDSDOWNLOADERLIB_H
#define DEBUSUDSDOWNLOADERLIB_H

#include "DebusUdsDownloaderLib_global.h"
#include "udsdownloaderdefine.h"
#include <memory>
class VbfDownLoaderManager;
#ifdef __cplusplus
extern "C" {
#endif

/**
 * 初始化Dll，初始化运行时使用到的资源
 * @param 无
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note 全局仅调用1次，用完需调用SDK_Destroy释放
 */
int Q_DECL_EXPORT DyDownloadLibInit();

/**
 * 添加编程文件到刷写队列当中
 * @param filePath：指向存储文件名称的缓冲区首地址  handle：文件指针，由用户传入，
 * 函数调用成功返回一个与该文件关联的句柄，之后文件相关操作通过该句柄进行
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT openPgmFile(const char* filePath, DyUdsDownloadLib::ProgrammingFileHandle* handle);

/**
 * bin文件不会存储编程首地址，需用户自己设置
 * @param handle：目标文件对应的文件句柄 address：首地址
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT setPgmFileStartAddress(DyUdsDownloadLib::ProgrammingFileHandle handle, uint32_t address);

/**
 * 将目标文件移除编程队列
 * @param handle：目标文件对应的文件句柄
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT closePgmFile(DyUdsDownloadLib::ProgrammingFileHandle handle);

/**
 * 将目标文件在编程队列中向前移动一位
 * @param handle：目标文件对应的文件句柄
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT movePgmFileUp(DyUdsDownloadLib::ProgrammingFileHandle handle);

/**
 * 获取目标文件编程过程的详细配置信息，详见DownloadFileInfo定义
 * @param handle：目标文件对应的文件句柄 VbfFileInfo：用户传入用户获取配置信息的指针
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT getPgmFileInfo(DyUdsDownloadLib::ProgrammingFileHandle handle, DyUdsDownloadLib::DownloadFileInfo *VbfFileInfo);

/**
 * 配置刷写目标文件前需要执行的自定义UDS服务
 * @param handle：目标文件对应的文件句柄 VbfFileInfo：用户传入用户获取配置信息的指针
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT addServiceRunBeforeThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle, const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);


/**
 * 清除刷写目标文件前需要执行的自定义UDS服务
 * @param handle：目标文件对应的文件句柄
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT clearServiceRunBeforeThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle);

/**
 * 获取刷写目标文件前需要执行的自定义UDS服务
 * @param handle：目标文件对应的文件句柄
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT getServiceRunBeforeThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle, UserDefineService *buffer, int length, int *realLength);

/**
 * 配置刷写目标文件后需要执行的自定义UDS服务
 * @param handle：目标文件对应的文件句柄 VbfFileInfo：用户传入用户获取配置信息的指针
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT addServiceRunAfterThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle, const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

/**
 * 清除刷写目标文件前需要执行的自定义UDS服务
 * @param handle：目标文件对应的文件句柄
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT clearServiceRunAfterThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle);

/**
 * 获取刷写目标文件前需要执行的自定义UDS服务
 * @param handle：目标文件对应的文件句柄
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT getServiceRunAfterThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle, UserDefineService *buffer, int length, int *realLength);

/**
 * 配置刷写任务开始前需要执行的UDS服务
 * @param name：service名称 serviceId：service id data：指向存储要发送的UDS请求数据的缓冲区首地址 dataLen：请求数据的长度 respectResp：用户传入用户
 * 接收应答的缓冲区首地址 respectRespLen：用于接收应答的缓冲区大小
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT addServiceRunBeforeProgramming(const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

/**
 * 清除刷写任务开始前需要执行的自定义UDS服务
 * @param
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT clearServiceRunBeforeProgramming();

/**
 * 获取刷写任务开始前需要执行的自定义UDS服务
 * @param
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT getServiceRunBeforeProgramming(UserDefineService *buffer, int length, int *realLength);

/**
 * 添加刷写任务完成后需要执行的自定义UDS服务
 * @param
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT addServiceRunAfterProgramming(const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

/**
 * 清除刷写任务完成后需要执行的自定义UDS服务
 * @param
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT clearServiceRunAfterProgramming();

/**
 * 获取刷写任务完成后需要执行的自定义UDS服务
 * @param
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT getServiceRunAfterProgramming(UserDefineService *buffer, int length, int *realLength);

/**
 * 配置UDS层参数，详见DiagParamit定义
 * @param
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT setTransParamiter(const DyUdsDownloadLib::DiagParamit* para);

/**
 * 获取UDS层参数，详见DiagParamit定义
 * @param
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT getTransParameter(DyUdsDownloadLib::DiagParamit* para);

//可以创建多个刷程实例
int Q_DECL_EXPORT createDownloadTask(DyUdsDownloadLib::ProgrammingInstance* instance, const char *taskName);

int Q_DECL_EXPORT destoryDownloadTask(DyUdsDownloadLib::ProgrammingInstance ins);

// protocol为CAN时，为CAN端口，如果使用Doip协议，为ip地址
int Q_DECL_EXPORT setTransportParams(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::TransProtocol protocol, const char* chn_ipaddr);

int Q_DECL_EXPORT getTransportParams(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::TransProtocol *protocol, char* chn, int bufferLen);

int Q_DECL_EXPORT checkParaValidable();
//cb 用于在本次下载结束时接收通知，可以为nullptr
int Q_DECL_EXPORT startDownLoadTask(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::ProgrammingNotifyCb cb, DyUdsDownloadLib::DonwLoadProgressCB progressCb=nullptr);

//cb 用于在本次下载结束时接收通知，可以为nullptr C++使用
int Q_DECL_EXPORT startDownLoadTaskCpp(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::ProgrammingNotifyFunc cb, DyUdsDownloadLib::DownloadProgressFunc progressCb);

//查询状态和下载进度
int Q_DECL_EXPORT getDownloadTaskRunState(DyUdsDownloadLib::ProgrammingInstance ins,int* state,int* err,int* progress);

//取消下载
int Q_DECL_EXPORT stopDownLoadTask(DyUdsDownloadLib::ProgrammingInstance ins);

// 添加周期

int Q_DECL_EXPORT testConnect(DyUdsDownloadLib::ProgrammingInstance ins);

#ifdef __cplusplus
}
#endif


#endif // DEBUSUDSDOWNLOADERLIB_H
