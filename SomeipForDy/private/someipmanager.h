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


typedef shared_ptr<sockaddr_in> PSockAddr;

class SomeIpManager
{
public:
    SomeIpManager(int clientId);
    ~SomeIpManager();
    int startSomeIpNeededEndPoint(const char* netWorkInterface,int udpPort,int tcpServerPort);
    void addSdOptionData(const POption& optionData);
    void addSdOptionData(POption&& optionData);

    //设定SD UDP使用的源端口，如果不设定，和destPort一样的端口
    void setSomeIpSdSrcPort(int srcPort);
    int startSomeIp();
    void stopSomeIp();

  //SomeIp Service Sd Offer
    void addOfferService(const OfferServiceInfo& serviceInfo, UseOptionType,const EndPoint *optionIp);
    void removeOfferService(const ServiceId& serviceId);

    //SomeIp Event Group Sd Subcript
    void addRequestServiceInfo(const RequiredServiceInfo& required, const EndPoint *ipAddr);
    void removeRequestService(const ServiceId& e);


    int readServiceFieldValue(ServiceId serviceId,const char* fieldName,ElementValue& value);
    int setServiceFieldValue(ServiceId serviceId,const char* fieldName,const ElementValue& value);
    void setServiceFieldValueCallBackObj(ValueCallBackObj);
    int getterServiceFieldValueByObj(ServiceId serviceId,const char* fieldName,ValueCallBackObj cb);

    //用我们作为客户端场景
    PComEndPiont makeCommunicationEndPoint(uint32_t eventInfo, POption serverOption);

    //用于我们作为服务端被TCP订阅场景
    PComEndPiont checkCommunicationEndPoint(uint32_t eventInfo, POption clientOption);
    void analysisSomeIpSdData(ByteArray &data, const string &addr, int port);

    ByteArray getServiceEventData(const SomeIpMessageHead& head);
    bool clientSetServiceEventData(const SomeIpMessageHead& head,ByteArray& data);
    void ServerNotifierEventData(const SomeIpMessageHead& head,ByteArray& data);

    bool addNewSubcripted(uint32_t eventKey,POption option);
    void clientStopSubcript(uint32_t eventKey,POption option);

    void sendNotifierDataMsg(uint32_t eventKey/*serviceId和事件组id*/,uint16_t method,const ByteArray& data);
    void sendSetterDataMsg(uint32_t eventKey,uint16_t method,const ByteArray& data);
    void sendGetterDataMsg(uint32_t eventKey,uint32_t method);
    void sendNotifierDataMsgToOneSubscirptor(uint32_t serviceId, const vector<EventValuePair>&values, POption option);
    string getInterfaceIp()const{return interFaceIp;}

    void notifierEventValueToUser(const uint16_t &serviceId, const uint16_t &eventId, const char* name, const ElementValue &);
private:
    shared_mutex sdMutex;   
    int sdMaxCycle=1000;
    int sdMinCycle=100;
    SomeIpSd someIpSd;

    map<SdDestAddressInfo,PSomeIpSd> someIpSdMap; //后续使用这个

    //在
    SOCKET TcpServerSocket=INVALID_SOCKET; //用于需要TCP通信的服务-服务器

    SOCKET sdUdpServerSocket=INVALID_SOCKET; //用于需要UDP通信的服务-服务器

    string interFaceIp;

    int TcpServerPort=31490;
    int udpDataRravellerPort=32490;

    thread sendSdThread;
    thread readSdUdpThread;
    thread tcpServerThread;
    condition_variable condition;
    bool someIpRunning=false;

    PComEndPiont deaultUdpTravllerEndPoint;

    map<POption,PComEndPiont> TcpPointJustCreatByClient; //下位机刚刚建立的TCP连接


    map<uint32_t/*服务16位+事件组16位*/,vector<CommInfo>> EventGroupSubcriptedMap; //已经被订阅的事件组和发送端口对应的关系
    map<uint32_t,vector<CommInfo>> EventGroupMySubcriptMap; //我订阅的事件组和发送端口对应的关系

    ValueCallBackObj eventValueCallback=nullptr;
private://functions
    void sendSdData(const char *ip, int destPort,int mincycle, int maxCycle);
    void readAndDealSdData();

    void dealSdEntried(const vector<PSomeIpSd>& list, const string &addr, int port);
    int writeSdData(ByteArray &data, const string &addr, int port);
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
uint32_t makeEventKey(uint16_t serviceId,uint16_t eventGroupId);
uint32_t getIp4FromString(const char* str);
}
#endif // SOMEIPMANAGER_H
