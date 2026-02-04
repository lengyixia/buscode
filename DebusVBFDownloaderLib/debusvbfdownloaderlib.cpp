#include "debusvbfdownloaderlib.h"

#include "debusvbfparser.h"
#include "vbfdownloadermanager.h"
std::shared_ptr<VbfDownLoaderManager> pVbfDownLoaderManager=nullptr;

int vbfDownloadLibInit()
{
    pVbfDownLoaderManager = std::make_shared<VbfDownLoaderManager>();
    return DyUdsDownloadLib::SUCCESS;
}

int openPgmFile(const char *filePath, DyUdsDownloadLib::ProgrammingFileHandle *handle)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->loadVbfFile(filePath, handle);
}

int closePgmFile(DyUdsDownloadLib::ProgrammingFileHandle handle)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->removeVbfFile(handle);
}

int movePgmFileUp(DyUdsDownloadLib::ProgrammingFileHandle handle)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->moveUpVbfFile(handle);
}

int getPgmFileInfo(DyUdsDownloadLib::ProgrammingFileHandle handle, DyUdsDownloadLib::VbfFileInfo *VbfFileInfo)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getVbfInfo(handle, VbfFileInfo);
}

int setTransParamiter(const DyUdsDownloadLib::DiagParamit *para)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->setTransParamiter(para);
}

int createDownloadTask(DyUdsDownloadLib::ProgrammingInstance *ins)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->createEcuInstance(ins);
}

int destoryDownloadTask(DyUdsDownloadLib::ProgrammingInstance ins)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->removeEcuInstance(ins);
}

int setTransportParams(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::TransProtocol protocol, const char *chn)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->setTransportParams(ins, protocol, chn);
}

int addServiceRunBeforeThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle, const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    UserDefineService userDefineService;
    userDefineService.serviceName = string(name);
    userDefineService.reqdata = vector<char>(data, data + dataLen);
    userDefineService.checkedRespData = vector<char>(respectResp, respectResp + respectRespLen);
    userDefineService.serviceId = serviceId;
    return pVbfDownLoaderManager->addServiceBeforeFileFlush(handle, userDefineService);
}

int addServiceRunAfterThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle, const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    UserDefineService userDefineService;
    userDefineService.serviceName = string(name);
    userDefineService.reqdata = vector<char>(data, data + dataLen);
    userDefineService.checkedRespData = vector<char>(respectResp, respectResp + respectRespLen);
    userDefineService.serviceId = serviceId;
    return pVbfDownLoaderManager->addServiceAfterFileFlush(handle, userDefineService);
}

int addServiceRunBeforeProgramming(const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    UserDefineService userDefineService;
    userDefineService.serviceName = string(name);
    userDefineService.reqdata = vector<char>(data, data + dataLen);
    userDefineService.checkedRespData = vector<char>(respectResp, respectResp + respectRespLen);
    userDefineService.serviceId = serviceId;
    return pVbfDownLoaderManager->addServiceBeforeFlush(userDefineService);
}

int addServiceRunAfterProgramming(const char *name, char serviceId, char *data, uint32_t dataLen, char *respectResp, uint32_t respectRespLen)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    UserDefineService userDefineService;
    userDefineService.serviceName = string(name);
    userDefineService.reqdata = vector<char>(data, data + dataLen);
    userDefineService.checkedRespData = vector<char>(respectResp, respectResp + respectRespLen);
    userDefineService.serviceId = serviceId;
    return pVbfDownLoaderManager->addServiceAfterFlush(userDefineService);
}

int getServiceRunBeforeThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle, UserDefineService *buffer, int length, int *realLength)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getUserServiceBeforeFileFlush(handle, buffer, length, realLength);
}

int clearServiceRunBeforeThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->clearServiceBeforeFileFlush(handle);
}

int clearServiceRunAfterThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->clearServiceAfterFileFlush(handle);
}

int getServiceRunAfterThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle, UserDefineService *buffer, int length, int *realLength)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getUserServiceAfterFileFlush(handle, buffer, length, realLength);
}

int clearServiceRunAfterProgramming()
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->clearUserServiceAfterFlush();
}

int getServiceRunAfterProgramming(UserDefineService *buffer, int length, int *realLength)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getUserServiceAfterFlush(buffer, length, realLength);
}

int clearServiceRunBeforeProgramming()
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->clearUserServiceBeforeFlush();
}

int getServiceRunBeforeProgramming(UserDefineService *buffer, int length, int *realLength)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getUserServiceBeforeFlush(buffer, length, realLength);
}

int getTransParameter(DyUdsDownloadLib::DiagParamit *para)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getTransParameter(para);
}

int checkEraseRoutineIdValid()
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->checkEraseRoutineIdValid();
}

int checkCalcCrcRoutineIdValid()
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->checkCalcCrcRoutineIdValid();
}

int checkActiveBooloaderRoutineIdValid()
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->checkActiveBooloaderRoutineIdValid();
}

int getTransportParams(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::TransProtocol *protocol, char *chn, int bufferLen)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getTransportParams(ins, protocol, chn, bufferLen);
}

int setDownloadTaskName(DyUdsDownloadLib::ProgrammingInstance ins, const char *ecuName)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->setEcuName(ins, ecuName);
}

int setDownloadTaskEnable(DyUdsDownloadLib::ProgrammingInstance ins, bool enable)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->setEcuState(ins, enable);
}

int getDownloadTaskEnable(DyUdsDownloadLib::ProgrammingInstance ins, bool *enable)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getEcuState(ins, enable);
}

int getDownloadTaskName(DyUdsDownloadLib::ProgrammingInstance ins, char *ecuName, int bufferLength)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getEcuName(ins, ecuName, bufferLength);
}

int setDownloadTaskDebugOutput(DyUdsDownloadLib::debugoutputcb cb)
{

}

int startDownLoadTask(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::downloadresultcb cb)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->startDownLoad(ins, cb);
}

int getDownloadTaskRunState(DyUdsDownloadLib::ProgrammingInstance ins, int state, int progress)
{

}

int stopDownLoadTask(DyUdsDownloadLib::ProgrammingInstance ins)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->stopDownLoad(ins);
}
