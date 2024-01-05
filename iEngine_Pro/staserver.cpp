#include "staserver.h"

StaServer::StaServer(QObject *parent)
    : QTcpServer(parent)
{

}

StaServer::~StaServer()
{
}

void StaServer::incomingConnection(int socketDescriptor)
{
    emit newComingConnection(socketDescriptor);

}

