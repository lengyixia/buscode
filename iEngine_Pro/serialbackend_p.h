#ifndef SERIALBACKEND_P_H
#define SERIALBACKEND_P_H

#include <QObject>

class SerialBackend;
class QSerialPort;
class SBKWriteNotifier;

class SerialBackendPrivate : public QObject
{
    Q_OBJECT
    Q_DECLARE_PUBLIC(SerialBackend)
public:
#define USB_CHUNK_LEN (1024*1024*8)
    SerialBackendPrivate(SerialBackend *parent);
    ~SerialBackendPrivate();
    int open();
    int close();
    int startWrite(const QByteArray& arr);
    int readAll(QByteArray& arr);
    void readSerialData();
    bool isOpen();
    SerialBackend * const q_ptr;
    QSerialPort *m_serial = NULL;
    int m_ffFlag = 0;
    QByteArray m_block;
    void startAutoRead();
    void stopAutoRead();

private:
    QByteArray recBuff;
    QByteArray lastLeft;
};

#endif // SERIALBACKEND_P_H
