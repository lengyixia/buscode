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
    close();
}

int SerialBackendPrivate::open()
{
    Q_Q(SerialBackend);

    /* disconnect device */
    if(m_serial) close();
    
    m_serial = new QSerialPort(QSerialPortInfo(q->getConnectKey().getConnectName()));
    if(!m_serial) {
        QLOG_ERROR() << "can't open serial port " << q->getConnectKey().getConnectName();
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

SerialBackend::SerialBackend(const ConnectKey &key, QObject *parent)
    : CANConnection(key,parent,FTUSB_MAX_PACK_SIZE_WRITE_TO_DEV,0,2)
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

    int ret=d_ptr->open();
    if(ret==0)
    {
        requestDeviceInfo();
        m_WriteTimer->start();
        startAutoRead();
    }
    return ret;
}

int SerialBackend::close()
{
   m_WriteTimer->stop();
   sendEnable=false;
   stopAutoRead();
   return  d_ptr->close();
}

int SerialBackend::write(const QByteArray &arr)
{
   int ret=  d_ptr->startWrite(arr);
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


