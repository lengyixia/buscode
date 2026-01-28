#ifndef VBFDOWNLOADERMANAGER_H
#define VBFDOWNLOADERMANAGER_H

#include <memory>
#include <vector>
#include "VbfStruct.h"
#include "vbfdownloaderdefine.h"

class DebusVbfParser;
using namespace std;

struct VbfFileToDownLoad
{
    string vbfPath;
    VBF vbfInfo;
    vector<UserDefineService> beforeFlush;
    vector<UserDefineService> afterFlush;
};

class VbfDownLoaderManager
{
public:
    VbfDownLoaderManager();
    // 加载VBF文件
    int loadVbfFile(const string &vbfPath, VbfDownloadLib::VBFFILEHANDLE* handle);
    int removeVbfFile(VbfDownloadLib::VBFFILEHANDLE handle);
    int addServiceBeforeFlush(VbfDownloadLib::VBFFILEHANDLE handle, const UserDefineService &userService);
    int addServiceAfterFlush(VbfDownloadLib::VBFFILEHANDLE handle, const UserDefineService &userService);

private:
    std::shared_ptr<DebusVbfParser> m_vbfParser = nullptr;
    vector<pair<VbfDownloadLib::VBFFILEHANDLE, VbfFileToDownLoad>> m_loadedVbfInfo;
};

extern std::shared_ptr<VbfDownLoaderManager> pVbfDownLoaderManager;

#endif // VBFDOWNLOADERMANAGER_H
