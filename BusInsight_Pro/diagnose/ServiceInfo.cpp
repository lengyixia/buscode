#include "ServiceInfo.h"
#include "QThread"

ModelItem::ModelItem(const QString &nm, ItemKind kd,ModelItem* parent):Name(nm),kind(kd),isEnable(false),m_parent(parent)
{
    switch(kd) {
    case RootItem:
    {
        auto chd=new ModelItem("ServiceGroup1",ModelItem::ServiceGroup,this);
        this->child<<chd;
        chd=new ModelItem("New ServiceGroup",ModelItem::NewGroup,this);
        this->child<<chd;
    }
    break;
    case ServiceGroup:
    {
        auto chd=new ModelItem("New Service",ModelItem::NewService,this);
        this->child<<chd;
    }
    break;
    case ServiceItem:
    case NewGroup:
    case NewService:
        break;
    }
}

ModelItem::ModelItem(const QString &nm, int id, const QByteArray &initdata, const QByteArray &userData):Name(nm),kind(ServiceItem),
    serviceId(id),isFunctionalRequest(false),userDefineData(userData),isEnable(true),state(STOPPED)
{
    if(initdata.isEmpty()){
        switch(id)
        {
        case 0x10:
            serviceData=QByteArrayLiteral("\x01");
            break;
        case 0x11:
        case 0x2a:
            serviceData=QByteArrayLiteral("\x00");
            break;
        case 0x27:
            serviceData=QByteArrayLiteral("\x01");
            break;
        case 0x28:
        case 0x24:
        case 0x2e:
        case 0x2f:
            serviceData=QByteArrayLiteral("\x00\x00");
            break;
        case 0x34:
            userDefineData=QByteArrayLiteral("\x00\x00");
            break;
        case 0x3e:
        case 0x85:
        case 0x19:  
            serviceData=QByteArrayLiteral("\x00");
            break;
        case 0x83:
        case 0x84:
        case 0x86:
        case 0x87:
        case 0x22:
        case 0x3d:
        case 0x14:
        case 0x35:
        case 0x37:
        case 0x36:
            serviceData=QByteArrayLiteral("");
            break;
        case 0xFB:
        case 0xFC:
        case 0xFD:
        case 0xFF: //此4个可能不需要发id，只发用户数据
            serviceData=QByteArrayLiteral("");
            break;
        case 0x23:
            serviceData=QByteArrayLiteral("\x11\x00\x00");
            break;
        case 0x2c:
            serviceData=QByteArrayLiteral("\x01\x00\x00");
            break;
        case 0x31:
            serviceData=QByteArrayLiteral("\x00");
            userDefineData=QByteArrayLiteral("\x00\x00");
            break;
        case 0xfe: //delay ,serviceData 当成整形量使用
            userDefineData=QByteArrayLiteral("\x00\x00\x00\x00");
            break;
        }
    }else
        serviceData= initdata;
}

ModelItem::~ModelItem()
{
    qDeleteAll(child);
}

QByteArray ModelItem::getTxData() const
{
    QByteArray ret;
    if(!isEnable)
        return ret;
    switch (serviceId) {
    case 0xfe:{
        QThread::msleep(serviceData.toInt());
    }
        break;
    case 0xFB:
    case 0xFC:
    case 0xFD:
    case 0xFF: //此4个可能不需要发id，只发用户数据
    {
        ret.append(serviceData).append(userDefineData);
    }
    break;
    default:
    {
        ret.append(serviceId).append(serviceData).append(userDefineData);
    }
        break;
    }
    return ret;
}

QByteArray ModelItem::getDisplayData() const
{
    QByteArray ret;
    if(!isEnable)
        return ret;
    switch (serviceId) {
    case 0xfe:{
        ret.append(serviceData);
    }
    break;
    case 0xFB:
    case 0xFC:
    case 0xFD:
    case 0xFF: //此4个可能不需要发id，只发用户数据
    {
        ret.append(serviceData).append(userDefineData);
    }
    break;
    default:
    {
        ret.append(serviceId).append(serviceData).append(userDefineData);
    }
    break;
    }
    return ret;
}
