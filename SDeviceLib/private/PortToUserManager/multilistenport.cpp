#include "multilistenport.h"
#include "global/factoryglobal.h"
#include "icommunication.h"
MultiListenPort::MultiListenPort(c_uint16_t maxBuffer):PortBasic(maxBuffer,true)
{

}

MultiListenPort::~MultiListenPort()
{
    for(auto& port : portListenList)
        CommInstance->removeListenPort(port);
}

void MultiListenPort::clearRxBuffer()
{
    std::vector<PPortNameData> throwaway;
    throwaway.resize(1000);
    while(DeviceRawData.try_dequeue_bulk(throwaway.begin(),1000)!=0);
}

void MultiListenPort::addListenPort(const std::string &str)
{
    portListenList.emplace_back(str);
    CommInstance->addListenPort(str);
}

void MultiListenPort::removeListenPort(const std::string &str)
{
    auto iter=std::find(portListenList.begin(),portListenList.end(),str);
    if(iter!=portListenList.end())
    {
        portListenList.erase(iter);
        CommInstance->removeListenPort(str);
    }
}

bool MultiListenPort::ifMessageMatchFilter(const SPData &data)
{
    std::unique_lock<std::mutex> lock(filterMutex);
    auto filter=msgFilterMap[(SDeviceProtocol)data->at(0)];
    if(!filter)
        return true;
    bool istx=data->at(1)&0x40;
    switch (filter->directionFilter) {
    case OnlyRx:
        if(istx)
            return false;
        break;
    case OnlyTx:
        if(!istx)
            return false;
        break;
    default:
        break;
    }

   //当为CAN协议时区分CAN和CANFD
    if(data->at(0)==SDeviceProtocol_T::Proto_CAN)
    {
        switch(filter->protocol)
        {
        case 1:
            if(data->at(2)&0x80) //canfd
                return false;
            break;
        case 2:
            if((data->at(2)&0x80)==0) //can
                return false;
            break;
        default:;
        }
    }

    c_uint32_t id;
    memcpy(&id,data->data()+3,sizeof(MessageID));
    id=changeEndian(id);
    switch (filter->filterType) {
    case NoIdFilter:
        return true;
    case IdSegment:
        if(filter->filterMode==0)
            return (id>=filter->idList[0])&&(id<=filter->idList[1]);
        else
            return !((id>=filter->idList[0])&&(id<=filter->idList[1]));
        break;
    case IdFilterType::IdMask:
    {
        uint32_t fil=  (filter->idList[0])&filter->idList[1];
        uint32_t recf=id&filter->idList[1];
        if(filter->filterMode==0)
            return fil==recf;
        else
            return fil!=recf;
    }
    break;
    case IdFilterType::IdList: //按用户定义列表过滤
    {
        if(filter->filterMode==0)
            return contains(filter->idList,id);
        else
            return !contains(filter->idList,id);

        break;
    }
    default:
        break;
    }
    return false;
}

bool MultiListenPort::ifPortListened(const std::string &str)
{
    return m_enablePolling&&contains(portListenList,str);
}
