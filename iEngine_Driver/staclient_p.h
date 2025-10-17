#ifndef STACLIENT_P_H
#define STACLIENT_P_H

#include "staclient.h"


#include <QPointer>
typedef std::vector<uint8_t> wbByteArray;
typedef std::shared_ptr<wbByteArray> SMessage;
class StaClientPrivate : public QObject
{
    Q_OBJECT
    Q_DECLARE_PUBLIC(StaClient)
public:
    StaClientPrivate(StaClient *parent = 0);
    virtual ~StaClientPrivate();

    void init(int sd);

public slots:
    void _q_dataRecived();
    void _q_disconnected();

public:
    StaClient * const q_ptr;
    QString m_sAddress;
    qintptr m_descriptor;
    QByteArray mRxBufer;
private:

};

template <typename T>
bool endWith(const T& t1,const T& t2)
{
    if(t1.size()<t2.size())
        return false;
    T t3(t1.end()-t2.size(),t1.end());
    return t3==t2;
}

#endif // STACLIENT_P_H
