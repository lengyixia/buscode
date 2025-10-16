#include "staserver.h"
#include <QDebug>

StaServer::StaServer(QObject *parent)
    : QTcpServer(parent)
{
    qRegisterMetaType<qintptr>("qintptr");
}

StaServer::~StaServer()
{
}

void StaServer::incomingConnection(qintptr socketDescriptor)
{
    emit newComingConnection(socketDescriptor);

}

