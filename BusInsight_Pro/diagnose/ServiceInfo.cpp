#include "ServiceInfo.h"
#include "QThread"
#include <QDebug>
#include "diagnosewindow.h"
#include "wizbus_docan.h"
#include "wizbus_dolin.h"
#include <qdatetime.h>

ModelItem::ModelItem()
{

}

ModelItem::ModelItem(const QString &nm, ItemKind kd, ModelItem* parent, DiagnoseWindow *window, bool creatFromConfig)
    :m_window(window),Name(nm),kind(kd),isEnable(false),m_parent(parent)
{
    isExpand=false;
    if(creatFromConfig)
        return;
    switch(kd) {
    case RootItem:
    {
        auto chd=new ModelItem("Diagnostic Task 1",ModelItem::ServiceGroup,this,m_window);
        chd->userDefineData="0";
        chd->isExpand=true;
        this->child<<chd;
        chd=new ModelItem("New Diagnostic Task",ModelItem::NewGroup,this,m_window);
        chd->isExpand=false;
        this->child<<chd;
    }
    break;
    case ServiceGroup:
    {
        auto chd=new ModelItem("New Diagnostic Service",ModelItem::NewService,this,m_window);
        chd->userDefineData="0";
        chd->isExpand=false;
        this->child<<chd;
    }
    break;
    case ServiceItem:
    case NewGroup:
    case NewService:
        break;
    }
}

ModelItem::ModelItem(const QString &nm, int id, const QByteArray &initdata, const QByteArray &userData, DiagnoseWindow *window):
    m_window(window),Name(nm),kind(ServiceItem),isExpand(false),
    serviceId(id),isFunctionalRequest(false),
    userDefineData(userData),isEnable(true),state(STOPPED)
{
    if(initdata.isEmpty()){
        switch(id)
        {
        case 0x10:
            serviceData=QByteArrayLiteral("\x01");
            break;
        case 0x11:
        case 0x2a:
            serviceData=QByteArrayLiteral("\x01");
            break;
        case 0x27:
            serviceData=QByteArrayLiteral("\x01");
            break;
        case 0x28:
            serviceData=QByteArrayLiteral("\x00");
            userDefineData=QByteArrayLiteral("\x00");
            break;
        case 0x2e:
        case 0x2f:
            serviceData=QByteArrayLiteral("\x00\x00");
            break;
        case 0x34:
        case 0x24:
        case 0x35:
        case 0x36:
        case 0x37:
        case 0x83:
        case 0x84:
        case 0x86:
        case 0x87:
            userDefineData=QByteArrayLiteral("\x00\x00");
            break;
        case 0x3e:
        case 0x85:
        case 0x19:  
            serviceData=QByteArrayLiteral("\x00");
            break;
        case 0x14:
            serviceData=QByteArrayLiteral("\x00\x00\x00");
            useDataKind=2;
            break;       
        case 0x22:
        case 0x3d: 
            serviceData=QByteArrayLiteral("");
            break;
        case 0xFF: //此4个可能不需要发id，只发用户数据
            serviceData=QByteArrayLiteral("");
            useServiceId=false;
            break;
        case 0xFB:
        case 0xFC:
        case 0xFD://此4个可能不需要发id，只发用户数据
            serviceData=QByteArrayLiteral("");
            useServiceId=false;
            break;
        case 0x23:
            serviceData=QByteArrayLiteral("\x11\x00\x00");
            break;
        case 0x2c:
            serviceData=QByteArrayLiteral("\x01\xF2\x00");
            break;
        case 0x31:
            serviceData=QByteArrayLiteral("\x00\x00\x00");
            break;
        case 0xfe: //delay ,serviceData 转化成整形量
            serviceData="100";
            break;
        }
    }else
        serviceData= initdata;
}

ModelItem::~ModelItem()
{
    qDeleteAll(child);
}

void ModelItem::startDiagnose(int protocol, const QString &namestr,int option/*其他选项*/)
{
    qDebug() << "service if : " << serviceId;
    if(kind!=ModelItem::ServiceItem)
        return;
    if(serviceId==0xfe)
    {
        QThread::msleep(serviceData.toInt());
        return;
    }
    QByteArray name=namestr.toLatin1();



    switch(protocol)
    {
    case 0:
    {
        wbSetDoCanIds(name.data(),internalRequestId,intermalResponseId);
        QByteArray data=getTxData();
        int ret=wbSendDoCanData(name.data(),(wb_uint8_t*)data.data(),data.size(),option);
        QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
        QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QByteArray&,data),
                                  Q_ARG(bool,false),
                                  Q_ARG(int,ret));
        if(noResponse)
            return ;
        QThread::msleep(100);
        wb_uint8_t response[4096];
        wb_uint16_t sz=sizeof(response);
        ret=wbRecvDoCanData(name.data(),response,&sz,1000);
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QByteArray&,QByteArray((char*)response,sz)),
                                  Q_ARG(bool,true),
                                  Q_ARG(int,ret));
        return ;

    }
    break;
    case 1:
    {
        QByteArray data=getTxData();
        int ret=wbSendDoLinData(name.data(),(wb_uint8_t*)data.data(),data.size());
        QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
        QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QByteArray&,data),
                                  Q_ARG(bool,false),
                                  Q_ARG(int,ret));
        if(noResponse)
            return;
        QThread::msleep(option);
        wbSendDoLinData(name.data(),nullptr,0);
        wb_uint8_t id ,nad;
        wb_uint8_t response[4096];
        wb_uint16_t respSz=sizeof(response);
        ret=wbRecvDoLinData(name.data(),&id,&nad,response,&respSz,3000);
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        QMetaObject::invokeMethod(m_window,"showDiagnoseData",
                                  Q_ARG(const QString&,time),
                                  Q_ARG(const QByteArray&,QByteArray((char*)response,respSz)),
                                  Q_ARG(bool,true),
                                  Q_ARG(int,ret));
        return ;
    }
    break;
    case 2: //DOIP
    {

        return ;
    }
    }
    return;
}

QByteArray ModelItem::getTxData() const
{
    QByteArray ret;
    if(useServiceId)
        ret.append(serviceId);
    switch(serviceId)
    {
    case 0x2f:
        ret.append(serviceData);
        if(otherBool1)
        {
            ret.append(comboxIndex);
            if(comboxIndex==3)
                ret.append(userDefineData2);
            if(otherBool2)
                ret.append(userDefineData);
        }

        break;
    default:
        switch (useDataKind) {
        case 0:
            ret.append(serviceData).append(userDefineData);
            break;
        case 1:
            ret.append(userDefineData);

            break;
        case 2:
            ret.append(serviceData);
            break;
        default:
            break;
        }

        break;
    }
    return ret;
}


