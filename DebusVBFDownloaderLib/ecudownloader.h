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
    int startDownloader(VbfDownloadLib::downloadresultcb cb);
    int stopDownloader();
    void setEcuName(const string &ecuName);

private:
    string m_ecuName;
    string m_channelName;
    bool m_isEnable = false;
    bool m_isdownloadRunning = false;
    thread m_downLoadThread;
    VbfDownloadLib::downloadresultcb callbackFunc;

    int configChannelParameter();
    int enterDownLoadSession();
    int startDownLoad();
    int sendReqWaitResp(const vector<uint8_t> &requsetData, vector<uint8_t> &responseData, int maxWaitTimeNrc = 5000);
    vector<uint8_t> makeService0x34Data(char dataFormuaIdentifer, int startAddr, int dataLen);
    int parse0x34Response(const vector<uint8_t>& resp);
    vector<uint8_t> pack0x36SendData(vector<uint8_t>& resp, int& lastBlock, int blockSize);
    void runCallBackFunc(int ret);

};

#endif // ECUDOWNLOADER_H
