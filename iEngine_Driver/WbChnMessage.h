#ifndef WBCHNMESSAGE_H
#define WBCHNMESSAGE_H
#include "GlobalDefine.h"

//用于上位机线程和下位机线程之间通信传输数据
class ChMessage{
public:
    QString name; //下发时为ConnectKeyStr，上传时为 设备名
    QByteArray data;
    bool isPortData; //端口数据标识
    ChMessage()=default;
    ChMessage(const QString& name,const QByteArray& dt);
    ChMessage(const QString& name, QByteArray&& dt);

    ~ChMessage();

};
typedef std::shared_ptr<ChMessage> PChMessage;
typedef QList<PChMessage> LPChMessage;
typedef std::shared_ptr<LPChMessage> PLPChMessage;
#endif // WBCHNMESSAGE_H
