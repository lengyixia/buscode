#include "doipmanager.h"

PDoipMng doipManager=nullptr;
DoipManager::DoipManager()
{
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    udpRecvBuffer.resize(4096);

    buildUdpSocket();
    ReadUdpDataThread=std::thread(&DoipManager::readUdpData,this);
}


string ipAddrToStr(const sockaddr* addr) {
    char ip_str[INET6_ADDRSTRLEN];
    const void* addr_ptr;

    if (addr->sa_family == AF_INET) {  // IPv4
        auto* ipv4 = reinterpret_cast<const sockaddr_in*>(addr);
        addr_ptr = &(ipv4->sin_addr);
        inet_ntop(AF_INET,const_cast<void*>(addr_ptr), ip_str, INET_ADDRSTRLEN);
    }
    else if (addr->sa_family == AF_INET6) {  // IPv6
        auto* ipv6 = reinterpret_cast<const sockaddr_in6*>(addr);
        addr_ptr = &(ipv6->sin6_addr);
        inet_ntop(AF_INET6, const_cast<void*>(addr_ptr), ip_str, INET6_ADDRSTRLEN);
    }
    else {
        std::cerr << "Unsupported address family" << std::endl;
        return "";
    }
    return string(ip_str);
}

DoipManager::~DoipManager()
{
    recvEnable=false;
    if(ReadUdpDataThread.joinable())
        ReadUdpDataThread.join();
    destructUDPSocket();
    DoipInstanceMap.clear();
    stopTCPServer();
    for(auto &sock:tcpClientSocketMap)
    {
        closesocket(sock.second);
    }
    tcpClientSocketMap.clear();
    WSACleanup();
}

Instance DoipManager::creatDoipIns()
{
    PCliet instance(new DoIPClient());
    Instance ins=Instance(instance.get());
    DoipInstanceMap.emplace(ins,std::move(instance));
    return ins;
}

void DoipManager::destroyInstance(Instance ins)
{
    DoipInstanceMap.erase(ins);
}

void DoipManager::requestVehicleIdInBroadCast(bool inIpv6Interface, int port)
{
    ByteArray header = DOIPAdu::buildDoIPHeader(DOIP_GENERIC_HEADER_VERSION, DOIP_GENERIC_HEADER_VERSION^0xFF, DOIPAdu::DOIP_PT_VID_REQ, 0);
    if(inIpv6Interface)
    {
        SOCKADDR_IN6 addrIn6;
        memset(&addrIn6,0,sizeof(SOCKADDR_IN6));
        addrIn6.sin6_family=AF_INET6;
        inet_pton(AF_INET6, ipv6broadecastip.c_str(), &addrIn6.sin6_addr);//绑定指定地址， ipv6
        addrIn6.sin6_port=htons(port);
        writeUdpData(true,header,(sockaddr*)&addrIn6,sizeof(addrIn6));
    }
    else
    {
        sockaddr_in sendAddr;
        sendAddr.sin_family = AF_INET;
        sendAddr.sin_port = htons(port);
        sendAddr.sin_addr.S_un.S_addr = INADDR_BROADCAST;
        writeUdpData(false,header,(sockaddr*)&sendAddr,sizeof(sendAddr));
    }
}

int DoipManager::requestVehicleIdInUniqueAddr(char *addr, int port)
{
    auto type=DOIPAdu::validIPAddress(string(addr));
    if(type==Neither)
        return WriteDataFail;
    ByteArray header = DOIPAdu::buildDoIPHeader(DOIP_GENERIC_HEADER_VERSION, DOIP_GENERIC_HEADER_VERSION^0xFF, DOIPAdu::DOIP_PT_VID_REQ, 0);
    if(type==IpIsV4){
        sockaddr_in sendAddr;
        sendAddr.sin_family = AF_INET;
        inet_pton(AF_INET, addr, &sendAddr.sin_addr);//绑定指定地址， ipv6
        sendAddr.sin_port = htons(port);
        writeUdpData(false,header,(sockaddr*)&sendAddr,sizeof(sendAddr));
    }
    if(type==IpIsV6){
        SOCKADDR_IN6 addrIn6;
        memset(&addrIn6,0,sizeof(SOCKADDR_IN6));
        addrIn6.sin6_family=AF_INET6;
        inet_pton(AF_INET6, addr, &addrIn6.sin6_addr);//绑定指定地址， ipv6
        addrIn6.sin6_port=htons(port);
        writeUdpData(true,header,(sockaddr*)&addrIn6,sizeof(addrIn6));
    }
    return DOIP_SUCCESS;
}

int DoipManager::getVehicleInfo(VehicleInfo *info, int number, int *realNumber)
{
    if(vihecleInfos.empty())
    {
        *realNumber=0;
        return -1;
    }
    if(vihecleInfos.size()>(size_t)number)
    {
      *realNumber= vihecleInfos.size();
      for(int i=0;i<number;i++)
      {
          auto& ref=vihecleInfos.at(i);
          memset(&info[i],0,sizeof(VehicleInfo));
          memcpy(info[i].VIN,ref.m_VIN.data(),ref.m_VIN.size());
          memcpy(info[i].EID,ref.m_EID.data(),ref.m_EID.size());
          memcpy(info[i].GID,ref.m_GID.data(),ref.m_GID.size());
          strncpy(info[i].ecuIpAddr,ref.udpdetectedAddr.c_str(),128);
          memcpy(&info[i].logicAddress,ref.m_logicAddress.data(),ref.m_logicAddress.size());
          info[i].ecuPort=vihecleInfos.at(i).udpDetectedPort;
      }
      return NeedMoreSpace;
    }else
    {
        *realNumber= vihecleInfos.size();
        for(size_t i=0;i<vihecleInfos.size();i++)
        {
            auto& ref=vihecleInfos.at(i);
            memset(&info[i],0,sizeof(VehicleInfo));
            memcpy(info[i].VIN,ref.m_VIN.data(),ref.m_VIN.size());
            memcpy(info[i].EID,ref.m_EID.data(),ref.m_EID.size());
            memcpy(info[i].GID,ref.m_GID.data(),ref.m_GID.size());
            strncpy(info[i].ecuIpAddr,ref.udpdetectedAddr.c_str(),128);
            memcpy(&info[i].logicAddress,ref.m_logicAddress.data(),ref.m_logicAddress.size());
            info[i].ecuPort=vihecleInfos.at(i).udpDetectedPort;
        }

        return DOIP_SUCCESS;
    }
}

void DoipManager::setVehicleCallback(uint64_t id, VehicleInfoCallbakObj obj)
{
    callbackMap.insert(std::make_pair(id,obj));
}

int DoipManager::setTartgetECUForDgn(Instance ins, const char *VIN)
{
    auto client=getClient(ins);
    if(!client)
        return InstanceInvalid;
    string name(VIN);
    for(auto & info:vihecleInfos)
    {

        string ViName(info.m_VIN.data());
        size_t trueNameSize{ViName.length()>=17?17:ViName.length()};
        auto &&trueName{ViName.substr(0,trueNameSize)};
        if(trueName==name){
            client->setTargetECUAddr(info.udpdetectedAddr,info.udpDetectedPort);
            return DOIP_SUCCESS;
        }
    }
    return VehicleNotFounde;
}

void DoipManager::setRawDataCallBackObj(DoIpRawDataCbObj obj)
{
    rawDataCallBackObj=obj;
}

int DoipManager::creatTCPServer(int port)
{
    if(tcpServerSocket!=INVALID_SOCKET)
        return TCP_SERVER_ALREADY_EXSIST;
    tcpServerSocket=socket(AF_INET,SOCK_STREAM,0);//确定用什么协议，用tcp ip 小于0代表失败
    if(tcpServerSocket==INVALID_SOCKET)
    {
        return BUILD_TCP_SERVER_SOCKET_FAIL;
    }

    sockaddr_in saddr; //存取ip地址，port
    saddr.sin_family=AF_INET; //tcp/ip协议
    saddr.sin_port=htons(port); // 统一转化为大端存储（网络默认）
    saddr.sin_addr.s_addr=htonl(0);//一个机器可能有多个ip,这里默认任意ip都可以接受

    // socket 和 端口ip等信息绑定
    if(bind(tcpServerSocket,(sockaddr*)&saddr,sizeof(saddr))!=0)
    {
        return BIND_TCP_SERVER_PORT_FAIL;
    }

    //开始监听
    int ret =listen(tcpServerSocket,10);
    if(ret<0)
        cout<<" Tcp Server listen fail!"<<endl;

    // int client_sock=accept(sock,0,0); //0代表不想知道对方的连接信息
    // // 会返回一个新的socket，与这个用户单独进行通信的，每一个连接都会生成一个socket
    // cout<<"client sock"<<client_sock<<endl;

    // 获取 连接客户端的ip和端口号
    auto func=[this](){
        while(true)
        {
            sockaddr_storage  caddr;//使用sockaddr_storage 可以存储Ipv4
            socklen_t len=sizeof(caddr);
            int client_sock=accept(tcpServerSocket,(sockaddr*)&caddr,&len);
            if(client_sock==-1)
            {
                break;
            }
            cout<<"new connect:"<<client_sock<<endl;
            {
             auto ipAddr=getIpStr(&caddr);
             std::unique_lock<mutex> lock(TcpClientMapMutex);
             tcpClientSocketMap[ipAddr]=client_sock;
             cout<<"connect ip:"<<ipAddr<<endl;
            }
        }
    };
    tcpServerThread=thread(func);
    return DOIP_SUCCESS;
}

void DoipManager::stopTCPServer()
{
    if(tcpServerSocket)
    {
        closesocket(tcpServerSocket);
        tcpServerSocket=INVALID_SOCKET;
        if(tcpServerThread.joinable())
            tcpServerThread.join();
    }
}

string DoipManager::getClientIp()
{
    string ret;
    std::unique_lock<mutex> lock(TcpClientMapMutex);
    for(auto&sock:tcpClientSocketMap )
    {
        if(!ret.empty())
            ret.append(",");
        ret.append(sock.first);
    }
    return ret;
}

int DoipManager::setTcpClientToDoipIns(Instance ins, const char *addr, uint32_t maxWaitTime)
{
    auto client=getClient(ins);
    if(!client)
        return InstanceInvalid;
    std::chrono::steady_clock::time_point startTime=std::chrono::steady_clock::now();
    do{
        {
            std::unique_lock<mutex> lock(TcpClientMapMutex);
            auto iter=tcpClientSocketMap.find(addr);
            if(iter==tcpClientSocketMap.end())
            {
                auto period=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-startTime).count();
                if(period>maxWaitTime)
                    return NO_TCP_CLIENT_FOUND;
            }
            else
            {
                auto socket=iter->second;
                tcpClientSocketMap.erase(iter);
                client->setClientTcpSocket(socket);
                return DOIP_SUCCESS;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

    }while(1);
}

void DoipManager::buildUdpSocket()
{
    reBuildUdpIpv4();
    reBuildUdpIpv6();
}

void DoipManager::destructUDPSocket()
{
    if(m_udpSocket_ipv4!=INVALID_SOCKET)
    {
        closesocket(m_udpSocket_ipv4);
        m_udpSocket_ipv4=INVALID_SOCKET;
    }
    if(m_udpSocket_ipv6!=INVALID_SOCKET)
    {
        closesocket(m_udpSocket_ipv6);
        m_udpSocket_ipv6=INVALID_SOCKET;
    }
}

void DoipManager::reBuildUdpIpv4()
{
    std::unique_lock<mutex> lock(socketMutex);
    if(m_udpSocket_ipv4!=INVALID_SOCKET)
        closesocket(m_udpSocket_ipv4);
    m_udpSocket_ipv4 = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    if (m_udpSocket_ipv4 == INVALID_SOCKET)
    {
        fprintf(stderr, "create ipv4 socket failed: %s\n", strerror(errno));
        flush(cerr);
        return ;
    }
    //    //设置超时
    //    int timeout=1;
    //    setsockopt(sockServer, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));
    SOCKADDR_IN addr_Server;
    memset(&addr_Server,0,sizeof(SOCKADDR_IN));
    addr_Server.sin_family = AF_INET;
    addr_Server.sin_port = htons(13200);
    addr_Server.sin_addr.S_un.S_addr = INADDR_ANY;
    int timeout=1;
    setsockopt(m_udpSocket_ipv4,SOL_SOCKET,SO_BROADCAST,(char*)&timeout,sizeof(timeout));

    if (bind(m_udpSocket_ipv4, (SOCKADDR*)&addr_Server, sizeof(addr_Server)) == 0)
    {//服务器与本地地址绑定
        cout<<"open ipv4 udp socket success!"<<endl;
        return;
    }
}

void DoipManager::reBuildUdpIpv6()
{
    std::unique_lock<mutex> lock(socketMutex);
    if(m_udpSocket_ipv6!=INVALID_SOCKET)
        closesocket(m_udpSocket_ipv6);
    m_udpSocket_ipv6 = socket(AF_INET6, SOCK_DGRAM, IPPROTO_UDP);
    if (m_udpSocket_ipv6 ==INVALID_SOCKET) {
        fprintf(stderr, "create ipv6 udp socket failed: %s\n", strerror(errno));
        flush(cerr);
        return;
    }
    SOCKADDR_IN6 addrIn6;
    memset(&addrIn6,0,sizeof(SOCKADDR_IN6));
    addrIn6.sin6_family=AF_INET6;
    addrIn6.sin6_addr=in6addr_any;
    addrIn6.sin6_port=htons(13400);
    if(bind(m_udpSocket_ipv6,(SOCKADDR*)&addrIn6,sizeof(addrIn6))==0)
    {
        cout<<"open ipv6 udp socket success!"<<endl;
    }
}


int DoipManager::writeUdpData(bool isIpv6, const ByteArray &data, sockaddr *addr, int addrLen)
{
  int ret=WriteDataFail;
  if(isIpv6)
  {
      unique_lock<mutex> lock(socketMutex);
      if(m_udpSocket_ipv6!=INVALID_SOCKET)
      {
        ret=sendto(m_udpSocket_ipv6,data.data(),data.size(),0,addr,addrLen);

      }
  }
  else
  {
      unique_lock<mutex> lock(socketMutex);
      if(m_udpSocket_ipv4!=INVALID_SOCKET)
        ret=sendto(m_udpSocket_ipv4,data.data(),data.size(),0,addr,addrLen);
  }
  if(ret>0&&rawDataCallBackObj)
  {
    auto str=ipAddrToStr(addr);
    tagDoIpRawData raw;
    std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
    raw.time=std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch()).count();
    raw.srcIp="";
    raw.destIp=str.c_str();
    raw.isTx=true;
    raw.isTcp=false;
    auto* ipv4 = reinterpret_cast<const sockaddr_in*>(addr);
    raw.port=htons(ipv4->sin_port);
    raw.rawData=data.data();
    raw.rawDataLen=data.size();
    rawDataCallBackObj(&raw);
  }

  return ret;
}


void DoipManager::readUdpData()
{
    timeval timeout;	// 定时变量
    timeout.tv_sec=0;
    timeout.tv_usec=1000*10;
    while(recvEnable)
    {
        fd_set rxfd;
        FD_ZERO(&rxfd);
        if(m_udpSocket_ipv6!=INVALID_SOCKET)
            FD_SET(m_udpSocket_ipv6,&rxfd);
        if(m_udpSocket_ipv4!=INVALID_SOCKET)
            FD_SET(m_udpSocket_ipv4,&rxfd);
        int nRet = select(0, &rxfd, NULL, NULL, &timeout);// 检测是否有套接口是否可读
        if(nRet>0)
        {
            if (FD_ISSET(m_udpSocket_ipv6, &rxfd))	// udp可读
            {
                SOCKADDR_IN6 remoteAddr;
                socklen_t remoteAddrLen = sizeof(remoteAddr);
                int bytesRecved=recvfrom(m_udpSocket_ipv6,udpRecvBuffer.data(),udpRecvBuffer.size(),0,(struct sockaddr*)&remoteAddr,&remoteAddrLen);
                inet_ntop(AF_INET6, &(remoteAddr.sin6_addr), remoteIp, INET_ADDRSTRLEN);
                remotePort=ntohs(remoteAddr.sin6_port);

                if(bytesRecved>0)
                {
                    if(rawDataCallBackObj)
                    {
                        auto str=ipAddrToStr(reinterpret_cast<const sockaddr*>(&remoteAddr));
                        tagDoIpRawData raw;
                        std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
                        raw.time=std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch()).count();
                        raw.srcIp=str.c_str();
                        raw.destIp="";
                        raw.isTx=false;
                        raw.rawData=udpRecvBuffer.data();
                        raw.rawDataLen=bytesRecved;
                        rawDataCallBackObj(&raw);
                    }
                    parseRecvUdpData(ByteArray(udpRecvBuffer.begin(),udpRecvBuffer.begin()+bytesRecved));
                }
                else  //读取数据出错
                {
                    cout<<"read udp last error:"<<GetLastError();

                    reBuildUdpIpv6();
                }
            }
            if (FD_ISSET(m_udpSocket_ipv4, &rxfd))	// udp可读
            {
                SOCKADDR_IN remoteAddr;
                socklen_t remoteAddrLen = sizeof(remoteAddr);
                int bytesRecved=recvfrom(m_udpSocket_ipv4,udpRecvBuffer.data(),udpRecvBuffer.size(),0,(struct sockaddr*)&remoteAddr,&remoteAddrLen);
                inet_ntop(AF_INET, &(remoteAddr.sin_addr), remoteIp, INET_ADDRSTRLEN);
                remotePort=ntohs(remoteAddr.sin_port);
                if(bytesRecved>0)
                {
                    if(rawDataCallBackObj)
                    {
                        auto str=ipAddrToStr(reinterpret_cast<const sockaddr*>(&remoteAddr));
                        tagDoIpRawData raw;
                        std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
                        raw.time=std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch()).count();
                        raw.srcIp=str.c_str();
                        raw.destIp="";
                        raw.isTx=false;
                        raw.isTcp=false;
                        raw.port=htons(remoteAddr.sin_port);
                        raw.rawData=udpRecvBuffer.data();
                        raw.rawDataLen=bytesRecved;
                        rawDataCallBackObj(&raw);
                    }
                    parseRecvUdpData(ByteArray(udpRecvBuffer.begin(),udpRecvBuffer.begin()+bytesRecved));
                }
                else  //读取数据出错
                {                   
                    reBuildUdpIpv4();
                }
            }
        }
        else if(nRet == 0){
            //no data to read
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        else{// has error!
            break;
        }
    }
}

void DoipManager::parseRecvUdpData(const ByteArray &data)
{
    coutVectorData(data,"recv data:");
    UINT8 doipVersion;
    UINT8 doipInverseVersion;
    UINT16 payLoadType;
    UINT32 payLoadLength;
    ByteArray payloadData;
    int headLen = sizeof(doipVersion) + sizeof(doipInverseVersion) + sizeof(payLoadType) + sizeof(payLoadLength);

    if (data.size() < headLen) {
        return;
    }
    doipVersion=data.at(0);
    doipInverseVersion=data.at(1);
    payLoadType=*(UINT16*)(data.data()+2);
    payLoadLength=*(UINT32*)(data.data()+4);
    payLoadType=changeEndian(payLoadType);
    payLoadLength=changeEndian(payLoadLength);
    if (data.size() < (headLen + payLoadLength)) {
        return;
    }
    payloadData.resize(payLoadLength);
    memcpy(payloadData.data(),data.data()+headLen,payLoadLength);
    switch (payLoadType) {
    case DOIPAdu::DOIP_PT_VID_ANNOUNCE:
    {
        //if (!m_isAnnounceMentAlready) {
        // parse vin
        // pasre logical address
        // EID
        // GID
        // further action required: No further action required 0x00
        // Length CHECK TODO
        if (payloadData.size() < VINLength) return;
        VehicleParamiter vihecle;
        vihecle.m_VIN = ByteArray(payloadData.begin()+VINIndex, payloadData.begin()+VINIndex+VINLength);
        for(auto& vehicle:vihecleInfos)
        {
            if(vehicle.m_VIN==vihecle.m_VIN)
                return;
        }

        if (payloadData.size() < LOGICAddressIndex + LOGICAddressLength) return;
        vihecle.m_logicAddress = ByteArray(payloadData.begin()+LOGICAddressIndex, payloadData.begin()+LOGICAddressIndex+LOGICAddressLength);

        vihecle.m_targetAddress |= vihecle.m_logicAddress.at(1) << 0;
        vihecle.m_targetAddress |= vihecle.m_logicAddress.at(0) << 8;

        if (payloadData.size() < EIDIndex + EIDLength) return;
        vihecle.m_EID = ByteArray(payloadData.begin()+EIDIndex, payloadData.begin()+EIDIndex+EIDLength);

        if (payloadData.size() < GIDIndex + GIDLength) return;
        vihecle.m_GID = ByteArray(payloadData.begin()+GIDIndex, payloadData.begin()+GIDIndex+GIDLength);

        if (payloadData.size() < FutureActionIndex + FutureActionLength) return;
        vihecle.furtherInfo = ByteArray(payloadData.begin()+FutureActionIndex, payloadData.begin()+FutureActionIndex+FutureActionLength);

        vihecle.udpdetectedAddr.clear();
        vihecle.udpdetectedAddr=string(remoteIp);
        vihecle.udpDetectedPort=remotePort;

        vihecleInfos.push_back(vihecle);

        for(auto& func:callbackMap)
        {
            if(func.second)
            {
                VehicleInfo info;
                memset(&info,0,sizeof(VehicleInfo));
                memcpy(info.VIN,vihecle.m_VIN.data(),vihecle.m_VIN.size());
                memcpy(info.EID,vihecle.m_EID.data(),vihecle.m_EID.size());
                memcpy(info.GID,vihecle.m_GID.data(),vihecle.m_GID.size());
                strncpy(info.ecuIpAddr,vihecle.udpdetectedAddr.c_str(),128);
                memcpy(&info.logicAddress,vihecle.m_logicAddress.data(),vihecle.m_logicAddress.size());
                info.ecuPort=vihecle.udpDetectedPort;
                func.second(&info);
            }
        }
    }
        break;

    default:
        break;
    }
}

string DoipManager::getIpStr(const sockaddr_storage *addr)
{
    ByteArray ip_str;
    ip_str.resize(INET_ADDRSTRLEN);
    switch (addr->ss_family) {
    case AF_INET: {
        // 转换为 IPv4 地址结构
        struct sockaddr_in* ipv4 = (struct sockaddr_in*)addr;
        // 将二进制地址转换为字符串（如 "192.168.1.1"）
        inet_ntop(AF_INET, &(ipv4->sin_addr), ip_str.data(), INET_ADDRSTRLEN);
        break;
    }
    case AF_INET6: {
        // 转换为 IPv6 地址结构
        struct sockaddr_in6* ipv6 = (struct sockaddr_in6*)addr;
        // 将二进制地址转换为字符串（如 "2001:db8::1"）
        inet_ntop(AF_INET6, &(ipv6->sin6_addr), ip_str.data(), INET_ADDRSTRLEN);
        break;
    }
    default:
        // 不支持的地址类型
        snprintf(ip_str.data(), INET_ADDRSTRLEN, "unknown family: %d", addr->ss_family);
        return "";
    }

    return string(ip_str.data());
}

