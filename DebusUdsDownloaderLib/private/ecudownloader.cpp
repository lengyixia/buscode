#include "ecudownloader.h"
#include "vbfdownloadermanager.h"
#include "Debus_CAN.h"
#include "Debus_Common.h"
#include "QTime"
#include <cmath>
#include <iostream>
#include <Debus_Doip.h>
#include <QDebug>
#include <QElapsedTimer>

const std::vector<char> DefaultSession = {0x10, 0x01};
const std::vector<char> ProgrameSession = {0x10, 0x02};
const std::vector<char> ExtendSession = {0x10, 0x03};
const std::vector<char> EndTranster = {0x37};

void convertBytesOrderUint16(vector<char>& bytes, uint16_t num)
{
    bytes.resize(2);
    memcpy(bytes.data(), &num, sizeof (num));
    reverse(bytes.begin(), bytes.end());
}

void convertBytesOrder(vector<char>& bytes, int num)
{
    bytes.resize(4);
    memcpy(bytes.data(), &num, sizeof (num));
    reverse(bytes.begin(), bytes.end());
}

EcuDownLoader::EcuDownLoader(const string &name)
    : m_taskName(name)
{

}

EcuDownLoader::~EcuDownLoader()
{
    if(doIpIns)
        destroyDoipInstance(doIpIns);
}

string EcuDownLoader::getTaskName()
{
    return m_taskName;
}

int EcuDownLoader::startDownloader(DyUdsDownloadLib::ProgrammingNotifyFunc cb, DyUdsDownloadLib::DownloadProgressFunc mprogressCb)
{
    m_noticeInformationCpp.name = m_taskName;
    programmingCb = cb;
    progressCb = mprogressCb;
    if (m_isdownloadRunning)
    {
        return DyUdsDownloadLib::RESULT::DOWNLOAD_ISRUNNING;
    }
    if (m_downLoadThread.joinable())
        m_downLoadThread.join();
    {
        std::unique_lock l(infoMutex);
        TaskRunInfoQueue=queue<TaskRunInfo>();
    }
    runProgramCallback("###Task Start###", 0, DyUdsDownloadLib::ProgramState::TASK_RESTART);
    int ret = configChannelParameter();
    if (ret)
    {
        runProgramCallback("Config Channel Paramiter Fail!", CONFIG_CHANNEL_PARAMIT_ERROR, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
        return ret;
    }
    m_isdownloadRunning = true;
    userStopDownLoad=false;
    m_downLoadThread = thread([this](){
        /// @date: 2026.04.28 change by mahg
        /// @brief:等待ECU唤醒
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        int ret = beforeDownLoad();
        if (ret)
        {
            m_isdownloadRunning = false;
            return;
        }
        ret = startDownLoad();
        if (ret)
        {
            m_isdownloadRunning = false;
            return;
        }
        ret = afterDownLoad();
        if (ret)
        {
            m_isdownloadRunning = false;
            return;
        }
        runProgramCallback("Download success", ret, DyUdsDownloadLib::ProgramState::PROGRAME_SUCCESS);
        runProgramCallback("###Task End###", ret, DyUdsDownloadLib::ProgramState::PROGRAME_SUCCESS);
        m_isdownloadRunning = false;
    });
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int EcuDownLoader::stopDownloader()
{
    userStopDownLoad=true;
    if(m_downLoadThread.joinable())
        m_downLoadThread.join();
    m_isdownloadRunning=false;
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

void EcuDownLoader::setDownLoadInsTransPort(DyUdsDownloadLib::TransProtocol protocol, const string &chnName)
{
    m_protocol = protocol;
    if(protocol==DyUdsDownloadLib::TransProtocol::TransByDoCan)
        m_channelName = chnName;
    else
        m_EcuiPAddr=chnName;
}

DyUdsDownloadLib::TransProtocol EcuDownLoader::getUsedProtocol()
{
    return m_protocol;
}

void EcuDownLoader::getRunState(int &state, int &err, int &progress, char *errInfo, int errInfoLen)
{
    state=m_noticeInformationCpp.runstate.state;
    err= m_noticeInformationCpp.runstate.error;
    progress= m_noticeInformationCpp.runstate.progress;
    std::shared_lock lock(smutex);
    strncpy(errInfo,m_noticeInformationCpp.runstate.errorInfo.c_str(),errInfoLen);
}

int EcuDownLoader::getRunState()
{
    return m_noticeInformationCpp.runstate.state;
}

int EcuDownLoader::testConnect()
{
    int ret = enterDownLoadSession();
    return ret;
}

string EcuDownLoader::getUsedChnName() const
{
    if(!m_isdownloadRunning)
        return "";
    return m_protocol==DyUdsDownloadLib::TransByDoCan?m_channelName:m_EcuiPAddr;
}

string EcuDownLoader::getWillUseChnName() const
{
    return m_protocol==DyUdsDownloadLib::TransByDoCan?m_channelName:m_EcuiPAddr;
}

int EcuDownLoader::readOneRunInfo(uint64_t *timestamp, int *error, char *programeInfo, int programeInfoLen)
{
    std::unique_lock lock(infoMutex);
    if(TaskRunInfoQueue.empty())
        return NO_INFO_TOBE_READ;
    auto info=TaskRunInfoQueue.front();
    TaskRunInfoQueue.pop();
    *timestamp=info.timestamp;
    *error=info.error;
    strncpy(programeInfo,info.infoStr.c_str(),programeInfoLen);
    return DyUdsDownloadLib::SUCCESS;
}

int EcuDownLoader::configChannelParameter()
{
    auto& diagnoseParameter = pVbfDownLoaderManager->getDiagnoseParameter();
    if (m_protocol == DyUdsDownloadLib::TransProtocol::TransByDoCan)
    {
        int ret = OpenCanChn(m_channelName.data(), 10000);
        if (ret)
            return DyUdsDownloadLib::RESULT::OPENCHANNEL_ERROR;
        ret = EnableRecvByCanChn(m_channelName.data(), true);
        if (ret)
            return DyUdsDownloadLib::RESULT::OPENCHANNEL_ERROR;
        // 默认将设备设置为fifo模式
        SetCanTxQueueType(m_channelName.data(), 1);
        // 配置通道参数
        if (diagnoseParameter.transPara.docanPara.useUserTransParamit)
        {
            SamplePoint sampleList[127];
            c_uint16_t len = sizeof(sampleList) / sizeof(DeBusDevice::SamplePoint);
            ret = GetCanSamplePointList(m_channelName.data(), diagnoseParameter.transPara.docanPara.userTransParamit.abitBaudrate, sampleList, &len, false);
            if (ret)
            {
                return DyUdsDownloadLib::RESULT::CONFIG_CHANNEL_PARAMIT_ERROR;
            }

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
            {
                return DyUdsDownloadLib::RESULT::CONFIG_CHANNEL_PARAMIT_ERROR;
            }

            len = sizeof(sampleList) / sizeof(DeBusDevice::SamplePoint);
            ret = GetCanSamplePointList(m_channelName.data(),diagnoseParameter.transPara.docanPara.userTransParamit.dbitBaudrate, sampleList, &len, true);
            if (ret)
            {
                return DyUdsDownloadLib::RESULT::CONFIG_CHANNEL_PARAMIT_ERROR;
            }

            f = INFINITY;
            useds = nullptr;
            for(int i = 0; i < len; i++){
                auto minus=abs(sampleList[i].sample - diagnoseParameter.transPara.docanPara.userTransParamit.dbitSamplePoint);
                if(minus < f)
                {
                    useds = &sampleList[i];
                    f = minus;
                }
            }
            ret = SetCanSamplePoint(m_channelName.data(), useds, true, true);
            if (ret)
            {
                return DyUdsDownloadLib::RESULT::CONFIG_CHANNEL_PARAMIT_ERROR;
            }
        }
        ret = EnableDoCanByChn(m_channelName.data(), true);
        if (ret)
        {
            return DyUdsDownloadLib::RESULT::CONFIG_DIAGNOSE_PARAMIT_ERROR;
        }

        ret = SetDoCanIds(m_channelName.data(), diagnoseParameter.transPara.docanPara.requestId, diagnoseParameter.transPara.docanPara.responseId);
        if (ret)
        {
            return DyUdsDownloadLib::RESULT::CONFIG_DIAGNOSE_PARAMIT_ERROR;
        }
        ret = SetCanfdOption(m_channelName.data(), true, diagnoseParameter.transPara.docanPara.enableBrs);
        if (ret)
            return DyUdsDownloadLib::RESULT::CONFIG_DIAGNOSE_PARAMIT_ERROR;
        ret = EnableDoCanCanfd(m_channelName.data(), diagnoseParameter.transPara.docanPara.diagnoseOnCanfd, diagnoseParameter.transPara.docanPara.dlc);
        if (ret)
            return DyUdsDownloadLib::RESULT::CONFIG_DIAGNOSE_PARAMIT_ERROR;
        ret = SetDoCanReqPadding(m_channelName.data(), diagnoseParameter.transPara.docanPara.framePadding, diagnoseParameter.transPara.docanPara.enableFPadding);
        if (ret)
            return DyUdsDownloadLib::RESULT::CONFIG_DIAGNOSE_PARAMIT_ERROR;
        ret = SetDoCanFlowControlPadding(m_channelName.data(), diagnoseParameter.transPara.docanPara.fcPadding, diagnoseParameter.transPara.docanPara.enableFcPadding);
        if (ret)
            return DyUdsDownloadLib::RESULT::CONFIG_DIAGNOSE_PARAMIT_ERROR;
        if (diagnoseParameter.enableTesterPresent)
        {
            c_uint8_t option = 0x0;
            if (diagnoseParameter.transPara.docanPara.enableBrs)
            {
                option |= 0x1 << 6;
            }
            ret = StartDoCanAutoTesterPresent(m_channelName.data(), option, 2000, nullptr);
            if (ret)
                return DyUdsDownloadLib::RESULT::START_AUTO_TESTER_PRESENT_ERROR;
        }
    }
    else if(m_protocol == DyUdsDownloadLib::TransProtocol::TransByDoIp)
    {
        //设置DOIP参数
        if(!doIpIns)
            createDoipInstance(&doIpIns);
        auto& doippara=diagnoseParameter.transPara.dopIpPara;
        setMaxRespTime(doIpIns,10000);
        setDoipAddress(doIpIns,doippara.sourceAddr,doippara.targetAddr);
        setConnectTcpType(doIpIns,false);
        if(strlen((char*)doippara.interfaceIp))
        {
            setUserSrcIp(doIpIns,true,(char*)doippara.interfaceIp,0);
        }
        if(m_EcuiPAddr.empty())
            return DyUdsDownloadLib::RESULT::INVALID_ECU_IP_ADDR;
        setConnectECUDirectly(doIpIns,true,m_EcuiPAddr.c_str());
        setRoatingActiveType(doIpIns,doippara.routineActiveType);
        setDisableRoatingActive(doIpIns,doippara.disableroutineActive);

    }
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int EcuDownLoader::enterDownLoadSession()
{
    runProgramCallback("Prepare to download.", DyUdsDownloadLib::RESULT::SUCCESS, DyUdsDownloadLib::ProgramState::BEFORE_PROGRAM);
    auto& diagnoseParameter = pVbfDownLoaderManager->getDiagnoseParameter();
    vector<char> responseData;
    // 1002
    int ret = sendReqWaitResp(ProgrameSession, responseData);
    if (ret || !responseData.size() || responseData.at(0) != 0x50)
    {
        runProgramCallback("Enter download session fail!", DyUdsDownloadLib::RESULT::ERROR_ENTER_DOWNLOAD_SESSION, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
        return DyUdsDownloadLib::RESULT::ERROR_ENTER_DOWNLOAD_SESSION;
    }
    runProgramCallback("Enter download session success.", ret, DyUdsDownloadLib::ProgramState::BEFORE_PROGRAM);
    // 2701
    /// @date: 2026.04.24 change by MAHG
    /// @brief:哈曼这边测试进入编程会话后必须等一会再解锁，不能立即解锁
    std::this_thread::sleep_for(std::chrono::milliseconds(diagnoseParameter.unlockParameter.delayAfterSession));
    runProgramCallback("Request Unlock.", ret, DyUdsDownloadLib::ProgramState::BEFORE_PROGRAM);
    responseData.clear();
    vector<char> reqSeedArr;
    reqSeedArr.push_back(0x27);
    reqSeedArr.push_back(diagnoseParameter.unlockParameter.unlockLevel);
    std::cout << QTime::currentTime().toString("HH:mm:ss.zzz").toStdString() << std::endl;
    ret = sendReqWaitResp(reqSeedArr, responseData);

    if (ret || !responseData.size() || responseData.at(0) != 0x67)
    {
        runProgramCallback("Unlock fail", DyUdsDownloadLib::RESULT::ERROR_REQUEST_UNLOCK_KEY, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
        return DyUdsDownloadLib::RESULT::ERROR_REQUEST_UNLOCK_KEY;
    }
    // 获取请求的seed存储在responseData
    responseData.erase(responseData.begin(), responseData.begin() + 2);

    if(responseData.empty()) //已经解锁了（重复调用27 XX场景）
    {
        runProgramCallback("Unlock success", ret, DyUdsDownloadLib::ProgramState::BEFORE_PROGRAM);
        return DyUdsDownloadLib::RESULT::SUCCESS;
    }
    c_int32_t calret;
    vector<char> key(128,'\0');
    c_uint16_t keysize;
    vector<char> reqData;
    reqData.push_back(0x27);
    reqData.push_back(diagnoseParameter.unlockParameter.unlockLevel+1);
    // 用戶指定key进行解锁
    if (!diagnoseParameter.unlockParameter.calKeyFromDll)
    {
        reqData.insert(reqData.end(), diagnoseParameter.unlockParameter.userKey.begin(), diagnoseParameter.unlockParameter.userKey.end());
        vector<char> responseData;
        int ret = sendReqWaitResp(reqData, responseData);
        if (ret || !responseData.size() || responseData[0] != 0x67)
        {
            runProgramCallback("Unlock fail", ERROR_UNLOCK_FAIL, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
            return DyUdsDownloadLib::RESULT::UNLOCK_FAIL;
        }
    }
    else
    {
        QElapsedTimer time;
        time.start();
        ret = calcUdsKeyFromSeed(diagnoseParameter.unlockParameter.calcKeyDllPath.data(),
                                 (c_uint8_t*)responseData.data(),
                                 responseData.size(),
                                 diagnoseParameter.unlockParameter.unlockLevel,
                                 diagnoseParameter.unlockParameter.calcKeyVariant.data(),
                                 diagnoseParameter.unlockParameter.calcOption.data(),
                                 &calret,
                                 (c_uint8_t*)key.data(),
                                 key.size(),
                                 &keysize);
        qDebug()<<"Calc key need:"<<time.elapsed()<<"ms";
        if (ret)
        {
            runProgramCallback("Calc Key fail", CALC_KEY_ERROR, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
            return DyUdsDownloadLib::RESULT::CALC_KEY_ERROR;
        }
        key.resize(keysize);
        vector<char> reqData;
        reqData.push_back(0x27);
        reqData.push_back(diagnoseParameter.unlockParameter.unlockLevel+1);
        reqData.insert(reqData.end(), key.begin(), key.end());
        ret = sendReqWaitResp(reqData, responseData);
        if (ret || !responseData.size() || responseData[0] != 0x67)
        {
            runProgramCallback("Unlock fail", DyUdsDownloadLib::RESULT::ERROR_UNLOCK_FAIL, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
            return DyUdsDownloadLib::RESULT::ERROR_UNLOCK_FAIL;
        }
    }
    runProgramCallback("Unlock success", ret, DyUdsDownloadLib::ProgramState::BEFORE_PROGRAM);
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int EcuDownLoader::startDownLoad()
{
    auto& diagnosePara = pVbfDownLoaderManager->getDiagnoseParameter();
    auto& loadedFiles = pVbfDownLoaderManager->getLoadedFiles();
    unsigned long long totalSize = 0;
    unsigned long long flushSize = 0;

    // 每次刷写文件前进入编程会话
    int ret = enterDownLoadSession();
    if(ret)
    {
        return DyUdsDownloadLib::RESULT::ENTER_PROGRAM_SESSION_FAIL;
    }
    if(userStopDownLoad)
        return DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK;
    for (const auto &loadedFile: loadedFiles)
    {
        for (const auto &block: loadedFile.second->vbfInfo.dataBlocks)
        {
            totalSize += block.data.size();
        }
    }
    for (const auto &loadedFile: loadedFiles)
    {
        /// @date: 2026.04.27 change by mahg
        /// @brief:刷写一个文件前根据用户定义的delay时间进行等待
//        std::this_thread::sleep_for(std::chrono::milliseconds(loadedFile.second->delayBeforeFlash));
//        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        /// @date: 2026.04.27 change by mahg
        /// @brief:分析哈曼的日志，有些ECU不需要重复进入编程会话，增加一个条件控制
        if(loadedFile.second->needReEnterProgramSession)
        {
            ret = enterDownLoadSession();
            if(ret)
            {
                return DyUdsDownloadLib::RESULT::ENTER_PROGRAM_SESSION_FAIL;
            }
        }


        if(userStopDownLoad)
            return DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK;

        // 执行每个文件刷写前用户自定义服务
        if(!loadedFile.second->beforeFlush.empty())
        {
            runProgramCallback("Start Run User Services before this file download.", 0, DyUdsDownloadLib::ProgramState::PROGRAMMING);
        }
        for (const auto &userDefineService: loadedFile.second->beforeFlush)
        {
            vector<char> reqData;
            reqData.push_back(userDefineService.serviceId);
            reqData.insert(reqData.end(), userDefineService.reqdata.begin(), userDefineService.reqdata.end());
            vector<char> respData;
            int ret = sendReqWaitResp(reqData, respData);
            if (ret || search(respData.begin(), respData.end(),
                              userDefineService.checkedRespData.begin(), userDefineService.checkedRespData.end()) == respData.end())
            {
                runProgramCallback("Run user service " + userDefineService.serviceName + "fail", USERSERVICE_ERROR, DyUdsDownloadLib::ProgramState::PROGRAMMING);
                return DyUdsDownloadLib::RESULT::USERSERVICE_ERROR;
            }
            runProgramCallback("Run user service " + userDefineService.serviceName + "success", ret, DyUdsDownloadLib::ProgramState::PROGRAMMING);
            if(userStopDownLoad)
            {
                runProgramCallback("User abort the downloading!", DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK, DyUdsDownloadLib::ProgramState::PROGRAMMING);
                return DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK;
            }
        }
        runProgramCallback("Begin download " + loadedFile.second->vbfPath, DyUdsDownloadLib::RESULT::SUCCESS, DyUdsDownloadLib::ProgramState::PROGRAMMING);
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
            {
                runProgramCallback("Run routine erase flash fail", ERASE_FAIL, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
                return DyUdsDownloadLib::RESULT::ERASE_FAIL;
            }
            runProgramCallback("Run routine erase flash success", ret, DyUdsDownloadLib::ProgramState::PROGRAMMING);
            if(userStopDownLoad)
            {
                runProgramCallback("User abort the downloading!", DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK, DyUdsDownloadLib::ProgramState::PROGRAMMING);
                return DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK;
            }
        }

        runProgramCallback("Start transfer data.", 0, DyUdsDownloadLib::ProgramState::PROGRAMMING);
        for (const auto &dataBlock: loadedFile.second->vbfInfo.dataBlocks)
        {
            // 开始执行download操作
            // 34
            vector<char> reqData = makeService0x34Data(0, dataBlock.startAddress, dataBlock.length);
            vector<char> respData;

            int ret = sendReqWaitResp(reqData, respData);
            if (ret || (respData.size() > 1 && respData[0] != 0x74))
            {
                runProgramCallback("Req download fail", ERROR_0x34, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
                return DyUdsDownloadLib::RESULT::ERROR_0x34;
            }
            if(userStopDownLoad)
            {
                runProgramCallback("User abort the downloading!", DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
                return DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK;
            }
            // 计算36服务一个block的大小
            int blockSize = parse0x34Response(respData);
            qDebug() << "blockSize" << blockSize;
            // 除去 service id 与 subfunction id
            blockSize -= 2;
            vector<char> blockData = dataBlock.data;
            int lastBlock = 0;
            while (blockData.size()) {
                vector<char> respData;
                vector<char> data_0x36 = pack0x36SendData(blockData, lastBlock, blockSize);
                int ret = sendReqWaitResp(data_0x36, respData);
                if (ret || !respData.size() || respData[0] != 0x76)
                {
                    qDebug() << "pack0x36SendData" << ret;
                    qDebug() << QByteArray(respData.data(), respData.size()).toHex().toUpper();
                    runProgramCallback("Data Transfer Fail", ERROR_36xx, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
                    return DyUdsDownloadLib::RESULT::ERROR_36xx;
                }
                flushSize += data_0x36.size() - 2;
                int progress = ((double)flushSize / (double)totalSize) * 100;
                runProgressCallback(progress);
                if(userStopDownLoad)
                {
                    runProgramCallback("User abort the downloading!", DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
                    return DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK;
                }
            }
            ret = sendReqWaitResp(EndTranster, respData);
            if (ret || !respData.size() || respData[0] != 0x77)
            {
                qDebug()<<"exit tran ret:"<<ret;
                runProgramCallback("Exit Data Transfer Fail", ERROR_0x37, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
                return DyUdsDownloadLib::RESULT::ERROR_0x37;
            }
            if(userStopDownLoad)
            {
                runProgramCallback("User abort the downloading!", DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
                return DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK;
            }
            if (diagnosePara.routingIdDef.checkCrcId.id > 0)
            {
                vector<char> startAddress;
                vector<char> length;
                vector<char> responseData;
                convertBytesOrder(startAddress, dataBlock.startAddress);
                convertBytesOrder(length, dataBlock.length);
                vector<char> checkCrcPara;
                checkCrcPara.insert(checkCrcPara.end(), startAddress.begin(), startAddress.end());
                checkCrcPara.insert(checkCrcPara.end(), length.begin(), length.end());

                vector<char> checkCrcData = makeRoutingControlData(diagnosePara.routingIdDef.checkCrcId.id, diagnosePara.routingIdDef.checkCrcId.type, checkCrcPara);
                int ret = sendReqWaitResp(checkCrcData, responseData);
                if (ret || !responseData.size() || responseData[0] != 0x71)
                {
                    runProgramCallback("Run Calc CRC Routine Fail", CALC_CRC32_FAIL, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
                    return DyUdsDownloadLib::RESULT::CALC_CRC32_FAIL;
                }

            }

        }
        runProgramCallback("Transfer data success.", 0, DyUdsDownloadLib::ProgramState::PROGRAMMING);
        runProgramCallback("Download " + loadedFile.second->vbfPath + " success", ret, DyUdsDownloadLib::ProgramState::PROGRAMMING);
        if (loadedFile.second->vbfInfo.callAddr)
        {
            vector<char> callAddrPara;
            convertBytesOrder(callAddrPara, loadedFile.second->vbfInfo.callAddr);
            vector<char> runcalladdrdata = makeRoutingControlData(diagnosePara.routingIdDef.activeSecBootloaderId.id, diagnosePara.routingIdDef.activeSecBootloaderId.type, callAddrPara);
            vector<char> responseData;
            ret=sendReqWaitResp(runcalladdrdata, responseData, 15000);
            if(ret || !responseData.size() || responseData[0] != 0x71)
            {
                runProgramCallback("Run call active bootloader routine fail", CALL_FAIL, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
                return DyUdsDownloadLib::RESULT::CALL_FAIL;
            }

            runProgramCallback("Run call active bootloader routine success", ret, DyUdsDownloadLib::ProgramState::PROGRAMMING);
        }

        // 执行每个文件刷写后用户自定义服务
        if(!loadedFile.second->afterFlush.empty())
        {
            runProgramCallback("Start Run User Services after this file download.", 0, DyUdsDownloadLib::ProgramState::PROGRAMMING);
        }
        for (const auto &userDefineService: loadedFile.second->afterFlush)
        {
            vector<char> reqData = userDefineService.reqdata;
            vector<char> respData;
            int ret = sendReqWaitResp(reqData, respData);
            if (ret || search(respData.begin(), respData.end(),
                              userDefineService.checkedRespData.begin(), userDefineService.checkedRespData.end()) == respData.end())
            {
                runProgramCallback("Run user service " + userDefineService.serviceName + " fail", USERSERVICE_ERROR, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
                return DyUdsDownloadLib::RESULT::USERSERVICE_ERROR;
            }
            runProgramCallback("Run user service " + userDefineService.serviceName + " success", ret, DyUdsDownloadLib::ProgramState::PROGRAMMING);
            if(userStopDownLoad)
            {
                runProgramCallback("User abort the downloading!", DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
                return DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK;
            }
        }
    }
    if (diagnosePara.routingIdDef.CheckValidApplicationId.id > 0)
    {
        vector<char> protocolData;
        vector<char> responseData;
        vector<char> requestData = makeRoutingControlData(diagnosePara.routingIdDef.CheckValidApplicationId.id, diagnosePara.routingIdDef.CheckValidApplicationId.type, protocolData);
        ret=sendReqWaitResp(requestData, responseData, 15000);
        if (ret || !responseData.size() || responseData[0] != 0x71)
        {
            runProgramCallback("Run Check Valid Application Id Routine fail", CHECK_VALID_APPLICATIONID_ERROR, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
            return DyUdsDownloadLib::RESULT::CHECK_VALID_APPLICATIONID_ERROR;
        }
        runProgramCallback("Application Check Valid Success.", DyUdsDownloadLib::RESULT::SUCCESS, DyUdsDownloadLib::ProgramState::PROGRAMMING);
    }
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int EcuDownLoader::sendReqWaitResp(const vector<char> &requsetData, vector<char> &responseData, int maxWaitTimeNrc)
{
    auto& diagnoseParameter = pVbfDownLoaderManager->getDiagnoseParameter();
    c_uint8_t nrc78 = 0;
    c_uint16_t maxResp = 4095;
    char respData[4095];
    int ret;
    if(m_protocol==TransProtocol::TransByDoCan)
    {
        ret = SendDoCanDataWaitResp(m_channelName.data(), (c_uint8_t*)requsetData.data(), requsetData.size(), diagnoseParameter.transPara.docanPara.enableBrs,
                                    3000, true, 10000, maxWaitTimeNrc, &nrc78, (c_uint8_t*)respData, &maxResp);
        if(ret)
            return ret;
        responseData.clear();
        responseData.insert(responseData.end(), respData, respData + maxResp);
    }
    else
    {
        int sid=requsetData.at(0);
        int ackType,ackCode,respLen;
        if(requsetData.size()<=1)
            ret= sendRequestWaitResponse(doIpIns,sid,nullptr,0,&ackType,&ackCode,respData,4095,&respLen);
        else
            ret= sendRequestWaitResponse(doIpIns,sid,const_cast<char*>(requsetData.data()+1),requsetData.size()-1,&ackType,&ackCode,respData,4095,&respLen);
        if(ret)
            return ret;
        responseData=std::vector<char>(respData,respData+respLen);
    }

    return 0;
}

vector<char> EcuDownLoader::makeService0x34Data(char dataFormuaIdentifer, int startAddr, int dataLen)
{
    vector<char> reqData;
    reqData.push_back(0x34);
    reqData.push_back(dataFormuaIdentifer);
    reqData.push_back(0x44);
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
        int mid = (uint8_t)resp.at(i + 2);
        ret += (mid << (identifier - 1 - i) * 8);
    }
    return ret;
}

vector<char> EcuDownLoader::pack0x36SendData(vector<char> &resp, int& lastBlock, int blockSize)
{
    vector<char> blockData;
    blockData.push_back(0x36);
    blockData.push_back(++lastBlock);
    if ((int)resp.size() < blockSize)
    {
        blockData.insert(blockData.end(), resp.begin(), resp.end());
        resp.clear();
        return blockData;
    }
    blockData.insert(blockData.end(), resp.begin(), resp.begin() + blockSize);
    resp.erase(resp.begin(), resp.begin() + blockSize);
    return blockData;
}

vector<char> EcuDownLoader::makeRoutingControlData(uint16_t routingId, int routingControltype, vector<char> &para)
{
    //routingControltype:1启动，2停止，3：请求结果
    vector<char> ret;
    ret.push_back(0x31);
    ret.push_back(routingControltype);
    vector<char> routingIdVec;
    convertBytesOrderUint16(routingIdVec, routingId);
    ret.insert(ret.end(), routingIdVec.begin(), routingIdVec.end());
    ret.insert(ret.end(), para.begin(), para.end());
    return ret;
}

void EcuDownLoader::runProgramCallback(const string &errinfo, int ret, DyUdsDownloadLib::ProgramState state)
{
    using namespace std::chrono;
    {
        std::unique_lock l(infoMutex);
        TaskRunInfoQueue.push(TaskRunInfo{});
        TaskRunInfo& info=TaskRunInfoQueue.back();
        info.timestamp=duration_cast<milliseconds>(
                             system_clock::now().time_since_epoch()
                             ).count();
        info.infoStr=errinfo;
        info.error=ret;
    }

    m_noticeInformationCpp.name = m_taskName;
    m_noticeInformationCpp.runstate.error = ret;
    {
        std::unique_lock lock(smutex);
        m_noticeInformationCpp.runstate.errorInfo = errinfo;
    }
    m_noticeInformationCpp.runstate.state = state;
    DyUdsDownloadLib::NoticeInformation m_noticeInformation;
    if (programmingCb)
    {
        m_noticeInformation.name = m_noticeInformationCpp.name.data();
        m_noticeInformation.runstate.error = m_noticeInformationCpp.runstate.error;
        m_noticeInformation.runstate.errorInfo = m_noticeInformationCpp.runstate.errorInfo.data();
        m_noticeInformation.runstate.state = m_noticeInformationCpp.runstate.state;
        programmingCb(&m_noticeInformation);
    }
}

void EcuDownLoader::runProgressCallback(int progress)
{
    if (progressCb)
    {
        progressCb(progress);
    }
    m_noticeInformationCpp.runstate.progress=progress;
}

int EcuDownLoader::enterDefaultSession()
{
    vector<char> responseData;
    int ret = sendReqWaitResp(DefaultSession, responseData);
    return ret;
}

int EcuDownLoader::enterExtendSession(int level, ProgramState currentState)
{
    auto& diagnoseParameter = pVbfDownLoaderManager->getDiagnoseParameter();
    vector<char> responseData;
    // 1002
    int ret = sendReqWaitResp(ExtendSession, responseData);
    if (ret || !responseData.size() || responseData.at(0) != 0x50)
    {
        runProgramCallback("Enter extend session fail!", DyUdsDownloadLib::RESULT::ENTER_EXTENDED_SESSION_FAIL, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
        return DyUdsDownloadLib::RESULT::ENTER_EXTENDED_SESSION_FAIL;
    }
    runProgramCallback("Enter extend session success.", ret, currentState);
    if(level){
        std::this_thread::sleep_for(std::chrono::milliseconds(diagnoseParameter.unlockParameter.delayAfterSession));
        runProgramCallback("Request Unlock.", ret, currentState);
        responseData.clear();
        vector<char> reqSeedArr;
        reqSeedArr.push_back(0x27);
        reqSeedArr.push_back(level);
        std::cout << QTime::currentTime().toString("HH:mm:ss.zzz").toStdString() << std::endl;
        ret = sendReqWaitResp(reqSeedArr, responseData);

        if (ret || !responseData.size() || responseData.at(0) != 0x67)
        {
            runProgramCallback("Unlock fail", DyUdsDownloadLib::RESULT::ERROR_REQUEST_UNLOCK_KEY, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
            return DyUdsDownloadLib::RESULT::ERROR_REQUEST_UNLOCK_KEY;
        }
        // 获取请求的seed存储在responseData
        responseData.erase(responseData.begin(), responseData.begin() + 2);

        if(responseData.empty()) //已经解锁了（重复调用27 XX场景）
        {
            runProgramCallback("Unlock success", ret, DyUdsDownloadLib::ProgramState::BEFORE_PROGRAM);
            return DyUdsDownloadLib::RESULT::SUCCESS;
        }
        c_int32_t calret;
        vector<char> key(128,'\0');
        c_uint16_t keysize;
        vector<char> reqData;
        reqData.push_back(0x27);
        reqData.push_back(level+1);
        // 用戶指定key进行解锁
        if (!diagnoseParameter.unlockParameter.calKeyFromDll)
        {
            reqData.insert(reqData.end(), diagnoseParameter.unlockParameter.userKey.begin(), diagnoseParameter.unlockParameter.userKey.end());
            vector<char> responseData;
            int ret = sendReqWaitResp(reqData, responseData);
            if (ret || !responseData.size() || responseData[0] != 0x67)
            {
                runProgramCallback("Unlock fail", ERROR_UNLOCK_FAIL, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
                return DyUdsDownloadLib::RESULT::UNLOCK_FAIL;
            }
        }
        else
        {
            ret = calcUdsKeyFromSeed(diagnoseParameter.unlockParameter.calcKeyDllPath.data(),
                                     (c_uint8_t*)responseData.data(),
                                     responseData.size(),
                                     level,
                                     diagnoseParameter.unlockParameter.calcKeyVariant.data(),
                                     diagnoseParameter.unlockParameter.calcOption.data(),
                                     &calret,
                                     (c_uint8_t*)key.data(),
                                     key.size(),
                                     &keysize);
            if (ret)
            {
                runProgramCallback("Calc Key fail", CALC_KEY_ERROR, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
                return DyUdsDownloadLib::RESULT::CALC_KEY_ERROR;
            }
            key.resize(keysize);
            vector<char> reqData;
            reqData.push_back(0x27);
            reqData.push_back(level+1);
            reqData.insert(reqData.end(), key.begin(), key.end());
            ret = sendReqWaitResp(reqData, responseData);
            if (ret || !responseData.size() || responseData[0] != 0x67)
            {
                runProgramCallback("Unlock fail", DyUdsDownloadLib::RESULT::ERROR_UNLOCK_FAIL, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
                return DyUdsDownloadLib::RESULT::ERROR_UNLOCK_FAIL;
            }
        }
        runProgramCallback("Unlock success", ret, currentState);
    }
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int EcuDownLoader::beforeDownLoad()
{
    runProgramCallback("Start Before Download Service.", DyUdsDownloadLib::RESULT::SUCCESS, DyUdsDownloadLib::ProgramState::BEFORE_PROGRAM);
    auto& SessInfo=pVbfDownLoaderManager->getBPSRunSession();
    int ret;
    if(SessInfo.session==1)
    {
        ret = enterDefaultSession(); //进入默认会话
        if (ret)
        {
            runProgramCallback("Enter default session fail", DyUdsDownloadLib::RESULT::ENTER_DEFAULT_SESSION_ERROR, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
            return DyUdsDownloadLib::RESULT::ENTER_DEFAULT_SESSION_ERROR;
        }
    }
    else
    {
        ret=enterExtendSession(SessInfo.SecurityLevel,DyUdsDownloadLib::ProgramState::BEFORE_PROGRAM);
        if(ret)
        {
            return ret;
        }
    }
    auto diagPara = pVbfDownLoaderManager->getDiagnoseParameter();
    if (diagPara.routingIdDef.CheckProgrammingPreconditionsId.id >= 0) //编程条件检查
    {
        auto tmpVec = vector<char>();
        auto byarr = makeRoutingControlData(diagPara.routingIdDef.CheckProgrammingPreconditionsId.id, 0x01, tmpVec);
        vector<char> resp;
        ret = sendReqWaitResp(byarr, resp, 5000);
        if (ret)
        {
            runProgramCallback("Check programming preconditions id fail", DyUdsDownloadLib::RESULT::CHECK_PROGRAM_ID_ERROR, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
            return DyUdsDownloadLib::RESULT::CHECK_PROGRAM_ID_ERROR;
        }
    }
    // 执行刷写流程执行前用户自定义服务
    vector<char> req;
    vector<char> responseData;
    auto userDefineService = pVbfDownLoaderManager->getUserServiceInFlush();
    for (auto &service: userDefineService.serviceBeforeFlush)
    {

        req.clear();
        req.push_back(service.serviceId);
        req.insert(req.end(), service.reqdata.begin(), service.reqdata.end());
        ret = sendReqWaitResp(req, responseData);
        if (ret || !responseData.size() || search(responseData.begin(), responseData.end(),
                                                  service.checkedRespData.begin(), service.checkedRespData.end()) == responseData.end())
        {
            runProgramCallback("Run user service " + service.serviceName + " fail", DyUdsDownloadLib::RESULT::USERSERVICE_ERROR, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
            return DyUdsDownloadLib::RESULT::USERSERVICE_ERROR;
        }
        runProgramCallback("Run user service " + service.serviceName + " success", ret, DyUdsDownloadLib::ProgramState::BEFORE_PROGRAM);

        if(userStopDownLoad)
        {
          runProgramCallback("User abort the downloading!", DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
          return DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK;
        }
    }
    return DyUdsDownloadLib::RESULT::SUCCESS;
}

int EcuDownLoader::afterDownLoad()
{
    auto userDefineService = pVbfDownLoaderManager->getUserServiceInFlush();
    if(!userDefineService.serviceAfterFlush.empty())
        runProgramCallback("Start After Download Service.", DyUdsDownloadLib::RESULT::SUCCESS, DyUdsDownloadLib::ProgramState::AFTER_PROGRAMMING);
    auto& sessInfo=pVbfDownLoaderManager->getAPSRunSession();
    int ret;
    if(sessInfo.session==1)
    {
        ret = enterDefaultSession();// 从编程会话退回到默认会话
        if (ret)
        {
            runProgramCallback("Enter default session fail", DyUdsDownloadLib::RESULT::ENTER_DEFAULT_SESSION_ERROR, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
            return DyUdsDownloadLib::RESULT::ENTER_DEFAULT_SESSION_ERROR;
        }
        runProgramCallback("Enter default session success", DyUdsDownloadLib::RESULT::SUCCESS, DyUdsDownloadLib::ProgramState::AFTER_PROGRAMMING);
    }
    else
    {
        ret=enterExtendSession(sessInfo.SecurityLevel,DyUdsDownloadLib::ProgramState::AFTER_PROGRAMMING);
        if(ret)
            return ret;
    }
    // 处理下载完的服务
    // 执行刷写流程执行完之后用户自定义服务
    vector<char> req;
    vector<char> responseData;

    for (auto &service: userDefineService.serviceAfterFlush)
    {
        req.clear();
        req.push_back(service.serviceId);
        req.insert(req.end(), service.reqdata.begin(), service.reqdata.end());
        ret = sendReqWaitResp(req, responseData);
        if (ret || !responseData.size() || search(responseData.begin(), responseData.end(),
                                                  service.checkedRespData.begin(), service.checkedRespData.end()) == responseData.end())
        {
            runProgramCallback("Run User Service " + service.serviceName + " Fail", DyUdsDownloadLib::RESULT::USERSERVICE_ERROR, DyUdsDownloadLib::ProgramState::AFTER_PROGRAMMING);
            return DyUdsDownloadLib::RESULT::USERSERVICE_ERROR;
        }
        runProgramCallback("Run user service " + service.serviceName + " success", ret, DyUdsDownloadLib::ProgramState::AFTER_PROGRAMMING);
        if(userStopDownLoad)
        {
            runProgramCallback("User abort the downloading!", DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK, DyUdsDownloadLib::ProgramState::AFTER_PROGRAMMING);
            return DyUdsDownloadLib::RESULT::USER_STOP_OWNLOAD_TASK;
        }
    }
    //退回默认会话
    if(sessInfo.session!=1)
    {
        ret=enterDefaultSession();
        if (ret)
        {
            runProgramCallback("Enter default session fail", DyUdsDownloadLib::RESULT::ENTER_DEFAULT_SESSION_ERROR, DyUdsDownloadLib::ProgramState::PROGRAME_BREAK);
            return DyUdsDownloadLib::RESULT::ENTER_DEFAULT_SESSION_ERROR;
        }
        runProgramCallback("Enter default session success", DyUdsDownloadLib::RESULT::SUCCESS, DyUdsDownloadLib::ProgramState::AFTER_PROGRAMMING);
    }
    return DyUdsDownloadLib::RESULT::SUCCESS;
}
