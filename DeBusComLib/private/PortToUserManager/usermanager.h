#ifndef USERMANAGER_H
#define USERMANAGER_H

#include "portbasic.h"
#include "Debus_Types.h"
#include "GlobalDefine.h"
#include <functional>
#include <memory>
#include "listensendport.h"
#include <shared_mutex>
#include <TimerCpp/timerCallback.h>

#if defined(WIN32)
#include <windows.h>
typedef HMODULE  MODULE_HANDLE;
typedef DWORD LDERRCODE;
#endif

#if defined(__linux__)
typedef void *  MODULE_HANDLE;
typedef char* LDERRCODE;
#endif

#define MAX_HANDLE_NUM 16
typedef std::shared_ptr<ListenSendPort> ListenAndSendPort;
typedef std::shared_ptr<PortBasic> OnlyListenPort;
typedef std::shared_ptr<uByteArray> SMessage;

typedef std::function<bool(const std::string&,TxDataArray&)> GlobalResponseFunction;
//User manager
//用户数据管理：主要管理该客户端连接下位机哪些端口
using namespace std;
namespace DeBusDevice {
struct tagCalSeedInfo;
struct tagCalKeyResult;

struct DbMngInterface{
    typedef int(*DBLoadDatabase)(const char*,c_uint8_t,DatabaseFileHandle* h);
    DBLoadDatabase dbLoadDatabase=nullptr;

    typedef int(*DBUnLoadDatabase)(DatabaseFileHandle h);
    DBUnLoadDatabase dbUnloadDatabase=nullptr;

    typedef int(*DBGetDatabaseEcuList)(DatabaseFileHandle, char *, c_uint16_t );
    DBGetDatabaseEcuList dbGetDatabaseEcuList=nullptr;

    typedef int(*DBGetFilePtr)(DatabaseFileHandle, PDatabase*,int*);
    DBGetFilePtr dbGetFilePtr=nullptr;

    typedef int(*DBSetSignalRawValueInDb)(DatabaseFileHandle, const char*,const char*,c_int64_t );
    DBSetSignalRawValueInDb dbSetSignalRawValueInDb=nullptr;

    typedef int(*DBSetSignalPhyValueInDb)(DatabaseFileHandle, const char*,const char*,double phyNalue );
    DBSetSignalPhyValueInDb dbSetSignalPhyValueInDb=nullptr;

    typedef int(*DBGetSignalRawValueInDb)(DatabaseFileHandle, const char*,const char *signalName, c_uint64_t *rawValue );
    DBGetSignalRawValueInDb dbGetSignalRawValueInDb=nullptr;

    typedef int(*DBGetSignalPhyValueInDb)(DatabaseFileHandle, const char*,const char *signalName, double *rawValue );
    DBGetSignalPhyValueInDb dbGetSignalPhyValueInDb=nullptr;

    typedef int(*DBCalcSignalPhyValueFromRaw)(DatabaseFileHandle, const char *frameName, const char *signalName, const char *rawData, c_uint16_t dataLen, double *phyValue);
    DBCalcSignalPhyValueFromRaw dbCalcSignalPhyValueFromRaw=nullptr;

    typedef int(*DBCalcSignalRawValueFromRaw)(DatabaseFileHandle, const char *frameName, const char *signalName, const char *rawData, c_uint16_t dataLen, c_uint64_t *rawValue);
    DBCalcSignalRawValueFromRaw dbCalcSignalRawValueFromRaw=nullptr;

    typedef int(*DBSetSignalPhyValueToFrameRaw)(DatabaseFileHandle, uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue);
    DBSetSignalPhyValueToFrameRaw dbSetSignalPhyValueToFrameRaw=nullptr;

    typedef int(*DBSetSignalRawValueToFrameRaw)(DatabaseFileHandle, uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, c_uint64_t rawValue);
    DBSetSignalRawValueToFrameRaw dbSetSignalRawValueToFrameRaw=nullptr;

    typedef int(*DBGetAllSignalNames)(DatabaseFileHandle, char msgsName[][120], int *number);
    DBGetAllSignalNames dbGetAllSignalNames=nullptr;

    typedef int(*DBGetAllFrameNamesInEcu)(DatabaseFileHandle, const char *ecuName, char msgsName[][120], int *number,bool);
    DBGetAllFrameNamesInEcu dbGetAllFrameNamesInEcu=nullptr;

    typedef int(*DBGetAllFrameNamesInDb)(DatabaseFileHandle, char msgsName[][120], int *number);
    DBGetAllFrameNamesInDb dbGetAllFrameNamesInDb=nullptr;

    typedef int(*DBGetSignalsInFrame)(DatabaseFileHandle, const char *frameName, char signalNames[][120], int *number);
    DBGetSignalsInFrame dbGetSignalsInFrame=nullptr;

    typedef int(*DBMakeMsgByName)(DatabaseFileHandle, const char *frameName, MessageID&, uByteArray&);
    DBMakeMsgByName dbMakeMsgByName=nullptr;

    typedef int(*DBcalcMsgNameById)(DatabaseFileHandle, int,const MessageID&, string&);
    DBcalcMsgNameById calcMsgNameById=nullptr;
};

class UserManager
{
public:
    UserManager();
    ~UserManager();
    void init();
    typedef std::pair<DeBusProtocol_T,ListenAndSendPort> ProPortl;
    ProPortl getOpendPort(const std::string& portName);
    int sendMessage(const std::string& port, DeBusProtocol_T p, TxDataMessage* message, bool isDiagnose,uint32_t diagnoseWaitTime=1000);//向某个端口发送数据
    int sendDiagnoseMessageWaitResp(const std::string& port,
                                    DeBusProtocol_T p,
                                    TxDataMessage* message,
                                    uint32_t sendRequestTime,
                                    bool needResp,
                                    uint32_t linSend3DDelay,
                                    uByteArray& resp,
                                    c_uint8_t &recvNRC78,
                                    uint32_t recvRespTime,
                                    uint32_t recvRespTimeIfNRC78
                                    );//向某个端口发送数据
    int readMessage(const std::string& port, DeBusProtocol_T p, RxDataMessage* message, c_uint32_t *realread, int maxtime);
    int readMessage(const std::string& port, DeBusProtocol_T p, PRxMsgVec& vec, c_uint32_t* realread, int maxtime);
    int readMessageBlocked(const std::string& port, DeBusProtocol_T p, RxDataMessage* message, c_uint32_t *realread, int maxtime);
    int readMessageBlocked(const std::string& port, DeBusProtocol_T p, PRxMsgVec& vec, c_uint32_t* realread, int maxtime);
    int readOneDiagnoseMessage(const std::string& port, uByteArray& message, int maxtime);

    //发送端口配置数据
    int sendChnSetCommand(const std::string& port, DeBusProtocol_T p, const uByteArray& command, bool isDiagnose);
    int sendChnSetCommandWaitAnswer(const std::string& devName, DeBusProtocol_T p, const uByteArray& command, bool isDiagnose, uByteArray& answer, uint32_t maxwaittime);

    //发送设备全局配置数据
    int sendDevSettingCommand(const string& key, const uByteArray &command);
    int sendDevSettingCommandWaitAnswer(const std::string &key, const uByteArray& command, uByteArray& answer, uint32_t maxwaittime);

    void messageFromDev(SMessage);

    int OpenPort(const std::string& port, uint16_t buffernum);
    int ClosePort(const std::string& port);
    int setEnablePolling(const std::string& port, DeBusProtocol_T p, bool enalbe);

    bool portIsOpen(const std::string& port)const;
    DeBusProtocol_T getPortProtol(const std::string& port);

    int addmessageFilter(const std::string& port, DeBusProtocol_T p, const tagMessageFilter *);
    int getmessageFilter(const std::string& port, DeBusProtocol_T p, tagMessageFilter*filter);
    int clearMessageFilter(const std::string&, DeBusProtocol_T p);

    int setRxMessageCallBack(const std::string&,DeBusProtocol_T,RECV_FUNCITON_OBJECT);
    int clearRxMessageCallBack(const std::string&, DeBusProtocol_T p);
    int clearRxMessageBuffer(const std::string& portname, DeBusProtocol_T p);
    int clearDiagRespBuffer(const std::string& portname, DeBusProtocol_T p);
    int getRxMsgNum(const std::string& portname,c_uint32_t* number);
    uByteArray getLastDeviceErrorCode()const{return lastDeviceErrorCode;}

    int setRecvBusLoadCallback(const std::string&,BUSLOAD_FUNCTION_OBJ);
    int readCurrentBusLoad(const std::string&,c_uint16_t* percent,c_uint64_t* time);
    int getDiinputData(const std::string&);
    //CAN错误帧
    int readCanErrors(const std::string&,c_uint8_t* rxnum,c_uint8_t* txnum,c_uint32_t* lost,c_uint64_t* time);
    int setRecvErrCallback(const std::string&, DeBusProtocol_T p, BUS_ERROR_FUNCTION_OBJ);
    int clearRecvErrCallback(const std::string&);
    //通过Handel接收数据
    int creatRecvHandel(C_HANDLE*,uint16_t maxbuffer);
    void removeRecvHandle(C_HANDLE handle);
    void clearRecvHandle();
    int addListenPort(C_HANDLE,const std::string& portname);
    int removeListenPort(C_HANDLE,const std::string& portname);
    int setHandleMessageFilter(C_HANDLE, DeBusProtocol p,const tagMessageFilter *filter);
    int getHandleMessageFilter(C_HANDLE, DeBusProtocol p,tagMessageFilter*filter);
    int clearHandleMessageFilter(C_HANDLE);
    int clearHandleRxBuffer(C_HANDLE);
    int setHandleRxCallBack(C_HANDLE,RECV_FUNCITON_OBJECT);
    int clearHandleRxCallBack(C_HANDLE);
    int getHandleRxMsgNum(C_HANDLE,c_uint32_t*);

    int readMessage(C_HANDLE handle, RxDataMessage* message, c_uint32_t *realread, int maxtime);
    int readMessageBlocked(C_HANDLE handle, RxDataMessage* message, c_uint32_t *realread, int maxtime);
    int readMessage(C_HANDLE handle, PRxMsgVec& vec,c_uint32_t *realread,int maxtime);
    int readMessageBlocked(C_HANDLE handle, PRxMsgVec& vec,c_uint32_t *realread,int maxtime);
    int setHandleRecvBusLoadCallback(C_HANDLE handle,BUSLOAD_FUNCTION_OBJ);
    int clearHandleRecvBusLoadCallback(C_HANDLE handle);

    //读取设备原始数据
    int setDevRawDataRecvCallBack(const std::string&,DevRawDataRecvCallBackObj callboj);
    int clearDevRawDataRecvCallBack(const std::string& devname);

    //读取DI状态
    int setDiInputCallBack(const std::string&,DIInputCallBackObj cbobj);
    int clearDiInputCallBack(const std::string &nm);
    int clearDiInputCallBack();
    //ISOTP设定读取回调
    int setDoCanRecvCallBack(const std::string&,DIAGDATA_FUNCTION_OBJ);
    int clearDoCanRecvCallBack(const std::string&);

    //DOLIN 设定读取回调
    int setDoLinRecvCallBack(const std::string&,DIAGDATA_FUNCTION_OBJ);
    int clearDoLinRecvCallBack(const std::string&);
    void setLastErrorCode(const uByteArray& code);
    void updatePortsInfo();   //当下位机端口表变化时，更新User 的一些信息

    int packDataMessage(const std::string&, TxDataMessage* msg, std::vector<c_uint8_t>& ret);
    void packCanDataMsg(int chnNum,const TxDataMessage* msg,std::vector<c_uint8_t>& ret);

    int loadDatabase(const std::string& chn,const std::string& path);
    int loadDatabase(const std::string& path,c_uint8_t protocl,DatabaseFileHandle* h);
    int unloadDatabase(const std::string& chn);
    DatabaseFileHandle getDatabaseHandle(const std::string& chn);
    int GetEcuListInDb(const char *chnName, char *ecuName, c_uint16_t length);
    int GetDbHandle(const char* chnName,PDatabase* handle,int* handleType);
    int setSigRawValueToDb(const char* chnName,
                                const char *frameName,
                                const char *signalName,
                                c_int64_t rawValue);
    int dbSetSignalPhyValueInDb(const char* chnName,
                                const char *frameName,
                                const char *signalName,
                                double phyNalue);
    int dbGetSignalRawValueInDb(const char* chnName,
                                const char *frameName,
                                const char *signalName,
                                c_uint64_t* rawValue);
    int dbGetSignalPhyValueInDb(const char* chnName,
                                const char *frameName,
                                const char *signalName,
                                double* phyValue);
    int dbCalcSignalPhyValueFromRaw(const char* chnName,
                                    const char *frameName,
                                    const char *signalName,
                                    const char* rawData,
                                    c_uint16_t dataLen,
                                    double* phyValue);
    int dbCalcSignalRawValueFromRaw(const char* chnName,
                                    const char *frameName,
                                    const char *signalName,
                                    const char* rawData,
                                    c_uint16_t dataLen,
                                    c_uint64_t* rawValue);
    int dbSetSignalPhyValueToFrameRaw(const char* chnName,
                                      c_uint8_t* rawData,
                                      c_uint16_t dataLen,
                                      const char *frameName,
                                      const char *signalName,
                                      double phyValue);
    int dbSetSignalRawValueToFrameRaw(const char* chnName,
                                      c_uint8_t* rawData,
                                      c_uint16_t dataLen,
                                      const char *frameName,
                                      const char *signalName,
                                      c_uint64_t rawValue);
    int dbGetAllSignalNames(const char* chnName,
                            char msgsName[][120],
                            int *number);
    int dbGetAllFrameNamesInEcu(const char* chnName,
                                const char* ecuName,
                                char msgsName[][120],
                                int *number,bool isOutput);
    int dbGetAllFrameNamesInDb(const char* chnName,
                               char msgsName[][120],
                               int *number);
    int dbGetSignalsInFrame(const char* chnName,
                            const char* frameName,
                            char signalNames[][120],
                            int *length);
    int dbMakeMsgByName(const char* chnName,
                        const char *frameName,
                        MessageID& id,
                        uByteArray &data);
    int  calcMsgNameById(const char* chnName, int,
                        MessageID &id,
                        std::string& msgName
                        );

   int requestFrMsgIndex(const std::string&, const MessageID& id, int &index);//申请一个index
   int getFrMsgIndex(const std::string&, const MessageID& id, int &index);//查询一个index
   int removeFrMsgIndex(const std::string&port, const MessageID& id);
   void* getDatabaseFuncAddr(const char *name);

   MODULE_HANDLE getBinLogHandle();
   bool calcFrameName(const std::string& chnName,int,MessageID&,std::string& msgName);
   void setCalcCanE2eCallback(const string& name,CalcCanE2eCallbackFuncObj);
   CalcCanE2eCallbackFuncObj getCalcCanE2eCallback(const string& name);

   //auto tester present 功能
   int startAutoTesterPresent(const string& name,c_uint8_t option ,c_uint32_t cycle, DIAGRESPCALLBack respCallback);
   int stopAutoTesterPresent(const string& name);
   //以太网C口统计数据读取
   void setEthStatisticDataCb(const string& devName,EthDataStatisticCbObj obj);
   int readEthStatisticData(const string& devName, EthStaticsticData* data, TIMESTAMP *time);

   //以太网V口统计数据读取
   int setEthVPortStatisticDataCb(const string& portname,EthDataStatisticCbObj obj);
   int readEthVPortStatisticData(const string& portname, EthStaticsticData* data, TIMESTAMP *tm);

   //UDS根据用户给的dll路径计算key
   int generateUDSkeyFromSeed(const string& dllPath, const uByteArray& seed, uint32_t acctype, const string &variant,const string &optData, int &dllRret, uByteArray& key);

   //用于一些不通用的场景
   int getOpenedPort(const string& portname,DeBusProtocol_T pro,ListenAndSendPort& result);
private:

    //接收到的所有消息列表
    typedef std::shared_ptr<PortBasic> ShPortBasic;

    mutable std::shared_mutex portMutex;
    std::unordered_map<std::string,ProPortl> userPortMap;//打开的端口

    std::unordered_map<PortBasic*,ShPortBasic> RecvHandleMap; //创建的handle

    std::shared_mutex DIInputMutex;
    std::unordered_map<std::string,int> DIInputMap;
    uByteArray lastDeviceErrorCode;

    std::shared_mutex funcmutex;
    std::atomic_int32_t funcnumber=0;
    std::unordered_map<int,GlobalResponseFunction> m_GlobalResponseFunc;
    void recvDeviceResponse(const std::string&,SPData& data,bool isdevname);


    std::shared_mutex devDataCbMutex;
    std::unordered_map<std::string,DevRawDataRecvCallBackObj> devRawDataCallBackMap;

    std::shared_mutex DIInputCbMutex;
    std::unordered_map<std::string,DIInputCallBackObj> DIInputCallBackMap;

    void packSendDeviceCmd(const string& devNmae,const uByteArray& data,uByteArray& ret);

    MODULE_HANDLE WizbusDbMngHandle=nullptr;
    MODULE_HANDLE binLogHandle=nullptr;
//动态加载dll
    MODULE_HANDLE gdl_Open(const std::string &dllName);//接受dll 完整路径
#ifdef __WIN32
    MODULE_HANDLE gdl_Open(const std::wstring &gdPath);//接受dll 完整路径
#endif
    void gdl_Close(MODULE_HANDLE h);
    void *gdl_GetProc(MODULE_HANDLE h, const std::string &funcName);
    LDERRCODE gdl_GetLastError();

#ifdef _WIN32  // Windows平台
    std::wstring thisDllRunPath; //运行时dll所在的路径
#elif __linux__
    std::string thisDllRunPath; //运行时dll所在的路径
#endif

    //处理下位机主动上传的数据，如DI端口采集的数据
    void analysisUnexpectedData(const std::string &name, SPData &data);
    bool sendSeedCakKey32(const tagCalSeedInfo &seed, tagCalKeyResult &key);
    //数据库加载的管理
    std::shared_mutex DatabaseMapMutex;
    std::map<string,DatabaseFileHandle> ChnDatabaseHandleMap;

    //计算CAN E2E的回调函数
    std::shared_mutex CalcCanE2EFunctionMutex;
    std::map<string,CalcCanE2eCallbackFuncObj> CalcCanE2eFuncMap;

    //以太网网关的C口统计数据
    std::shared_mutex CPortStatisticMutex;
    std::unordered_map<string,PStaticsticData> EthDevCPortStatisticData;
    std::unordered_map<string,EthDataStatisticCbObj> EthCPortStatisticCbMap;
    void loadDbMngDll();
    DbMngInterface dbMngInterface;
};
using  OpenedPort=UserManager::ProPortl;
extern std::shared_ptr<UserManager> Usermanager;
}

#endif // USERMANAGER_H
