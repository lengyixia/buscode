#include "icommunication.h"
#include "ienginecommprotocol.h"
#include "Debus_Types.h"
#include "GlobalDefine.h"

#include <iostream>
#include "factoryglobal.h"
#include <ctime>
#if defined(__WIN32__)
#include <shlobj.h>
#elif defined(__linux__)

#endif
#include "log.h"
#define OneTimeSendCount 20
PROTOCOL_T getLineNumFromProtocolType(DeBusProtocol pType)
{
    switch (pType) {
    case Proto_CAN:
    case Proto_ISO15765:
        return BusCAN;
        break;
    case Proto_LIN:
    case Proto_DOLIN:
        return BusLIN;
        break;
    case Proto_FLEXRAY:
        return BusFLEXRAY;
        break;
    case Proto_ETHERNET:
        return BusETHERNET;
        break;
    default:
        return BusOTHER;
        break;
    }
}

namespace DeBusDevice {
std::shared_ptr<ICommunication> CommInstance=nullptr;


void ICommunication::dealRecievedData(uByteArray &buffer, int start, int dataLen, uByteArray &left)
{
    std::vector<SMessage> msgArr;
    IengineCommProtocol::unpackDataFromEngine(buffer,start,dataLen,msgArr,left);
    for(auto& arr:msgArr)
    {
        if(arr->size()<2)
            continue;
        Function funct=Function(arr->at(0));
        switch (funct) {
        case OnlyToIengine:
        {
            IEngFunction ifunc=IEngFunction(arr->at(1));
            switch (ifunc) {
            case RequestPort:
            {
                arr->erase(arr->begin(),arr->begin()+2);
                std::string str((char*)arr->data(),arr->size());
                std::vector<std::string> list;
                PortInfoMap mPortmap;
                Stringsplit(str,"**!!##**",list);
                for(size_t i=0;i<list.size();i++)
                {
                    PPortCommInfo newDev(new PortCommInfo);
                    std::vector<std::string> devinfo;
                    Stringsplit(list[i],":",devinfo);
                    if(devinfo.size()<2)
                        continue;
                    std::vector<std::string> dvf;
                    Stringsplit(devinfo.at(0),"=",dvf);
                    if(dvf.size()<2)
                        continue;
                    newDev->devName=dvf.at(0);
                    newDev->devKey=dvf.at(1);

                    std::vector<std::string> portlist;
                    Stringsplit(devinfo[1],";",portlist);
                    for(auto& p:portlist)
                    {
                        std::vector<std::string> pinfo;
                        Stringsplit(p,"=",pinfo);
                        if(pinfo.size()<2)
                            continue;
                        DeBusProtocol protocol=Proto_UNKNOWN;
                        if(pinfo.at(0)=="can")
                           protocol= Proto_CAN;
                        else if(pinfo.at(0)=="lin")
                           protocol= Proto_LIN;
                        else if(pinfo.at(0)=="flexray")
                            protocol=Proto_FLEXRAY;
                        else if(pinfo.at(0)=="ethernet"){
                            protocol= Proto_ETHERNET;
                        }
                        else if(pinfo.at(0)=="iocontroller"){
                            protocol= Proto_IOControl;
                        }
                        std::vector<std::string> plist;
                        Stringsplit(pinfo[1],",",plist);
                        for(auto& pp:plist)
                        {
                            std::vector<std::string> portIndex;
                            Stringsplit(pp,"@",portIndex);
                            if(portIndex.size()<2)
                            {
                                continue;
                            }
                            PortOption newPort(new TagPortInfo);
                            newPort->index=atoi(portIndex.at(1).c_str());
                            newPort->protocol=protocol;
                            newPort->portCommPara=newDev;
                            mPortmap.emplace(std::make_pair(portIndex.at(0),newPort));

                        }
                    }
                }

                {
                    std::unique_lock<std::shared_mutex> lock(portMapMutex);
                    m_PortMap.swap(mPortmap);
                }
                Usermanager->updatePortsInfo();
                std::string portString;
                for(auto& p:m_PortMap)
                {
                    if(!portString.empty())
                        portString.push_back(',');
                    portString.append(p.first);
                }
                if(portCallback)
                {
                    portCallback(portString.c_str());
                }
                isPortRequest=true;
                getPortInfoCv.notify_all();
            }

                break;
            case RequestDevice:
            {
                arr->erase(arr->begin(),arr->begin()+2);
                std::string str((char*)arr->data(),arr->size());
                std::vector<std::string> list;
                std::string devs;
                Stringsplit(str,"**!!##**",list);
                DMap nameList;
                for(auto &dev:list)
                {
                    if(dev.empty())
                        continue;
                  std::vector<std::string> devIfo;
                  Stringsplit(dev,"$#$",devIfo);
                  if(devIfo.size()<2)
                      continue;
                  std::vector<std::string> paraList;
                  Stringsplit(devIfo.at(1),",",paraList);
                  if(paraList.size()<5)
                      continue;
                  DevInfo info;
                  info.commType=atoi(paraList.at(1).c_str());
                  info.devKey=paraList.at(0)+paraList.at(1);
                  info.fmversion=paraList.at(2);
                  info.funciton=std::stoi(paraList[3]);
                  info.tp=TagDeviceType(std::stoi(paraList[4]));
                  nameList[devIfo[0]]=info;

                  if(!devs.empty())
                        devs.append(",");
                  devs.append(devIfo[0]);
                }
                m_deviceList.swap(nameList);

                getDeviceInfoCv.notify_all();
                if(devCallBack)
                {
                    devCallBack(devs.c_str());
                }
            }
                break;
            case SomeIpData:
            {
                if(ethDataCallBack)
                {
                arr->erase(arr->begin(),arr->begin()+2);
                EthRawDataFromSomeip* ethRaw=reinterpret_cast<EthRawDataFromSomeip*>(arr->data());
                assert(arr->size()==sizeof(EthRawDataFromSomeip)+ethRaw->dataLeng);
                PEthRawDataFromSomeIp ptr(EthRawDataFromSomeip::create(ethRaw->dataLeng));
                memcpy(ptr.get(),arr->data(),arr->size());
                ethDataCallBack(std::move(ptr));
                }
            }

                break;
            default:
                break;
            }
        }
        break;
        case ToDevice:
        case ToPort:
        {
          Usermanager->messageFromDev(arr);
        }
            break;
        default:
            break;
        }
    }
}

void ICommunication::startReAddNowPort()
{
    for(auto& li:portListended)
    {
        TxDataArray data(new uByteArray);
        makeIengineFuncData(AddListenPort,data,li.first);
        addDataToTxList(data);
    }
}

void ICommunication::makeIengineFuncData(IEngFunction func,TxDataArray &dest, const std::string &name)
{
    dest->emplace_back(OnlyToIengine);
    dest->emplace_back(func);
    if(!name.empty())
        dest->insert(dest->end(),name.begin(),name.end());
}

int ICommunication::getAllPorts(DeBusProtocol type, std::list<std::string> &list)
{
    while(getConnectState()==IEngineConnect::ConnectNotStart)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    if(getConnectState()==IEngineConnect::ConnectFail)
    {
        return DRIVER_CONNECT_FAIL;
    }
    getAllDevices();
    TxDataArray txarr(new uByteArray());
    makeIengineFuncData(RequestPort,txarr);
    addDataToTxList(txarr);
    std::unique_lock<std::mutex> lock(getInfoMutex);
    auto cvret=getPortInfoCv.wait_for(lock,std::chrono::milliseconds(3000));
    if(cvret==std::cv_status::timeout)
        SPDLOG_DEBUG("getPortInfoCv ret:{}","TimeOut");
    std::shared_lock<std::shared_mutex> mlock(portMapMutex);
    if(type==Proto_UNKNOWN)
    {
        for(auto& pp:m_PortMap)
            list.push_back(pp.first);
        return list.empty()?NO_PORT_FOUND:SUCCESS;
    }
    else
    {
        for(auto iter=m_PortMap.begin();iter!=m_PortMap.end();iter++)
        {
            if(iter->second->protocol==type)
                list.push_back(iter->first);
        }
        return list.empty()?NO_PORT_FOUND:SUCCESS;
    }
}

int ICommunication::getAllPorts()
{
    while(getConnectState()==IEngineConnect::ConnectNotStart)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    if(getConnectState()==IEngineConnect::ConnectFail)
    {
        return DRIVER_CONNECT_FAIL;
    }
    getAllDevices();
    TxDataArray txarr(new uByteArray());
    makeIengineFuncData(RequestPort,txarr);
    addDataToTxList(txarr);
    std::unique_lock<std::mutex> lock(getInfoMutex);
    auto cvret=getPortInfoCv.wait_for(lock,std::chrono::milliseconds(3000));
    if(cvret==std::cv_status::timeout)
        SPDLOG_DEBUG("getPortInfoCv ret:{}","TimeOut");
    std::shared_lock<std::shared_mutex> mlock(portMapMutex);
    return SUCCESS;
}

int ICommunication::getAllDevices(std::list<std::string> &list)
{
    while(getConnectState()==IEngineConnect::ConnectNotStart)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    if(getConnectState()==IEngineConnect::ConnectFail)
    {
        return DRIVER_CONNECT_FAIL;
    }
    getAllDevices();
    std::unique_lock<std::mutex> lock(getInfoMutex);
    getDeviceInfoCv.wait_for(lock,std::chrono::milliseconds(1000));
    if(m_deviceList.empty())
        return NO_DEVICE_FOUND;
    for(auto& dev:m_deviceList)
    {
        list.push_back(dev.first);
    }
    return SUCCESS;
}

string ICommunication::getDevFirmware(const string &name)
{
    if(m_deviceList.find(name)==m_deviceList.end())
        return "";
    return m_deviceList[name].fmversion;
}

string ICommunication::getDeviceKey(const string &name)
{
    if(m_deviceList.find(name)==m_deviceList.end())
        return "";
    return m_deviceList[name].devKey;
}

int ICommunication::getDevFunction(const string &name)
{
    if(m_deviceList.find(name)==m_deviceList.end())
        return 0;
    return m_deviceList[name].funciton;
}


void ICommunication::getAllDevices()
{
    TxDataArray txarr(new uByteArray());
    makeIengineFuncData(RequestDevice,txarr);
    addDataToTxList(txarr);
}

int ICommunication::addDataToTxList(TxDataArray data)
{
    if(m_EngConnect->getConnectState()!=IEngineConnect::ConnectSuccess)
        return DRIVER_CONNECT_FAIL;
    moodycamel::ProducerToken ptok(dataToTxDev);
    dataToTxDev.enqueue(ptok,data);
    needSend.store(true,std::memory_order_acq_rel);
    writeCv.notify_all();
    return SUCCESS;
}

bool ICommunication::checkDeviceConnect(const string &devname)
{
    return m_deviceList.find(devname)!=m_deviceList.end();
}

TagDeviceType ICommunication::getDeviceType(const string &devname)
{
    return m_deviceList[devname].tp;
}

int ICommunication::getPortOption(const std::string &name, PortOption & option)
{
    auto state=m_EngConnect->getConnectState();
    if(state!=IEngineConnect::ConnectSuccess)
        return DRIVER_CONNECT_FAIL;
    std::shared_lock<std::shared_mutex> mlock(portMapMutex);
    auto iter=m_PortMap.find(name);
    if(iter!=m_PortMap.end())
    {
        option= iter->second;
        return SUCCESS;
    }
    return NO_PORT_FOUND;
}

DeBusProtocol ICommunication::getPortProtocol(const std::string &name)
{
    std::shared_lock<std::shared_mutex> mlock(portMapMutex);
    auto iter=m_PortMap.find(name);
    if(iter==m_PortMap.end())
        return Proto_UNKNOWN;
    return iter->second->protocol;
}

bool ICommunication::isPortNameValid(const std::string &portname) const
{
    std::shared_lock<std::shared_mutex> mlock(portMapMutex);
    return m_PortMap.find(portname)!=m_PortMap.end();
}

int ICommunication::getConnectPortState(c_uint16_t &port, bool & state) const
{
    auto ret= m_EngConnect->getPortAndState();
    port=ret.first;
    state=ret.second;
    return SUCCESS;
}

int ICommunication::setPortInfoChangedCallback(PortInfoCallbackObj callback)
{
    portCallback=callback;
    std::string portString;
    std::shared_lock<std::shared_mutex> mlock(portMapMutex);

    if(callback)
    {
        for(auto& p:m_PortMap)
        {
            if(!portString.empty())
                portString.push_back(',');
            portString.append(p.first);

        }
        portCallback(portString.c_str());
    }

    return SUCCESS;
}

int ICommunication::clearPortInfoChangedCallback()
{
    portCallback=nullptr;
    return SUCCESS;
}

int ICommunication::setDevInfoChangedCallback(PortInfoCallbackObj callback)
{
    devCallBack=callback;
    return SUCCESS;
}

int ICommunication::clearDevInfoChangedCallback()
{
    devCallBack=nullptr;
    return SUCCESS;
}

void ICommunication::doSomethingWhendFirstConn()
{
    std::unique_lock<std::mutex> lock(initMutex);
    if(!SendEnable) //在非堵塞线程中已经执行了软件关闭动作了
        return;
    m_EngConnect->startRead();
    startSend();
}

int ICommunication::setCommStateCallBack(CommStateCallBackObj callback)
{
    commStateCallBack=callback;
    return SUCCESS;
}

int ICommunication::clearCommStateCallBack()
{
    commStateCallBack=nullptr;
    return SUCCESS;
}

void ICommunication::noticefyCommStateChange(bool b)
{
    if(commStateCallBack)
        commStateCallBack(b);
}

void ICommunication::getDevChnInfo(const std::string &devName, std::vector<ChannelInfo> &info)
{
    for(auto& port:m_PortMap)
    {
        if(port.second->portCommPara->devName==devName)
        {
            ChannelInfo minfo;
            minfo.index=port.second->index;
            minfo.protocol=getBusFromProtocol(port.second->protocol);
            strncpy(minfo.name,port.first.c_str(),MAX_PORTNAME_LEN);
            info.emplace_back(minfo);
        }
    }
}

int ICommunication::setiEngineDeviceHighSpeedEnable(const string &devName, bool b)
{
    TxDataArray txarr(new uByteArray());
    makeIengineFuncData(b?EnableHighSpeedMode:DisableHighSpeedMode,txarr,devName);
    return addDataToTxList(txarr);
}

void ICommunication::setEthRawDataCallback(EthRawDataFromSomeipCallbackObj cb)
{
    ethDataCallBack=cb;
}


ICommunication::ICommunication(UserManager * mna):dataToTxDev(1000),m_usermanager(mna)
{
    dataToTx.resize(OneTimeSendCount);
    m_EngConnect=new IEngineConnect(this);    
}

int ICommunication::sendDataToIengine(const TxDataArray &data)
{
    uByteArray arr;
    arr.reserve(1024);
    IengineCommProtocol::packDataToEngine(*data,arr);

    int ret=m_EngConnect->writeData(arr);
    //需不需要处理写长度和实际写长度不符的情况？
    return SUCCESS;
}

int ICommunication::sendDataToIengine(const std::vector<TxDataArray> &data, int count)
{
    uByteArray arr;
    arr.reserve(1024);
    for(int i=0;i<count;i++)
        {
            IengineCommProtocol::packDataToEngine(*(data[i]),arr);
        }
    int ret=m_EngConnect->writeData(arr);
    //需不需要处理写长度和实际写长度不符的情况？
    return SUCCESS;
}

ICommunication::~ICommunication()
{
    m_usermanager=nullptr;
    delete m_EngConnect;
    m_EngConnect=nullptr;
    m_PortMap.clear();
    m_deviceList.clear();
    dataToTx.clear();
}

void ICommunication::closeIengineComm()
{
    std::unique_lock<std::mutex> lock(initMutex);
    /// @date: 2025.04.24 change by mahg
    /// @brief:在此处加锁保护SendEnable，在send线程中不使用 waitfor，改为wait 提高效率
    {
        std::unique_lock<mutex> lock(writeMutex);
        SendEnable=false;
    }

    needSend.store(true,std::memory_order_acq_rel);
    writeCv.notify_all();
    if(sendthread.joinable()) //停止发送线程
      sendthread.join();
    //把发送缓冲区数据都发送出去
    TxDataArray data;
    moodycamel::ConsumerToken ctok(dataToTxDev);
    while(dataToTxDev.try_dequeue(ctok,data))
    {
      sendDataToIengine(data);
    }
    m_EngConnect->stopRead();
}

void ICommunication::init()
{
    //do nothing
}

void ICommunication::SendData()
{
    moodycamel::ConsumerToken ctok(dataToTxDev);
    for(;;)
    {

        if((dequeNum=dataToTxDev.try_dequeue_bulk(ctok,dataToTx.begin(),OneTimeSendCount))>0)
        {
            sendDataToIengine(dataToTx,dequeNum);
            continue;
        }
        std::unique_lock<std::mutex> lock(writeMutex);
        if(!SendEnable)
        {
            break;
        }
        writeCv.wait(lock,[this](){return needSend.load(std::memory_order_acq_rel);});
        needSend.store(false,std::memory_order_relaxed);
    }
}

void ICommunication::startSend()
{
    sendthread=std::thread(&ICommunication::SendData,this);
}

void ICommunication::addListenPort(const std::string &name)
{
    std::unique_lock<std::mutex> lock(portListenMutex);
    if(portListended.find(name)!=portListended.end())
    {
        portListended[name]++; //已经有句柄收听此端口，次数+1
    }
    else
    {
        portListended[name]=1;
        TxDataArray txarr(new uByteArray());
        makeIengineFuncData(AddListenPort,txarr,name);
        addDataToTxList(txarr);
    }
    return;
}

void ICommunication::removeListenPort(const std::string &name)
{   
   std::unique_lock<std::mutex> lock(portListenMutex);
   if(portListended.find(name)!=portListended.end())
   {
       if(--portListended[name]==0)
       {
           TxDataArray txarr(new uByteArray());
           makeIengineFuncData(RmListenPort,txarr,name);
           addDataToTxList(txarr);
           portListended.erase(name);
       }
   }
   return;
}

}
