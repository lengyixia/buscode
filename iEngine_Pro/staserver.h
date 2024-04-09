#ifndef STASERVER_H
#define STASERVER_H

#include <QObject>
#include <QTcpSocket>
#include <QTcpServer>

class TaskManager;
class StaServerPrivate;

class StaServer : public QTcpServer
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(StaServer)
public:
    explicit StaServer(QObject *parent = nullptr);
    ~StaServer();
	
protected:
    void incomingConnection(qintptr socketDescriptor);
signals:
    void newComingConnection(qintptr socketDescriptor);

};

#endif // STASERVER_H
