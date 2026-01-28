#include "vbfdownloadermanager.h"
#include "vbfdownloaderdefine.h"
#include "debusvbfparser.h"

VbfDownLoaderManager::VbfDownLoaderManager()
{
    m_vbfParser = std::make_shared<DebusVbfParser>();
}

int VbfDownLoaderManager::loadVbfFile(const string &vbfPath, VbfDownloadLib::VBFFILEHANDLE *handle)
{
    VbfFileToDownLoad vbfFileInfo;
    int ret = m_vbfParser->parseVbfFile(vbfPath, &vbfFileInfo.vbfInfo);
    if (ret) // 解析成功
        return VbfDownloadLib::RESULT::PARSE_VBF_ERROR;
    *handle = (uint64_t)&vbfFileInfo;
    m_loadedVbfInfo.push_back({*handle, vbfFileInfo});
    return VbfDownloadLib::RESULT::SUCCESS;
}

int VbfDownLoaderManager::removeVbfFile(VbfDownloadLib::VBFFILEHANDLE handle)
{
    for (auto it = m_loadedVbfInfo.begin(); it != m_loadedVbfInfo.end(); it++)
    {
        if (it->first == handle)
        {
            std::remove_if(it, it, true);
            return VbfDownloadLib::RESULT::SUCCESS;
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
            it->second.beforeFlush.push_back(userService);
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
            it->second.afterFlush.push_back(userService);
            return VbfDownloadLib::RESULT::SUCCESS;
        }
    }
    return VbfDownloadLib::RESULT::FIND_FILE_ERROR;
}
