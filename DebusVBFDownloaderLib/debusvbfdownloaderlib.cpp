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
    int ret = pVbfDownLoaderManager->getVbfInfo(handle, VbfFileInfo);
    return ret;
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

int setEcuName(VbfDownloadLib::DOWNLOADINS ins, const char *ecuName)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->setEcuName(ins, ecuName);
}

int getEcuName(VbfDownloadLib::DOWNLOADINS ins, char *ecuName, int bufferLength)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getEcuName(ins, ecuName, bufferLength);
}

int setEnableEcu(VbfDownloadLib::DOWNLOADINS ins, bool enable)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->setEnableEcu(ins, enable);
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

int getEcuEnable(VbfDownloadLib::DOWNLOADINS ins, bool *enable)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getEcuEnable(ins, enable);
}

int getDownLoadInsTransPort(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::TransProtocol *protocol, char *chn, int bufferLen)
{
    if (!pVbfDownLoaderManager) return VbfDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getDownLoadInsTransPort(ins, protocol, chn, bufferLen);
}
