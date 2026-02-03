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

    int addServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, const UserDefineService &userService);
    int clearServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle);
    int getUserServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, UserDefineService *buffer, int length, int *realLength);

    int addServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, const UserDefineService &userService);
    int clearServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle);
    int getUserServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, UserDefineService *buffer, int length, int *realLength);


    int addServiceAfterFlush(const UserDefineService &userService);
    int clearUserServiceAfterFlush();
    int getUserServiceAfterFlush(UserDefineService *buffer, int length, int *realLength);

    int addServiceBeforeFlush(const UserDefineService &userService);
    int clearUserServiceBeforeFlush();
    int getUserServiceBeforeFlush(UserDefineService *buffer, int length, int *realLength);

    int getVbfInfo(VbfDownloadLib::VBFFILEHANDLE handle, VbfDownloadLib::VbfFileInfo *vbfInfo);
    int setTransParamiter(const VbfDownloadLib::DiagParamit *para);
    int getTransParameter(VbfDownloadLib::DiagParamit *para);

    static VbfDownloadLib::DiagParamitCpp getDiagnoseParameter();
    static VbfDownloadLib::UserServiceInFlush getUserServiceInFlush();
    static vector<pair<VbfDownloadLib::VBFFILEHANDLE, VbfFileToDownLoadPtr>> getLoadedFiles();
    int createEcuInstance(VbfDownloadLib::DOWNLOADINS *handle);
    int removeEcuInstance(VbfDownloadLib::DOWNLOADINS handle);
    int setEcuName(VbfDownloadLib::DOWNLOADINS handle, const string &ecuName);
    int getEcuName(VbfDownloadLib::DOWNLOADINS handle, char *ecuName, int bufferLength);
    int setEnableEcu(VbfDownloadLib::DOWNLOADINS handle, bool enable);
    int setDownLoadInsTransPort(VbfDownloadLib::DOWNLOADINS handle, VbfDownloadLib::TransProtocol protocol, const string &chnName);
    int startDownLoad(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::downloadresultcb cb);
    int stopDownLoad(VbfDownloadLib::DOWNLOADINS ins);
    int checkEraseRoutineIdValid();
    int checkCalcCrcRoutineIdValid();
    int checkActiveBooloaderRoutineIdValid();
    int getEcuEnable(VbfDownloadLib::DOWNLOADINS handle, bool *enable);
    int getDownLoadInsTransPort(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::TransProtocol *protocol, char *chn, int bufferLen);

private:
    std::shared_ptr<DebusVbfParser> m_vbfParser = nullptr;
    static vector<pair<VbfDownloadLib::VBFFILEHANDLE, VbfFileToDownLoadPtr>> m_loadedVbfInfo;
    static VbfDownloadLib::DiagParamitCpp m_diagnoseParameter;
    static vector<pair<VbfDownloadLib::DOWNLOADINS, EcuDownLoaderPtr>> m_configEcu;
    static VbfDownloadLib::UserServiceInFlush userServiceInfo;
};

extern std::shared_ptr<VbfDownLoaderManager> pVbfDownLoaderManager;

#endif // VBFDOWNLOADERMANAGER_H
