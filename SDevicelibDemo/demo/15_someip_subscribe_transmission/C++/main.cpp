#include "SDeviceSomeip.h"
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
 * @brief changeElementValue：修改某个field里某个属性的值，先获取原来的值再修改新值
 * @param client1Handle：代表某个client
 * @param elementPath：属性的路径，格式：servicename.fieldname.subelementname.subelementname...
 * @param fieldValue：field值
 * @return ：0=成功，其他=失败
 */
int changeElementValue(HANDLE &client1Handle,const string &elementPath,FieldValue &fieldValue)
{
    cout<<"field element-->name:"<<elementPath<<" fieldValue.len:"<<fieldValue.len<<endl;
    ElementValue elementValue;
    auto ret{getElementValueFromRaw(client1Handle,elementPath.c_str(),&fieldValue,&elementValue)};//获取原来值
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"getElementValueFromRaw:"<<ret<<endl;
        return ret;
    }
    cout<<"field element-->name:"<<elementPath<<" value:"<<elementValue.value()<<endl;

    elementValue.setValue(111);//设置新值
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
int changeFieldValue(HANDLE &client1Handle,const string &fieldPath,FieldValue &fieldValue)
{
    vector<CppValueTemplateInfo> cppValueInfoBuffer{100};//缓冲区
    c_uint32_t cppValueInfoCount{0};//实际获取到的属性个数
    //获取field里某个属性的信息
    auto ret{getElementInfoInFieldPath(client1Handle,fieldPath.c_str(),cppValueInfoBuffer.data(),cppValueInfoBuffer.size(),&cppValueInfoCount)};
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"getElementInfoInFieldPath:"<<ret<<endl;
        return ret;
    }

    //遍历所有属性
    for(auto begin{cppValueInfoBuffer.begin()};begin!=cppValueInfoBuffer.begin()+cppValueInfoCount;++begin)
    {
        switch (begin->categorgy)//根据属性类型进行不同处理
        {
        case VALUE:
        case STRING:
        case TYPE_REFERENCE://等同value
        {

            auto elementPath{fieldPath+'.'+string{begin->name}};
            cout<<"TYPE_REFERENCE:"<<" elementPath:"<<elementPath<<endl;
            printFieldValue("before changeElementValue=====================",fieldValue);
            changeElementValue(client1Handle,elementPath,fieldValue);
            printFieldValue("after changeElementValue=======================",fieldValue);
            break;
        }
        case ARRAY:
        case VECTOR:
        {
            int index{0};
            auto elementPath{fieldPath+'.'+string{begin->name}};
            do
            {
                elementPath.append('['+std::to_string(index)+']');
                ret=changeElementValue(client1Handle,elementPath,fieldValue);
                ++index;
            }while(ret==SOMEIP_SUCCESS);
            break;
        }
        case STRUCTURE:
        {
            //对结构体类型进行递归
            auto elementPath{fieldPath+'.'+string{begin->name}};
            changeFieldValue(client1Handle,elementPath,fieldValue);
            break;
        }
        case NONE:
        {
            cout<<"NONE cppvalue type"<<endl;
            break;
        }
        default:
        {
            cout<<"Unknow cppvalue type"<<endl;
            break;
        }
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
    auto ret{libSomeIpInit(clientId)};//初始化库和设定client ID
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"libSomeIpInit:"<<ret<<endl;
        return ret;
    }

    string netWorkInterface{"192.168.99.100"};//指定本机用于SOME/IP通信的IP
    int udpPort{33400};//用于订阅后数据传输的UDP端口
    int tcpServerPort{32400};//用于订阅后传输数据的TCP端口
    int sdPort{30490};//用于发现的UDP端口
    ret=libStartSomeIp(netWorkInterface.c_str(),udpPort,tcpServerPort,sdPort);//启动SOME/IP功能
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
 * @param fieldName：field名称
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
int loadArxmlAndGetNames(HANDLE &client1Handle)
{
    vector<char> dllPathBuffer(500,0);
    auto ret{getSomeipDllPath(dllPathBuffer.data(),dllPathBuffer.size())};
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"getSomeipDllPath:"<<ret<<endl;
        return ret;
    }

//    string arxmlFilePath{string{dllPathBuffer.data()}+"\\..\\..\\..\\demodatabase\\demoSOMEIPARXML.arxml"};
    string arxmlFilePath{"C:\\Users\\lai\\Desktop\\BusInsight_Pro\\businsight4\\SDevicelibDemo\\demodatabase\\demoSOMEIPARXML.arxml"};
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

    //获取所有服务名称
    ret=getAllServiceInterfaceNames(client1Handle,serviceInstanceNamesBuffer.data(),serviceInstanceNamesBuffer.size());
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"getAllServiceInterfaceNames:"<<ret<<endl;
        return ret;
    }
    splitStr(serviceInstanceNamesBuffer.data(),g_serviceInterfaceNames,',');
    for(const auto &serviceInterfaceName:g_serviceInterfaceNames)
    {
        cout<<"serviceInterfaceName:"<<serviceInterfaceName<<endl;
    }
    return SOMEIP_SUCCESS;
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


/**
 * @brief loadFieldRawData：将数据库默认值加载到fieldValue里
 * @param client1Handle：client句柄
 * @param interfaceName：服务名称
 * @param fieldName：field名称
 * @param fieldValue：field值
 * @param serviceInterfaceId：服务ID
 * @return
 */
int loadFieldRawData(HANDLE &client1Handle,const char *interfaceName,const char *fieldName,FieldValue &fieldValue,const c_uint16_t &serviceInterfaceId)
{
    vector<char> fieldValueRawDataBuffer(1024,0);//读取field默认值的缓冲区
    c_uint32_t realDataLen{0};//实际读取到的字节数
    auto ret{makeDataArrayFromDb(client1Handle,interfaceName,fieldName,fieldValueRawDataBuffer.data(),fieldValueRawDataBuffer.size(),&realDataLen)};
    if(ret!=SOMEIP_SUCCESS)
    {
        cout<<"makeDataArrayFromDb:"<<ret<<endl;
        return ret;
    }
    fieldValueRawDataBuffer.resize(realDataLen);
    fieldValue.value=fieldValueRawDataBuffer.data();//设置field值
    fieldValue.len=fieldValueRawDataBuffer.size();

    string namePath{string{interfaceName}+/*'.'+interfaceInstanceName+*/'.'+string{fieldName}};
    changeFieldValue(client1Handle,namePath,fieldValue);//手动修改field值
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
int addRequiredService(HANDLE &client1Handle)
{
    InterfaceInfo interfaceInfo;//某个服务信息
    EventGroupInfoForSuscript eventGroupInfo;//用户自己手动设置的订阅行为
    FieldValue fieldValue;//读取到的field值
    int interfaceCount{1};//需要订阅的服务个数

    for(const auto &interfaceName:g_serviceInterfaceNames)
    {
        //读取服务信息
        auto ret{getServiceInterfaceInformation(client1Handle,interfaceName.data(),&interfaceInfo)};
        if(ret!=SOMEIP_SUCCESS)
        {
            cout<<"getServiceInterfaceInformation:"<<ret<<endl;
            return ret;
        }
        cout<<string{interfaceInfo.shortName}<<"-------------------------------------"<<endl;

        vector<c_uint16_t> idVec(interfaceInfo.eventGroupNumber,0);//服务组ID缓存
        for(c_uint16_t i{0};i!=interfaceInfo.eventGroupNumber;++i)
        {
            idVec[i]=(interfaceInfo.eventGroup+i)->eventGroupId;
        }
        eventGroupInfo.eventGroupId=idVec.data();//设置服务组ID
        eventGroupInfo.eventGroupNum=0;//设置成0订阅所有服务组
        eventGroupInfo.subscritptWhenFound=1;//发现服务就立即订阅
        //不管服务属于哪种类型，都订阅
        if(interfaceInfo.providedServiceInstaceInfoNumber>0)
        {
            //提供的服务实例也可以当做需要订阅的服务实例
            eventGroupInfo.ttl=interfaceInfo.providedServiceInstaceInfo->sd.endpoint.ttl;
            for(c_uint16_t i{0};i!=interfaceInfo.providedServiceInstaceInfoNumber;++i)
            {
                //添加需要订阅的服务
                ret=addRequiredServiceFromDatabase(client1Handle,
                                                   (interfaceInfo.providedServiceInstaceInfo+i)->shortName,
                                                   interfaceName.c_str(),
                                                   eventGroupInfo);
                if(ret!=SOMEIP_SUCCESS)
                {
                    cout<<"addRequiredServiceFromDatabase0:"<<ret<<endl;
                    return ret;
                }
            }
        }
        else if(interfaceInfo.requiredServiceInstaceInfoNumber>0)
        {
            eventGroupInfo.ttl=interfaceInfo.requiredServiceInstaceInfo->sd.endpoint.ttl;
            for(c_uint16_t i{0};i!=interfaceInfo.requiredServiceInstaceInfoNumber;++i)
            {
                //订阅
                ret=addRequiredServiceFromDatabase(client1Handle,
                                                   (interfaceInfo.requiredServiceInstaceInfo+i)->shortName,
                                                   interfaceName.c_str(),
                                                   eventGroupInfo);
                if(ret!=SOMEIP_SUCCESS)
                {
                    cout<<"addRequiredServiceFromDatabase1:"<<ret<<endl;
                    return ret;
                }
            }
        }
        else
        {
            cout<<interfaceName<<" contains neither provided service nor required service."<<endl;
        }

        this_thread::sleep_for(chrono::seconds(1));//等待一段时间，在server端修改被订阅了的属性值可在回调函数里接收到新值

        for(c_uint16_t i{0};i!=interfaceInfo.fieldNumber;++i)
        {
            auto fieldPtr{interfaceInfo.field+i};//服务包含的field
            loadFieldRawData(client1Handle,interfaceInfo.shortName,fieldPtr->shortName,fieldValue,interfaceInfo.serviceInterfaceId);
            if(nullptr!=fieldPtr->getting)//如果field有getter则调用getter方法
            {
                cout<<"nullptr!=fieldPtr->getting"<<endl;
                bool needResp{true};//需要返回方法调用输出值
                ret=callServiceMethod(interfaceInfo.serviceInterfaceId,fieldPtr->getting->methodId,&fieldValue,needResp);
                if(ret!=SOMEIP_SUCCESS)
                {
                    cout<<"callServiceMethod:"<<ret<<endl;
                    return ret;
                }
                this_thread::sleep_for(chrono::seconds(3));//等待方法调用完成
                printFieldValue("after callServiceMethod",fieldValue);
                //读取方法调用结果
                //readAndShowLastMethodCallInfo("getter",interfaceInfo.serviceInterfaceId,fieldPtr->getting->methodId);
            }

            //调用setter方法将修改后的field值发送给服务端
            if(nullptr!=fieldPtr->setting)
            {
                cout<<"nullptr!=fieldPtr->setting"<<endl;
                bool needResp{true};//需要返回方法调用输出值
                cout<<"fieldValue.len:"<<fieldValue.len<<endl;
                ret=callServiceMethod(interfaceInfo.serviceInterfaceId,fieldPtr->setting->methodId,&fieldValue,needResp);//#返回unknow method/event
                if(ret!=SOMEIP_SUCCESS)
                {
                    cout<<"callServiceMethod:"<<ret<<endl;
                    return ret;
                }
                this_thread::sleep_for(chrono::seconds(3));
                readAndShowLastMethodCallInfo("setter",interfaceInfo.serviceInterfaceId,fieldPtr->setting->methodId);
            }
        }
        --interfaceCount;
        if(interfaceCount<1)
            break;
    }
    return SOMEIP_SUCCESS;
}


/**
 * @brief addOfferService：加载提供的服务
 * @param client1Handle：client句柄
 * @return ：0=成功，其他=失败
 */
int addOfferService(HANDLE &client1Handle)
{
    InterfaceInfo interfaceInfo;//接口信息
    FieldValue fieldValue;//field值
    int interfaceCount{1};//需要提供的服务个数

    for(const auto &interfaceName:g_serviceInterfaceNames)
    {
        //获取服务信息
        auto ret{getServiceInterfaceInformation(client1Handle,interfaceName.data(),&interfaceInfo)};
        if(ret!=SOMEIP_SUCCESS)
        {
            cout<<"getServiceInterfaceInformation:"<<ret<<endl;
            return ret;
        }

        vector<c_uint16_t> idVec(interfaceInfo.eventGroupNumber,0);
        for(c_uint16_t i{0};i!=interfaceInfo.eventGroupNumber;++i)
        {
            idVec[i]=(interfaceInfo.eventGroup+i)->eventGroupId;
        }
        string interfaceInstanceName;
        //无论服务类型都设置为提供的服务
        if(interfaceInfo.providedServiceInstaceInfoNumber>0)//根据providedServiceInstaceInfoNumber判断是提供的服务还是需要订阅的服务
        {
            for(c_uint16_t i{0};i!=interfaceInfo.providedServiceInstaceInfoNumber;++i)
            {
                interfaceInstanceName=string{(interfaceInfo.providedServiceInstaceInfo+i)->shortName};
                ret=addOfferServiceFromDatabase(client1Handle,
                                                (interfaceInfo.providedServiceInstaceInfo+i)->shortName,
                                                interfaceName.c_str());
                if(ret!=SOMEIP_SUCCESS)
                {
                    cout<<"addOfferServiceFromDatabase:"<<ret<<endl;
                    return ret;
                }
            }
        }
        else if(interfaceInfo.requiredServiceInstaceInfoNumber>0)
        {
            for(c_uint16_t i{0};i!=interfaceInfo.requiredServiceInstaceInfoNumber;++i)
            {
                interfaceInstanceName=string{(interfaceInfo.requiredServiceInstaceInfo+i)->shortName};
                ret=addOfferServiceFromDatabase(client1Handle,
                                                (interfaceInfo.requiredServiceInstaceInfo+i)->shortName,
                                                interfaceName.c_str());
                if(ret!=SOMEIP_SUCCESS)
                {
                    cout<<"addOfferServiceFromDatabase:"<<ret<<endl;
                    return ret;
                }
            }
        }
        else
        {
            cout<<interfaceName<<" contains neither provided service nor required service."<<endl;
        }

        for(c_uint16_t i{0};i!=interfaceInfo.fieldNumber;++i)
        {
            auto fieldName{(interfaceInfo.field+i)->shortName};
            vector<char> fieldValueRawDataBuffer(1024,0);//读取field默认值的缓冲区
            c_uint32_t realDataLen{0};//实际读取到的字节数
            ret=makeDataArrayFromDb(client1Handle,interfaceInfo.shortName,fieldName,fieldValueRawDataBuffer.data(),fieldValueRawDataBuffer.size(),&realDataLen);
            if(ret!=SOMEIP_SUCCESS)
            {
                cout<<"makeDataArrayFromDb:"<<ret<<endl;
                return ret;
            }
            fieldValueRawDataBuffer.resize(realDataLen);
            fieldValue.value=fieldValueRawDataBuffer.data();//设置field值
            fieldValue.len=fieldValueRawDataBuffer.size();

            //修改后的值设置为默认值
            ret=modifyFieldValueToNetWork(client1Handle,interfaceInfo.shortName,fieldName,&fieldValue);
            if(ret!=SOMEIP_SUCCESS)
            {
                cout<<"modifyFieldValueToNetWork:"<<ret<<endl;
                return ret;
            }
            this_thread::sleep_for(chrono::seconds(2));//等待可能的notifier完成

            ret=setServiceFieldValue(interfaceInfo.serviceInterfaceId,fieldName,&fieldValue);//发送notifier
            if(ret!=SOMEIP_SUCCESS)
            {
                cout<<"setServiceFieldValue:"<<ret<<endl;
                return ret;
            }
        }
        this_thread::sleep_for(chrono::seconds(100));//等待一段时间，让订阅端调用方法
        --interfaceCount;
        if(interfaceCount<1)
            break;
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

    HANDLE client1Handle{nullptr};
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

