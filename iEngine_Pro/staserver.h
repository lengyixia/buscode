#ifndef STASERVER_H
#define STASERVER_H

#include <QObject>
#include <winsock2.h>
#include <thread>

class StaServer : public QObject
{
    Q_OBJECT
public:
    explicit StaServer(QObject *parent = nullptr);
    ~StaServer();
    bool startListen(int& realPort);
    void close();
    bool getStatus()const{return status;}
    int getListenPort(){return listenPort;}
signals:
    void newComingConnection(SOCKET socketDescriptor,int port);

private:
    SOCKET TcpServerSocket=INVALID_SOCKET;
    std::thread listenThread;
    bool status=false;
    int listenPort=-1;

};

#endif // STASERVER_H
