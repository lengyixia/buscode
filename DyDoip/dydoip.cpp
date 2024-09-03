#include "dydoip.h"
#include "doip/prot_iso13400.h"
#define SPDLOG_WCHAR_FILENAMES
#include "log.h"
#include <string.h>
#include <tchar.h>
#include <iostream>
#include <io.h>
#include <windows.h>

#define LOG_FILE_SIZE       (64*1024*1024)
#define LOG_FILE_NUMBER     16
static bool isSpdLogUsed=false;
void doIpInit(bool b)
{
  client.reset(new DoIPClient(b));
  SPDLOG_DEBUG("Doip Dll Init Success!");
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
  client.reset();  
}

void setDoipAddress(int srcAddr, int targetAddr)
{
  client->setSourceAddress(srcAddr);
  client->setTargetAddress(targetAddr);
}

void setConnectECUDirectly(bool enable, char *ip, int port)
{
  client->setUserConnectInfo(enable,ip,port);
}

int getDeviceInfo(VehicleInfo *info)
{
  return   client->getVehicleInfo(info);
}

void setUdpWorkMode(int type, char *address, int port)
{
   client->setUdpWorkMode(type,string(address),port);
}

int requestVehicleId()
{
    client->sendVehicleIdentificationRequest();
    return 0;
}

int sendRequestWaitResponse(int serviceId, char *requestData, int requestDataLen,
                            int *ackType,int* nackcode,
                            char *response, int responseLen, int *realResponseLen)
{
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
      return SUCCESS;
  }
  return ret;
}

void setIpVersion(bool isIpv6)
{
  client->setIpVersionV6(isIpv6);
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
