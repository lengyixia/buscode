#ifndef ECUDOWNLOADER_H
#define ECUDOWNLOADER_H

#include <string>
#include <thread>
#include <vector>
#include "vbfdownloaderdefine.h"

using namespace std;
using namespace DyUdsDownloadLib;


class EcuDownLoader
{
public:
    EcuDownLoader(const string &name);
    string getTaskName();
    int startDownloader(DyUdsDownloadLib::ProgrammingNotifyFunc cb, DyUdsDownloadLib::DownloadProgressFunc);
    int stopDownloader();
    void setDownLoadInsTransPort(DyUdsDownloadLib::TransProtocol protocol, const string &chnName);
    DyUdsDownloadLib::TransProtocol getUsedProtocol();

private:
    string m_taskName;
    string m_channelName;
    bool m_isdownloadRunning = false;
    thread m_downLoadThread;
    DyUdsDownloadLib::ProgrammingNotifyFunc programmingCb = nullptr;
    DyUdsDownloadLib::DownloadProgressFunc progressCb = nullptr;
    DyUdsDownloadLib::TransProtocol m_protocol;
    DyUdsDownloadLib::NoticeInformation m_noticeInformation;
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
    int beforeDownLoad();
    int afterDownLoad();
};

#endif // ECUDOWNLOADER_H
