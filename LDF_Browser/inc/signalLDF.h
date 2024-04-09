#pragma once
#include <QString>
#include <QList>
namespace Vector {
namespace LDF {


class signalLDF
{
//public:
//    signalLDF();

public:
    QString signalName;
    quint8 bitLength;
    qint16 signalInitValue;
    QString signalPublishedNodeName;
    QList<QString> signalSubscribeNodeName;
public:
    bool operator == (QString text){
        if(this->signalName == text)
            return true;
    }
};
}
}
