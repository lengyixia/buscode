#ifndef COMMUNICATIONENDPOINT_H
#define COMMUNICATIONENDPOINT_H

#include <memory>
#include <winsock2.h>
#include "SomeIpDefine.h"
#include <thread>
#include <mutex>
using namespace std;
//负责Someip 通信过程中Server端接受连接，或订阅别人时建立连接
namespace DySomeIp {
class CommunicationEndPoint;

typedef std::shared_ptr<CommunicationEndPoint> PComEndPiont;
class OptionDataBase;
typedef shared_ptr<OptionDataBase> POption;

class CommunicationEndPoint
{

public:
    static PComEndPiont makeTcpClientEndPoint(const string& serverAddr, int port);
    static PComEndPiont makeTcpEndPointOfServer(SOCKET socket);
    static PComEndPiont makeUdpSelfEndPoint(int addr,int port);
    static PComEndPiont makeUdpMultEndPoint(string serverAddr,int port);
    const POption& comOption()const;
    POption copyComOption()const;
    ~CommunicationEndPoint();

    bool isValid()const{return m_socket!=INVALID_SOCKET;}
    bool isTcp()const{return m_isTcp; }
    void close();
    int writeTcpData(const ByteArray& data);
    int writeUdpData(const ByteArray& data,const string& ip,int port);
    int writeUdpData(const ByteArray& data,sockaddr_in* addr);
private:
    CommunicationEndPoint(const string& serverAddr,int port);
    CommunicationEndPoint(SOCKET socket);
    CommunicationEndPoint(int addr,int port);
    CommunicationEndPoint(int port,string serverAddr);
    SOCKET m_socket;
    bool m_isTcp=false;
    //存储的是本地的通信的信息，不是远端的option信息
    POption m_op=nullptr;
    thread readingThread;
    void readingData();
    mutex sockMutex;
    //解析someip传输数据的报文
    void analysisSomeIpDataMsgFromTcp(ByteArray &data);
    void analysisSomeIpDataMsgFromUdp(ByteArray &data,sockaddr_in* src);
};

}


#endif // COMMUNICATIONENDPOINT_H
