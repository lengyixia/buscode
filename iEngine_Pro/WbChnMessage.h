#ifndef WBCHNMESSAGE_H
#define WBCHNMESSAGE_H
#include "GlobalDefine.h"

class ChMessage{

public:
    qintptr userid=0;
    QString name;
    CANCon::Connect_Type cType;
    QByteArray data;
    bool isPortData; //端口数据标识
    ChMessage(qintptr id,const QString& name,const QByteArray& dt);
    ChMessage(qintptr id, const QString&& name, QByteArray&& dt);

    ~ChMessage();

};
typedef std::shared_ptr<ChMessage> PChMessage;
typedef QList<PChMessage> LPChMessage;
typedef std::shared_ptr<LPChMessage> PLPChMessage;
#endif // WBCHNMESSAGE_H
