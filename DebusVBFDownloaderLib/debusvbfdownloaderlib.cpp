#include "debusvbfdownloaderlib.h"

#include "debusvbfparser.h"
#include "vbfdownloadermanager.h"
std::shared_ptr<VbfDownLoaderManager> pVbfDownLoaderManager=nullptr;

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
    return pVbfDownLoaderManager->getVbfInfo(handle, VbfFileInfo);
}

int setTransParamiter(const VbfDownloadLib::DiagParamit *para)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->setTransParamiter(para);
}

int createDownloadTask(VbfDownloadLib::DOWNLOADINS *ins)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->createEcuInstance(ins);
}

int destoryDownloadTask(VbfDownloadLib::DOWNLOADINS ins)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->removeEcuInstance(ins);
}

int setTransportParams(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::TransProtocol protocol, const char *chn)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->setTransportParams(ins, protocol, chn);
}

int addUserServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    UserDefineService userDefineService;
    userDefineService.serviceName = string(name);
    userDefineService.reqdata = vector<char>(data, data + dataLen);
    userDefineService.checkedRespData = vector<char>(respectResp, respectResp + respectRespLen);
    userDefineService.serviceId = serviceId;
    return pVbfDownLoaderManager->addServiceBeforeFileFlush(handle, userDefineService);
}

int addUserServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    UserDefineService userDefineService;
    userDefineService.serviceName = string(name);
    userDefineService.reqdata = vector<char>(data, data + dataLen);
    userDefineService.checkedRespData = vector<char>(respectResp, respectResp + respectRespLen);
    userDefineService.serviceId = serviceId;
    return pVbfDownLoaderManager->addServiceAfterFileFlush(handle, userDefineService);
}

int addUserServiceBeforeFlush(const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    UserDefineService userDefineService;
    userDefineService.serviceName = string(name);
    userDefineService.reqdata = vector<char>(data, data + dataLen);
    userDefineService.checkedRespData = vector<char>(respectResp, respectResp + respectRespLen);
    userDefineService.serviceId = serviceId;
    return pVbfDownLoaderManager->addServiceBeforeFlush(userDefineService);
}

int addUserServiceAfterFlush(const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    UserDefineService userDefineService;
    userDefineService.serviceName = string(name);
    userDefineService.reqdata = vector<char>(data, data + dataLen);
    userDefineService.checkedRespData = vector<char>(respectResp, respectResp + respectRespLen);
    userDefineService.serviceId = serviceId;
    return pVbfDownLoaderManager->addServiceAfterFlush(userDefineService);
}

int getUserServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, UserDefineService *buffer, int length, int *realLength)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getUserServiceBeforeFileFlush(handle, buffer, length, realLength);
}

int clearUserServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->clearServiceBeforeFileFlush(handle);
}

int clearUserServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->clearServiceAfterFileFlush(handle);
}

int getUserServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, UserDefineService *buffer, int length, int *realLength)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getUserServiceAfterFileFlush(handle, buffer, length, realLength);
}

int clearUserServiceAfterFlush()
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->clearUserServiceAfterFlush();
}

int getUserServiceAfterFlush(UserDefineService *buffer, int length, int *realLength)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getUserServiceAfterFlush(buffer, length, realLength);
}

int clearUserServiceBeforeFlush()
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->clearUserServiceBeforeFlush();
}

int getUserServiceBeforeFlush(UserDefineService *buffer, int length, int *realLength)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getUserServiceBeforeFlush(buffer, length, realLength);
}

int getTransParameter(VbfDownloadLib::DiagParamit *para)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getTransParameter(para);
}

int checkEraseRoutineIdValid()
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->checkEraseRoutineIdValid();
}

int checkCalcCrcRoutineIdValid()
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->checkCalcCrcRoutineIdValid();
}

int checkActiveBooloaderRoutineIdValid()
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->checkActiveBooloaderRoutineIdValid();
}

int getTransportParams(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::TransProtocol *protocol, char *chn, int bufferLen)
{
    if (!pVbfDownLoaderManager)
        return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getTransportParams(ins, protocol, chn, bufferLen);
}

int setDownloadTaskName(VbfDownloadLib::DOWNLOADINS ins, const char *ecuName)
{
    if (!pVbfDownLoaderManager)
        return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->setEcuName(ins, ecuName);
}

int setDownloadTaskEnable(VbfDownloadLib::DOWNLOADINS ins, bool enable)
{
    if (!pVbfDownLoaderManager)
        return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->setEcuState(ins, enable);
}

int getDownloadTaskEnable(VbfDownloadLib::DOWNLOADINS ins, bool *enable)
{
    if (!pVbfDownLoaderManager)
        return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getEcuState(ins, enable);
}

int getDownloadTaskName(VbfDownloadLib::DOWNLOADINS ins, char *ecuName, int bufferLength)
{
    if (!pVbfDownLoaderManager)
        return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getEcuName(ins, ecuName, bufferLength);
}

int setDownloadTaskDebugOutput(VbfDownloadLib::debugoutputcb cb)
{

}

int startDownLoadTask(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::downloadresultcb cb)
{
    if (!pVbfDownLoaderManager)
        return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->startDownLoad(ins, cb);
}

int getDownloadTaskRunState(VbfDownloadLib::DOWNLOADINS ins, int state, int progress)
{

}

int stopDownLoadTask(VbfDownloadLib::DOWNLOADINS ins)
{
    if (!pVbfDownLoaderManager)
        return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->stopDownLoad(ins);
}
