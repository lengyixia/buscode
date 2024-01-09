#ifndef SENDOBJECT_H
#define SENDOBJECT_H

#include <QObject>
#include <QTimer>
#include <QAtomicInt>

class SendObject : public QObject
{
    Q_OBJECT
public:
    explicit SendObject(QObject *parent = nullptr);
    SendObject(const QString&,int alltms,int frames,int jgtm
               ,int sid,QObject *parent = nullptr);
    static void clearAllSend();
    static void clearNum();
    void setUserData(const QByteArray& data);
    void setFrameSize(int size){oneFrameSize=size;}
    void setUseTime(bool b){useTimeData=b;}
    void setUseMyData(bool b){useMyData=b;}
    void setOption(bool b1,bool b2){isCanfd=b1;isBrs=b2;}
signals:
    void finished(const QString& port);
    void allSendFrame(int);

public slots:
    void sendFrames();
    void quit();
private:
    QTimer* tm;
    QString portname;
    int allSendTimes;
    int oneSendFrames;
    int jiangeTime;
    int startId;
    int oneFrameSize=8;

    int makeAndSend(const QByteArray& data,int num);

    bool useTimeData=false;


    bool useMyData=false;
    QByteArray usrData;

    bool isCanfd=false;
    bool isBrs=false;

    static QAtomicInt allFramesHasSend;

    static QAtomicInteger<long long> number;

};

#endif // SENDOBJECT_H
