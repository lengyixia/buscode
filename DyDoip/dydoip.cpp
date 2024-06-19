#include "dydoip.h"
#include "doip/prot_iso13400.h"

void doIpInit()
{
  client.reset(new DoIPClient());
}

void dopIpExit()
{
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

int sendRequestWaitResponse(int serviceId, char *requestData, int requestDataLen, int *ackType, char *response, int responseLen, int *realResponseLen)
{
  ByteArray  requestDataArr;
  requestDataArr.emplace_back(serviceId);
  requestDataArr.insert(requestDataArr.end(),requestData,requestData+requestDataLen);


  ByteArray responseArray;
  int tp;

  int ret=0;

  return 0;

}
