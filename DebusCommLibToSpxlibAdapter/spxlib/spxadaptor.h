#ifndef SPXADAPTOR_H
#define SPXADAPTOR_H
#include <QString>
#include <QList>
#include "Debus_Common.h"
#include "Debus_Common_CPP.h"
#include <windows.h>
#include <QMap>

using namespace std;
class Spxadaptor
{
public:
    Spxadaptor(const QString& devName);
    ~Spxadaptor();
    QString getPortName(char protocol, char index);
    QList<QPair<QString, int>> getCanPortList();
    QList<QPair<QString, int>> getLinPortList();
    QList<QPair<QString, int>> getFlexrayPortList();
    C_HANDLE getRecvHandle();
    int closePort();
    int getNetInstance(int protocol, const QString &portName);

private:
    QMap<int,QString> canChns;
    QMap<QString,int> CanChnIdex;
    QMap<int,QString> linChns;
    QMap<QString,int> LinChnIdex;
    QMap<int,QString> frChns;
    QMap<QString,int> frChnIdex;

    QString m_devName;
    C_HANDLE recvHandle;
};

#endif // SPXADAPTOR_H
