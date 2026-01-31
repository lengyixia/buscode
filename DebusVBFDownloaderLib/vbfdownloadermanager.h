#ifndef VBFDOWNLOADERMANAGER_H
#define VBFDOWNLOADERMANAGER_H

#include <memory>
#include <vector>
#include "VbfStruct.h"
#include "vbfdownloaderdefine.h"
#include "ecudownloader.h"

class DebusVbfParser;
class ActiveMessage;
using namespace std;

struct VbfFileToDownLoad
{
    string vbfPath;
    VBF vbfInfo;
    vector<UserDefineService> beforeFlush;
    vector<UserDefineService> afterFlush;
};

using EcuDownLoaderPtr = shared_ptr<EcuDownLoader>;
using VbfFileToDownLoadPtr = std::shared_ptr<VbfFileToDownLoad>;
using ActiveMessagePtr = std::shared_ptr<ActiveMessage>;

class VbfDownLoaderManager
{
public:
    VbfDownLoaderManager();
    // 加载VBF文件
    int loadVbfFile(const string &vbfPath, VbfDownloadLib::VBFFILEHANDLE* handle);
    int removeVbfFile(VbfDownloadLib::VBFFILEHANDLE handle);
    int moveUpVbfFile(VbfDownloadLib::VBFFILEHANDLE handle);
    int addServiceBeforeFlush(VbfDownloadLib::VBFFILEHANDLE handle, const UserDefineService &userService);
    int addServiceAfterFlush(VbfDownloadLib::VBFFILEHANDLE handle, const UserDefineService &userService);
    int addServiceBeforeBlock(VbfDownloadLib::VBFFILEHANDLE handle, uint16_t blockIndex, const UserDefineService &userService);
    int addServiceAfterBlock(VbfDownloadLib::VBFFILEHANDLE handle, uint16_t blockIndex, const UserDefineService &userService);
    int getVbfInfo(VbfDownloadLib::VBFFILEHANDLE handle, VbfDownloadLib::VbfFileInfo *vbfInfo);
    int setTransParamiter(const VbfDownloadLib::DiagParamit *para);
    static VbfDownloadLib::DiagParamit getDiagnoseParameter();
    static vector<pair<VbfDownloadLib::VBFFILEHANDLE, VbfFileToDownLoadPtr>> getLoadedFiles();
    int createEcuInstance(VbfDownloadLib::DOWNLOADINS *handle);
    int removeEcuInstance(VbfDownloadLib::DOWNLOADINS handle);
    int setDownLoadInsTransPort(VbfDownloadLib::DOWNLOADINS handle, VbfDownloadLib::TransProtocol protocol, const string &chnName);
    int startDownLoad(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::downloadresultcb cb);
    int stopDownLoad(VbfDownloadLib::DOWNLOADINS ins);
private:
    std::shared_ptr<DebusVbfParser> m_vbfParser = nullptr;
    static vector<pair<VbfDownloadLib::VBFFILEHANDLE, VbfFileToDownLoadPtr>> m_loadedVbfInfo;
    static VbfDownloadLib::DiagParamit m_diagnoseParameter;
    static vector<pair<VbfDownloadLib::DOWNLOADINS, EcuDownLoaderPtr>> m_configEcu;
};

extern std::shared_ptr<VbfDownLoaderManager> pVbfDownLoaderManager;

#endif // VBFDOWNLOADERMANAGER_H
