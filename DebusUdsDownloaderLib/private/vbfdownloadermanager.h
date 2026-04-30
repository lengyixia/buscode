#ifndef VBFDOWNLOADERMANAGER_H
#define VBFDOWNLOADERMANAGER_H

#include <memory>
#include <vector>
#include "VbfStruct.h"
#include "udsdownloaderdefine.h"
#include "ecudownloader.h"
#include <mutex>

class DebusVbfParser;
using namespace std;

struct VbfFileToDownLoad
{
    string vbfPath;
    FileInfo vbfInfo;
    vector<UserDefineService> beforeFlush;
    vector<UserDefineService> afterFlush;
    int delayBeforeFlash=100;
    bool needReEnterProgramSession=false;
};

using EcuDownLoaderPtr = shared_ptr<EcuDownLoader>;
using VbfFileToDownLoadPtr = std::shared_ptr<VbfFileToDownLoad>;

struct SessionInfo{
    int session = 0x01;
    int SecurityLevel=0x0;
};

class VbfDownLoaderManager
{
public:
    VbfDownLoaderManager();
    ~VbfDownLoaderManager();
    // 操作刷写文件队列
    int loadProgramFile(const string &filePath, DyUdsDownloadLib::ProgrammingFileHandle* handle);
    int removeProgramFile(DyUdsDownloadLib::ProgrammingFileHandle handle);
    int moveUpProgramFile(DyUdsDownloadLib::ProgrammingFileHandle handle);

    // 文件前后自定义服务配置
    int addServiceBeforeFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle, const UserDefineService &userService);
    int clearServiceBeforeFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle);
    int getUserServiceBeforeFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle, UserDefinedServiceInfo *buffer, int length, int *realLength);

    int addServiceAfterFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle, const UserDefineService &userService);
    int clearServiceAfterFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle);
    int getUserServiceAfterFileFlush(DyUdsDownloadLib::ProgrammingFileHandle handle, UserDefinedServiceInfo *buffer, int length, int *realLength);

    // 刷写流程前后自定义服务配置
    int addServiceAfterFlush(const UserDefineService &userService);
    int clearUserServiceAfterFlush();
    int getUserServiceAfterFlush(UserDefinedServiceInfo *buffer, int length, int *realLength);

    int addServiceBeforeFlush(const UserDefineService &userService);
    int clearUserServiceBeforeFlush();
    int getUserServiceBeforeFlush(UserDefinedServiceInfo *buffer, int length, int *realLength);

    // 获取解析的VBF信息
    int getVbfInfo(DyUdsDownloadLib::ProgrammingFileHandle handle, DyUdsDownloadLib::DownloadFileInfo *vbfInfo);

    // 获取诊断层配置参数(SDK接口使用)
    int setTransParamiter(const DyUdsDownloadLib::DiagParamit *para);
    int getTransParameter(DyUdsDownloadLib::DiagParamit *para);

    // 获取诊断层配置参数(内部使用)
    const DyUdsDownloadLib::DiagParamitCpp& getDiagnoseParameter();
    const DyUdsDownloadLib::UserServiceInFlush& getUserServiceInFlush();
    const vector<pair<DyUdsDownloadLib::ProgrammingFileHandle, VbfFileToDownLoadPtr>>& getLoadedFiles();

    // 创建一个ECU实例, 存储在ECU队列当中
    int createEcuInstance(DyUdsDownloadLib::ProgrammingInstance *handle, const string &name);
    int removeEcuInstance(DyUdsDownloadLib::ProgrammingInstance handle);

    // 设置通讯参数(CAN/DOIP)
    int setTransportParams(DyUdsDownloadLib::ProgrammingInstance handle, DyUdsDownloadLib::TransProtocol protocol, const string &portName);
    int getTransportParams(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::TransProtocol *protocol, char *buffer, int bufferLen);

    int startDownLoad(DyUdsDownloadLib::ProgrammingInstance ins, DyUdsDownloadLib::ProgrammingNotifyFunc cb, DyUdsDownloadLib::DownloadProgressFunc progressCb);
    int stopDownLoad(DyUdsDownloadLib::ProgrammingInstance ins);

    // 对于用户刷写队列文件的校验

    int checkParaValid()const;

    int getDownloadTaskRunState(DyUdsDownloadLib::ProgrammingInstance ins, int *state, int *err, int *progress,char* info,int InfoLen);
    int getDownloadTaskRunInfo(DyUdsDownloadLib::ProgrammingInstance ins,
                               uint64_t* timestamp,
                               int* error,
                               char* programeInfo,
                               int programeInfoLen);

    int testConnect(DyUdsDownloadLib::ProgrammingInstance ins);

    int setPgmFileStartAddress(ProgrammingFileHandle handle, uint32_t address);
    int setFilePgmPara(ProgrammingFileHandle handle, const FilePgmParamit* para);
    void setBPSRunSession(int s,int SecurityLevel);
    void setAPSRunSession(int s,int SecurityLevel);
    const SessionInfo& getBPSRunSession()const{return BPSSessionInfo;}
    const SessionInfo& getAPSRunSession()const{return APSSessionInfo;}
private:
    std::shared_ptr<DebusVbfParser> m_parser = nullptr;
    vector<pair<DyUdsDownloadLib::ProgrammingFileHandle, VbfFileToDownLoadPtr>> m_programFileList;
    DyUdsDownloadLib::DiagParamitCpp m_diagnoseParameter;
    vector<pair<DyUdsDownloadLib::ProgrammingInstance, EcuDownLoaderPtr>> m_configEcu;
    DyUdsDownloadLib::UserServiceInFlush userServiceInfo;
    int checkEraseRoutineIdValid()const;
    int checkCalcCrcRoutineIdValid()const;
    int checkActiveBooloaderRoutineIdValid()const;

    SessionInfo BPSSessionInfo; //编程前服务运行的会话
    SessionInfo APSSessionInfo; //编程后服务运行的会话

};
extern std::shared_ptr<VbfDownLoaderManager> pVbfDownLoaderManager;

#endif // VBFDOWNLOADERMANAGER_H
