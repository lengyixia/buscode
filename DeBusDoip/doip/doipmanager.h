#ifndef DOIPMANAGER_H
#define DOIPMANAGER_H
#include <map>
#include "Debus_Doip_global.h"
#include "prot_iso13400.h"
#include <mutex>
#include <map>

class DoipManager
{
public:
    DoipManager();

    ~DoipManager();

    PCliet getClient(Instance ins){return DoipInstanceMap[ins];}

    Instance creatDoipIns();
    void destroyInstance(Instance ins);
    //not used
    void requestVehicleIdInBroadCast(bool inIpv6Interface,int port=13400);
    int  requestVehicleIdInUniqueAddr(char* addr,int port=13400);
    int  getVehicleInfo(VehicleInfo* info,int number,int* realNumber);

    void setVehicleCallback(uint64_t,VehicleInfoCallbakObj obj);

    int setTartgetECUForDgn(Instance ins, const char* VIN);

    void setRawDataCallBackObj(DoIpRawDataCbObj obj);
    DoIpRawDataCbObj getRawDataCbObj()const{return rawDataCallBackObj;}
    int creatTCPServer(int port);
    void stopTCPServer();
    string getClientIp();
    int setTcpClientToDoipIns(Instance ins, const char *addr, uint32_t maxWaitTime);
private:
    std::map<Instance,PCliet> DoipInstanceMap;
    void buildUdpSocket();
    void destructUDPSocket();
    void reBuildUdpIpv4();
    void reBuildUdpIpv6();
    ByteArray udpRecvBuffer;
    string ipv6broadecastip="ff02::1";
    int writeUdpData(bool isIpv6,const ByteArray& data,sockaddr* addr,int addrLen);

    void readUdpData();
    std::vector<VehicleParamiter> vihecleInfos;

    SOCKET m_udpSocket_ipv4 = INVALID_SOCKET;
    SOCKET m_udpSocket_ipv6 = INVALID_SOCKET;
    SOCKET tcpServerSocket = INVALID_SOCKET;
    void parseRecvUdpData(const ByteArray& data);
    thread ReadUdpDataThread;
    thread tcpServerThread;

    bool recvEnable=true;
    char remoteIp[INET_ADDRSTRLEN];
    int remotePort;

    std::mutex socketMutex;
    std::map<uint64_t /*Thread id or window id*/,VehicleInfoCallbakObj> callbackMap;
    DoIpRawDataCbObj rawDataCallBackObj=nullptr;

    std::mutex TcpClientMapMutex;
    std::map<std::string/*ip*/,int/*socket*/> tcpClientSocketMap;
    string getIpStr(const sockaddr_storage *sockip);
};

typedef std::shared_ptr<DoipManager> PDoipMng;

extern PDoipMng doipManager;
#endif // DOIPMANAGER_H
