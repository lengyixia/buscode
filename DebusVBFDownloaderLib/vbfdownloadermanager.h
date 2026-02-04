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
    int loadVbfFile(const string &vbfPath, DyUdsDownloadLib::VBFFILEHANDLE* handle);
    int removeVbfFile(DyUdsDownloadLib::VBFFILEHANDLE handle);
    int moveUpVbfFile(DyUdsDownloadLib::VBFFILEHANDLE handle);

    // 文件前后自定义服务配置
    int addServiceBeforeFileFlush(DyUdsDownloadLib::VBFFILEHANDLE handle, const UserDefineService &userService);
    int clearServiceBeforeFileFlush(DyUdsDownloadLib::VBFFILEHANDLE handle);
    int getUserServiceBeforeFileFlush(DyUdsDownloadLib::VBFFILEHANDLE handle, UserDefineService *buffer, int length, int *realLength);

    int addServiceAfterFileFlush(DyUdsDownloadLib::VBFFILEHANDLE handle, const UserDefineService &userService);
    int clearServiceAfterFileFlush(DyUdsDownloadLib::VBFFILEHANDLE handle);
    int getUserServiceAfterFileFlush(DyUdsDownloadLib::VBFFILEHANDLE handle, UserDefineService *buffer, int length, int *realLength);

    // 刷写流程前后自定义服务配置
    int addServiceAfterFlush(const UserDefineService &userService);
    int clearUserServiceAfterFlush();
    int getUserServiceAfterFlush(UserDefineService *buffer, int length, int *realLength);

    int addServiceBeforeFlush(const UserDefineService &userService);
    int clearUserServiceBeforeFlush();
    int getUserServiceBeforeFlush(UserDefineService *buffer, int length, int *realLength);

    // 获取解析的VBF信息
    int getVbfInfo(DyUdsDownloadLib::VBFFILEHANDLE handle, DyUdsDownloadLib::VbfFileInfo *vbfInfo);

    // 获取诊断层配置参数(SDK接口使用)
    int setTransParamiter(const DyUdsDownloadLib::DiagParamit *para);
    int getTransParameter(DyUdsDownloadLib::DiagParamit *para);

    // 获取诊断层配置参数(内部使用)
    static DyUdsDownloadLib::DiagParamitCpp getDiagnoseParameter();
    static DyUdsDownloadLib::UserServiceInFlush getUserServiceInFlush();
    static vector<pair<DyUdsDownloadLib::VBFFILEHANDLE, VbfFileToDownLoadPtr>> getLoadedFiles();

    // 创建一个ECU实例, 存储在ECU队列当中
    int createEcuInstance(DyUdsDownloadLib::DOWNLOADINS *handle);
    int removeEcuInstance(DyUdsDownloadLib::DOWNLOADINS handle);

    // 设置ECU标识
    int setEcuName(DyUdsDownloadLib::DOWNLOADINS handle, const string &ecuName);
    int getEcuName(DyUdsDownloadLib::DOWNLOADINS handle, char *ecuName, int bufferLength);

    // 设置ECU状态, 只有Enable的ECU才可以参与刷写流程
    int setEcuState(DyUdsDownloadLib::DOWNLOADINS handle, bool enable);
    int getEcuState(DyUdsDownloadLib::DOWNLOADINS handle, bool *enable);

    // 设置通讯参数(CAN/DOIP)
    int setTransportParams(DyUdsDownloadLib::DOWNLOADINS handle, DyUdsDownloadLib::TransProtocol protocol, const string &portName);
    int getTransportParams(DyUdsDownloadLib::DOWNLOADINS ins, DyUdsDownloadLib::TransProtocol *protocol, char *buffer, int bufferLen);

    // 诊断进程控制
    int startDownLoad(DyUdsDownloadLib::DOWNLOADINS ins, DyUdsDownloadLib::downloadresultcb cb);
    int stopDownLoad(DyUdsDownloadLib::DOWNLOADINS ins);

    // 对于用户刷写队列文件的校验
    int checkEraseRoutineIdValid();
    int checkCalcCrcRoutineIdValid();
    int checkActiveBooloaderRoutineIdValid();


private:
    std::shared_ptr<DebusVbfParser> m_vbfParser = nullptr;
    static vector<pair<DyUdsDownloadLib::VBFFILEHANDLE, VbfFileToDownLoadPtr>> m_loadedVbfInfo;
    static DyUdsDownloadLib::DiagParamitCpp m_diagnoseParameter;
    static vector<pair<DyUdsDownloadLib::DOWNLOADINS, EcuDownLoaderPtr>> m_configEcu;
    static DyUdsDownloadLib::UserServiceInFlush userServiceInfo;
};

extern std::shared_ptr<VbfDownLoaderManager> pVbfDownLoaderManager;

#endif // VBFDOWNLOADERMANAGER_H
