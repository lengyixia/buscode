#include "ecudownloader.h"
#include "vbfdownloadermanager.h"
#include "Debus_CAN.h"
#include "Debus_Common.h"
#include <cmath>

const std::vector<char> ProgrameSession = {0x10, 0x02};
const std::vector<char> RequestSeed = {0x27, 0x01};
const std::vector<char> SendKey = {0x27, 0x02};
const std::vector<char> EndTranster = {0x37, 0x00};

void convertBytesOrder(vector<char>& bytes, int num)
{
    bytes.resize(4);
    memcpy(bytes.data(), &num, sizeof (num));
    reverse(bytes.begin(), bytes.end());
}

EcuDownLoader::EcuDownLoader()
{

}

int EcuDownLoader::startDownloader(DyUdsDownloadLib::downloadresultcb cb)
{
    callbackFunc = cb;
    if ((!m_isEnable) || m_isdownloadRunning)
    {
        runCallBackFunc(DyUdsDownloadLib::RESULT::SUCCESS);
        return DyUdsDownloadLib::RESULT::SUCCESS;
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
        int ret = beforeDownLoad();
        if (ret)
        {
            runCallBackFunc(ret);
            return ret;
        }
        ret = enterDownLoadSession();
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
        ret = afterDownLoad();
        if (ret)
        {
            runCallBackFunc(ret);
            return ret;
        }
    });
    runCallBackFunc(ret);
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int EcuDownLoader::stopDownloader()
{

}

void EcuDownLoader::setEcuName(const string &ecuName)
{
    m_ecuName = ecuName;
}

void EcuDownLoader::enableEcu(bool enable)
{
    m_isEnable = enable;
}

string EcuDownLoader::getEcuName()
{
    return m_ecuName;
}

bool EcuDownLoader::isEnable()
{
    return m_isEnable;
}

void EcuDownLoader::setDownLoadInsTransPort(DyUdsDownloadLib::TransProtocol protocol, const string &chnName)
{
    m_protocol = protocol;
    m_channelName = chnName;
}

DyUdsDownloadLib::TransProtocol EcuDownLoader::getUsedProtocol()
{
    return m_protocol;
}

int EcuDownLoader::configChannelParameter()
{
    auto diagnoseParameter = VbfDownLoaderManager::getDiagnoseParameter();
    if (diagnoseParameter.protocol == DyUdsDownloadLib::TransProtocol::TransByDoCan)
    {
        int ret = OpenCanChn(m_channelName.data(), 10000);
        if (ret)
            return DyUdsDownloadLib::RESULT::OPENCHANNEL_ERROR;
        // 配置通道参数
        if (diagnoseParameter.transPara.docanPara.useUserTransParamit)
        {
            SamplePoint sampleList[127];
            c_uint16_t len = sizeof(sampleList) / sizeof(DeBusDevice::SamplePoint);
            ret = GetCanSamplePointList(m_channelName.data(), diagnoseParameter.transPara.docanPara.userTransParamit.abitBaudrate, sampleList, &len, false);
            if (ret)
                return DyUdsDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;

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
                return DyUdsDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;

            len = sizeof(sampleList) / sizeof(DeBusDevice::SamplePoint);
            ret = GetCanSamplePointList(m_channelName.data(),diagnoseParameter.transPara.docanPara.userTransParamit.abitBaudrate, sampleList, &len, true);
            if (ret)
                return DyUdsDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;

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
                return DyUdsDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;
        }
        ret = EnableDoCanByChn(m_channelName.data(), true);
        if (ret)
            return DyUdsDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;
        ret = EnableRecvByCanChn(m_channelName.data(), true);
        if (ret)
            return DyUdsDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;
        ret = SetDoCanIds(m_channelName.data(), diagnoseParameter.transPara.docanPara.requestId, diagnoseParameter.transPara.docanPara.responseId);
        if (ret)
            return DyUdsDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;
        ret = SetCanfdOption(m_channelName.data(), true, diagnoseParameter.transPara.docanPara.enableBrs);
        if (ret)
            return DyUdsDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;
        ret = EnableDoCanCanfd(m_channelName.data(), diagnoseParameter.transPara.docanPara.diagnoseOnCanfd, diagnoseParameter.transPara.docanPara.dlc);
        if (ret)
            return DyUdsDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;
        ret = SetDoCanReqPadding(m_channelName.data(), diagnoseParameter.transPara.docanPara.framePadding, diagnoseParameter.transPara.docanPara.enableFPadding);
        if (ret)
            return DyUdsDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;
        ret = SetDoCanFlowControlPadding(m_channelName.data(), diagnoseParameter.transPara.docanPara.fcPadding, diagnoseParameter.transPara.docanPara.enableFcPadding);
        if (ret)
            return DyUdsDownloadLib::RESULT::CONFIG_CHANNEL_ERROR;
    }
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int EcuDownLoader::enterDownLoadSession()
{
    vector<char> responseData;
    // 1002
    int ret = sendReqWaitResp(ProgrameSession, responseData);
    if (ret || (responseData.size() > 1 && responseData.at(0) != 0x50))
        return DyUdsDownloadLib::RESULT::ERROR_1002;
    // 2701
    responseData.clear();
    ret = sendReqWaitResp(RequestSeed, responseData);
    if (ret || (responseData.size() > 1 && responseData.at(0) != 0x67))
        return DyUdsDownloadLib::RESULT::ERROR_2701;
    // 获取请求的seed存储在responseData
    responseData.erase(responseData.begin(), responseData.begin() + 2);
    while (responseData.back() == '\0') {
        responseData.pop_back();
    }
    if(responseData.empty()) //已经解锁了（重复调用27 XX场景）
        return DyUdsDownloadLib::RESULT::SUCCESS;
    c_int32_t calret;
    vector<char> key(128,'\0');
    c_uint16_t keysize;
    auto diagnoseParameter = VbfDownLoaderManager::getDiagnoseParameter();
    vector<char> reqData;
    reqData.push_back(0x27);
    reqData.push_back(diagnoseParameter.unlockParameter.unlockLevel);
    // 用戶指定key进行解锁
    if (!diagnoseParameter.unlockParameter.calKeyFromDll)
    {
        reqData.insert(reqData.end(), diagnoseParameter.unlockParameter.userKey.begin(), diagnoseParameter.unlockParameter.userKey.end());
        vector<char> responseData;
        int ret = sendReqWaitResp(reqData, responseData);
        if (ret)
            return DyUdsDownloadLib::RESULT::UNLOCK_FAIL;
    }
    else
    {
        ret = calcUdsKeyFromSeed(diagnoseParameter.unlockParameter.calcKeyDllPath.data(), (c_uint8_t*)responseData.data(), responseData.size(), 2, diagnoseParameter.unlockParameter.calcKeyVariant.data(), &calret, (c_uint8_t*)key.data(), key.size(), &keysize);
        if (ret)
            return DyUdsDownloadLib::RESULT::CALC_KEY_ERROR;
        key.resize(keysize);
        vector<char> reqData;
        reqData.insert(reqData.end(), SendKey.begin(), SendKey.end());
        reqData.insert(reqData.end(), key.begin(), key.end());
        ret = sendReqWaitResp(reqData, responseData);
        if (ret || (reqData.size() > 1 && reqData[0] != 0x67))
            return DyUdsDownloadLib::RESULT::ERROR_2702;
        int ret = sendReqWaitResp(reqData, responseData);
        if (ret)
            return DyUdsDownloadLib::RESULT::UNLOCK_FAIL;

    }
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int EcuDownLoader::startDownLoad()
{
    auto diagnosePara = VbfDownLoaderManager::getDiagnoseParameter();
    auto loadedFiles = VbfDownLoaderManager::getLoadedFiles();
    for (const auto &loadedFile: loadedFiles)
    {
        // 每次刷写文件前进入编程会话
        int ret = enterDownLoadSession();
        if(ret)
            return DyUdsDownloadLib::RESULT::ENTER_PROGRAM_SESSION_FAIL;
        // 执行每个文件刷写前用户自定义服务
        for (const auto &userDefineService: loadedFile.second->beforeFlush)
        {
            vector<char> reqData;
            reqData.push_back(userDefineService.serviceId);
            reqData.insert(reqData.end(), userDefineService.reqdata.begin(), userDefineService.reqdata.end());
            vector<char> respData;
            int ret = sendReqWaitResp(reqData, respData);
            if (ret || search(respData.begin(), respData.end(),
                              userDefineService.checkedRespData.begin(), userDefineService.checkedRespData.end()) == respData.end())
                return DyUdsDownloadLib::RESULT::USERSERVICE_ERROR;

        }
        // 如果文件中定义了擦除区域，就对指定区域进行擦除操作
        for(auto& erase: loadedFile.second->vbfInfo.eraseBlocks)
        {
            vector<char> startAddress;
            vector<char> length;
            convertBytesOrder(startAddress, erase.startAddress);
            convertBytesOrder(length, erase.length);
            vector<char> para;
            vector<char> respData;
            para.insert(para.end(), startAddress.begin(), startAddress.end());
            para.insert(para.end(), length.begin(), length.end());
            vector<char> eraseArr = makeRoutingControlData(diagnosePara.routingIdDef.eraseFlashId.id,
                                                           diagnosePara.routingIdDef.eraseFlashId.type, para);
            ret = sendReqWaitResp(eraseArr, respData, 15000);
            if (ret || respData.size() < 1 || respData[0] != 0x71)
                return DyUdsDownloadLib::RESULT::ERASE_FAIL;
        }
        for (const auto &dataBlock: loadedFile.second->vbfInfo.dataBlocks)
        {
            // 在刷写block之前执行用户自定义服务
            for (const auto &userDefineService: dataBlock.ServiceBeforeDownload)
            {
                vector<char> reqData = userDefineService.reqdata;
                vector<char> respData;
                int ret = sendReqWaitResp(reqData, respData);
                if (ret || search(respData.begin(), respData.end(),
                                  userDefineService.checkedRespData.begin(), userDefineService.checkedRespData.end()) == respData.end())
                    return DyUdsDownloadLib::RESULT::USERSERVICE_ERROR;
            }
            // 开始执行download操作
            // 34
            vector<char> reqData = makeService0x34Data(0x44, dataBlock.startAddress, dataBlock.length);
            vector<char> respData;
            int ret = sendReqWaitResp(reqData, respData);
            if (ret || (respData.size() > 1 && respData[0] != 0x74))
                return DyUdsDownloadLib::RESULT::ERROR_0x34;
            // 计算36服务一个block的大小
            int blockSize = parse0x34Response(respData);
            // 除去 service id 与 subfunction id
            blockSize -= 2;
            vector<char> blockData = dataBlock.data;
            int lastBlock = 0;
            while (blockData.size()) {
                vector<char> respData;
                vector<char> data_0x36 = pack0x36SendData(blockData, lastBlock, blockSize);
                int ret = sendReqWaitResp(data_0x36, respData);
                if (ret || !data_0x36.size() || data_0x36[0] != 0x76)
                    return DyUdsDownloadLib::RESULT::ERROR_36xx;
            }

            if (diagnosePara.routingIdDef.checkCrcId.id >= 0)
            {
                vector<char> checkCrcPara;
                vector<char> startAddress;
                vector<char> length;
                vector<char> responseData;
                convertBytesOrder(startAddress, dataBlock.startAddress);
                convertBytesOrder(length, dataBlock.length);
                checkCrcPara.insert(checkCrcPara.end(), startAddress.begin(), startAddress.end());
                checkCrcPara.insert(checkCrcPara.end(), length.begin(), length.end());
                int ret = sendReqWaitResp(checkCrcPara, responseData);
                if (ret || !checkCrcPara.size() || checkCrcPara[0] != 0x71)
                    return DyUdsDownloadLib::RESULT::CALC_CRC32_FAIL;
            }
            // 在刷写一个block之后执行用户自定义服务
            for (const auto &userDefineService: dataBlock.ServiceAfterDownload)
            {
                vector<char> reqData = userDefineService.reqdata;
                vector<char> respData;
                int ret = sendReqWaitResp(reqData, respData);
                if (ret || search(respData.begin(), respData.end(),
                                  userDefineService.checkedRespData.begin(), userDefineService.checkedRespData.end()) == respData.end())
                    return DyUdsDownloadLib::RESULT::USERSERVICE_ERROR;
            }

        }
        if (loadedFile.second->vbfInfo.callAddr)
        {
            vector<char> callAddrPara;
            convertBytesOrder(callAddrPara, loadedFile.second->vbfInfo.callAddr);
            vector<char> runcalladdrdata = makeRoutingControlData(diagnosePara.routingIdDef.activeSecBootloaderId.id, diagnosePara.routingIdDef.activeSecBootloaderId.type, callAddrPara);
            vector<char> responseData;
            ret=sendReqWaitResp(runcalladdrdata, responseData, 15000);
            if(ret || !responseData.size() || responseData[0] != 0x71)
                return DyUdsDownloadLib::RESULT::CALL_FAIL;
        }

        // 执行每个文件刷写后用户自定义服务
        for (const auto &userDefineService: loadedFile.second->afterFlush)
        {
            vector<char> reqData = userDefineService.reqdata;
            vector<char> respData;
            int ret = sendReqWaitResp(reqData, respData);
            if (ret || search(respData.begin(), respData.end(),
                              userDefineService.checkedRespData.begin(), userDefineService.checkedRespData.end()) == respData.end())
                return DyUdsDownloadLib::RESULT::USERSERVICE_ERROR;

        }
    }
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int EcuDownLoader::sendReqWaitResp(const vector<char> &requsetData, vector<char> &responseData, int maxWaitTimeNrc)
{
    auto diagnoseParameter = VbfDownLoaderManager::getDiagnoseParameter();
    c_uint8_t nrc78 = 0;
    c_uint16_t maxResp = 4095;
    char respData[4095];
    int ret = SendDoCanDataWaitResp(m_channelName.data(), (c_uint8_t*)requsetData.data(), requsetData.size(), diagnoseParameter.transPara.docanPara.enableBrs,
                                    3000, true, 10000, maxWaitTimeNrc, &nrc78, (c_uint8_t*)respData, &maxResp);
    if(ret)
        return ret;
    responseData.clear();
    responseData.insert(responseData.end(), respData, respData + maxResp);
    return 0;
}

vector<char> EcuDownLoader::makeService0x34Data(char dataFormuaIdentifer, int startAddr, int dataLen)
{
    vector<char> reqData;
    reqData.push_back(0x34);
    reqData.push_back(dataFormuaIdentifer);
    vector<char> bytesArray1;
    vector<char> bytesArray2;
    convertBytesOrder(bytesArray1, startAddr);
    convertBytesOrder(bytesArray2, dataLen);
    reqData.insert(reqData.end(), bytesArray1.begin(), bytesArray1.end());
    reqData.insert(reqData.end(), bytesArray2.begin(), bytesArray2.end());
    return reqData;
}

int EcuDownLoader::parse0x34Response(const vector<char> &resp)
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

vector<char> EcuDownLoader::pack0x36SendData(vector<char> &resp, int& lastBlock, int blockSize)
{
    vector<char> blockData;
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

vector<char> EcuDownLoader::makeRoutingControlData(uint16_t routingId, int routingControltype, vector<char> &para)
{
    //routingControltype:1启动，2停止，3：请求结果
    vector<char> ret;
    ret.push_back(0x31);
    ret.push_back(routingControltype);
    vector<char> routingIdVec;
    convertBytesOrder(routingIdVec, routingId);
    ret.insert(ret.end(), routingIdVec.begin(), routingIdVec.end());
    ret.insert(ret.end(), para.begin(), para.end());
    return ret;
}

void EcuDownLoader::runCallBackFunc(int ret)
{
    if (callbackFunc)
    {
        callbackFunc(uint64_t(this), ret);
    }
}

int EcuDownLoader::enterDefaultSession()
{
    vector<char> responseData;
    int ret = sendReqWaitResp(ProgrameSession, responseData);
    return ret;
}

int EcuDownLoader::beforeDownLoad()
{
    int ret = enterDefaultSession(); //进入默认会话
    // 做一些在默认会话下做的服务
    auto diagPara = VbfDownLoaderManager::getDiagnoseParameter();
    if (diagPara.routingIdDef.CheckProgrammingPreconditionsId.id >= 0) //编程条件检查
    {
        auto tmpVec = vector<char>();
        auto byarr = makeRoutingControlData(diagPara.routingIdDef.CheckProgrammingPreconditionsId.id, 0x01, tmpVec);
        vector<char> resp;
        ret = sendReqWaitResp(byarr, resp, 5000);
    }
    // 执行刷写流程执行前用户自定义服务
    vector<char> req;
    vector<char> responseData;
    auto userDefineService = VbfDownLoaderManager::getUserServiceInFlush();
    for (auto &service: userDefineService.serviceBeforeFlush)
    {

        req.clear();
        req.push_back(service.serviceId);
        req.insert(req.end(), service.reqdata.begin(), service.reqdata.end());
        ret = sendReqWaitResp(req, responseData);
        if (ret || !responseData.size() || search(responseData.begin(), responseData.end(),
                                                  service.checkedRespData.begin(), service.checkedRespData.end()) == responseData.end())
            return ret;
    }
    return ret;
}

int EcuDownLoader::afterDownLoad()
{
    int ret = enterDefaultSession();// 从编程会话退回到默认会话
    // 处理下载完的服务
    // 执行刷写流程执行完之后用户自定义服务
    vector<char> req;
    vector<char> responseData;
    auto userDefineService = VbfDownLoaderManager::getUserServiceInFlush();
    for (auto &service: userDefineService.serviceAfterFlush)
    {
        req.clear();
        req.push_back(service.serviceId);
        req.insert(req.end(), service.reqdata.begin(), service.reqdata.end());
        ret = sendReqWaitResp(req, responseData);
        if (ret || !responseData.size() || search(responseData.begin(), responseData.end(),
                                                  service.checkedRespData.begin(), service.checkedRespData.end()) == responseData.end())
            return ret;
    }
    return ret;
}
