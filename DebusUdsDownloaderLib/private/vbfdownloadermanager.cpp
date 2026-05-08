#include "vbfdownloadermanager.h"
#include "udsdownloaderdefine.h"
#include "debusvbfparser.h"
#include "DebusVbfParser_global.h"
#include "ecudownloader.h"
#include "Debus_Common.h"
#include "Debus_Doip.h"

#include <QByteArray>
#include <QString>
#include <iostream>

std::shared_ptr<VbfDownLoaderManager> pVbfDownLoaderManager=nullptr;
VbfDownLoaderManager::VbfDownLoaderManager()
{
    m_parser = std::make_shared<DebusVbfParser>();
    DebusLibInit();
    doIpInit();
}

VbfDownLoaderManager::~VbfDownLoaderManager()
{
    DebusLibExit();
    dopIpExit();
}

int VbfDownLoaderManager::loadProgramFile(const string &filePath, DyUdsDownloadLib::ProgrammingFileHandle *handle)
{
    VbfFileToDownLoadPtr vbfFileInfo = make_shared<VbfFileToDownLoad>();
    int ret = m_parser->parseDownloadFile(filePath, &vbfFileInfo->vbfInfo);
    if (ret) // 解析成功
        return DyUdsDownloadLib::RESULT::PARSE_VBF_ERROR;
    vbfFileInfo->vbfPath = filePath;
    *handle = (uint64_t)vbfFileInfo.get();
    m_programFileList.push_back({*handle, vbfFileInfo});
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::removeProgramFile(DyUdsDownloadLib::ProgrammingFileHandle handle)
{
    for (auto it = m_programFileList.begin(); it != m_programFileList.end(); it++)
    {
        if (it->first == handle)
        {
            m_programFileList.erase(it);
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::moveUpProgramFile(DyUdsDownloadLib::ProgrammingFileHandle handle)
{
    for (int i = 0; i < (int)m_programFileList.size(); i++)
    {
        if (m_programFileList[i].first == handle)
        {
            if (i > 0)
            {
                swap(m_programFileList[i - 1], m_programFileList[i]);
                return DyUdsDownloadLib::RESULT::SUCCESS;
            }
            return DyUdsDownloadLib::RESULT::TOP_FILE_MOVE_UP_FORBIDDEN;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::addServiceAfterFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle, const UserDefineService &userService)
{
    for (auto it = m_programFileList.begin(); it != m_programFileList.end(); it++)
    {
        if (it->first == handle)
        {
            it->second->afterFlush.push_back(userService);
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::addServiceBeforeFlush(const UserDefineService &userService)
{
    userServiceInfo.serviceBeforeFlush.push_back(userService);
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::addServiceAfterFlush(const UserDefineService &userService)
{
    userServiceInfo.serviceAfterFlush.push_back(userService);
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::clearServiceBeforeFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle)
{
    for (auto it = m_programFileList.begin(); it != m_programFileList.end(); it++)
    {
        if (it->first == handle)
        {
            it->second->beforeFlush.clear();
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::getUserServiceBeforeFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle, UserDefinedServiceInfo *buffer, int length, int *realLength)
{
    int row = 0;
    for (auto it = m_programFileList.begin(); it != m_programFileList.end(); it++)
    {
        if (it->first == handle)
        {
            if (length < (int)it->second->beforeFlush.size())
            {
                return DyUdsDownloadLib::RESULT::NOENOUGH_SPACE;
            }
            for (const auto &userService: it->second->beforeFlush)
            {
                strncpy(buffer[row].name,userService.serviceName.c_str(),32);
                buffer[row].serviceId = userService.serviceId;
                memcpy(buffer[row].reqData,userService.reqdata.data(),userService.reqdata.size());
                buffer[row].reqDataLen = userService.reqdata.size();
                memcpy(buffer[row].checkedRespData,userService.checkedRespData.data(),userService.checkedRespData.size());
                buffer[row].checkedRespDataLen = userService.checkedRespData.size();
                row++;
            }
            *realLength = it->second->beforeFlush.size();
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::clearServiceAfterFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle)
{
    for (auto it = m_programFileList.begin(); it != m_programFileList.end(); it++)
    {
        if (it->first == handle)
        {
            it->second->afterFlush.clear();
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::getUserServiceAfterFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle, DyUdsDownloadLib::UserDefinedServiceInfo *buffer, int length, int *realLength)
{
    for (auto it = m_programFileList.begin(); it != m_programFileList.end(); it++)
    {
        if (it->first == handle)
        {
            if (length < (int)it->second->afterFlush.size())
            {
                return DyUdsDownloadLib::RESULT::NOENOUGH_SPACE;
            }
            int row = 0;
            for (const auto &userService: it->second->afterFlush)
            {
                strncpy(buffer[row].name,userService.serviceName.c_str(),32);
                buffer[row].serviceId = userService.serviceId;
                memcpy(buffer[row].reqData,userService.reqdata.data(),userService.reqdata.size());
                buffer[row].reqDataLen = userService.reqdata.size();
                memcpy(buffer[row].checkedRespData,userService.checkedRespData.data(),userService.checkedRespData.size());
                buffer[row].checkedRespDataLen = userService.checkedRespData.size();
                row++;
            }
            *realLength = it->second->afterFlush.size();
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::clearUserServiceAfterFlush()
{
    userServiceInfo.serviceAfterFlush.clear();
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::getUserServiceAfterFlush(DyUdsDownloadLib::UserDefinedServiceInfo *buffer, int length, int *realLength)
{
    if (length < (int)userServiceInfo.serviceAfterFlush.size())
        return DyUdsDownloadLib::RESULT::NOENOUGH_SPACE;

    int row = 0;
    for (const auto &userService: userServiceInfo.serviceAfterFlush)
    {
        strncpy(buffer[row].name,userService.serviceName.c_str(),32);
        buffer[row].serviceId = userService.serviceId;
        memcpy(buffer[row].reqData,userService.reqdata.data(),userService.reqdata.size());
        buffer[row].reqDataLen = userService.reqdata.size();
        memcpy(buffer[row].checkedRespData,userService.checkedRespData.data(),userService.checkedRespData.size());
        buffer[row].checkedRespDataLen = userService.checkedRespData.size();
        row ++;
    }
    *realLength = userServiceInfo.serviceAfterFlush.size();
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::clearUserServiceBeforeFlush()
{
    userServiceInfo.serviceBeforeFlush.clear();
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::getUserServiceBeforeFlush(DyUdsDownloadLib::UserDefinedServiceInfo *buffer, int length, int *realLength)
{
    if (length < (int)userServiceInfo.serviceBeforeFlush.size())
        return DyUdsDownloadLib::RESULT::NOENOUGH_SPACE;
    int row = 0;
    for (const auto &userService: userServiceInfo.serviceBeforeFlush)
    {
        strncpy(buffer[row].name,userService.serviceName.c_str(),32);
        buffer[row].serviceId = userService.serviceId;
        memcpy(buffer[row].reqData,userService.reqdata.data(),userService.reqdata.size());
        buffer[row].reqDataLen = userService.reqdata.size();
        memcpy(buffer[row].checkedRespData,userService.checkedRespData.data(),userService.checkedRespData.size());
        buffer[row].checkedRespDataLen = userService.checkedRespData.size();
        row ++;
    }
    *realLength = userServiceInfo.serviceBeforeFlush.size();
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::addServiceBeforeFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle, const UserDefineService &userService)
{
    for (auto it = m_programFileList.begin(); it != m_programFileList.end(); it++)
    {
        if (it->first == handle)
        {
            it->second->beforeFlush.push_back(userService);
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::getVbfInfo(DyUdsDownloadLib::ProgrammingFileHandle handle, DyUdsDownloadLib::DownloadFileInfo *vbfInfo)
{
    for (auto it = m_programFileList.begin(); it != m_programFileList.end(); it++)
    {
        if (it->first == handle)
        {
            vbfInfo->filePath = it->second->vbfPath.data();
            vbfInfo->programFileInfo = it->second->vbfInfo;
            vbfInfo->afterFlush = it->second->afterFlush.data();
            vbfInfo->sizeAfterFlush = it->second->afterFlush.size();
            vbfInfo->beforeFlush = it->second->beforeFlush.data();
            vbfInfo->sizeBeforeFlush = it->second->beforeFlush.size();
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::setTransParamiter(const DyUdsDownloadLib::DiagParamit *para)
{
    m_diagnoseParameter.transPara = para->transPara;
    m_diagnoseParameter.unlockParameter.unlockLevel = para->unlockParameter.unlockLevel;
    m_diagnoseParameter.unlockParameter.userKey = vector<char>(para->unlockParameter.userKey, para->unlockParameter.userKey+ para->unlockParameter.userKeyLength);
    m_diagnoseParameter.unlockParameter.delayAfterSession = para->unlockParameter.delayAfterSession;
    m_diagnoseParameter.unlockParameter.calKeyFromDll = para->unlockParameter.calKeyFromDll;
    m_diagnoseParameter.unlockParameter.calcKeyDllPath = string(para->unlockParameter.calcKeyDllPath);
    m_diagnoseParameter.unlockParameter.calcKeyVariant = string(para->unlockParameter.calcKeyVariant);
    m_diagnoseParameter.unlockParameter.calcOption = string(para->unlockParameter.calcKeyIOption);
    m_diagnoseParameter.routingIdDef = para->routingIdDef;
    m_diagnoseParameter.enableTesterPresent = para->enableTesterPresent;
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::getTransParameter(DyUdsDownloadLib::DiagParamit *para)
{
    para->transPara = m_diagnoseParameter.transPara;
    para->routingIdDef = m_diagnoseParameter.routingIdDef;
    para->enableTesterPresent = m_diagnoseParameter.enableTesterPresent;
    memcpy(para->unlockParameter.userKey,m_diagnoseParameter.unlockParameter.userKey.data(),m_diagnoseParameter.unlockParameter.userKey.size());
    para->unlockParameter.userKeyLength = m_diagnoseParameter.unlockParameter.userKey.size();
    para->unlockParameter.delayAfterSession=m_diagnoseParameter.unlockParameter.delayAfterSession;
    para->unlockParameter.calKeyFromDll = m_diagnoseParameter.unlockParameter.calKeyFromDll;
    para->unlockParameter.unlockLevel = m_diagnoseParameter.unlockParameter.unlockLevel;
    strncpy(para->unlockParameter.calcKeyDllPath, m_diagnoseParameter.unlockParameter.calcKeyDllPath.c_str(),128);
    strncpy(para->unlockParameter.calcKeyVariant,m_diagnoseParameter.unlockParameter.calcKeyVariant.c_str(),64);
    strncpy(para->unlockParameter.calcKeyIOption,m_diagnoseParameter.unlockParameter.calcOption.c_str(),64);
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

const DiagParamitCpp &VbfDownLoaderManager::getDiagnoseParameter()
{
    return m_diagnoseParameter;
}

const UserServiceInFlush &VbfDownLoaderManager::getUserServiceInFlush()
{
    return userServiceInfo;
}

const vector<pair<ProgrammingFileHandle, VbfFileToDownLoadPtr> > &VbfDownLoaderManager::getLoadedFiles()
{
    return m_programFileList;
}

int VbfDownLoaderManager::createEcuInstance(DyUdsDownloadLib::ProgrammingInstance *handle, const string &name)
{
    EcuDownLoaderPtr ecuPtr = make_shared<EcuDownLoader>(name);
    *handle = (uint64_t)ecuPtr.get();
    m_configEcu.push_back({*handle, ecuPtr});
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::removeEcuInstance(DyUdsDownloadLib::ProgrammingInstance handle)
{
    for (auto it = m_configEcu.begin(); it != m_configEcu.end(); it++)
    {
        if (it->first == handle)
        {
            if(it->second->getRunState()==PROGRAMMING)
                return DOWNLOAD_ISRUNNING;

            m_configEcu.erase(it);
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_ECU_ERROR;
}

int VbfDownLoaderManager::setTransportParams(DyUdsDownloadLib::ProgrammingInstance handle, DyUdsDownloadLib::TransProtocol protocol, const string &portName)
{
    if(portName.empty())
        return PORT_NAME_INVALID;
    for (auto &ecuInstance: m_configEcu)
    {
        if (ecuInstance.first == handle)
        {
            ecuInstance.second->setDownLoadInsTransPort(protocol, portName);
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_ECU_ERROR;
}

int VbfDownLoaderManager::startDownLoad(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::ProgrammingNotifyFunc cb, DyUdsDownloadLib::DownloadProgressFunc progressCb)
{
    if(m_programFileList.empty())
        return NO_FILE_TO_BE_DOWNLOAD;

    EcuDownLoaderPtr insPtr(nullptr);
    for (auto &ecuInstance: m_configEcu)
    {
        if (ecuInstance.first == ins)
        {
            insPtr=ecuInstance.second;
            break;;
        }
    }
    if(!insPtr)
        return DyUdsDownloadLib::RESULT::FIND_ECU_ERROR;

    for (auto &ecuInstance: m_configEcu)
    {
        if (ecuInstance.first == ins)
            continue;
        if(ecuInstance.second->getUsedChnName()==insPtr->getWillUseChnName())
            return PORT_MULTI_USED;
    }

    for (const auto &configEcu: m_configEcu)
    {
        if (configEcu.first == ins)
        {
            return configEcu.second->startDownloader(cb, progressCb);
        }

    }
    return DyUdsDownloadLib::RESULT::FIND_ECU_ERROR;
}

int VbfDownLoaderManager::stopDownLoad(DyUdsDownloadLib::ProgrammingInstance ins)
{
    for (const auto &configEcu: m_configEcu)
    {
        if (configEcu.first == ins)
        {
            configEcu.second->stopDownloader();
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_ECU_ERROR;
}

int VbfDownLoaderManager::checkParaValid() const
{
    int ret=checkEraseRoutineIdValid();
    if(ret)
        return ret;
    ret=checkActiveBooloaderRoutineIdValid();
    if(ret)
        return ret;
    return checkCalcCrcRoutineIdValid();

}

int VbfDownLoaderManager::checkEraseRoutineIdValid() const
{
    for (auto it = m_programFileList.begin(); it != m_programFileList.end(); it++)
    {
        if (!it->second->vbfInfo.eraseBlocks.empty())
        {
            if (m_diagnoseParameter.routingIdDef.eraseFlashId.id < 0)
                return DyUdsDownloadLib::RESULT::EREASE_ROUTINEID_INVALID;
        }
    }
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::checkCalcCrcRoutineIdValid() const
{
    return m_diagnoseParameter.routingIdDef.checkCrcId.id >= 0? DyUdsDownloadLib::RESULT::SUCCESS: DyUdsDownloadLib::RESULT::CRC_ROUTINEID_INVALID;
}

int VbfDownLoaderManager::checkActiveBooloaderRoutineIdValid() const
{
    for (auto it = m_programFileList.begin(); it != m_programFileList.end(); it++)
    {
        if (it->second->vbfInfo.callAddr > 0)
        {
            if(m_diagnoseParameter.routingIdDef.activeSecBootloaderId.id<0)
                return DyUdsDownloadLib::RESULT::ACTIVE_BOOTLOADER_ROUTINEID_INVALID;
        }
    }
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::getDownloadTaskRunState(DyUdsDownloadLib::ProgrammingInstance ins, int *state, int *err, int *progress, char *info, int InfoLen)
{
    for (auto it = m_configEcu.begin(); it != m_configEcu.end(); it++)
    {
        if (it->first == ins)
        {
            it->second->getRunState(*state,*err,*progress,info,InfoLen);
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_ECU_ERROR;
}

int VbfDownLoaderManager::getDownloadTaskRunInfo(ProgrammingInstance ins, uint64_t *timestamp, int *error, char *programeInfo, int programeInfoLen)
{
    for (auto it = m_configEcu.begin(); it != m_configEcu.end(); it++)
    {
        if (it->first == ins)
        {
            return it->second->readOneRunInfo(timestamp,error,programeInfo,programeInfoLen);
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_ECU_ERROR;
}

int VbfDownLoaderManager::testConnect(ProgrammingInstance ins)
{
    for (auto it = m_configEcu.begin(); it != m_configEcu.end(); it++)
    {
        if (it->first == ins)
        {
            return it->second->testConnect();
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_ECU_ERROR;
}

int VbfDownLoaderManager::setPgmFileStartAddress(ProgrammingFileHandle handle, uint32_t address)
{
    for (auto it = m_programFileList.begin(); it != m_programFileList.end(); it++)
    {
        if (it->first == handle)
        {
            it->second->vbfInfo.dataBlocks[0].startAddress = address;
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::setFilePgmPara(ProgrammingFileHandle handle, const FilePgmParamit *para)
{
    for (auto it = m_programFileList.begin(); it != m_programFileList.end(); it++)
    {
        if (it->first == handle)
        {
            it->second->delayBeforeFlash = para->delayBeforeFlash;
            it->second->needReEnterProgramSession = para->needReEnterProSession;
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_FILE_ERROR;
}

void VbfDownLoaderManager::setBPSRunSession(int s, int SecurityLevel)
{
    BPSSessionInfo.session=s;
    BPSSessionInfo.SecurityLevel=SecurityLevel;
}

void VbfDownLoaderManager::setAPSRunSession(int s, int SecurityLevel)
{
    APSSessionInfo.session=s;
    APSSessionInfo.SecurityLevel=SecurityLevel;
}

int VbfDownLoaderManager::getTransportParams(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::TransProtocol *protocol, char *buffer, int bufferLen)
{
    for (const auto &configEcu: m_configEcu)
    {
        if (configEcu.first == ins)
        {
            string ecuName = configEcu.second->getUsedChnName();
            if (bufferLen < (int)ecuName.size()+1)
            {
                return DyUdsDownloadLib::RESULT::NOENOUGH_SPACE;
            }
            *protocol = configEcu.second->getUsedProtocol();
            strncpy(buffer, ecuName.data(),bufferLen);
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_ECU_ERROR;
}

