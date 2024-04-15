#include "serialbackend.h"
#include "serialbackend_p.h"
#include "QsLog.h"

#include <QSerialPort>
#include <QSerialPortInfo>
#include <QTimer>
#include <QTimerEvent>
#include "userclientmanager.h"


SerialBackendPrivate::SerialBackendPrivate(SerialBackend *parent)
    : q_ptr(parent)
{
//    Q_Q(SerialBackend);
//    QObject::connect(q, &CANConnection::frameToBeWrite, q, &SerialBackend::handle_frameToBeWrite,
//        Qt::QueuedConnection);
}

SerialBackendPrivate::~SerialBackendPrivate()
{
//    Q_Q(SerialBackend);
    close();
//    emit q->finished();
}

int SerialBackendPrivate::open()
{
    Q_Q(SerialBackend);

    /* disconnect device */
    if(m_serial) close();
    
    m_serial = new QSerialPort(QSerialPortInfo(q->getConnectName()));
    if(!m_serial) {
        QLOG_ERROR() << "can't open serial port " << q->getConnectName();
        return -1;
    }

    m_serial->setBaudRate(57600);
    m_serial->setDataBits(QSerialPort::Data8);
    m_serial->setParity(QSerialPort::NoParity);
    m_serial->setStopBits(QSerialPort::OneStop);
    m_serial->setFlowControl(QSerialPort::NoFlowControl);

    if (!m_serial->open(QIODevice::ReadWrite)) {
        QLOG_DEBUG() << m_serial->errorString();
    }
    connect(m_serial, &QSerialPort::readyRead, this, &SerialBackendPrivate::readSerialData);
    return 0;
}

int SerialBackendPrivate::close()
{
//    Q_Q(SerialBackend);

    if (m_serial != NULL) {
        if (m_serial->isOpen()) {
            m_serial->clear();
            m_serial->close();
        }
        m_serial->disconnect(); //disconnect all signals
        delete m_serial;
        m_serial = NULL;
    }
    return 0;
}

int SerialBackendPrivate::startWrite(const QByteArray &arr)
{
    if(!m_serial||!m_serial->isOpen())
        return -1;
    return m_serial->write(arr);
}

int SerialBackendPrivate::readAll(QByteArray &arr)
{
    if(!isOpen())
        return -1;
    QByteArray rc=m_serial->readAll();
    arr.append(rc);
    return rc.size();
}

void SerialBackendPrivate::readSerialData()
{
    Q_Q(SerialBackend);
    recBuff.append(m_serial->readAll());
    recBuff.prepend(lastLeft);
    q->procRXChar(recBuff,0,recBuff.size(),lastLeft);
    recBuff.clear();

}


bool SerialBackendPrivate::isOpen()
{
    return (m_serial&&m_serial->isOpen());
}

void SerialBackendPrivate::startAutoRead()
{
    connect(m_serial, &QSerialPort::readyRead, this, &SerialBackendPrivate::readSerialData,Qt::UniqueConnection);
}

void SerialBackendPrivate::stopAutoRead()
{
   disconnect(m_serial, &QSerialPort::readyRead, this, &SerialBackendPrivate::readSerialData);
}

SerialBackend::SerialBackend(QString devName, QObject *parent)
    : CANConnection(devName,parent,FTUSB_MAX_PACK_SIZE_WRITE_TO_DEV)
    , d_ptr(new SerialBackendPrivate(this))
{

}

SerialBackend::~SerialBackend()
{
   delete d_ptr;
}

QStringList SerialBackend::getDeviceList()
{
   QList<QSerialPortInfo> ports = QSerialPortInfo::availablePorts();
   QStringList devList;
   foreach (auto& port, ports) {
        devList.append(port.portName());
   }
   return devList;
}

int SerialBackend::open()
{
   return  d_ptr->open();
}

int SerialBackend::close()
{
   sendEnable=false;
   writeCv.notify_all();
   if(writeThread)
   {
        writeThread->wait();
        writeThread->deleteLater();
        writeThread= nullptr;
   }
   return  d_ptr->close();
}

int SerialBackend::write(PByteArr arr)
{
   int ret=  d_ptr->startWrite(*arr);
   arr->clear();
   USERMANAGER->tryPushPraw(arr);
   return ret;
}

int SerialBackend::readAll(QByteArray &arr)
{
   return d_ptr->readAll(arr);
}

void SerialBackend::startAutoRead()
{
   d_ptr->startAutoRead();
}

void SerialBackend::stopAutoRead()
{
   d_ptr->stopAutoRead();
}


