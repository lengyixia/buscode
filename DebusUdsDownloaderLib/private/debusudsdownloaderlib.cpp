#include "debusudsdownloaderlib.h"
#include "vbfdownloadermanager.h"
#include <memory>

int DyDownloadLibInit()
{
    if (!pVbfDownLoaderManager)
        pVbfDownLoaderManager = std::make_shared<VbfDownLoaderManager>();
    return DyUdsDownloadLib::SUCCESS;
}

int openPgmFile(const char *filePath, DyUdsDownloadLib::ProgrammingFileHandle *handle)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->loadProgramFile(filePath, handle);
}

int closePgmFile(DyUdsDownloadLib::ProgrammingFileHandle handle)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->removeProgramFile(handle);
}

int movePgmFileUp(DyUdsDownloadLib::ProgrammingFileHandle handle)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->moveUpProgramFile(handle);
}

int getPgmFileInfo(DyUdsDownloadLib::ProgrammingFileHandle handle, DyUdsDownloadLib::DownloadFileInfo *VbfFileInfo)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getVbfInfo(handle, VbfFileInfo);
}

int setTransParamiter(const DyUdsDownloadLib::DiagParamit *para)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->setTransParamiter(para);
}

int createDownloadTask(DyUdsDownloadLib::ProgrammingInstance *ins, const char *taskName)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->createEcuInstance(ins, taskName);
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

int getServiceRunBeforeThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle, DyUdsDownloadLib::UserDefinedServiceInfo *buffer, int length, int *realLength)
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

int getServiceRunAfterThisFile(DyUdsDownloadLib::ProgrammingFileHandle handle, DyUdsDownloadLib::UserDefinedServiceInfo *buffer, int length, int *realLength)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getUserServiceAfterFileFlush(handle, buffer, length, realLength);
}

int clearServiceRunAfterProgramming()
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->clearUserServiceAfterFlush();
}

int getServiceRunAfterProgramming(DyUdsDownloadLib::UserDefinedServiceInfo *buffer, int length, int *realLength)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getUserServiceAfterFlush(buffer, length, realLength);
}

int clearServiceRunBeforeProgramming()
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->clearUserServiceBeforeFlush();
}

int getServiceRunBeforeProgramming(DyUdsDownloadLib::UserDefinedServiceInfo *buffer, int length, int *realLength)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getUserServiceBeforeFlush(buffer, length, realLength);
}

int getTransParameter(DyUdsDownloadLib::DiagParamit *para)
{
    if (!pVbfDownLoaderManager) return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getTransParameter(para);
}

int getTransportParams(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::TransProtocol *protocol, char *chn, int bufferLen)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getTransportParams(ins, protocol, chn, bufferLen);
}

int startDownLoadTask(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::ProgrammingNotifyCb cb, DyUdsDownloadLib::DonwLoadProgressCB progressCb)
{
    return startDownLoadTaskCpp(ins, cb, progressCb);
}

int stopDownLoadTask(DyUdsDownloadLib::ProgrammingInstance ins)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->stopDownLoad(ins);
}

int getDownloadTaskRunState(DyUdsDownloadLib::ProgrammingInstance ins, int *state, int *err, int *progress, char *programeInfo, int programeInfoLen)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getDownloadTaskRunState(ins, state, err, progress,programeInfo,programeInfoLen);
}

int startDownLoadTaskCpp(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::ProgrammingNotifyFunc cb, DyUdsDownloadLib::DownloadProgressFunc progressCb)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->startDownLoad(ins, cb, progressCb);
}

int checkParaValidable()
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->checkParaValid();
}

int testConnect(ProgrammingInstance ins)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->testConnect(ins);
}

int setPgmFileStartAddress(ProgrammingFileHandle handle, uint32_t address)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->setPgmFileStartAddress(handle, address);
}

int DyDownloadLibExit()
{
    pVbfDownLoaderManager.reset();
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int setFilePgmPara(DyUdsDownloadLib::ProgrammingFileHandle handle, const DyUdsDownloadLib::FilePgmParamit *pgmPara)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->setFilePgmPara(handle, pgmPara);
}

int setServiceBeforeProgrammingRunSession(int session, int SecurityLevel)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    pVbfDownLoaderManager->setBPSRunSession(session, SecurityLevel);
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int setServiceAfterProgrammingRunSession(int session, int SecurityLevel)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    pVbfDownLoaderManager->setAPSRunSession(session, SecurityLevel);
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int getServiceBeforeProgrammingRunSession(int *session, int *SecurityLevel)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    auto& sess=pVbfDownLoaderManager->getBPSRunSession();
    *session=sess.session;
    *SecurityLevel=sess.SecurityLevel;
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int getServiceAfterProgrammingRunSession(int *session, int *SecurityLevel)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    auto& sess=pVbfDownLoaderManager->getAPSRunSession();
    *session=sess.session;
    *SecurityLevel=sess.SecurityLevel;
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int getDownLoadTaskRunInfo(DyUdsDownloadLib::ProgrammingInstance ins, uint64_t *timestamp, int *error, char *programeInfo, int programeInfoLen)
{
    if (!pVbfDownLoaderManager)
        return DyUdsDownloadLib::RESULT::LIB_INIT_ERROR;
    return pVbfDownLoaderManager->getDownloadTaskRunInfo(ins, timestamp, error, programeInfo,programeInfoLen);
}
