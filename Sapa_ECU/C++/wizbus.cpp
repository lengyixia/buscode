#include "wizbus.h"
#include "wizbus_basic.h"
#include "wizbus_docan.h"
#include "wizbus_error.h"
#include <QThread>
#include <QDebug>
#include "wizbus_can.h"

Wizbus::Wizbus(QObject *parent)
    : QObject{parent},m_openState(false)
{

}

QStringList Wizbus::ports() const
{
    return m_ports;
}

void Wizbus::setPorts(const QStringList &newPorts)
{
    if (m_ports == newPorts)
        return;
    m_ports = newPorts;
    emit portsChanged();
}

void Wizbus::runSimulation()
{
    setSimulationRunning(true);
    QByteArray port=currentOpenPort.toLatin1().data();
    wb_uint8_t arr[1024]={0};
    while(true)
    {
        if(!m_simulationRunning)
        {
            break;
        }
        wb_uint16_t size=sizeof(arr);
        int ret=wbRecvDoCanData(port.data(),arr,&size,10);
        if(ret==SUCCESS)
        {
            QByteArray reqest((char*)arr,size);
            emit recievedRequest(reqest.toHex());
        }       
    }
}


void Wizbus::getAllPort()
{
    wb_int8_t portchar[1024];
    int ret=wbGetAvaliableCanChns(portchar,1024);
    if(ret==SUCCESS)
    {
        QString str((char*)portchar);
        setPorts(str.split(",",QString::SkipEmptyParts));
    }
}

void Wizbus::openPort(const QString &port)
{
    int ret=wbOpenCanChn(port.toLatin1().data(),1000);
    if(ret==SUCCESS)
    {
        wbEnableRecvByChn(port.toLatin1().data(),1);
        qDebug()<<"here";
        ret= wbEnableDoCanByChn(port.toLatin1().data(),true);
        qDebug()<<"ret"<<ret;
        if(ret==SUCCESS)
        {
            qDebug()<<"here2";
            setOpenState(true);
            currentOpenPort=port;
        }
    }
}

void Wizbus::setCanfdEnable(const QString &port, bool enable, const QString &str)
{
    wbSetCanfdOption(port.toLatin1().data(),enable,false);
    wbEnableDoCanCanfd(port.toLatin1().data(),enable,str.toInt());
}



void Wizbus::closePort()
{
    m_simulationRunning=false;

    int ret=wbCloseCanChn(currentOpenPort.toLatin1().data());
    if(ret==SUCCESS)
    {
        setOpenState(false);
    }
}

void Wizbus::startSimulation()
{
    if(m_simulationRunning)
        return;
    auto thread=QThread::create(&Wizbus::runSimulation,this);
    connect(this,&Wizbus::simulationFinished,thread,&QThread::deleteLater);
    thread->start();
}

void Wizbus::stopSimulation()
{
    setSimulationRunning(false);
}

void Wizbus::sendResponse(const QString &response,bool brs)
{
    if(response.isEmpty())
    {
        emit lastSendResponse(response);
        return;
    }
    QByteArray tx=QByteArray::fromHex(response.toLatin1());
    int ret=wbSendDoCanData(currentOpenPort.toLatin1().data(),(wb_uint8_t*)tx.data(),tx.size(),brs);
    if(ret==SUCCESS)
    {
        setAllSendBytes(m_allSendBytes+=tx.size());
        emit lastSendResponse(QString(tx.toHex(' ')));
    }
    else
        emit lastSendResponse(QString("send response err:%1").arg(ret));
}

void Wizbus::sendSetId(const QString &request, const QString &response)
{
    int req=request.toInt(nullptr,16);
    int res=response.toInt(nullptr,16);
    int ret=wbSetDoCanIds(currentOpenPort.toLatin1().data(),req,res);
    qDebug()<<"ret:"<<ret;
}

bool Wizbus::openState() const
{
    return m_openState;
}

void Wizbus::setOpenState(bool newOpenState)
{
    if (m_openState == newOpenState)
        return;
    m_openState = newOpenState;
    emit openStateChanged();
}

bool Wizbus::simulationRunning() const
{
    return m_simulationRunning;
}

void Wizbus::setSimulationRunning(bool newSimulationRunning)
{
    if (m_simulationRunning == newSimulationRunning)
        return;
    m_simulationRunning = newSimulationRunning;
    emit simulationRunningChanged();
}

int Wizbus::allSendBytes() const
{
    return m_allSendBytes;
}

void Wizbus::setAllSendBytes(int newAllSendBytes)
{
    if (m_allSendBytes == newAllSendBytes)
        return;
    m_allSendBytes = newAllSendBytes;
    emit allSendBytesChanged();
}

bool Wizbus::isoTpEnable() const
{
    return m_isoTpEnable;
}

void Wizbus::setIsoTpEnable(bool newIsoTpEnable)
{
    if (m_isoTpEnable == newIsoTpEnable)
        return;
    m_isoTpEnable = newIsoTpEnable;
    emit isoTpEnableChanged();
}
