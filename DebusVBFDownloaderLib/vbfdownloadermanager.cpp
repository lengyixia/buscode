#include "vbfdownloadermanager.h"
#include "vbfdownloaderdefine.h"
#include "debusvbfparser.h"
#include "DebusVbfParser_global.h"
#include "ecudownloader.h"

vector<pair<DyUdsDownloadLib::VBFFILEHANDLE, VbfFileToDownLoadPtr>> VbfDownLoaderManager::m_loadedVbfInfo;
DyUdsDownloadLib::DiagParamitCpp VbfDownLoaderManager::m_diagnoseParameter;
vector<pair<DyUdsDownloadLib::DOWNLOADINS, EcuDownLoaderPtr>> VbfDownLoaderManager::m_configEcu;
DyUdsDownloadLib::UserServiceInFlush VbfDownLoaderManager::userServiceInfo;

VbfDownLoaderManager::VbfDownLoaderManager()
{
    m_vbfParser = std::make_shared<DebusVbfParser>();
}

int VbfDownLoaderManager::loadVbfFile(const string &vbfPath, DyUdsDownloadLib::VBFFILEHANDLE *handle)
{
    VbfFileToDownLoadPtr vbfFileInfo = make_shared<VbfFileToDownLoad>();
    int ret = m_vbfParser->parseVbfFile(vbfPath, &vbfFileInfo->vbfInfo);
    if (ret) // 解析成功
        return DyUdsDownloadLib::RESULT::PARSE_VBF_ERROR;
    *handle = (uint64_t)vbfFileInfo.get();
    m_loadedVbfInfo.push_back({*handle, vbfFileInfo});
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::removeVbfFile(DyUdsDownloadLib::VBFFILEHANDLE handle)
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (it->first == handle)
        {
            m_loadedVbfInfo.erase(it);
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::moveUpVbfFile(DyUdsDownloadLib::VBFFILEHANDLE handle)
{
    for (int i = 0; i < (int)m_loadedVbfInfo.size(); i++)
    {
        if (m_loadedVbfInfo[i].first == handle)
        {
            if (i > 0)
            {
                swap(m_loadedVbfInfo[i - 1], m_loadedVbfInfo[i]);
                return DyUdsDownloadLib::RESULT::SUCCESS;
            }
            return DyUdsDownloadLib::RESULT::TOP_FILE_MOVE_UP_FORBIDDEN;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::addServiceAfterFileFlush(DyUdsDownloadLib::VBFFILEHANDLE handle, const UserDefineService &userService)
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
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

int VbfDownLoaderManager::clearServiceBeforeFileFlush(DyUdsDownloadLib::VBFFILEHANDLE handle)
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (it->first == handle)
        {
            it->second->beforeFlush.clear();
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::getUserServiceBeforeFileFlush(DyUdsDownloadLib::VBFFILEHANDLE handle, UserDefineService *buffer, int length, int *realLength)
{
    int row = 0;
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (it->first == handle)
        {
            if (length < (int)it->second->beforeFlush.size())
            {
                return DyUdsDownloadLib::RESULT::NOENOUGH_SPACE;
            }
            for (const auto &userService: it->second->beforeFlush)
            {
                buffer[row].serviceName = userService.serviceName;
                buffer[row].serviceId = userService.serviceId;
                buffer[row].reqdata = userService.reqdata;
                buffer[row].checkedRespData = userService.checkedRespData;
                row++;
            }
            *realLength = it->second->beforeFlush.size();
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::clearServiceAfterFileFlush(DyUdsDownloadLib::VBFFILEHANDLE handle)
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (it->first == handle)
        {
            it->second->afterFlush.clear();
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::getUserServiceAfterFileFlush(DyUdsDownloadLib::VBFFILEHANDLE handle, UserDefineService *buffer, int length, int *realLength)
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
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
                buffer[row].serviceName = userService.serviceName;
                buffer[row].serviceId = userService.serviceId;
                buffer[row].reqdata = userService.reqdata;
                buffer[row].checkedRespData = userService.checkedRespData;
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

int VbfDownLoaderManager::getUserServiceAfterFlush(UserDefineService *buffer, int length, int *realLength)
{
    if (length < (int)userServiceInfo.serviceAfterFlush.size())
        return DyUdsDownloadLib::RESULT::NOENOUGH_SPACE;

    int row = 0;
    for (const auto &userService: userServiceInfo.serviceAfterFlush)
    {
        buffer[row].serviceName = userService.serviceName;
        buffer[row].serviceId = userService.serviceId;
        buffer[row].reqdata = userService.reqdata;
        buffer[row].checkedRespData = userService.checkedRespData;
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

int VbfDownLoaderManager::getUserServiceBeforeFlush(UserDefineService *buffer, int length, int *realLength)
{
    if (length < (int)userServiceInfo.serviceBeforeFlush.size())
        return DyUdsDownloadLib::RESULT::NOENOUGH_SPACE;
    int row = 0;
    for (const auto &userService: userServiceInfo.serviceBeforeFlush)
    {
        buffer[row].serviceName = userService.serviceName;
        buffer[row].serviceId = userService.serviceId;
        buffer[row].reqdata = userService.reqdata;
        buffer[row].checkedRespData = userService.checkedRespData;
        row ++;
    }
    *realLength = userServiceInfo.serviceBeforeFlush.size();
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::addServiceBeforeFileFlush(DyUdsDownloadLib::VBFFILEHANDLE handle, const UserDefineService &userService)
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (it->first == handle)
        {
            it->second->beforeFlush.push_back(userService);
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::getVbfInfo(DyUdsDownloadLib::VBFFILEHANDLE handle, DyUdsDownloadLib::VbfFileInfo *vbfInfo)
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (it->first == handle)
        {
            vbfInfo->vbfPath = it->second->vbfPath.data();
            vbfInfo->vbfInfo = it->second->vbfInfo;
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
    m_diagnoseParameter.protocol = para->protocol;
    m_diagnoseParameter.unlockParameter.unlockLevel = para->unlockParameter.unlockLevel;
    m_diagnoseParameter.unlockParameter.userKey = vector<char>(para->unlockParameter.userKey, para->unlockParameter.userKey+ para->unlockParameter.userKeyLength);
    m_diagnoseParameter.unlockParameter.calKeyFromDll = para->unlockParameter.calKeyFromDll;
    m_diagnoseParameter.unlockParameter.calcKeyDllPath = para->unlockParameter.calcKeyDllPath;
    m_diagnoseParameter.unlockParameter.calcKeyVariant = para->unlockParameter.calcKeyVariant;
    m_diagnoseParameter.routingIdDef = para->routingIdDef;
    m_diagnoseParameter.enableTesterPresent = para->enableTesterPresent;
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::getTransParameter(DyUdsDownloadLib::DiagParamit *para)
{
    para->transPara = m_diagnoseParameter.transPara;
    para->routingIdDef = m_diagnoseParameter.routingIdDef;
    para->enableTesterPresent = m_diagnoseParameter.enableTesterPresent;
    if (m_diagnoseParameter.unlockParameter.userKey.size())
    {
        para->unlockParameter.userKey = m_diagnoseParameter.unlockParameter.userKey.data();
        para->unlockParameter.userKeyLength = m_diagnoseParameter.unlockParameter.userKey.size();
    }
    else
    {
        para->unlockParameter.userKey = nullptr;
        para->unlockParameter.userKeyLength = 0;
    }

    para->unlockParameter.calKeyFromDll = m_diagnoseParameter.unlockParameter.calKeyFromDll;
    para->unlockParameter.unlockLevel = m_diagnoseParameter.unlockParameter.unlockLevel;
    if (!m_diagnoseParameter.unlockParameter.calcKeyDllPath.empty())
        para->unlockParameter.calcKeyDllPath = m_diagnoseParameter.unlockParameter.calcKeyDllPath.data();
    else
        para->unlockParameter.calcKeyDllPath = nullptr;
    if (m_diagnoseParameter.unlockParameter.calcKeyVariant.size())
    {
        para->unlockParameter.calcKeyVariant = m_diagnoseParameter.unlockParameter.calcKeyVariant.data();
    }
    else
    {
        para->unlockParameter.calcKeyVariant = nullptr;
    }
        return DyUdsDownloadLib::RESULT::SUCCESS;
}

DyUdsDownloadLib::DiagParamitCpp VbfDownLoaderManager::getDiagnoseParameter()
{
    return m_diagnoseParameter;
}

DyUdsDownloadLib::UserServiceInFlush VbfDownLoaderManager::getUserServiceInFlush()
{
    return userServiceInfo;
}

vector<pair<DyUdsDownloadLib::VBFFILEHANDLE, VbfFileToDownLoadPtr> > VbfDownLoaderManager::getLoadedFiles()
{
    return m_loadedVbfInfo;
}

int VbfDownLoaderManager::createEcuInstance(DyUdsDownloadLib::DOWNLOADINS *handle)
{
    EcuDownLoaderPtr ecuPtr = make_shared<EcuDownLoader>();
    *handle = (uint64_t)ecuPtr.get();
    m_configEcu.push_back({*handle, ecuPtr});
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::removeEcuInstance(DyUdsDownloadLib::DOWNLOADINS handle)
{
    for (auto it = m_configEcu.begin(); it != m_configEcu.end(); it++)
    {
        if (it->first == handle)
            return DyUdsDownloadLib::RESULT::SUCCESS;
    }
    return DyUdsDownloadLib::RESULT::FIND_ECU_ERROR;
}

int VbfDownLoaderManager::setEcuName(DyUdsDownloadLib::DOWNLOADINS handle, const string &ecuName)
{
    for (auto it = m_configEcu.begin(); it != m_configEcu.end(); it++)
    {
        if (it->first == handle)
        {
            it->second->setEcuName(ecuName);
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_ECU_ERROR;
}

int VbfDownLoaderManager::getEcuName(DyUdsDownloadLib::DOWNLOADINS handle, char *ecuName, int bufferLength)
{
    for (auto it = m_configEcu.begin(); it != m_configEcu.end(); it++)
    {
        if (it->first == handle)
        {
            string ecuStr = it->second->getEcuName();
            if (ecuStr.size() > bufferLength)
                return DyUdsDownloadLib::RESULT::NOENOUGH_SPACE;
            memcpy(ecuName, ecuStr.data(), ecuStr.size());
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_ECU_ERROR;
}

int VbfDownLoaderManager::setEcuState(DyUdsDownloadLib::DOWNLOADINS handle, bool enable)
{
    for (auto it = m_configEcu.begin(); it != m_configEcu.end(); it++)
    {
        if (it->first == handle)
        {
            it->second->enableEcu(enable);
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_ECU_ERROR;
}

int VbfDownLoaderManager::setTransportParams(DyUdsDownloadLib::DOWNLOADINS handle, DyUdsDownloadLib::TransProtocol protocol, const string &portName)
{
    m_diagnoseParameter.protocol = protocol;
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

int VbfDownLoaderManager::startDownLoad(DyUdsDownloadLib::DOWNLOADINS ins, DyUdsDownloadLib::downloadresultcb cb)
{
    for (const auto &configEcu: m_configEcu)
    {
        if (configEcu.first == ins)
        {
            configEcu.second->startDownloader(cb);
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }

    }
    return DyUdsDownloadLib::RESULT::FIND_ECU_ERROR;
}

int VbfDownLoaderManager::stopDownLoad(DyUdsDownloadLib::DOWNLOADINS ins)
{
    for (const auto &configEcu: m_configEcu)
    {
        if (configEcu.first == ins)
        {
            configEcu.second->stopDownloader();
        }
        return DyUdsDownloadLib::RESULT::SUCCESS;
    }
    return DyUdsDownloadLib::RESULT::FIND_ECU_ERROR;
}

int VbfDownLoaderManager::checkEraseRoutineIdValid()
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (!it->second->vbfInfo.eraseBlocks.empty())
        {
            if (m_diagnoseParameter.routingIdDef.eraseFlashId.id < 0)
                return DyUdsDownloadLib::RESULT::ROUTINEID_INVALID;
        }
    }
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::checkCalcCrcRoutineIdValid()
{
    return m_diagnoseParameter.routingIdDef.checkCrcId.id >= 0? DyUdsDownloadLib::RESULT::SUCCESS: DyUdsDownloadLib::RESULT::ROUTINEID_INVALID;
}

int VbfDownLoaderManager::checkActiveBooloaderRoutineIdValid()
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (it->second->vbfInfo.callAddr > 0)
        {
            if(m_diagnoseParameter.routingIdDef.activeSecBootloaderId.id<0)
                return DyUdsDownloadLib::RESULT::ROUTINEID_INVALID;
        }
    }
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::getEcuState(DyUdsDownloadLib::DOWNLOADINS handle, bool *enable)
{
    for (const auto &configEcu: m_configEcu)
    {
        if (configEcu.first == handle)
        {
            *enable = configEcu.second->isEnable();
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }

    }
    return DyUdsDownloadLib::RESULT::FIND_ECU_ERROR;
}

int VbfDownLoaderManager::getTransportParams(DyUdsDownloadLib::DOWNLOADINS ins, DyUdsDownloadLib::TransProtocol *protocol, char *buffer, int bufferLen)
{
    for (const auto &configEcu: m_configEcu)
    {
        if (configEcu.first == ins)
        {
            string ecuName = configEcu.second->getEcuName();
            if (bufferLen < ecuName.size())
            {
                return DyUdsDownloadLib::RESULT::NOENOUGH_SPACE;
            }
            *protocol = configEcu.second->getUsedProtocol();
            memcpy(buffer, ecuName.data(), ecuName.size());
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
    }
    return DyUdsDownloadLib::RESULT::FIND_ECU_ERROR;
}

