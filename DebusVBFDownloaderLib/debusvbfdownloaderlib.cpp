#include "debusvbfdownloaderlib.h"

#include "debusvbfparser.h"
#include "vbfdownloadermanager.h"

int vbfDownloadLibInit()
{
    pVbfDownLoaderManager = std::make_shared<VbfDownLoaderManager>();
    return VbfDownloadLib::SUCCESS;
}

int openVbfFile(const char *filePath, VbfDownloadLib::VBFFILEHANDLE *handle)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->loadVbfFile(filePath, handle);
}

int closeVbfFile(VbfDownloadLib::VBFFILEHANDLE handle)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->removeVbfFile(handle);
}

int moveVbfFileUp(VbfDownloadLib::VBFFILEHANDLE handle)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->moveUpVbfFile(handle);
}

int getVbfFileInfo(VbfDownloadLib::VBFFILEHANDLE handle, VbfDownloadLib::VbfFileInfo *VbfFileInfo)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    int ret = pVbfDownLoaderManager->getVbfInfo(handle, VbfFileInfo);
    return ret;
}

int addServiceBeforeDownload(VbfDownloadLib::VBFFILEHANDLE handle, const char *name, char serviceId, char *data, uint32_t datalen, char *respectResp, uint32_t respectRespLen)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    UserDefineService userDefineService;
    userDefineService.serviceName = string(name);
    userDefineService.reqdata = vector<uint8_t>(data, data + datalen);
    userDefineService.checkedRespData = vector<uint8_t>(respectResp, respectResp + respectRespLen);
    userDefineService.serviceId = serviceId;
    return pVbfDownLoaderManager->addServiceBeforeFlush(handle, userDefineService);
}

int addServiceAfterDownload(VbfDownloadLib::VBFFILEHANDLE handle, const char *name, char serviceId, char *data, uint32_t datalen, char *respectResp, uint32_t respectRespLen)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    UserDefineService userDefineService;
    userDefineService.serviceName = string(name);
    userDefineService.reqdata = vector<uint8_t>(data, data + datalen);
    userDefineService.checkedRespData = vector<uint8_t>(respectResp, respectResp + respectRespLen);
    userDefineService.serviceId = serviceId;
    return pVbfDownLoaderManager->addServiceAfterFlush(handle, userDefineService);
}

int addServiceBeforeBlockDownload(VbfDownloadLib::VBFFILEHANDLE handle, uint16_t blockIndex, const char *name, char serviceId, char *data, uint32_t datalen, char *respectResp, uint32_t respectRespLen)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    UserDefineService userDefineService;
    userDefineService.serviceName = string(name);
    userDefineService.reqdata = vector<uint8_t>(data, data + datalen);
    userDefineService.checkedRespData = vector<uint8_t>(respectResp, respectResp + respectRespLen);
    userDefineService.serviceId = serviceId;
    return pVbfDownLoaderManager->addServiceBeforeBlock(handle, blockIndex, userDefineService);
}

int addServiceAfterBlockDownload(VbfDownloadLib::VBFFILEHANDLE handle, uint16_t blockIndex, const char *name, char serviceId, char *data, uint32_t datalen, char *respectResp, uint32_t respectRespLen)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    UserDefineService userDefineService;
    userDefineService.serviceName = string(name);
    userDefineService.reqdata = vector<uint8_t>(data, data + datalen);
    userDefineService.checkedRespData = vector<uint8_t>(respectResp, respectResp + respectRespLen);
    userDefineService.serviceId = serviceId;
    return pVbfDownLoaderManager->addServiceAfterBlock(handle, blockIndex, userDefineService);
}

int setTransParamiter(const VbfDownloadLib::DiagParamit *para)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->setTransParamiter(para);
}

int creatDownLoadIns(VbfDownloadLib::DOWNLOADINS *ins)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->createEcuInstance(ins);
}

int removeDownLoadIns(VbfDownloadLib::DOWNLOADINS ins)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->removeEcuInstance(ins);
}

int setDownLoadInsTransPort(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::TransProtocol protocol, const char *chn)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->setDownLoadInsTransPort(ins, protocol, chn);
}

int startDownLoad(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::downloadresultcb cb)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->startDownLoad(ins, cb);
}

int getDownLoadIns(VbfDownloadLib::DOWNLOADINS ins, int state, int progress)
{

}

int abortDownLoad(VbfDownloadLib::DOWNLOADINS ins)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->stopDownLoad(ins);
}
