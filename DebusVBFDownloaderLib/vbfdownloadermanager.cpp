#include "vbfdownloadermanager.h"
#include "vbfdownloaderdefine.h"
#include "debusvbfparser.h"
#include "DebusVbfParser_global.h"
#include "ecudownloader.h"

vector<pair<VbfDownloadLib::VBFFILEHANDLE, VbfFileToDownLoadPtr>> VbfDownLoaderManager::m_loadedVbfInfo;
VbfDownloadLib::DiagParamit VbfDownLoaderManager::m_diagnoseParameter;
vector<pair<VbfDownloadLib::DOWNLOADINS, EcuDownLoaderPtr>> VbfDownLoaderManager::m_configEcu;
VbfDownloadLib::UserServiceInFlush VbfDownLoaderManager::userServiceInfo;

VbfDownLoaderManager::VbfDownLoaderManager()
{
    m_vbfParser = std::make_shared<DebusVbfParser>();
}

int VbfDownLoaderManager::loadVbfFile(const string &vbfPath, VbfDownloadLib::VBFFILEHANDLE *handle)
{
    VbfFileToDownLoadPtr vbfFileInfo = make_shared<VbfFileToDownLoad>();
    int ret = m_vbfParser->parseVbfFile(vbfPath, &vbfFileInfo->vbfInfo);
    if (ret) // 解析成功
        return VbfDownloadLib::RESULT::PARSE_VBF_ERROR;
    *handle = (uint64_t)vbfFileInfo.get();
    m_loadedVbfInfo.push_back({*handle, vbfFileInfo});
    return VbfDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::removeVbfFile(VbfDownloadLib::VBFFILEHANDLE handle)
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (it->first == handle)
        {
            m_loadedVbfInfo.erase(it);
            return VbfDownloadLib::RESULT::SUCCESS;
        }
    }
    return VbfDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::moveUpVbfFile(VbfDownloadLib::VBFFILEHANDLE handle)
{
    for (int i = 0; i < (int)m_loadedVbfInfo.size(); i++)
    {
        if (m_loadedVbfInfo[i].first == handle)
        {
            if (i > 0)
            {
                swap(m_loadedVbfInfo[i - 1], m_loadedVbfInfo[i]);
                return VbfDownloadLib::RESULT::SUCCESS;
            }
            return VbfDownloadLib::RESULT::TOP_FILE_MOVE_UP_FORBIDDEN;
        }
    }
    return VbfDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::addServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, const UserDefineService &userService)
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (it->first == handle)
        {
            it->second->beforeFlush.push_back(userService);
            return VbfDownloadLib::RESULT::SUCCESS;
        }
    }
    return VbfDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::addServiceBeforeFlush(const UserDefineService &userService)
{
    userServiceInfo.serviceBeforeFlush.push_back(userService);
    return VbfDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::addServiceAfterFlush(const UserDefineService &userService)
{
    userServiceInfo.serviceAfterFlush.push_back(userService);
    return VbfDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::clearServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle)
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (it->first == handle)
        {
            it->second->beforeFlush.clear();
            return VbfDownloadLib::RESULT::SUCCESS;
        }
    }
    return VbfDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::getUserServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, UserDefineService *buffer, int length, int *realLength)
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (it->first == handle)
        {
            if (length < (int)it->second->beforeFlush.size())
            {
                return VbfDownloadLib::RESULT::NOENOUGH_SPACE;
            }
            memcpy(buffer, it->second->beforeFlush.data(), it->second->beforeFlush.size());
            *realLength = it->second->beforeFlush.size();
            return VbfDownloadLib::RESULT::SUCCESS;
        }
    }
    return VbfDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::clearServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle)
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (it->first == handle)
        {
            it->second->afterFlush.clear();
            return VbfDownloadLib::RESULT::SUCCESS;
        }
    }
    return VbfDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::getUserServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, UserDefineService *buffer, int length, int *realLength)
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (it->first == handle)
        {
            if (length < (int)it->second->afterFlush.size())
            {
                return VbfDownloadLib::RESULT::NOENOUGH_SPACE;
            }
            memcpy(buffer, it->second->afterFlush.data(), it->second->afterFlush.size());
            *realLength = it->second->afterFlush.size();
            return VbfDownloadLib::RESULT::SUCCESS;
        }
    }
    return VbfDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::clearUserServiceAfterFlush()
{
    userServiceInfo.serviceAfterFlush.clear();
    return VbfDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::getUserServiceAfterFlush(UserDefineService *buffer, int length, int *realLength)
{
    if (length < (int)userServiceInfo.serviceAfterFlush.size())
        return VbfDownloadLib::RESULT::NOENOUGH_SPACE;
    memcpy(buffer, userServiceInfo.serviceAfterFlush.data(), userServiceInfo.serviceAfterFlush.size());
    return VbfDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::clearUserServiceBeforeFlush()
{
    userServiceInfo.serviceBeforeFlush.clear();
    return VbfDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::getUserServiceBeforeFlush(UserDefineService *buffer, int length, int *realLength)
{
    if (length < (int)userServiceInfo.serviceBeforeFlush.size())
        return VbfDownloadLib::RESULT::NOENOUGH_SPACE;
    memcpy(buffer, userServiceInfo.serviceBeforeFlush.data(), userServiceInfo.serviceBeforeFlush.size());
    return VbfDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::addServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, const UserDefineService &userService)
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (it->first == handle)
        {
            it->second->afterFlush.push_back(userService);
            return VbfDownloadLib::RESULT::SUCCESS;
        }
    }
    return VbfDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::getVbfInfo(VbfDownloadLib::VBFFILEHANDLE handle, VbfDownloadLib::VbfFileInfo *vbfInfo)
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
            return VbfDownloadLib::RESULT::SUCCESS;
        }
    }
    return VbfDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::setTransParamiter(const VbfDownloadLib::DiagParamit *para)
{
    m_diagnoseParameter = *para;
    return VbfDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::getTransParameter(VbfDownloadLib::DiagParamit *para)
{
    *para = m_diagnoseParameter;
    return VbfDownloadLib::RESULT::SUCCESS;
}

VbfDownloadLib::DiagParamit VbfDownLoaderManager::getDiagnoseParameter()
{
    return m_diagnoseParameter;
}

VbfDownloadLib::UserServiceInFlush VbfDownLoaderManager::getUserServiceInFlush()
{
    return userServiceInfo;
}

vector<pair<VbfDownloadLib::VBFFILEHANDLE, VbfFileToDownLoadPtr> > VbfDownLoaderManager::getLoadedFiles()
{
    return m_loadedVbfInfo;
}

int VbfDownLoaderManager::createEcuInstance(VbfDownloadLib::DOWNLOADINS *handle)
{
    EcuDownLoaderPtr ecuPtr = make_shared<EcuDownLoader>();
    *handle = (uint64_t)ecuPtr.get();
    m_configEcu.push_back({*handle, ecuPtr});
    return VbfDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::removeEcuInstance(VbfDownloadLib::DOWNLOADINS handle)
{
    for (auto it = m_configEcu.begin(); it != m_configEcu.end(); it++)
    {
        if (it->first == handle)
            return VbfDownloadLib::RESULT::SUCCESS;
    }
    return VbfDownloadLib::RESULT::FIND_ECU_ERROR;
}

int VbfDownLoaderManager::setDownLoadInsTransPort(VbfDownloadLib::DOWNLOADINS handle, VbfDownloadLib::TransProtocol protocol, const string &chnName)
{
    m_diagnoseParameter.transPara.protocol = protocol;
    for (auto &ecuInstance: m_configEcu)
    {
        if (ecuInstance.first == handle)
        {
            ecuInstance.second->setEcuName(chnName);
            return VbfDownloadLib::RESULT::SUCCESS;
        }
    }
    return VbfDownloadLib::RESULT::FIND_ECU_ERROR;
}

int VbfDownLoaderManager::startDownLoad(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::downloadresultcb cb)
{
    for (const auto &configEcu: m_configEcu)
    {
        if (configEcu.first == ins)
        {
            configEcu.second->startDownloader(cb);
        }
        return VbfDownloadLib::RESULT::SUCCESS;
    }
    return VbfDownloadLib::RESULT::FIND_ECU_ERROR;
}

int VbfDownLoaderManager::stopDownLoad(VbfDownloadLib::DOWNLOADINS ins)
{
    for (const auto &configEcu: m_configEcu)
    {
        if (configEcu.first == ins)
        {
            configEcu.second->stopDownloader();
        }
        return VbfDownloadLib::RESULT::SUCCESS;
    }
    return VbfDownloadLib::RESULT::FIND_ECU_ERROR;
}

