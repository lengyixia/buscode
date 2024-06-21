#include "dydoip.h"
#include "doip/prot_iso13400.h"

void doIpInit(bool b)
{
  client.reset(new DoIPClient(b));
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
