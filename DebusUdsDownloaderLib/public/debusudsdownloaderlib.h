#ifndef DEBUSUDSDOWNLOADERLIB_H
#define DEBUSUDSDOWNLOADERLIB_H

#include "DebusUdsDownloaderLib_global.h"
#include "udsdownloaderdefine.h"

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
int Q_DECL_EXPORT DyDownloadLibExit();

/**
 * 添加编程文件到刷写队列当中
 * @param filePath：指向存储文件名称的缓冲区首地址  handle：文件指针，由用户传入，
 * 函数调用成功返回一个与该文件关联的句柄，之后文件相关操作通过该句柄进行
 * @return 0成功，负数为错误码，见udsdownloaderdefine.h定义
 * @note
 */
int Q_DECL_EXPORT openPgmFile(const char* filePath, DyUdsDownloadLib::ProgrammingFileHandle* handle);

//设置待刷的文件的一些参数:比如是否需要重新进入编程会话
int Q_DECL_EXPORT setFilePgmPara(DyUdsDownloadLib::ProgrammingFileHandle handle, const DyUdsDownloadLib::FilePgmParamit* pgmPara);

/**
 * @brief 设置bin文件的起始烧写地址
 *
 * @param[in] handle 已打开的bin文件句柄
 * @param[in] address 起始地址（32位无符号整型）
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT setPgmFileStartAddress(DyUdsDownloadLib::ProgrammingFileHandle handle, uint32_t address);

/**
 * @brief 关闭已打开的编程文件句柄，释放相关资源
 *
 * @param[in] handle 已打开的编程文件操作句柄
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT closePgmFile(DyUdsDownloadLib::ProgrammingFileHandle handle);

/**
 * @brief 在编程文件队列中将指定文件向前移动一位
 *
 * @param[in] handle 已打开的编程文件操作句柄
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义

 */
int Q_DECL_EXPORT movePgmFileUp(DyUdsDownloadLib::ProgrammingFileHandle handle);

/**
 * @brief 获取编程文件的详细信息
 *
 * @param[in]  handle      已打开的编程文件句柄
 * @param[out] VbfFileInfo 输出参数，用于存储PGM文件信息的结构体指针
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT getPgmFileInfo(DyUdsDownloadLib::ProgrammingFileHandle handle, DyUdsDownloadLib::DownloadFileInfo *VbfFileInfo);

/**
 * @brief 添加指定文件刷写前需要执行的用户自定义UDS服务
 *
 * @param[in]  handle      已打开的编程文件句柄   name 指向用于存储自定义uds服务名称的缓冲区首地址    serviceId 服务id   data  服务请求数据
 * dataLen  服务请求数据   respectResp 期待uds服务应答数据   respectRespLen  期待uds服务应答数据长度
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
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
 * @brief 获取指定文件刷写前需要执行的用户自定义UDS服务
 *
 * @param[in]  handle      已打开的编程文件句柄   buffer  用户传入用于获取所有自定义服务的缓冲区地址  length 用户传入的缓冲区大小
 * @param[out]  buffer  函数调用成功返回所有已配置的自定义服务   realLength  函数调用成功返回已配置uds服务的个数
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT getServiceRunBeforeThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle, DyUdsDownloadLib::UserDefinedServiceInfo *buffer, int length, int *realLength);

/**
 * @brief 添加指定文件刷写后需要执行的用户自定义UDS服务
 *
 * @param[in]  handle      已打开的编程文件句柄   name 指向用于存储自定义uds服务名称的缓冲区首地址    serviceId 服务id   data  服务请求数据
 * dataLen  服务请求数据   respectResp 期待uds服务应答数据   respectRespLen  期待uds服务应答数据长度
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT addServiceRunAfterThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle, const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

/**
 * @brief 清空指定文件刷写后需要执行的用户自定义UDS服务
 *
 * @param[in]  handle      已打开的编程文件句柄
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT clearServiceRunAfterThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle);

/**
 * @brief 获取指定文件刷写后需要执行的用户自定义UDS服务
 *
 * @param[in]  handle      已打开的编程文件句柄   buffer  用户传入用于获取所有自定义服务的缓冲区地址  length 用户传入的缓冲区大小
 * @param[out]  buffer  函数调用成功返回所有已配置的自定义服务   realLength  函数调用成功返回已配置uds服务的个数
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT getServiceRunAfterThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle, DyUdsDownloadLib::UserDefinedServiceInfo *buffer, int length, int *realLength);

/**
 * @brief 添加刷写流程开始前需要执行的用户自定义UDS服务
 *
 * @param[in]  name 指向用于存储自定义uds服务名称的缓冲区首地址    serviceId 服务id   data  服务请求数据
 * dataLen  服务请求数据   respectResp 期待uds服务应答数据   respectRespLen  期待uds服务应答数据长度
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT addServiceRunBeforeProgramming(const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

//设置编程前服务在扩展会话下运行，如果不设定，为默认会话
int Q_DECL_EXPORT setServiceBeforeProgrammingRunSession(int session,int SecurityLevel/*安全等级*/);
int Q_DECL_EXPORT getServiceBeforeProgrammingRunSession(int *session,int *SecurityLevel/*安全等级*/);
/**
 * @brief 清空指刷写流程开始前需要执行的用户自定义UDS服务
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT clearServiceRunBeforeProgramming();

/**
 * @brief 获取刷写流程开始前需要执行的用户自定义UDS服务
 *
 * @param[in]  buffer  用户传入用于获取所有自定义服务的缓冲区地址  length 用户传入的缓冲区大小
 * @param[out]  buffer  函数调用成功返回所有已配置的自定义服务   realLength  函数调用成功返回已配置uds服务的个数
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT getServiceRunBeforeProgramming(DyUdsDownloadLib::UserDefinedServiceInfo *buffer, int length, int *realLength);

/**
 * @brief 添加刷写流程开始后需要执行的用户自定义UDS服务
 *
 * @param[in]  name 指向用于存储自定义uds服务名称的缓冲区首地址    serviceId 服务id   data  服务请求数据
 * dataLen  服务请求数据   respectResp 期待uds服务应答数据   respectRespLen  期待uds服务应答数据长度
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT addServiceRunAfterProgramming(const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen);

//设置编程后执行的服务在哪个会话执行，如果不设定，为默认会话
int Q_DECL_EXPORT setServiceAfterProgrammingRunSession(int session,int SecurityLevel/*安全等级*/);
int Q_DECL_EXPORT getServiceAfterProgrammingRunSession(int* session,int* SecurityLevel/*安全等级*/);

/**
 * @brief 清空指刷写流程开始后需要执行的用户自定义UDS服务
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT clearServiceRunAfterProgramming();

/**
 * @brief 获取刷写流程开始后需要执行的用户自定义UDS服务
 *
 * @param[in]  buffer  用户传入用于获取所有自定义服务的缓冲区地址  length 用户传入的缓冲区大小
 * @param[out]  buffer  函数调用成功返回所有已配置的自定义服务   realLength  函数调用成功返回已配置uds服务的个数
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT getServiceRunAfterProgramming(DyUdsDownloadLib::UserDefinedServiceInfo *buffer, int length, int *realLength);

/**
 * @brief 配置UDS参数以及通道参数
 *
 * @param[in]  para uds与通道配置参数
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT setTransParamiter(const DyUdsDownloadLib::DiagParamit* para);

/**
 * @brief 获取UDS参数以及通道参数
 *
 * @param[in]  para 用户传入用于获取UDS参数以及通道参数
 * @param[out]  para 函数调用成功返回UDS参数以及通道参数
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT getTransParameter(DyUdsDownloadLib::DiagParamit* para);

/**
 * @brief 创建下载任务
 *
 * @param[in] instance 编程实例指针
 * @param[in] taskName 任务名称字符串（不能为空）
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT createDownloadTask(DyUdsDownloadLib::ProgrammingInstance* instance, const char *taskName);

/**
 * @brief 销毁下载任务，释放相关资源
 *
 * @param[in] ins 编程实例
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT destoryDownloadTask(DyUdsDownloadLib::ProgrammingInstance ins);

/**
 * @brief 设置刷写使用的协议以及相关参数，protocol为CAN时，为CAN端口，如果使用Doip协议，为ip地址
 *
 * @param[in] protocol 协议 chn_ipaddr 为CAN时，为CAN端口，如果使用Doip协议，为ip地址
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT setTransportParams(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::TransProtocol protocol, const char* chn_ipaddr);

/**
 * @brief 获取当前刷写使用的传输协议及相关参数
 *
 * @param[in]  ins        编程实例
 * @param[out] protocol   输出参数，当前使用的传输协议类型
 * @param[out] chn        输出参数，传输参数缓存（CAN端口/DoIP地址）
 * @param[in]  bufferLen  输入参数，存储chn的缓存最大长度，防止越界
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT getTransportParams(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::TransProtocol *protocol, char* chn, int bufferLen);

/**
 * @brief 检查刷写过程使用到的例程id是否正确配置
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT checkParaValidable();

/**
 * @brief 启动刷程任务
 *
 * @param[in]  ins        编程实例
 * @param[in]  cb 用于在本次下载结束时接收通知  progressCb  用于接收下载过程信息可以为nullptr
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT startDownLoadTask(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::ProgrammingNotifyCb cb, DyUdsDownloadLib::DonwLoadProgressCB progressCb=nullptr);

//cb 用于在本次下载结束时接收通知，可以为nullptr C++使用
int Q_DECL_EXPORT startDownLoadTaskCpp(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::ProgrammingNotifyFunc cb, DyUdsDownloadLib::DownloadProgressFunc progressCb);

/**
 * @brief 查询状态和下载进度
 *
 * @param[in]  ins        编程实例
 * @param[in]  state  编程状态 参见udsdownloaderdefine.h定义
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
//查询状态和下载进度
int Q_DECL_EXPORT getDownloadTaskRunState(DyUdsDownloadLib::ProgrammingInstance ins,
                                          int* state,
                                          int* err,
                                          int* progress,
                                          char* programeInfo,
                                          int programeInfoLen);

//读取下载任务的历史信息，上一次任务的历史信息会在start时候清除，没有信息可读时返回 NO_INFO_TOBE_READ
//可以在一次下载任务后下次下载任务前连续读取
int Q_DECL_EXPORT getDownLoadTaskRunInfo(DyUdsDownloadLib::ProgrammingInstance ins,
                                         uint64_t* timestamp,
                                         int* error,
                                         char* programeInfo,
                                         int programeInfoLen
                                         );

/**
 * @brief 停止下载任务
 *
 * @param[in]  ins        编程实例
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT stopDownLoadTask(DyUdsDownloadLib::ProgrammingInstance ins);

/**
 * @brief 检验设备连接状态
 *
 * @param[in]  ins        编程实例
 *
 * @return    函数执行状态码 参见udsdownloaderdefine.h定义
 */
int Q_DECL_EXPORT testConnect(DyUdsDownloadLib::ProgrammingInstance ins);

#ifdef __cplusplus
}
#endif


#endif // DEBUSUDSDOWNLOADERLIB_H
