#include "ecudownloader.h"
#include "vbfdownloadermanager.h"
#include "Debus_CAN.h"
#include "Debus_Common.h"
#include <cmath>

const std::vector<uint8_t> ProgrameSession = {0x10, 0x02};
const std::vector<uint8_t> RequestSeed = {0x27, 0x01};
const std::vector<uint8_t> SendKey = {0x27, 0x02};
const std::vector<uint8_t> EndTranster = {0x37, 0x00};

void convertBytesOrder(vector<uint8_t>& bytes, int num)
{
    bytes.resize(4);
    memcpy(bytes.data(), &num, sizeof (num));
    reverse(bytes.begin(), bytes.end());
}

EcuDownLoader::EcuDownLoader()
{

}

int EcuDownLoader::startDownloader(VbfDownloadLib::downloadresultcb cb)
{
    callbackFunc = cb;
    if (!m_isEnable || !m_isdownloadRunning)
    {
        runCallBackFunc(VbfDownloadLib::RESULT::SUCCESS);
        return VbfDownloadLib::RESULT::SUCCESS;
    }
    if (m_downLoadThread.joinable())
        m_downLoadThread.join();

    m_isdownloadRunning = true;
    int ret = configChannelParameter();
    if (ret)
    {
        runCallBackFunc(ret);
        return ret;
    }
    m_downLoadThread = thread([this](){
        this_thread::sleep_for(std::chrono::seconds(3));
        int ret = enterDownLoadSession();
        if (ret)
        {
            runCallBackFunc(ret);
            return ret;
        }
        ret = startDownLoad();
        if (ret)
        {
            runCallBackFunc(ret);
            return ret;
        }
    });
    runCallBackFunc(ret);
    return VbfDownloadLib::RESULT::SUCCESS;
}

int EcuDownLoader::stopDownloader()
{

}

void EcuDownLoader::setEcuName(const string &ecuName)
{
    m_ecuName = ecuName;
}

int EcuDownLoader::configChannelParameter()
{
    auto diagnoseParameter = VbfDownLoaderManager::getDiagnoseParameter();
    if (diagnoseParameter.transPara.protocol == VbfDownloadLib::TransProtocol::TransByDoCan)
    {
        int ret = OpenCanChn(m_channelName.data(), 10000);
        if (ret)
            return VbfDownloadLib::RESULT::OPENCHANNEL_ERROR;
        // 配置通道参数
        if (diagnoseParameter.transPara.docanPara.useUserTransParamit)
        {
            SamplePoint sampleList[127];
            c_uint16_t len = sizeof(sampleList) / sizeof(DeBusDevice::SamplePoint);
            ret = GetCanSamplePointList(m_channelName.data(), diagnoseParameter.transPara.docanPara.userTransParamit.abitBaudrate, sampleList, &len, false);
            if (ret)
                return VbfDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;

            float f = INFINITY;
            SamplePoint* useds = nullptr;
            for(int i=0; i < len; i++){
                auto minus = abs(sampleList[i].sample - diagnoseParameter.transPara.docanPara.userTransParamit.abitSamplePoint);
                if(minus < f)
                {
                    useds = &sampleList[i];
                    f = minus;
                }
            }
            ret = SetCanSamplePoint(m_channelName.data(),useds,true,false);
            if (ret)
                return VbfDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;

            len = sizeof(sampleList) / sizeof(DeBusDevice::SamplePoint);
            ret = GetCanSamplePointList(m_channelName.data(),diagnoseParameter.transPara.docanPara.userTransParamit.abitBaudrate, sampleList, &len, true);
            if (ret)
                return VbfDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;

            f = INFINITY;
            useds = nullptr;
            for(int i = 0; i < len; i++){
                auto minus=abs(sampleList[i].sample - diagnoseParameter.transPara.docanPara.userTransParamit.abitSamplePoint);
                if(minus < f)
                {
                    useds = &sampleList[i];
                    f = minus;
                }
            }
            ret = SetCanSamplePoint(m_channelName.data(), useds, true, true);
            if (ret)
                return VbfDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;
        }
        ret = EnableDoCanByChn(m_channelName.data(), true);
        if (ret)
            return VbfDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;
        ret = EnableRecvByCanChn(m_channelName.data(), true);
        if (ret)
            return VbfDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;
        ret = SetDoCanIds(m_channelName.data(), diagnoseParameter.transPara.docanPara.requestId, diagnoseParameter.transPara.docanPara.responseId);
        if (ret)
            return VbfDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;
        ret = EnableDoCanCanfd(m_channelName.data(), diagnoseParameter.transPara.docanPara.diagnoseOnCanfd, diagnoseParameter.transPara.docanPara.dlc);
        if (ret)
            return VbfDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;
        ret = SetDoCanReqPadding(m_channelName.data(), diagnoseParameter.transPara.docanPara.framePadding, diagnoseParameter.transPara.docanPara.enableFPadding);
        if (ret)
            return VbfDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;
        ret = SetDoCanFlowControlPadding(m_channelName.data(), diagnoseParameter.transPara.docanPara.fcPadding, diagnoseParameter.transPara.docanPara.enableFcPadding);
        if (ret)
            return VbfDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;
    }
    return VbfDownloadLib::RESULT::SUCCESS;
}

int EcuDownLoader::enterDownLoadSession()
{
    vector<uint8_t> responseData;
    // 1002
    int ret = sendReqWaitResp(ProgrameSession, responseData);
    if (ret || (responseData.size() > 1 && responseData.at(0) != 0x50))
        return VbfDownloadLib::RESULT::ERROR_1002;
    // 2701
    responseData.clear();
    ret = sendReqWaitResp(RequestSeed, responseData);
    if (ret || (responseData.size() > 1 && responseData.at(0) != 0x67))
        return VbfDownloadLib::RESULT::ERROR_2701;
    // 获取请求的seed存储在responseData
    responseData.erase(responseData.begin(), responseData.begin() + 2);
    c_int32_t calret;
    vector<uint8_t> key(128,'\0');
    c_uint16_t keysize;
    auto diagnoseParameter = VbfDownLoaderManager::getDiagnoseParameter();
    ret = calcUdsKeyFromSeed(diagnoseParameter.calcKeyDllPath, responseData.data(), responseData.size(), 2, diagnoseParameter.variantKey, &calret, key.data(), key.size(), &keysize);
    if (ret)
        return VbfDownloadLib::RESULT::CALC_KEY_ERROR;
    key.resize(keysize);
    // 发送key请求解锁
    vector<uint8_t> reqData;
    reqData.insert(reqData.end(), SendKey.begin(), SendKey.end());
    reqData.insert(reqData.end(), key.begin(), key.end());
    ret = sendReqWaitResp(reqData, responseData);
    if (ret || (reqData.size() > 1 && reqData[0] != 0x67))
        return VbfDownloadLib::RESULT::ERROR_2702;
    return VbfDownloadLib::RESULT::SUCCESS;
}

int EcuDownLoader::startDownLoad()
{
    auto loadedFiles = VbfDownLoaderManager::getLoadedFiles();
    for (const auto &loadedFile: loadedFiles)
    {
        // 执行每个文件刷写前用户自定义服务
        for (const auto &userDefineService: loadedFile.second->beforeFlush)
        {
            vector<uint8_t> reqData = userDefineService.reqdata;
            vector<uint8_t> respData;
            int ret = sendReqWaitResp(reqData, respData);
            if (ret || search(respData.begin(), respData.end(),
                              userDefineService.checkedRespData.begin(), userDefineService.checkedRespData.end()) == respData.end())
                return VbfDownloadLib::RESULT::USERSERVICE_ERROR;

        }
        for (const auto &dataBlock: loadedFile.second->vbfInfo.dataBlocks)
        {
            // 在刷写block之前执行用户自定义服务
            for (const auto &userDefineService: dataBlock.ServiceBeforeDownload)
            {
                vector<uint8_t> reqData = userDefineService.reqdata;
                vector<uint8_t> respData;
                int ret = sendReqWaitResp(reqData, respData);
                if (ret || search(respData.begin(), respData.end(),
                                  userDefineService.checkedRespData.begin(), userDefineService.checkedRespData.end()) == respData.end())
                    return VbfDownloadLib::RESULT::USERSERVICE_ERROR;
            }
            // 开始执行download操作
            // 34
            vector<uint8_t> reqData = makeService0x34Data(0, dataBlock.startAddress, dataBlock.length);
            vector<uint8_t> respData;
            int ret = sendReqWaitResp(reqData, respData);
            if (ret || (respData.size() > 1 && respData[0] != 0x74))
                return VbfDownloadLib::RESULT::ERROR_0x34;
            // 计算36服务一个block的大小
            int blockSize = parse0x34Response(respData);
            // 除去 service id 与 subfunction id
            blockSize -= 2;
            vector<uint8_t> blockData = dataBlock.data;
            int lastBlock = 0;
            while (blockData.size()) {
                vector<uint8_t> respData;
                vector<uint8_t> data_0x36 = pack0x36SendData(blockData, lastBlock, blockSize);
                int ret = sendReqWaitResp(data_0x36, respData);
                if (ret || !data_0x36.size() || data_0x36[0] != 0x76)
                    return VbfDownloadLib::RESULT::ERROR_36xx;
            }
            // 在刷写一个block之后执行用户自定义服务
            for (const auto &userDefineService: dataBlock.ServiceAfterDownload)
            {
                vector<uint8_t> reqData = userDefineService.reqdata;
                vector<uint8_t> respData;
                int ret = sendReqWaitResp(reqData, respData);
                if (ret || search(respData.begin(), respData.end(),
                                  userDefineService.checkedRespData.begin(), userDefineService.checkedRespData.end()) == respData.end())
                    return VbfDownloadLib::RESULT::USERSERVICE_ERROR;
            }

        }
        // 执行每个文件刷写后用户自定义服务
        for (const auto &userDefineService: loadedFile.second->afterFlush)
        {
            vector<uint8_t> reqData = userDefineService.reqdata;
            vector<uint8_t> respData;
            int ret = sendReqWaitResp(reqData, respData);
            if (ret || search(respData.begin(), respData.end(),
                              userDefineService.checkedRespData.begin(), userDefineService.checkedRespData.end()) == respData.end())
                return VbfDownloadLib::RESULT::USERSERVICE_ERROR;

        }
    }
    return VbfDownloadLib::RESULT::SUCCESS;
}

int EcuDownLoader::sendReqWaitResp(const vector<uint8_t> &requsetData, vector<uint8_t> &responseData, int maxWaitTimeNrc)
{
    auto diagnoseParameter = VbfDownLoaderManager::getDiagnoseParameter();
    c_uint8_t nrc78 = 0;
    c_uint16_t maxResp = 4095;
    vector<uint8_t> respData('\0', maxResp);
    int ret = SendDoCanDataWaitResp(m_channelName.data(), requsetData.data(), requsetData.size(), diagnoseParameter.transPara.docanPara.enableBrs,
                                    3000, true, 10000, maxWaitTimeNrc, &nrc78, responseData.data(), &maxResp);
    if(ret)
        return ret;
    respData.resize(maxResp);
    responseData.swap(respData);
    return 0;
}

vector<uint8_t> EcuDownLoader::makeService0x34Data(char dataFormuaIdentifer, int startAddr, int dataLen)
{
    vector<uint8_t> reqData;
    reqData.push_back(0x34);
    reqData.push_back(dataFormuaIdentifer);
    vector<uint8_t> bytesArray1;
    vector<uint8_t> bytesArray2;
    convertBytesOrder(bytesArray1, startAddr);
    convertBytesOrder(bytesArray1, dataLen);
    reqData.insert(reqData.end(), bytesArray1.begin(), bytesArray1.end());
    reqData.insert(reqData.end(), bytesArray2.begin(), bytesArray2.end());
    return reqData;
}

int EcuDownLoader::parse0x34Response(const vector<uint8_t> &resp)
{
    char identifier = (resp.at(1) >> 4) & 0xf;
    int ret = 0;
    for(int i = 0; i < identifier; i++)
    {
        int mid = resp.at(i + 2);
        ret += (mid << (identifier - 1 - i) * 8);
    }
    return ret;
}

vector<uint8_t> EcuDownLoader::pack0x36SendData(vector<uint8_t> &resp, int& lastBlock, int blockSize)
{
    vector<uint8_t> blockData;
    blockData.push_back(0x36);
    blockData.push_back(lastBlock++);
    if ((int)resp.size() < blockSize)
    {
        blockData.insert(blockData.end(), resp.begin(), resp.begin() + blockSize);
        resp.erase(resp.begin(), resp.begin() + blockSize);
        return blockData;
    }
    blockData.insert(blockData.end(), resp.begin(), resp.end());
    return blockData;
}

void EcuDownLoader::runCallBackFunc(int ret)
{
    if (callbackFunc)
    {
        callbackFunc(uint64_t(this), ret);
    }
}
