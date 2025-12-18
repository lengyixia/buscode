#ifndef CLIENTWATCHDOG_H
#define CLIENTWATCHDOG_H
#include <QObject>
#include <QTimer>

class ClientWatchDog : public QObject
{
    Q_OBJECT
public:
    explicit ClientWatchDog(QObject *parent = nullptr);
    ~ClientWatchDog();
    void feedDog()
    {
        m_dogTimer->start();
        m_isAlive = true;
    }
    bool isAlive()
    {
        return m_isAlive;
    }
    void startWatch();
    void setEnalbe(){isEnable=true;}
signals:
    void feedDogFail();
private:
    bool m_isAlive;
    QTimer *m_dogTimer;
    bool isEnable=false;
};


#endif // UDPCLIENTWATCHDOG_H
