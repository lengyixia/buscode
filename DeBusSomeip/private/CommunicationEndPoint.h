#ifndef COMMUNICATIONENDPOINT_H
#define COMMUNICATIONENDPOINT_H

#include <memory>
#include <winsock2.h>
#include "Debus_SomeIpDefine.h"
#include <thread>
#include <mutex>
using namespace std;
//负责Someip 通信过程中Server端接受连接，或订阅别人时建立连接
namespace DySomeIp {


class OptionDataBase;
typedef shared_ptr<OptionDataBase> POption;

class CommunicationEndPointBase
{
public:
    CommunicationEndPointBase();
    const POption& comOption()const;
    POption copyComOption()const;
    virtual ~CommunicationEndPointBase();
    bool isValid()const{return m_socket!=INVALID_SOCKET;}
    virtual bool isTcp()=0;
    void close();
    SOCKET getSocket()const{return m_socket;}

protected:
    SOCKET m_socket;
    //存储的是本地的通信的信息，不是远端的option信息
    POption m_op=nullptr;
    thread readingThread;
    mutex sockMutex;
    std::atomic<bool> willCloseRxThread=false;
    //解析someip传输数据的报文
};
typedef std::shared_ptr<CommunicationEndPointBase> PComEndPiont;
class TcpEndPoint:public CommunicationEndPointBase
{
public:
    TcpEndPoint(const string& serverAddr,int port);
    TcpEndPoint(SOCKET socket,sockaddr_storage* addr);
    ~TcpEndPoint();
    bool isTcp(){return true;}
    int writeTcpData(const ByteArray& data);
private:
    void analysisSomeIpDataMsgFromTcp(ByteArray &data);
    void readingTcpData();
    ByteArray ip;
    int destPort;

};
typedef std::shared_ptr<TcpEndPoint> PTcpEndPoint;
class UdpEndPoint:public CommunicationEndPointBase
{
public:
    UdpEndPoint(int port);
    UdpEndPoint(const string& localip,int port,int& result);//用于创建sd
    UdpEndPoint(int port,const string& serverAddr);
    bool isTcp(){return false;}
    int writeUdpData(const ByteArray& data,const string& ip,int port);
    int writeUdpData(const ByteArray& data,sockaddr_in* addr);
protected:
    virtual void analysisSomeIpDataMsgFromUdp(ByteArray &data,sockaddr_in* src);
    void readingUdpData();
    bool buildUdpSocket(const string& localIp,bool canChangePort=true);
    void startRead();
    bool udpJionMulticast(const string& addr);
    bool setSocketMultiOpt();
    int m_port;
    bool isForSd;


private:
    bool buildMultiSocket(const string& serverAddr);
};
typedef std::shared_ptr<UdpEndPoint> PUdpEndPoint;

 class UdpEndPiontForSd:public UdpEndPoint
{
public:
      UdpEndPiontForSd(const string& localIp,int port,int& creatResult);
      ~UdpEndPiontForSd();
      bool jionMulticast(const string & addr);
      bool leaveMulticast(const string & addr);
      const vector<string>& getSdAddrs()const{return SdAddrs;}
private:
      void analysisSomeIpDataMsgFromUdp(ByteArray &data,sockaddr_in* src);
      vector<string> SdAddrs;
};

typedef std::shared_ptr<UdpEndPiontForSd> PUdpEndPiontForSd;

PComEndPiont makeTcpClientEndPoint(const string& serverAddr, int port);
PComEndPiont makeTcpEndPointOfServer(SOCKET socket,sockaddr_storage* addr);
PComEndPiont makeUdpSelfEndPoint(int port);
PComEndPiont makeUdpMultEndPoint(string serverAddr,int port);
}


#endif // COMMUNICATIONENDPOINT_H
