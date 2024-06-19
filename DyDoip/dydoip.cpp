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

int getDeviceInfo(DeviceInfo *info)
{

}

int sendRequestWaitResponse(int serviceId, char *requestData, int *ackType, char *response, int responseLen, int *realResponseLen)
{

}

void setUdpWorkMode(int type, char *address, int port)
{
   client->setUdpWorkMode(type,QString(address),port);
}
