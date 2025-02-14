#ifndef FTUSBBACKEND_P_H
#define FTUSBBACKEND_P_H

#include "ftusbbackend.h"
#include "ftd2xx.h"

#include <QThread>
#include <QTimer>
#include "canconnection.h"

#ifdef __WIN32__
#define EVENT_HANDLE HANDLE
#endif

namespace FTBInternal {
class ReadNotifier;
class WriteNotifier;
}

class FTUSBBackendPrivate : public QObject
{
    Q_OBJECT
    Q_DECLARE_PUBLIC(FTUSBBackend)
public:
#define USB_CHUNK_LEN (1024*1024*8)
    FTUSBBackendPrivate(FTUSBBackend *parent);
    ~FTUSBBackendPrivate();

    int open();
    int close();
    void startRead();
    void stopAutoRead();
    void startAutoRead();
    int startWrite(const QByteArray& arr);
    int readAll(QByteArray& arr);

    FTUSBBackend * const q_ptr;
    FT_HANDLE m_ftHandle = NULL;
    EVENT_HANDLE m_eh;
    FTBInternal::ReadNotifier *m_readNotifier = NULL;
    QByteArray rxBuffer;
    int m_ffFlag = 0;
    QByteArray lastLeft;

};

#endif // FTUSBBACKEND_P_H
