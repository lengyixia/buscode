#ifndef SOMEIPMANAGER_H
#define SOMEIPMANAGER_H

#include <memory>
#include <SomeIpDefine.h>
#include "someipsd.h"
#include <winsock2.h>
#include <shared_mutex>
#include <thread>
#include <condition_variable>
#include "CommunicationEndPoint.h"
namespace DySomeIp{

typedef shared_ptr<EndPoint> P_EndPoint;
typedef shared_ptr<sockaddr_in> PSockAddr;

struct SomeIpSdParamit{
    string ipAddr;
    int port;
    int minCycle;
    int maxCycle;
};

class SomeIpManager
{
public:
    SomeIpManager();
    ~SomeIpManager();
    void setClientId(int clinetId);
    int startSomeIpNeededEndPoint(const char* ip,int udpPort,int tcpServerPort);
    void addSdOptionData(const POption& optionData);
    void addSdOptionData(POption&& optionData);

  //设置接下来SD时所使用的EndPoint,如果不配置，使用默认的：first为Udp，sec为Tcp
    void setEndPointsSdWillUse(const EndPoint *first=nullptr, const EndPoint *second=nullptr);
  //SomeIp Service Sd Offer
    void addOfferService(const OfferServiceInfo& serviceInfo,bool useFirstEndPoint,bool useSecEndPoint);
    void removeOfferService(const ServiceId& serviceId);

    //SomeIp Event Group Sd Subcript
    void addRequestServiceInfo(const RequiredServiceInfo& e);
    void removeRequestService(const ServiceId& e);

    void setSomeIpSdOption(const char *sdIp, int destPort, int minCycle, int maxCycle);

    int startSomeIp();
    void stopSomeIp();

    int readServiceFieldValue(ServiceId serviceId,const char* fieldName,ElementValue& value);
    int setServiceFieldValue(ServiceId serviceId,const char* fieldName,const ElementValue& value);
    int setServiceFieldValueCallBackObj(ValueCallBackObj);
    int getterServiceFieldValueByObj(ServiceId serviceId,const char* fieldName,ValueCallBackObj cb);

    //用我们作为客户端场景
    PComEndPiont makeCommunicationEndPoint(uint32_t eventInfo, POption serverOption);

    //用于我们作为服务端被TCP订阅场景
    PComEndPiont checkCommunicationEndPoint(uint32_t eventInfo, POption clientOption);
    void analysisSomeIpSdData(ByteArray &data,PSockAddr addr);

    ByteArray getServiceEventData(const SomeIpMessageHead& head);
    void clientSetServiceEventData(const SomeIpMessageHead& head,ByteArray& data);
    void ServerNotifierEventData(const SomeIpMessageHead& head,ByteArray& data);

    void addNewSubcripted(uint32_t eventKey,POption option);
    void clientStopSubcript(uint32_t eventKey,POption option);

    void sendNotifierDataMsg(uint32_t eventKey,uint32_t method,const ByteArray& data);
    void sendSetterDataMsg(uint32_t eventKey,uint32_t method,const ByteArray& data);
    void sendGetterDataMsg(uint32_t eventKey,uint32_t method);
private:
    shared_mutex sdMutex;
    SomeIpSd someIpSd;

    P_EndPoint m_FirstEndPoint=nullptr;
    P_EndPoint m_SecondEndPoint=nullptr;

    //在
    SOCKET TcpServerSocket=INVALID_SOCKET; //用于需要TCP通信的服务-服务器

    SOCKET sdUdpServerSocket=INVALID_SOCKET; //用于需要UDP通信的服务-服务器

    string sdUdpIpAddr;
    int sdUdpPort=30490;

    int TcpServerPort=31490;
    int udpDataRravellerPort=32490;

    thread sendSdThread;
    thread readSdUdpThread;
    thread tcpServerThread;
    condition_variable condition;
    bool someIpRunning=false;

    PComEndPiont deaultUdpTravllerEndPoint;
    SomeIpSdParamit sdOption;

    map<POption,PComEndPiont> TcpPointJustCreatByClient; //下位机刚刚建立的TCP连接

    map<uint32_t,vector<CommInfo>> EventGroupSubcriptedMap; //已经被订阅的事件组和发送端口对应的关系
    map<uint32_t,vector<CommInfo>> EventGroupMySubcriptMap; //我订阅的事件组和发送端口对应的关系
private://functions
    void sendSdData(const char *ip, int destPort,int mincycle, int maxCycle);
    void readAndDealSdData();

    void dealSdEntried(const vector<PSomeIpSd>& list,PSockAddr addr);
    int writeSdData(ByteArray &data,sockaddr_in* addr);
    PComEndPiont creatEndPointIfNeed(POption serveroption);
    //组装Someip 数据类型消息
    ByteArray makeNotifierDataMsg(ServiceId,MethodId,const ByteArray& data);
    //组装SomeIp request 数据类型消息：用于getter和setter
    ByteArray makeSetterDataMsg(ServiceId,MethodId,const ByteArray& data,bool needResponse);
    ByteArray makeGetterDataMsg(ServiceId,MethodId);

    void startTcpServer();
    void stopTcpServer();
    void stopSomeipSd();
    void onTcpClientConnect(int socket,sockaddr_in*);
    void creatUdpForTransferData();
    bool isMultiAddr(const char* addr);
};

typedef std::unique_ptr<SomeIpManager> PSMng;
extern  PSMng SomeIpMng;
void coutVectorData(const ByteArray& data,const std::string& head );
}
#endif // SOMEIPMANAGER_H
