#ifndef ECUDOWNLOADER_H
#define ECUDOWNLOADER_H

#include <string>
#include <thread>
#include <vector>
#include "vbfdownloaderdefine.h"

using namespace std;

class EcuDownLoader
{
public:
    EcuDownLoader();
    int startDownloader(DyUdsDownloadLib::downloadresultcb cb);
    int stopDownloader();
    void setEcuName(const string &ecuName);
    void enableEcu(bool enable);
    string getEcuName();
    bool isEnable();
    void setDownLoadInsTransPort(DyUdsDownloadLib::TransProtocol protocol, const string &chnName);
    DyUdsDownloadLib::TransProtocol getUsedProtocol();

private:
    string m_ecuName;
    string m_channelName;
    bool m_isEnable = false;
    bool m_isdownloadRunning = false;
    thread m_downLoadThread;
    DyUdsDownloadLib::downloadresultcb callbackFunc;
    DyUdsDownloadLib::TransProtocol m_protocol;

    int configChannelParameter();
    int enterDownLoadSession();
    int startDownLoad();
    int sendReqWaitResp(const vector<char> &requsetData, vector<char> &responseData, int maxWaitTimeNrc = 5000);
    vector<char> makeService0x34Data(char dataFormuaIdentifer, int startAddr, int dataLen);
    int parse0x34Response(const vector<char>& resp);
    vector<char> pack0x36SendData(vector<char>& resp, int& lastBlock, int blockSize);
    vector<char> makeRoutingControlData(uint16_t routingId, int routingControltype, vector<char>& para);
    void runCallBackFunc(int ret);
    int enterDefaultSession();
    int beforeDownLoad();
    int afterDownLoad();
};

#endif // ECUDOWNLOADER_H
