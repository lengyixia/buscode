#ifndef SOMEIPMANAGER_H
#define SOMEIPMANAGER_H

#include <memory>
#include <SDevSomeIpDefine.h>
#include "someipsd.h"
#include <winsock2.h>
#include <shared_mutex>
#include <thread>
#include <condition_variable>
#include "CommunicationEndPoint.h"
#include <tuple>
#include "SomeipRawDataParsed.h"
#include "SDev_ETHERNET.h"
#include <string>

namespace DySomeIp{

class IEngineConnect;
typedef shared_ptr<sockaddr_in> PSockAddr;
typedef tuple<SOCKET,vector<string>> SdSocketJionMulti;

class SomeIpManager
{
public:
    SomeIpManager(int clientId);
    ~SomeIpManager();
    int startSomeIpNeededEndPoint(int udpPort,int tcpServerPort,int SDPort=30490);
    void setSomeIpNetworkInterface(const string& ipAddr);
    void setSdExternOptionData(const POption& optionData);
    void setSdExternOptionData(POption&& optionData);
    void clearSdExternOptionData();
    //设定SD UDP使用的源端口，如果不设定，和destPort一样的端口
    void setSomeIpSdSrcPort(int srcPort);
    int startSomeIp();
    void stopSomeIp();
    void startTcpServer();

    int callServiceMethod(ServiceId serviceId, MethodId methodId, const FieldValue *paramit, bool needResp);
    int setServiceMethodCallRunObj(ServiceId serviceId, MethodId methodId,MethodCallRunObj);
    int getServiceRole(ServiceId serviceId, ServiceRole *role);
    int readLastCallInfomation(ServiceId serviceId,MethodId methodId,FieldValue* in,FieldValue* out,char* returnCode);
  //SomeIp Service Sd Offer
    int addOfferService(const OfferServiceInfo& serviceInfo, const char* addr, uint16_t targetPort, DataTransmitProtocol, const EndPoint *optionIp);
    void removeOfferService(const ServiceId& serviceId);

    //SomeIp Event Group Sd Subcript
    int addRequestServiceInfo(const RequiredServiceInfo& required, const char* addr, uint16_t targetSdPort, const EndPoint *ipAddr);
    void removeRequestService(const ServiceId& e);
    int getEventGroupsHasBeenSubscripted(const ServiceId& e,vector<EventGroupId>& ids);

    int readServiceFieldValue(ServiceId serviceId, const char* fieldName, FieldValue &value);
    int setServiceFieldValue(ServiceId serviceId, const char* fieldName, const FieldValue &value);
    void setServiceMethodCallCallBackObj(FiedValueCallBackObj);
    void setServiceMethodCallRespCallBackObj(MethodCallRespCallbackObj);
    void notifierMethodCallRespToUser(const uint16_t &serviceId, const MethodId &eventId, const FieldValue &,char returnCode);
    //用我们作为客户端场景
    PComEndPiont makeCommunicationEndPoint(POption serverOption);

    //用于我们作为服务端被TCP订阅场景
    PComEndPiont checkCommunicationEndPoint(uint32_t eventInfo, POption clientOption/*对方发来的发起TCP连接的端点*/);
    void analysisSomeIpSdData(ByteArray &data, const string &addr, int port);

    ByteArray clientCallMethodNoParamit(const SomeIpMessageHead& head, SomeIpReturnCode &);
    ByteArray clientCallMethodWithParamit(const SomeIpMessageHead& head, ByteArray& in, SomeIpReturnCode &rcode);
    void ServerRespForMethodCall(const SomeIpMessageHead& head, ByteArray& result);

    void ServerNotifierEventData(const SomeIpMessageHead& head,ByteArray& data);

    bool addNewSubcripted(uint32_t eventKey,POption option);
    void clientStopSubcript(uint32_t eventKey,POption option);

    void sendNotifierDataMsg(uint32_t eventKey/*serviceId和事件组id*/, uint16_t method, uint8_t serviceVersion, ByteArray data);
    void sendNotifierDataMsgToOneSubscirptor(uint32_t serviceId, uint8_t serviceVersion, const vector<EventValuePair>&values, POption option);
    const string& getInterfaceIp()const{return interFaceIp;}

    void notifierEventValueToUser(const uint16_t &serviceId, const EventId &eventId, const char* name, const FieldValue &);
    //组装Someip 数据类型消息
    vector<ByteArray> makeNotifierDataMsg(ServiceId,MethodId,uint8_t serviceversion,ByteArray& data,bool isTcp);
    //组装SomeIp request 数据类型消息：用于getter和setter
    vector<ByteArray> makeSetterDataMsg(ServiceId, MethodId, uint8_t serviceversion, ByteArray &data, bool needResponse, bool isTcp);
    vector<ByteArray> makeGetterDataMsg(ServiceId, MethodId, uint8_t serviceVersion);

    void setSomeipRawDataRecvCb(EthRawDataCallbackObj cb);
    EthRawDataCallbackObj& getSomeipRawDataRecvCb(){return RawDataCallBack;}
    static void parseSomeIpRawData(ByteArray& data, SomeIpRawDataParsedVec &result);

    void doSomethingWhendFirstConn();
    void doSomethingWhendReConn();
    void closeIengineComm();
    int sendSomeIpDataToIengine(const EthRawData *data);

    void setSubscriptCb(SubscripteStateCallbackObj cb);
    int getSubcriptState(SubscriptState *OffersState, int *OffersStateNumber, SubscriptState *requiresState, int *requiresNumber);

    string getSdMultcastAddr()const;
    bool AddNewSdMultiAddr(const string& addr);
    int getNotifyService(ServiceNotify* offerServices,uint32_t* offerNumber,
                         ServiceNotify* findServices,uint32_t* findNumber);

    vector<POption> getOptionForSd(DataTransmitProtocol type,const PUsedOptionIp& userIp);
private:
    shared_mutex sdMutex;

    int sdMaxCycle=1000;
    int sdMinCycle=100;
    int someIpSdPort=30490;
    SomeIpSd someIpSd;
    PUdpEndPiontForSd udpForSd;

    POption sdExternOption;//SD额外的Option
    SOCKET TcpServerSocket=INVALID_SOCKET; //用于需要TCP通信的服务-服务器

    string interFaceIp;

    int TcpServerPort=31490;
    int udpDataRravellerPort=32490;

    thread sendSdThread;
    condition_variable condition;

    thread tcpServerThread;

    bool someIpRunning=false;

    //用来传输服务数据的udp
    PComEndPiont UdpForSendServiceDataEndPoint=nullptr;


    shared_mutex TcpPointCreatMutex;//保护TcpPointJustCreatByClient
    map<POption,PComEndPiont> TcpPointJustCreatByClient; //下位机刚刚建立的TCP连接
    //已经被订阅的事件组和发送端口对应的关系,用vector是因为一个连接可能会被多个事件组使用
    shared_mutex EventGroupSubcriptedMapMutex;//保护EventGroupSubcriptedMap
    map<uint32_t/*服务16位+事件组16位*/,vector<CommInfo>> EventGroupSubcriptedMap;

    FiedValueCallBackObj methodCallCallback=nullptr;
    MethodCallRespCallbackObj methodCallRespCallback=nullptr;
    shared_mutex SbuscriptSessionIdMutex;//保护SbuscriptSessionId
    map<string,uint16_t> SbuscriptSessionId;//用于订阅回复的sessionId 的计算

    std::mutex initMutex;
    bool SendEnable=true;
    IEngineConnect* m_EngConnect=nullptr;
    EthRawDataCallbackObj RawDataCallBack=nullptr;
    SubscripteStateCallbackObj subscriptCallback=nullptr;

    //存储方式:serviceid_instanceid_mainversion_minversion
    std::set<string> OfferServiceNotify;
    std::set<string> requiredServiceNotify;
    set<string> IpAddrToJion;
private://functions
    void sendSdData(int mincycle, int maxCycle);
    void dealSdEntried(const vector<PSomeIpSd>& list, const string &addr, int port);
    int writeSdData(ByteArray &data, const string &addr, int port);
    PComEndPiont creatEndPointIfNeed(POption serveroption);



    void stopTcpServer();
    void onTcpClientConnect(int socket, sockaddr_storage *);
    void creatUdpForTransferData();
    bool isMultiAddr(const string& addr);
    uint16_t getSubscriptRespSessionId(const string& addr);

    void flushSubscriptState(vector<SubscriptState>& offers,vector<SubscriptState>& requires);

};

typedef std::unique_ptr<SomeIpManager> PSMng;
extern  PSMng SomeIpMng;
void coutVectorData(const ByteArray& data,const std::string& head );
uint32_t makeEventKey(uint16_t serviceId,uint16_t eventGroupId);
uint32_t getIp4FromString(const string& str);
}
#endif // SOMEIPMANAGER_H
