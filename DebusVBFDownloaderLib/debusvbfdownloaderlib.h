#ifndef DEBUSVBFDOWNLOADERLIB_H
#define DEBUSVBFDOWNLOADERLIB_H

#include "DebusVBFDownloaderLib_global.h"
#include "vbfdownloaderdefine.h"
#include <memory>
class VbfDownLoaderManager;
#ifdef __cplusplus
extern "C" {
#endif


std::shared_ptr<VbfDownLoaderManager> pVbfDownLoaderManager=nullptr;

int Q_DECL_EXPORT vbfDownloadLibInit();
//可以打开多个文件，如果没移动文件时，按照打开的顺序刷写

int Q_DECL_EXPORT openVbfFile(const char* filePath, VbfDownloadLib::VBFFILEHANDLE* handle);

int Q_DECL_EXPORT closeVbfFile(VbfDownloadLib::VBFFILEHANDLE handle);

//当打开多个vbf文件时，把一个VBF文件前移，影响文件刷写的顺序
int Q_DECL_EXPORT moveVbfFileUp(VbfDownloadLib::VBFFILEHANDLE handle);

int getVbfFileInfo(VBFFILEHANDLE handle,VbfFileInfo* info);
//添加一个文件或一个文件的一个block刷写前后需要执行的用户的命令
int addServiceBeforeDownload(VBFFILEHANDLE handle,const char* name,char serviceId,char* data,uint32_t datalen,char* respectResp,uint32_t respectRespLen);
int addServiceAfterDownload(VBFFILEHANDLE handle,const char* name,char serviceId,char* data,uint32_t datalen,char* respectResp,uint32_t respectRespLen);
int addServiceBeforeBlockDownload(VBFFILEHANDLE handle,uint16_t blockIndex,const char* name,char serviceId,char* data,uint32_t datalen,char* respectResp,uint32_t respectRespLen);
int addServiceAfterBlockDownload(VBFFILEHANDLE handle,uint16_t blockIndex,const char* name,char serviceId,char* data,uint32_t datalen,char* respectResp,uint32_t respectRespLen);

int setTransParamiter(const DiagParamit* para);

//可以创建多个刷程实例
int creatDownLoadIns(DOWNLOADINS* ins);
//chn:可以为CAN端口，或者IP地址(DO IP)
int setDownLoadInsTransPort(TransProtocol protocl,const char* chn);
//注册一个回调函数，用于接收下载过程中的一些信息
int setInsDebugOutput(debugoutputcb cb);
//cb 用于在本次下载结束时接收通知，可以为nullptr
int startDownLoad(DOWNLOADINS ins,downloadresultcb cb);
//查询状态和下载进度
int getDownLoadIns(DOWNLOADINS ins,int state,int progress);
//取消下载
int abortDownLoad(DOWNLOADINS ins);

#ifdef __cplusplus
}
#endif


#endif // DEBUSVBFDOWNLOADERLIB_H
