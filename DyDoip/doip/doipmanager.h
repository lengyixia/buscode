#ifndef DOIPMANAGER_H
#define DOIPMANAGER_H
#include <map>
#include "DyDoip_global.h"
#include "prot_iso13400.h"

class DoipManager
{
public:
    DoipManager();

    ~DoipManager();

    PCliet getClient(Instance ins){return DoipInstanceMap[ins];}

    Instance creatDoipIns(bool isIpv6);
    void destroyInstance(Instance ins);

    //not used
    void requestVehicleIdInBroadCast(bool inIpv6Interface,int port=13400);


    int  requestVehicleIdInUniqueAddr(char* addr,int port=13400);
    int  getVehicleInfo(VehicleInfo* info,int number,int* realNumber);
private:
    std::map<Instance,PCliet> DoipInstanceMap;
    void buildUdpSocket();
    void destructUDPSocket();
    ByteArray udpRecvBuffer;
    string ipv6broadecastip="ff02::1";
    int writeUdpData(bool isIpv6,const ByteArray& data,sockaddr* addr,int addrLen);

    void readUdpData();
    std::vector<VehicleParamiter> vihecleInfos;

    SOCKET m_udpSocket_ipv4 = INVALID_SOCKET;
    SOCKET m_udpSocket_ipv6 = INVALID_SOCKET;
    void parseRecvUdpData(const ByteArray& data);
    thread ReadUdpDataThread;

    bool recvEnable=true;
    char remoteIp[INET_ADDRSTRLEN];
    int remotePort;
};

typedef std::shared_ptr<DoipManager> PDoipMng;

extern PDoipMng doipManager;
#endif // DOIPMANAGER_H
