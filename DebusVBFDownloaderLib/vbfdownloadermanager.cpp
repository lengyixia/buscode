#include "vbfdownloadermanager.h"
#include "vbfdownloaderdefine.h"
#include "debusvbfparser.h"
#include "DebusVbfParser_global.h"
#include "ecudownloader.h"

vector<pair<VbfDownloadLib::VBFFILEHANDLE, VbfFileToDownLoadPtr>> VbfDownLoaderManager::m_loadedVbfInfo;
VbfDownloadLib::DiagParamit VbfDownLoaderManager::m_diagnoseParameter;
vector<pair<VbfDownloadLib::DOWNLOADINS, EcuDownLoaderPtr>> VbfDownLoaderManager::m_configEcu;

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

int VbfDownLoaderManager::addServiceBeforeFlush(VbfDownloadLib::VBFFILEHANDLE handle, const UserDefineService &userService)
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

int VbfDownLoaderManager::addServiceAfterFlush(VbfDownloadLib::VBFFILEHANDLE handle, const UserDefineService &userService)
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

int VbfDownLoaderManager::addServiceBeforeBlock(VbfDownloadLib::VBFFILEHANDLE handle, uint16_t blockIndex, const UserDefineService &userService)
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (it->first == handle)
        {
            if (((int)it->second->vbfInfo.dataBlocks.size() - 1) < blockIndex)
            {
                return VbfDownloadLib::RESULT::BLOCKINDEX_OUTOF_RANGE;
            }
            it->second->vbfInfo.dataBlocks[blockIndex].ServiceBeforeDownload.push_back(userService);
            return VbfDownloadLib::RESULT::SUCCESS;
        }
    }
    return VbfDownloadLib::RESULT::FIND_FILE_ERROR;
}

int VbfDownLoaderManager::addServiceAfterBlock(VbfDownloadLib::VBFFILEHANDLE handle, uint16_t blockIndex, const UserDefineService &userService)
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (it->first == handle)
        {
            if (((int)it->second->vbfInfo.dataBlocks.size() - 1) < blockIndex)
            {
                return VbfDownloadLib::RESULT::BLOCKINDEX_OUTOF_RANGE;
            }
            it->second->vbfInfo.dataBlocks[blockIndex].ServiceAfterDownload.push_back(userService);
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

VbfDownloadLib::DiagParamit VbfDownLoaderManager::getDiagnoseParameter()
{
    return m_diagnoseParameter;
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

