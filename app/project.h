#ifndef PROJECT_H
#define PROJECT_H
#include <QObject>
//#include "hal.h"
#include "xcommtype.h"

/// @date: 2023.08.30 change by name
/// @brief:
///
class Project :public QObject
{
    Q_OBJECT

public:
    Project(QWidget*w) :mw(w){}
    ~Project();
    bool openBusEngine();
    void getAllDevice(int);
    void closeDevice() {emit sigCloseDevice();}
    void openDevice(int, QString dev) {emit sigOpenDevice(dev);}
    void sendMsgRaw(const QByteArray &raw);
//    QString getHalMode() {return current->getMode();}
    int getAction() {return m_action;}
    virtual void setAction(int s, int type = 0) {m_action = s;}
//    HAL *hal() const {return current;}
    bool isStart() { return m_action == 1;}
public slots:

    virtual void updateDeviceList(QStringList ) {}
    virtual void updateDeviceConnState(const QString &devName, bool isConnected) {}
    virtual void handleFrame(const QByteArray &) {}
    virtual void reConDev(const QString &) {}
#ifdef XMSG_TEST
    void handle_canMessageReceived(const QSharedPointer<XMessage> &msg);
#endif

protected:
//    HAL *current = NULL;
//    QList <HAL *> hals;
    QWidget *mw;
    int m_action = 0; // 0 stop, 1 start, 2 pause
    QThread *m_workerThread;

    void initHAL(int);
//    void setupSig(HAL *hal);
//    void registerHAL(HAL *hal) {hals << hal; /* hal->start(); */}
//    virtual void sendFrame(const XBusFrame *frame) {emit sigSendFrame(frame);}

signals:
    void sigRefreshDevice(int argu = 0);
    void sigOpenDevice(QString);
    void sigCloseDevice();
    void sigSendRawData(QByteArray raw);
//    void sigSendFrame(const XBusFrame *);
    void sigServerChanged();
    void halCmdFrameResponse(const QByteArray&);
    void halUpgradeResponse(const QByteArray&);
    void halIsotpResponse(const QByteArray&);
    void usbEvent(bool);
private:
    bool checkSaintBusEngine();
    bool checkiEngine();
};
#endif
