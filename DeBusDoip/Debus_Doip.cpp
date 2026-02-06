#include "Debus_Doip.h"
#include "doip/prot_iso13400.h"
#define SPDLOG_WCHAR_FILENAMES
#include "log.h"
#include <string.h>
#include <tchar.h>
#include <iostream>
#include <io.h>
#include <windows.h>
#include <doip/doipmanager.h>

#define LOG_FILE_SIZE       (64*1024*1024)
#define LOG_FILE_NUMBER     16
static bool isSpdLogUsed=false;

void doIpInit()
{
  if(!doipManager)
    doipManager.reset(new DoipManager);
  return;
}

void dopIpExit()
{
  SPDLOG_DEBUG("Doip Dll Exit Success!");
  if(isSpdLogUsed)
  {
    spdlog::drop_all();
    spdlog::shutdown();
    isSpdLogUsed=false;
  }
    doipManager.reset();
}

int setDoipAddress(Instance ins,int srcAddr, int targetAddr)
{
    auto client=doipManager->getClient(ins);
    if(!client)
        return InstanceInvalid;
    client->setSourceAddress(srcAddr);
    client->setTargetAddress(targetAddr);
    return DOIP_SUCCESS;
}

int setConnectECUDirectly(Instance ins, bool enable, const char *ip, int port)
{
    auto client=doipManager->getClient(ins);
    if(!client)
        return InstanceInvalid;
  client->setUserConnectInfo(enable,ip,port);
  return DOIP_SUCCESS;
}

int getDeviceInfo(VehicleInfo *info,int number,int* realNumber)
{
    return  doipManager->getVehicleInfo(info,number,realNumber);
}



int sendRequestWaitResponse(Instance ins, int serviceId, const char *requestData, int requestDataLen,
                            int *ackType, int* nackcode,
                            char *response, int responseLen, int *realResponseLen)
{
    auto client=doipManager->getClient(ins);
    if(!client)
        return InstanceInvalid;
  ByteArray  requestDataArr;
  requestDataArr.emplace_back(serviceId);
  requestDataArr.insert(requestDataArr.end(),requestData,requestData+requestDataLen);
  ByteArray responseArray;
  int ack;
  int nnackcode;
  int ret=client->sendDoipdataWaitResp(requestDataArr,ack,nnackcode,responseArray);
  if(ret==0)
  {
      *ackType=ack;
      *nackcode=nnackcode;
      if(responseArray.size()>responseLen)
          return NeedMoreSpace;
      memcpy(response,responseArray.data(),responseArray.size());
      *realResponseLen=responseArray.size();
      return DOIP_SUCCESS;
  }
  return ret;
}

static std::wstring getLogFilePath()
{
    TCHAR szFilePath[MAX_PATH + 1]={0};
    GetModuleFileName(NULL, szFilePath, MAX_PATH);
    (_tcsrchr(szFilePath, _T('\\')))[1] = 0; // 删除文件名，只获得路径字串

    std::wstring path(szFilePath);
    path.append(L"Log");
    int ret=_waccess(path.c_str(),6);
    if(ret<0)
        CreateDirectoryW(path.c_str(),nullptr);
    path.append(L"\\DoipLog.log");
    std::wcout<<"path:"<<path<<std::endl;
    return path;
}

void doIpSetLogLevel(int level)
{
    if (isSpdLogUsed) {
        return ;
    }
    isSpdLogUsed=true;
    auto file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(getLogFilePath(), LOG_FILE_SIZE, LOG_FILE_NUMBER);
    file_sink->set_pattern("[%Y-%m-%d %H:%M:%S:%e] [%n] [%t] [%l] %v");
    file_sink->set_level(spdlog::level::debug);

    std::vector<spdlog::sink_ptr> sinks;
    sinks.push_back(file_sink);

    auto logger = std::make_shared<spdlog::logger>("multi_sink", begin( sinks ), end( sinks ));
    logger->set_level(spdlog::level::level_enum(level));
    spdlog::register_logger(logger);
    spdlog::set_default_logger(logger);
    spdlog::flush_every(std::chrono::seconds(3));

    SPDLOG_INFO("spxl_init_debug called");

    return;
}

void createDoipInstance(Instance * ins, bool)
{
  *ins=doipManager->creatDoipIns();
}



void destroyDoipInstance(Instance ins)
{
    if(doipManager)
        doipManager->destroyInstance(ins);
}

int setMaxRespTime(Instance ins, int ms)
{
    auto client=doipManager->getClient(ins);
    if(!client)
        return InstanceInvalid;
   client->setMaxWaitTime(ms);
   return DOIP_SUCCESS;
}

int setConnectTcpType(Instance ins,bool isBlocked)
{
    auto client=doipManager->getClient(ins);
    if(!client)
        return InstanceInvalid;
   client->setConnectTcpType(isBlocked);
   return DOIP_SUCCESS;
}

int setUserSrcIp(Instance ins,bool enable, const char *ip, int port)
{
    auto client=doipManager->getClient(ins);
    if(!client)
        return InstanceInvalid;
   client->setSrcIpUsed(enable,ip,port);
   return DOIP_SUCCESS;
}

int setRoatingActiveType(Instance ins, UINT8 type)
{
    auto client=doipManager->getClient(ins);
    if(!client)
        return InstanceInvalid;
    client->setRoatingActiveType(type);
    return DOIP_SUCCESS;
}


int requestVehicle(char *addr, int port)
{
   printf("requestVehicleIdInUniqueAddr");
   doipManager->requestVehicleIdInUniqueAddr(addr,port);
   return DOIP_SUCCESS;
}

int sendKeepAliveResponse(Instance ins)
{
    auto client=doipManager->getClient(ins);
    if(!client)
        return InstanceInvalid;
    return client->sendKeepCheckResponse();

}

int setFoundVehicleCallback(uint64_t id,foundVehicleCallback cb)
{
    if(!cb)
        doipManager->setVehicleCallback(id,nullptr);

    auto func=std::bind(cb,std::placeholders::_1);
    doipManager->setVehicleCallback(id,func);
    return DOIP_SUCCESS;
}

int setFoundVehicleCallbackObj(uint64_t id,VehicleInfoCallbakObj cb)
{
  doipManager->setVehicleCallback(id,cb);
  return DOIP_SUCCESS;
}

int setECUForDiagnostic(Instance ins, const char *VIN)
{
    return doipManager->setTartgetECUForDgn(ins,VIN);
}

int setDoIpRawDataCallBack(DoIpRawDataCb cb)
{
    auto f=std::bind(cb,std::placeholders::_1);
    doipManager->setRawDataCallBackObj(f);
    return DOIP_SUCCESS;
}

int setDoIpRawDataCallBackObj(DoIpRawDataCbObj cb)
{
    doipManager->setRawDataCallBackObj(cb);
    return DOIP_SUCCESS;
}

int readLastResponseData(Instance ins, char *response, int responseLen, int *realResponseLen)
{
    auto client=doipManager->getClient(ins);
    if(!client)
        return InstanceInvalid;
    ByteArray data;
    std::chrono::time_point<chrono::steady_clock> startTime=std::chrono::steady_clock::now();
    while(true)
    {
        const ByteArray& data=client->readResponseData();
        if(data.empty())
        {
            if(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-startTime).count()>1000*8)
            {
                *realResponseLen=0;
                return  ResonseTimeout;
            }
            else
            {
                std::this_thread::yield();
                continue;
            }
        }
        *realResponseLen=data.size();
        if(data.size()>responseLen)
        {
            return NeedMoreSpace;
        }
        memcpy(response,data.data(),data.size());
        return DOIP_SUCCESS;
    }

}

void parseDoIpReturnCodeToString(int ret, CodeString str)
{
    switch ((DoipReturnCode)ret) {
    case DOIP_SUCCESS:
        sprintf(str, "SUCCESS");
        return;
    case ConnectFail:
        sprintf(str, "ConnectFail");
        return;
    case ResonseTimeout:
        sprintf(str, "ResonseTimeout");
        return;
    case NeedMoreSpace:
        sprintf(str, "NeedMoreSpace");
        return;
    case WriteDataFail:
        sprintf(str, "WriteDataFail");
        return;
    case RoutingActiveFail:
        sprintf(str, "RoutingActiveFail");
        return;
    case BuildSocketError:
        sprintf(str, "BuildSocketError");
        return;
    case VehicleNotFounde:
        sprintf(str, "VehicleNotFounde");
        return;
    case InstanceInvalid:
        sprintf(str, "InstanceInvalid");
        return;
    default:
        sprintf(str, "Unknown");
        return;
    }
}

int startDoIpAutoTesterPresent(Instance ins, int maxDelayTime)
{
    return 0;
}

int stopDoIpAutoTesterPresent(Instance ins)
{
    return 0;
}

int setDisableRoatingActive(Instance ins, bool disable)
{
    auto client=doipManager->getClient(ins);
    if(!client)
        return InstanceInvalid;
    client->setDisableRoatingActive(disable);
    return DOIP_SUCCESS;
}

int startTcpSever(int port=13400)
{
    return doipManager->creatTCPServer(port);
}

void stopTcpSever()
{
    doipManager->stopTCPServer();
}

int setTcpClientConnectionToInstance(Instance ins, const char *addr, uint32_t maxWaitTime)
{
    return doipManager->setTcpClientToDoipIns(ins,addr,maxWaitTime);
}

int getTcpClientIpLists(char *ipAddr, uint32_t len)
{
    string ips=doipManager->getClientIp();
    if(ips.size()+1>len)
        return NeedMoreSpace;
    strcpy(ipAddr,ips.c_str());
    return DOIP_SUCCESS;
}
