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
    int loadVbfFile(const string &vbfPath, VbfDownloadLib::VBFFILEHANDLE* handle);
    int removeVbfFile(VbfDownloadLib::VBFFILEHANDLE handle);
    int moveUpVbfFile(VbfDownloadLib::VBFFILEHANDLE handle);

    // 文件前后自定义服务配置
    int addServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, const UserDefineService &userService);
    int clearServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle);
    int getUserServiceBeforeFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, UserDefineService *buffer, int length, int *realLength);

    int addServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, const UserDefineService &userService);
    int clearServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle);
    int getUserServiceAfterFileFlush(VbfDownloadLib::VBFFILEHANDLE handle, UserDefineService *buffer, int length, int *realLength);

    // 刷写流程前后自定义服务配置
    int addServiceAfterFlush(const UserDefineService &userService);
    int clearUserServiceAfterFlush();
    int getUserServiceAfterFlush(UserDefineService *buffer, int length, int *realLength);

    int addServiceBeforeFlush(const UserDefineService &userService);
    int clearUserServiceBeforeFlush();
    int getUserServiceBeforeFlush(UserDefineService *buffer, int length, int *realLength);

    // 获取解析的VBF信息
    int getVbfInfo(VbfDownloadLib::VBFFILEHANDLE handle, VbfDownloadLib::VbfFileInfo *vbfInfo);

    // 获取诊断层配置参数(SDK接口使用)
    int setTransParamiter(const VbfDownloadLib::DiagParamit *para);
    int getTransParameter(VbfDownloadLib::DiagParamit *para);

    // 获取诊断层配置参数(内部使用)
    static VbfDownloadLib::DiagParamitCpp getDiagnoseParameter();
    static VbfDownloadLib::UserServiceInFlush getUserServiceInFlush();
    static vector<pair<VbfDownloadLib::VBFFILEHANDLE, VbfFileToDownLoadPtr>> getLoadedFiles();

    // 创建一个ECU实例, 存储在ECU队列当中
    int createEcuInstance(VbfDownloadLib::DOWNLOADINS *handle);
    int removeEcuInstance(VbfDownloadLib::DOWNLOADINS handle);

    // 设置ECU标识
    int setEcuName(VbfDownloadLib::DOWNLOADINS handle, const string &ecuName);
    int getEcuName(VbfDownloadLib::DOWNLOADINS handle, char *ecuName, int bufferLength);

    // 设置ECU状态, 只有Enable的ECU才可以参与刷写流程
    int setEcuState(VbfDownloadLib::DOWNLOADINS handle, bool enable);
    int getEcuState(VbfDownloadLib::DOWNLOADINS handle, bool *enable);

    // 设置通讯参数(CAN/DOIP)
    int setTransportParams(VbfDownloadLib::DOWNLOADINS handle, VbfDownloadLib::TransProtocol protocol, const string &portName);
    int getTransportParams(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::TransProtocol *protocol, char *buffer, int bufferLen);

    // 诊断进程控制
    int startDownLoad(VbfDownloadLib::DOWNLOADINS ins, VbfDownloadLib::downloadresultcb cb);
    int stopDownLoad(VbfDownloadLib::DOWNLOADINS ins);

    // 对于用户刷写队列文件的校验
    int checkEraseRoutineIdValid();
    int checkCalcCrcRoutineIdValid();
    int checkActiveBooloaderRoutineIdValid();


private:
    std::shared_ptr<DebusVbfParser> m_vbfParser = nullptr;
    static vector<pair<VbfDownloadLib::VBFFILEHANDLE, VbfFileToDownLoadPtr>> m_loadedVbfInfo;
    static VbfDownloadLib::DiagParamitCpp m_diagnoseParameter;
    static vector<pair<VbfDownloadLib::DOWNLOADINS, EcuDownLoaderPtr>> m_configEcu;
    static VbfDownloadLib::UserServiceInFlush userServiceInfo;
};

extern std::shared_ptr<VbfDownLoaderManager> pVbfDownLoaderManager;

#endif // VBFDOWNLOADERMANAGER_H
