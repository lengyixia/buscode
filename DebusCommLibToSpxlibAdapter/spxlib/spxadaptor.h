#ifndef SPXADAPTOR_H
#define SPXADAPTOR_H
#include <QString>
#include <QList>
#include "Debus_Common.h"
#include "Debus_Common_CPP.h"
#include <windows.h>

using namespace std;
class Spxadaptor
{
public:
    Spxadaptor(const QString& devName);
    ~Spxadaptor();
    QString getPortName(char protocol, char index);
    C_HANDLE getRecvHandle();
    int closePort();
    int getNetInstance(int protocol, const QString &portName);

private:
    QList<ChannelInfo> canPorts;
    QList<ChannelInfo> linPorts;
    QList<ChannelInfo> frPorts;
    QString m_devName;
    C_HANDLE recvHandle;
};

#endif // SPXADAPTOR_H
