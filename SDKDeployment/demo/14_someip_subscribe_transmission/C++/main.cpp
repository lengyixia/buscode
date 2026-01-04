#include "Debus_Someip.h"
#include <iostream>
#include <sstream>
#include <string>
#include <thread>
#include <atomic>
#include <list>
#include <chrono>

/*
 * Demo功能：
@.演示SDeviceSomeipLib库实现订阅、调用方法、提供服务和修改field等
@.初始化库，设置IP和端口
@.统一注册回调函数
@.加载数据库和读取服务名称
@.订阅服务和调用方法
@.提供服务和发送notifier
@.停止功能并退出库

运行条件：
@.另一台PC与运行demo的PC直连，且运行着可供demo订阅和可订阅demo的SOME/IP节点（可用鼎煜汽车总线分析工具模拟）
@.有名称为CAN1和CAN2的两个通道，且可互相通信
@.编译条件：C++11及以上
*/

using namespace std;
vector<string> g_providedServiceInstanceNames;
vector<string> g_requiredServiceInstanceNames;
vector<string> g_serviceInterfaceNames;

/**
 * @brief splitStr：input按separateChar拆成多个子字符串放到splistResult里
 * @param input：被拆字符串
 * @param splistResult：拆分得到的子字符串
 * @param separateChar：分界标记字符
 */
void splitStr(const string& input,vector<string> &splistResult,const char separateChar=';')
{
    list<string> result;
    stringstream ss(input);
    string token;
    while (getline(ss, token, separateChar))
    {
        result.push_back(token);
    }
    vector<string> tmp(result.cbegin(),result.cend());
    splistResult.swap(tmp);
}


/**
 * @brief changeElementValue：修改某个field里某个属性的值，先获取原来的值再修改新值
 * @param client1Handle：代表某个client
 * @param elementPath：属性的路径，格式：servicename.fieldname.subelementname.subelementname...
 * @param fieldValue：field值
 * @return ：0=成功，其他=失败
 */
int changeElementValue(ARXMLHANDLE &client1Handle,const string &elementPath,FieldValue &fieldValue)
{
    ElementValue elementValue;
    auto ret{getElementValueFromRaw(client1Handle,elementPath.c_str(),&fieldValue,&elementValue)};//获取原来值
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"getElementValueFromRaw:"<<ret<<endl;
        return ret;
    }
    cout<<"field element-->name:"<<elementPath<<" value:"<<elementValue.value()<<endl;

    elementValue.setValue(1);//设置新值
    ret=setElementValueToRaw(client1Handle,elementPath.c_str(),fieldValue.value,fieldValue.len,elementValue);//更新field值
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"setElementValueToRaw:"<<ret<<endl;
        return ret;
    }

    return SOMEIP_SUCCESS;
}


/**
 * @brief changeFieldValue：修改某个field里所有属性的值
 * @param client1Handle：客户端句柄
 * @param fieldPath：field路径
 * @param fieldValue：被修改field值
 * @return 0=成功，其他=失败
 */
int changeFieldValue(ARXMLHANDLE &client1Handle,const string& insName,const string &fieldPath,FieldValue &fieldValue)
{
    vector<ArElementInfo> cppValueInfoBuffer{100};//缓冲区
    c_uint32_t cppValueInfoCount{0};//实际获取到的属性个数
    //获取field里某个属性的信息
    auto ret{getElementInfoInField(client1Handle,insName.c_str(),fieldPath.c_str(),cppValueInfoBuffer.data(),cppValueInfoBuffer.size(),&cppValueInfoCount)};
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"getElementInfoInFieldPath:"<<ret<<endl;
        return ret;
    }

    //遍历所有属性
    for(auto begin{cppValueInfoBuffer.begin()};begin!=cppValueInfoBuffer.begin()+cppValueInfoCount;++begin)
    {
        if(begin->isLeafNode)
        {
            changeElementValue(client1Handle,string(begin->fullPath),fieldValue);
        }
    }
    return SOMEIP_SUCCESS;
}


/**
 * @brief initSomeIp：初始化库和指定IP和端口
 * @return ：0=成功，其他=失败
 */
int initSomeIp()
{
    const int clientId{0x10};
    //指定本机用于SOME/IP通信的以太网接口
    string netWorkInterface{"192.168.99.99"};
    //用于创建SOME/IP-SD的UDP端口
    int sdPort{30490};
    auto ret{libSomeIpInit(clientId,netWorkInterface.c_str(),sdPort)};//初始化库和设定client ID
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"libSomeIpInit:"<<ret<<endl;
        return ret;
    }

    int udpPort{33400};//用于订阅后数据传输的UDP端口
    //作为server端时，对于需要tcp传输的服务，用于建立tcp服务器的端口
    int tcpServerPort{32400};

    ret=libStartSomeIp(udpPort,tcpServerPort);//启动SOME/IP功能
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"libStartSomeIp:"<<ret<<endl;
        return ret;
    }

    return SOMEIP_SUCCESS;
}


/**
 * @brief subscriptionStateChangedCallback：接收订阅状态的回调函数
 * @param OffersState：提供的服务状态对象指针
 * @param OffersStateNumber：OffersState的个数
 * @param requiresState：请求状态对象指针
 * @param requiresNumber：请求状态个数
 */
void subscriptionStateChangedCallback(const SubscriptState* OffersState,
                                      int OffersStateNumber,
                                      const SubscriptState* requiresState,
                                      int requiresNumber)
{
    if(requiresNumber>0)
    {
        for(int i{0};i!=requiresNumber;++i)
        {
            const auto state{(requiresState+i)};
            cout<<"state->serviceId:"<<hex<<state->serviceId<<"  state->state:"<<state->state<<dec<<endl;
        }
    }
    if(OffersStateNumber>0)
    {
        for(int i{0};i!=OffersStateNumber;++i)
        {
            const auto state{(OffersState+i)};
            cout<<"OffersState->serviceId:"<<hex<<state->serviceId<<"  OffersState->state:"<<state->state<<dec<<endl;
        }
    }
}


/**
 * @brief readFieldValueCallback：接收field值的回调函数，比如method call的结果，field值被远程修改时
 * @param serviceId：服务ID
 * @param methodId：方法ID
 * @param value：field值
 * @param returnCode：调用方法时的返回码，比如0x03=被调用方返回没有该方法
 * @param fieldName：field名称，如果是方法调用的返回，为空字符串
 */
void readFieldValueCallback(ServiceId serviceId,MethodId methodId,const FieldValue* value,char returnCode,const char* fieldName)
{
    cout<<"serviceId:"<<(int)serviceId<<" methodId:"<<(int)methodId<<" fieldName:"<<string{fieldName}<<"returnCode:"<<returnCode<<" value.len:"<<value->len<<endl;
    cout<<"value:"<<hex;
    for(uint32_t i{0};i!=value->len;++i )
    {
        cout<<int(*(value->value+i))<<endl;
    }
    cout<<dec<<endl;
}


/**
 * @brief registerCallback：注册需要的回调函数
 * @return ：0=成功，其他=失败
 */
int registerCallback()
{
    auto ret{setSubscripteStateCallback(subscriptionStateChangedCallback)};//注册接收订阅状态信息的回调函数
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"setSubscripteStateCallback:"<<ret<<endl;
        return ret;
    }

    ret=setServiceFiledValueMethodCallRespCallBack(readFieldValueCallback);//注册接收field值的回调函数
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"setServiceFiledValueCallBack:"<<ret<<endl;
        return ret;
    }
    return SOMEIP_SUCCESS;
}


/**
 * @brief loadArxmlAndGetNames：加载arxml数据库并读取interface等名称
 * @param client1Handle：client句柄
 * @return ：0=成功，其他=失败
 */
int loadArxmlAndGetNames(ARXMLHANDLE &client1Handle)
{
    vector<char> dllPathBuffer(500,0);
    auto ret{getSomeipDllPath(dllPathBuffer.data(),dllPathBuffer.size())};
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"getSomeipDllPath:"<<ret<<endl;
        return ret;
    }

    string arxmlFilePath{string{dllPathBuffer.data()}+"\\..\\..\\..\\demodatabase\\demoSOMEIPARXML.arxml"};
    ret=creatArxmlParser(&client1Handle,arxmlFilePath.c_str());//解析arxml
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"creatArxmlParser:"<<ret<<endl;
        return ret;
    }

    vector<char> serviceInstanceNamesBuffer(5*1024*1024,0);//5M缓冲区
    //获取arxml里定义的提供的服务名称
    ret=getAllProvidedServiceInstanceNames(client1Handle,serviceInstanceNamesBuffer.data(),serviceInstanceNamesBuffer.size());
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"getAllProvidedServiceInstanceNames:"<<dec<<ret<<endl;
        return ret;
    }
    //处理获取到的名称并把保存到全局变量里
    splitStr(serviceInstanceNamesBuffer.data(),g_providedServiceInstanceNames,',');
    for(const auto &providedServiceInstanceName:g_providedServiceInstanceNames)
    {
        cout<<"instanceName:"<<providedServiceInstanceName<<endl;
    }

    //获取arxml里定义的需要订阅的服务名称
    ret=getAllRequiredServiceInstanceNames(client1Handle,serviceInstanceNamesBuffer.data(),serviceInstanceNamesBuffer.size());
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"getAllRequiredServiceInstanceNames:"<<ret<<endl;
        return ret;
    }
    splitStr(serviceInstanceNamesBuffer.data(),g_requiredServiceInstanceNames,',');
    for(const auto &requiredInstanceName:g_requiredServiceInstanceNames)
    {
        cout<<"requiredInstanceName:"<<requiredInstanceName<<endl;
    }

    return SOMEIP_SUCCESS;
}


/**
 * @brief printFieldValue：打印某个field值内容
 * @param fieldName：field名称
 * @param fieldValue：field值，被打印对象
 */
void printFieldValue(const string &fieldName,const FieldValue& fieldValue)
{
    cout<<"fieldName:"<<fieldName<<" Field Length:"<<(int)fieldValue.len<<" data:";
    for(uint32_t i{0};i!=fieldValue.len;++i)
    {
        cout<<hex<<(int)(*(fieldValue.value+i))<<endl;
    }
    cout<<dec<<endl;
}


/**
 * @brief readAndShowLastMethodCallInfo：读取打印上一个方法调用收到的调用结果field值
 * @param description：用户传入的用于描述field的字符串
 * @param serviceId：要读取的服务ID
 * @param methodId：方法ID
 * @return :0=成功，其他=失败
 */
int readAndShowLastMethodCallInfo(const string &description,const ServiceId &serviceId,const MethodId &methodId)
{
    FieldValue methodArgument;//调用方法时传入的参数
    FieldValue methodReturn;//方法调用输出值
    char returnCode{-1};//调用返回码，比如0x00=调用成功
    cout<<"description:"<<description<<" serviceId:"<<serviceId<<" methodId:"<<methodId<<endl;
    auto ret{readLastMethodCallInfo(serviceId,methodId,&methodArgument,&methodReturn,&returnCode)};//读取信息
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"readLastMethodCallInfo:"<<ret<<endl;
        return ret;
    }
    //打印读取到的信息
    printFieldValue("methodReturn",methodReturn);
    printFieldValue("methodArgument",methodArgument);
    cout<<"returnCode:"<<(int)returnCode<<endl;

    return SOMEIP_SUCCESS;
}


int loadFieldRawData(ARXMLHANDLE &client1Handle,const char *interfaceName,const char *fieldName,FieldValue &fieldValue,const c_uint16_t &serviceInterfaceId)
{
    vector<char> fieldValueRawDataBuffer(1024,0);//读取field默认值的缓冲区
    c_uint32_t realDataLen{0};//实际读取到的字节数
    auto ret{makeFieldValueDataArrayFromDb(client1Handle,interfaceName,fieldName,fieldValueRawDataBuffer.data(),fieldValueRawDataBuffer.size(),&realDataLen)};
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"makeDataArrayFromDb:"<<ret<<endl;
        return ret;
    }
    fieldValueRawDataBuffer.resize(realDataLen);
    fieldValue.value=fieldValueRawDataBuffer.data();//设置field值
    fieldValue.len=fieldValueRawDataBuffer.size();

    string namePath{string{interfaceName}+/*'.'+interfaceInstanceName+*/'.'+string{fieldName}};
    changeFieldValue(client1Handle,interfaceName,namePath,fieldValue);//手动修改field值
    printFieldValue("after makeDataArrayFromDb",fieldValue);

    //修改后的值设置为默认值
    ret=modifyFieldValueToNetWork(client1Handle,interfaceName,fieldName,&fieldValue);
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"modifyFieldValueToNetWork:"<<ret<<endl;
        return ret;
    }
    this_thread::sleep_for(chrono::seconds(2));

    ret=readServiceFieldValue(serviceInterfaceId,fieldName,&fieldValue);
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"readServiceFieldValue:"<<ret<<endl;
        return ret;
    }

    return SOMEIP_SUCCESS;
}


/**
 * @brief addRequiredService：订阅服务
 * @param client1Handle：client句柄
 * @return :0=成功，其他=失败
 */
int addRequiredService(ARXMLHANDLE &client1Handle)
{

    EventGroupInfoForSuscript eventGroupInfo;//用户自己手动设置的订阅行为
    FieldValue fieldValue;//读取到的field值
    int interfaceCount{1};//需要订阅的服务个数
    for(const auto &interfaceName:g_requiredServiceInstanceNames)
    {
        InterfaceInfo interfaceInfo;//某个服务信息
        getServiceInterfaceInfoByInstanceName(client1Handle,interfaceName.c_str(),&interfaceInfo);
        eventGroupInfo.eventGroupId=nullptr;//设置服务组ID
        eventGroupInfo.eventGroupNum=0;//设置成0订阅所有服务组
        eventGroupInfo.subscritptWhenFound=1;//发现服务就立即订阅
            //提供的服务实例也可以当做需要订阅的服务实例
        eventGroupInfo.ttl=interfaceInfo.providedServiceInstaceInfo->sd.endpoint.ttl;
                //添加需要订阅的服务
        int ret=addRequiredServiceFromDatabase(client1Handle,
                                               interfaceName.c_str(),
                                               eventGroupInfo);
        if(ret!=SOMEIP_SUCCESS)
        {
            cout<<"addRequiredServiceFromDatabase0:"<<ret<<endl;
            return ret;
        }
    }
    for(const auto &interfaceName:g_providedServiceInstanceNames)
    {
        InterfaceInfo interfaceInfo;//某个服务信息
        getServiceInterfaceInfoByInstanceName(client1Handle,interfaceName.c_str(),&interfaceInfo);
        eventGroupInfo.eventGroupId=nullptr;//设置服务组ID
        eventGroupInfo.eventGroupNum=0;//设置成0订阅所有服务组
        eventGroupInfo.subscritptWhenFound=1;//发现服务就立即订阅
        //提供的服务实例也可以当做需要订阅的服务实例
        eventGroupInfo.ttl=interfaceInfo.providedServiceInstaceInfo->sd.endpoint.ttl;
        //添加需要订阅的服务
        int ret=addRequiredServiceFromDatabase(client1Handle,
                                                 interfaceName.c_str(),
                                                 eventGroupInfo);
        if(ret!=SOMEIP_SUCCESS)
        {
            cout<<"addRequiredServiceFromDatabase0:"<<ret<<endl;
            return ret;
        }
    }

    return SOMEIP_SUCCESS;
}


/**
 * @brief addOfferService：加载提供的服务
 * @param client1Handle：client句柄
 * @return ：0=成功，其他=失败
 */
int addOfferService(ARXMLHANDLE &client1Handle)
{
    for(const auto &interfaceName:g_requiredServiceInstanceNames)
    {
        //添加需要订阅的服务
        int ret=addOfferServiceFromDatabase(client1Handle,
                                            interfaceName.c_str()
                                              );
        if(ret!=SOMEIP_SUCCESS)
        {
            cout<<"addRequiredServiceFromDatabase0:"<<ret<<endl;
            return ret;
        }
    }
    for(const auto &interfaceName:g_providedServiceInstanceNames)
    {
        int ret=addOfferServiceFromDatabase(client1Handle,
                                            interfaceName.c_str()
                                                 );
        if(ret!=SOMEIP_SUCCESS)
        {
            cout<<"addRequiredServiceFromDatabase0:"<<ret<<endl;
            return ret;
        }
    }

    return SOMEIP_SUCCESS;
}

/**
 * @brief exitDemo：停止功能，退出库
 */
void exitDemo()
{
    auto ret=libStopSomeIp();//停止SOME/IP功能
    cout<<"libStopSomeIp:"<<ret<<endl;

    ret=libSomeIpExit();//退出库
    cout<<"libSomeIpExit:"<<ret<<endl;
}


#define REQUIRED_MODE //用于控制demo是处于server模式还是client模式
//@演示SDeviceSomeipLib库实现订阅、调用方法、提供服务和修改field等
int main()
{
    auto ret{initSomeIp()};//@初始化库，设置IP和端口
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"initSomeIp:"<<ret<<endl;
        exitDemo();
        return ret;
    }

    ret=registerCallback();//@统一注册回调函数
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"initSomeIp:"<<ret<<endl;
        exitDemo();
        return ret;
    }

    ARXMLHANDLE client1Handle{0};
    ret=loadArxmlAndGetNames(client1Handle);//@加载数据库和读取服务名称
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"loadArxmlAndGetNames:"<<ret<<endl;
        exitDemo();
        return ret;
    }

#ifdef REQUIRED_MODE
    //@订阅服务和调用方法

    ret=addRequiredService(client1Handle);//#调用setter 返回错误
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"addRequiredService:"<<ret<<endl;
        exitDemo();
        return ret;
    }
#else

    //@提供服务和发送notifier
    ret=addOfferService(client1Handle);// #修改element报错
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"addOfferService:"<<ret<<endl;
    }
#endif
    //@停止功能并退出库
    exitDemo();
    return ret;
}

