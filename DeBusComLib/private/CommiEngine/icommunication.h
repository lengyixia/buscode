#ifndef ICOMMUNICATION_H
#define ICOMMUNICATION_H

#include "ienginecomm.h"
#include "Debus_Types.h"
#include "concurrentqueue.h"
#include <list>
#include <condition_variable>
#include <mutex>
#include <map>
#include "GlobalDefine.h"
#include "Debus_Common_CPP.h"
#include <shared_mutex>
#include <atomic>


using namespace std;
namespace DeBusDevice {

typedef map<string,DevInfo> DMap;

class UserManager;
//与iengine通信创建和协议解析
class ICommunication
{
public:
    enum IEngFunction{
        RequestPort = 0,
        RequestDevice ,
        AddListenPort,
        RmListenPort,
        EnableHighSpeedMode,
        DisableHighSpeedMode,
        SetWorkMode,  //指明连接方的功能： 0：Wizbus,1:Someip
        SomeIpData,  //传输的是SomeIp数据
    };
    ICommunication(UserManager*);
    ~ICommunication();
   //处理iEngine（下位机）上传上来的数据
    void closeIengineComm();
    void init();
    void addListenPort(const std::string& name);
    void removeListenPort(const std::string& name);
    IEngineConnect::ConnectState getConnectState()const{return m_EngConnect->getConnectState();}
    int getAllPorts(DeBusProtocol type,std::list<std::string>& list);
    int getAllPorts();
    int getAllDevices(std::list<std::string>& list);
    std::string getDevFirmware(const std::string& name);
    std::string getDeviceKey(const std::string& name);
    int getDevFunction(const std::string& name);
    int addDataToTxList(TxDataArray data);
    bool checkDeviceConnect(const string& devname);
    TagDeviceType getDeviceType(const string& devname);
    /// @date: 2026.02.12 change by mahg
    /// @brief:从返回bool改成返回int，判断是否连接iengine，解决iengine从打开到关闭，也能获取端口信息的问题
    int getPortOption(const std::string& name,PortOption&);
    DeBusProtocol getPortProtocol(const std::string& name);
    bool isPortNameValid(const std::string & portname)const;
    int getConnectPortState(c_uint16_t& port,bool&)const;
    int setPortInfoChangedCallback(PortInfoCallbackObj callback);
    int clearPortInfoChangedCallback();
    int setDevInfoChangedCallback(PortInfoCallbackObj callback);
    int clearDevInfoChangedCallback();
    void doSomethingWhendFirstConn();
    int setCommStateCallBack(CommStateCallBackObj callback);
    int clearCommStateCallBack();
    void noticefyCommStateChange(bool b);

    void getDevChnInfo(const std::string& devName,std::vector<ChannelInfo>& info);
    int setiEngineDeviceHighSpeedEnable(const std::string& devName,bool b);
    void setEthRawDataCallback(EthRawDataFromSomeipCallbackObj cb);
    bool getIsPortHasRequested()const{return isPortRequest;}
private:
    IEngineConnect* m_EngConnect=nullptr;
    PortInfoMap m_PortMap;

    DMap m_deviceList;
    moodycamel::ConcurrentQueue<TxDataArray> dataToTxDev;
    mutable std::shared_mutex portMapMutex;
    //发送数据到 iengine,参数分别为 操作名字，数据,是否只发送给 iengine
    int sendDataToIengine(const TxDataArray &data);
    int sendDataToIengine(const std::vector<TxDataArray> &data,int count);
    /// @date: 2025.04.23 change by mahg
    /// @brief:在关闭的时候有时候发送线程关不掉，改为原子变量
    bool SendEnable=true;
    void SendData();
    void startSend();
    std::thread sendthread;
    void dealRecievedData(uByteArray& data,int start,int dataLen,uByteArray& left);
    //当iengine重启，sdk的应用程序每重启时，连接上iengine后通知iengine当前监听的端口
    void startReAddNowPort();
    void getAllDevices();
    friend class IEngineConnect;

    std::mutex getInfoMutex;
    std::condition_variable getPortInfoCv;
    std::condition_variable getDeviceInfoCv;
    std::condition_variable writeCv;
    std::mutex writeMutex;

    PortInfoCallbackObj portCallback=nullptr;
    DevInfoCallBackObj devCallBack=nullptr;

    CommStateCallBackObj commStateCallBack=nullptr;
    std::vector<TxDataArray> dataToTx;
    int dequeNum=0;
    UserManager* m_usermanager;
    void makeIengineFuncData(IEngFunction, TxDataArray& dest, const std::string& name="");

    std::map<std::string /*端口名*/,int/*打开的次数*/> portListended;
    std::mutex portListenMutex;
    std::mutex initMutex;
    EthRawDataFromSomeipCallbackObj ethDataCallBack=nullptr;
    /// @date: 2025.08.01 change by mahg
    /// @brief:有时数据添加到队列里notifyall，但是发送线程已经执行到wait前，导致刚添加的数据不会立即发送
    std::atomic<bool> needSend=false;
    bool isPortRequest=false;
};
extern std::shared_ptr<ICommunication> CommInstance;
}
#endif // COMMUNICATION_H
