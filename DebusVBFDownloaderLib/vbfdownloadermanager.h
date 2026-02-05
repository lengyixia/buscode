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

    // 操作VBF文件队列
    int loadVbfFile(const string &vbfPath, DyUdsDownloadLib::ProgrammingFileHandle* handle);
    int removeVbfFile(DyUdsDownloadLib::ProgrammingFileHandle handle);
    int moveUpVbfFile(DyUdsDownloadLib::ProgrammingFileHandle handle);

    // 文件前后自定义服务配置
    int addServiceBeforeFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle, const UserDefineService &userService);
    int clearServiceBeforeFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle);
    int getUserServiceBeforeFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle, UserDefineService *buffer, int length, int *realLength);

    int addServiceAfterFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle, const UserDefineService &userService);
    int clearServiceAfterFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle);
    int getUserServiceAfterFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle, UserDefineService *buffer, int length, int *realLength);

    // 刷写流程前后自定义服务配置
    int addServiceAfterFlush(const UserDefineService &userService);
    int clearUserServiceAfterFlush();
    int getUserServiceAfterFlush(UserDefineService *buffer, int length, int *realLength);

    int addServiceBeforeFlush(const UserDefineService &userService);
    int clearUserServiceBeforeFlush();
    int getUserServiceBeforeFlush(UserDefineService *buffer, int length, int *realLength);

    // 获取解析的VBF信息
    int getVbfInfo(DyUdsDownloadLib::ProgrammingFileHandle handle, DyUdsDownloadLib::VbfFileInfo *vbfInfo);

    // 获取诊断层配置参数(SDK接口使用)
    int setTransParamiter(const DyUdsDownloadLib::DiagParamit *para);
    int getTransParameter(DyUdsDownloadLib::DiagParamit *para);

    // 获取诊断层配置参数(内部使用)
    static DyUdsDownloadLib::DiagParamitCpp getDiagnoseParameter();
    static DyUdsDownloadLib::UserServiceInFlush getUserServiceInFlush();
    static vector<pair<DyUdsDownloadLib::ProgrammingFileHandle, VbfFileToDownLoadPtr>> getLoadedFiles();

    // 创建一个ECU实例, 存储在ECU队列当中
    int createEcuInstance(DyUdsDownloadLib::ProgrammingInstance *handle, const string &name);
    int removeEcuInstance(DyUdsDownloadLib::ProgrammingInstance handle);

    // 设置通讯参数(CAN/DOIP)
    int setTransportParams(DyUdsDownloadLib::ProgrammingInstance handle, DyUdsDownloadLib::TransProtocol protocol, const string &portName);
    int getTransportParams(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::TransProtocol *protocol, char *buffer, int bufferLen);

    int startDownLoad(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::ProgrammingNotifyFunc cb, DyUdsDownloadLib::DownloadProgressFunc progressCb);
    int stopDownLoad(DyUdsDownloadLib::ProgrammingInstance ins);

    // 对于用户刷写队列文件的校验
    static int checkEraseRoutineIdValid();
    static int checkCalcCrcRoutineIdValid();
    static int checkActiveBooloaderRoutineIdValid();

    int getDownloadTaskRunState(DyUdsDownloadLib::ProgrammingInstance ins, int *state, int *err, int *progress);

private:
    std::shared_ptr<DebusVbfParser> m_vbfParser = nullptr;
    static vector<pair<DyUdsDownloadLib::ProgrammingFileHandle, VbfFileToDownLoadPtr>> m_loadedVbfInfo;
    static DyUdsDownloadLib::DiagParamitCpp m_diagnoseParameter;
    static vector<pair<DyUdsDownloadLib::ProgrammingInstance, EcuDownLoaderPtr>> m_configEcu;
    static DyUdsDownloadLib::UserServiceInFlush userServiceInfo;

};

extern std::shared_ptr<VbfDownLoaderManager> pVbfDownLoaderManager;

#endif // VBFDOWNLOADERMANAGER_H
