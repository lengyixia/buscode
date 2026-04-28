#ifndef ECUDOWNLOADER_H
#define ECUDOWNLOADER_H

#include <string>
#include <thread>
#include <vector>
#include "udsdownloaderdefine.h"
#include "Debus_Doip_global.h"
#include <shared_mutex>

using namespace std;
using namespace DyUdsDownloadLib;


class EcuDownLoader
{
public:
    EcuDownLoader(const string &name);
    ~EcuDownLoader();
    string getTaskName();
    int startDownloader(DyUdsDownloadLib::ProgrammingNotifyFunc cb, DyUdsDownloadLib::DownloadProgressFunc);
    int stopDownloader();
    void setDownLoadInsTransPort(DyUdsDownloadLib::TransProtocol protocol, const string &chnName);
    DyUdsDownloadLib::TransProtocol getUsedProtocol();
    void getRunState(int &state, int &err, int &progress,char* errInfo,int errInfoLen);
    int getRunState();
    int testConnect();
    string getUsedChnName()const;
    string getWillUseChnName()const;

private:
    string m_taskName;
    string m_channelName; //用于DOCAN
    string m_EcuiPAddr;  //用于DOCIP
    Instance doIpIns=0;
    bool m_isdownloadRunning = false;
    bool userStopDownLoad=false;
    thread m_downLoadThread;
    DyUdsDownloadLib::ProgrammingNotifyFunc programmingCb = nullptr;
    DyUdsDownloadLib::DownloadProgressFunc progressCb = nullptr;
    DyUdsDownloadLib::TransProtocol m_protocol;

    std::shared_mutex smutex;
    DyUdsDownloadLib::NoticeInformationCpp m_noticeInformationCpp;

    int configChannelParameter();
    int enterDownLoadSession();
    int startDownLoad();
    int sendReqWaitResp(const vector<char> &requsetData, vector<char> &responseData, int maxWaitTimeNrc = 5000);
    vector<char> makeService0x34Data(char dataFormuaIdentifer, int startAddr, int dataLen);
    int parse0x34Response(const vector<char>& resp);
    vector<char> pack0x36SendData(vector<char>& resp, int& lastBlock, int blockSize);
    vector<char> makeRoutingControlData(uint16_t routingId, int routingControltype, vector<char>& para);
    void runProgramCallback(const string& errinfo, int ret, DyUdsDownloadLib::ProgramState state);
    void runProgressCallback(int progress);
    int enterDefaultSession();
    int enterExtendSession(int level,DyUdsDownloadLib::ProgramState currentState);
    int beforeDownLoad();
    int afterDownLoad();
};

#endif // ECUDOWNLOADER_H
