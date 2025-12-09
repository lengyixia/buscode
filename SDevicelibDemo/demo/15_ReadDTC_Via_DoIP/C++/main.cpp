#include "SDeviceDoip.h"
#include "SDev_Common.h"
#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include <iomanip>
#include <chrono>
#include <atomic>

/*
 * Demo实现的功能：展示使用SDeviceLib和SDeviceDoip的API开发doip诊断的流程,用户可基于此DEMO流程，开发自己的业务逻辑
具体实现：
@.初始化两个库
@.创建诊断实体，并设定doip层相关参数
@.启动socket保持连接功能线程
@.请求进入扩展会话
@.获取种子，计算秘钥，解锁扩展会话
@.启动保持会话功能
@.读取一百次DTC数据(19服务)

Demo运行条件：
@.连接上鼎煜汽车仿真设备
@.有一个网口与被诊断ECU连接（如无ECU也可以使用鼎煜汽车的模拟ECU代替)
4.编译条件：C++11及以上版本
*/

using  namespace std;
atomic<bool> g_stopKeepAlive{false};

/**
 * @brief exitDemo：退出库
 * @param instance：doip对象
 */
void exitDemo(const Instance &instance)
{
    //结束诊断流程
    destroyDoipInstance(instance);
    cout<<"destroyDoipInstance:"<<endl;

    dopIpExit();//清除连接、结束后台线程等
    cout<<"dopIpExit:"<<endl;

    SDev_LibExit();
    cout<<"SDev_LibExit:"<<endl;
}


/**
 * @brief printHex：辅助函数，打印给定内容
 * @param description：对打印内容的描述
 * @param data：被打印数据
 */
void printHex(const string &description,const vector<char> &data)
{
    auto defaultStdCoutFill{std::cout.fill()};
    auto defaultStdCoutFlags{std::cout.flags()};

    cout<<description<<":"<<hex;
    for(auto &oneByte:data)
    {
        cout<<setfill('0')<<setw(2)<<(int)oneByte;
    }
    cout<<dec<<endl;

    cout.fill(defaultStdCoutFill);
    cout.flags(defaultStdCoutFlags);
}


/**
 * @brief printHex：上一函数的重载版本
 * @param description
 * @param data
 */
void printHex(const string &description,const vector<uint8_t> &data)
{
    printHex(description,vector<char>{data.cbegin(),data.cend()});
}


/**
 * @brief request：发送doip请求数据
 * @param doip1：诊断实体
 * @param requestData：诊断请求数据
 * @param response：诊断响应
 * @return ：0=成功，其他=失败
 */
int request(const Instance &doip1,const vector<char> &requestData,vector<char> &response)
{
    if(requestData.size()<1)
        return WriteDataFail;

    int serviceId{requestData[0]};//诊断服务ID，比如10服务
    vector<char> data{requestData.cbegin()+1,requestData.cend()};//诊断数据
    int ackType{20};//doip层的响应类型，比如正响应，负响应
    int nackCode{20};//负响应码
    int realResponseLen{0};//实际的诊断响应数据长度
    auto ret{sendRequestWaitResponse(doip1,
                                     serviceId,
                                     data.data(),
                                     data.size(),
                                     &ackType,
                                     &nackCode,
                                     response.data(),
                                     response.size(),
                                     &realResponseLen)};
    cout<<"sendRequestWaitResponse:"<<ret<<endl;
    if(ret!=DOIP_SUCCESS)
    {
        response.resize(0);
        return ret;
    }
    response.resize(realResponseLen);
    cout<<"ackType:"<<(int)ackType<<endl;
    cout<<"nackCode:"<<(int)nackCode<<endl;
    printHex("request",requestData);
    printHex("response",response);

    return DOIP_SUCCESS;
}


/**
 * @brief keepAlive：保持socket
 * @param doip1：诊断实体
 */
void keepAlive(const Instance &doip1)
{
    auto lastTime{chrono::steady_clock::now()};

    while(!g_stopKeepAlive)
    {
        auto now{chrono::steady_clock::now()};
        if((chrono::duration_cast<chrono::milliseconds>(now-lastTime).count()>60*1000))//两秒发送一次
        {
            cout<<"keepAlive--------------------------------------"<<endl;
            lastTime=now;
            auto ret{sendKeepAliveResponse(doip1)};//启动保持会话功能
            if(ret!=DOIP_SUCCESS)
            {
                cout<<"sendKeepAliveResponse:"<<ret<<endl;
                return;
            }
        }
        else
        {
            this_thread::sleep_for(chrono::milliseconds(100));
        }
    }
}


/**
 * @brief setDoipParameter：设置doip相关的参数
 * @param doip1：doip实体
 * @return ：0=成功，其他=失败
 */
int setDoipParameter(const Instance &doip1)
{
    doIpSetLogLevel(0);//设置日志级别
    cout<<"doIpSetLogLevel:"<<endl;

    int timeMs{1000};//诊断请求超时时间为1000毫秒，即一秒
    auto ret{setMaxRespTime(doip1,timeMs)};
    cout<<"setMaxRespTime:"<<ret<<endl;
    if(ret!=DOIP_SUCCESS)
    {
        return ret;
    }

    int sourceAddr{0x01};//源地址
    int targetAddr{0x02};//目标地址
    ret=setDoipAddress(doip1,sourceAddr,targetAddr);
    cout<<"setDoipAddress:"<<ret<<endl;
    if(ret!=DOIP_SUCCESS)
    {
        return ret;
    }

    bool blockedMode{true};//建立连接时使用同步模式
    ret=setConnectTcpType(doip1,blockedMode);
    cout<<"setConnectTcpType:"<<ret<<endl;
    if(ret!=DOIP_SUCCESS)
    {
        return ret;
    }

    bool enable{true};
    string ip{"192.168.217.1"};
    int port{13400};
    //设置本机用于诊断的IP和端口
    ret=setUserSrcIp(doip1,enable,ip.c_str(),port);
    cout<<"setUserSrcIp:"<<ret<<endl;
    if(ret!=DOIP_SUCCESS)
    {
        return ret;
    }

    UINT8 type{0};//默认类型
    ret=setRoatingActiveType(doip1,type);//设置路由激活类型
    cout<<"setRoatingActiveType:"<<ret<<endl;
    if(ret!=DOIP_SUCCESS)
    {
        return ret;
    }

    bool enableDirectConnection{true};
    vector<char> ecuIp{ip.cbegin(),ip.cend()};//诊断对象IP（这里设置为本机IP，然后使用模拟ECU进行诊断，客户需要改成自己ECU的IP）
    int ecuPort{13400};//诊断对象端口号
    ret=setConnectECUDirectly(doip1,enableDirectConnection,ecuIp.data(),ecuPort);
    cout<<"setConnectECUDirectly:"<<ret<<endl;
    if(ret!=DOIP_SUCCESS)
    {
        return ret;
    }

    return DOIP_SUCCESS;
}


/**
 * @brief unlock：解锁ECU
 * @param doip1：ECU实体
 * @return ：0=成功，其他=失败
 */
bool unlock(const Instance &doip1)
{
    cout<<"start unlock"<<endl;
    vector<char> requestData{0x27,0x01};//请求种子服务
    vector<char> response(1024,0);//响应缓冲区
    auto ret{request(doip1,requestData,response)};
    if(ret!=DOIP_SUCCESS)
    {
        //处理诊断错误
        cout<<"Request seed failed.error code="<<ret<<endl;
        return false;
    }

    if(response.size()>=2&&response[0]==0x67)//正响应，获取种子成功
    {
        vector<char> seed{response.cbegin()+2,response.cend()};
        printHex("Seed",seed);

        //调用dll计算Key
        vector<c_uint8_t> keyBuffer(1024,0);
        c_uint16_t keyLen{sizeof(keyBuffer)};
        c_int32_t calRet{0};
        c_uint32_t acctype{0};
        //用户在使用时,需替换成自己的密钥dll路径，
        std::string seedAndKeyDllPath{"C:/Users/lai/Desktop/BusInsight_Pro/businsight4/SDevicelibDemo/demodatabase/DemoGenerateKey.dll"};
        ret=calcUdsKeyFromSeed(seedAndKeyDllPath.c_str(),
                               (c_uint8_t*)seed.data(),
                               seed.size(),acctype,
                               nullptr,
                               &calRet,
                               keyBuffer.data(),
                               keyBuffer.size(),
                               &keyLen);
        if(ret!=ReturnCode::SUCCESS)
        {
            cout<<"calcUdsKeyFromSeed:"<<ret<<endl;
            return false;
        }
        if(keyLen<=0||calRet!=0)//Key为空或者dll返回计算失败
        {
            cout<<"keyLen<=0"<<endl;
            return false;
        }

        keyBuffer.resize(keyLen);
        printHex("Key",keyBuffer);

        vector<c_uint8_t> sendKeyData{0x27,0x02};//发送Key命令
        sendKeyData.resize(keyLen+2);
        for(int i{0};i!=keyLen;++i)
        {
            sendKeyData[i+2]=keyBuffer[i];
        }

        //发送Key
        response.resize(1024);
        ret=request(doip1,vector<char>{sendKeyData.data(),sendKeyData.data()+sendKeyData.size()},response);
        if(ret!=DOIP_SUCCESS)
        {
            cout<<"Send seed failed.error code="<<ret<<endl;
            return false;
        }
        else if(response.size()>=2&&response[0]==0x67)//正响应，解锁成功
        {
            return true;
        }
        else if(response.size()>=2&&response[0]==0x7f)
        {
            printHex("Unclock response",response);
            return false;//解锁失败
        }
    }
    else//请求种子负响应，请求种子失败
    {
        printHex("Get seed failed",response);
        return false;
    }

    return false;
}


/**
 * @brief enterExtendedDiagnosticSession：进入扩展会话，解锁
 * @param doip1：诊断实体
 * @return ：true=进入扩展会话成功，false=进入失败
 */
bool enterExtendedDiagnosticSession(const Instance &doip1)//回复数据返回出去
{
    vector<char> requestData{0x10,0x03};//进入扩展会话服务
    vector<char> response(1024,0);
    auto ret{request(doip1,requestData,response)};
    if(ret!=DOIP_SUCCESS)
    {
        //处理诊断错误
        cout<<"Enter extended diagnostic session failed.error code="<<ret<<endl;
        return false;
    }
    else
    {
        //判断肯定或者否定响应
        if(response.size()>=2&&response[0]==50)//肯定响应
        {
            return true;//进入扩展会话成功
        }
        else if(response.size()>=3&&((response[0]==0x7f)&&(response[1]==0x10)&&(response[2]==0x33)))//否定响应，明确返回需要解锁才能进入扩展会话
        {
            //@.获取种子，计算秘钥，解锁ECU
            return unlock(doip1);
        }
        else//只是返回普通否定响应则判断为进入扩展会话失败
        {
            printHex("Enter extended diagnostic session response",response);
            return false;
        }
    }
}


/**
 * @brief startReadDtc：读取DTC
 * @param doip1：诊断实体
 */
void startReadDtc(const Instance &doip1)
{
    int cycleCount{100};//读取100次DTC
    vector<char> readDtcCmd{0x19,0x03,0x08};//诊断数据,读取DTC
    std::this_thread::sleep_for(std::chrono::milliseconds(800));

    while (cycleCount>0)
    {
        cout<<endl<<endl;
        cout<<"start send docan data:"<<cycleCount<<endl;
        vector<char> response(1024,0);
        auto ret{request(doip1,readDtcCmd,response)};
        if(ret!=DOIP_SUCCESS||response.size()<1)//函数调用失败或者返回空内容
        {
            printHex("Read DTC failed.response",response);
        }
        else if(response[0]==0x59)//返回正响应
        {
            printHex("Read DTC success. DTC",response);
        }
        else//返回负响应
        {
            printHex("Read DTC response",response);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(800));
        --cycleCount;
    }
    //如果还要继续诊断则继续调用 SDev_SendDoCanDataWaitResp
}


/**
 * @brief runDiagnosticWork：开始诊断
 * @param doip1：诊断实体
 */
void runDiagnosticWork(const Instance &doip1)
{
    //@.请求进入扩展会话.请求密钥，计算key并发送，解锁扩展会话
    if(enterExtendedDiagnosticSession(doip1))//进入扩展会话
    {
        cout<<"Enter extended diagnostics session success."<<endl;
        int delayTime{3800};//3800毫秒发一次会话保持
        auto ret{startDoIpAutoTesterPresent(doip1,delayTime)};//@.启动保持会话功能
        cout<<"startDoIpAutoTesterPresent:"<<ret<<endl;
        if(ret!=DOIP_SUCCESS)
        {
            return;
        }
        //@.读取一百次DTC数据(19服务)
        startReadDtc(doip1);
        ret=stopDoIpAutoTesterPresent(doip1);
        cout<<"stopDoIpAutoTesterPresent:"<<ret<<endl;
    }
    else
    {
        cout<<"Enter extended diagnostics session failed."<<endl;
    }
}


/**
 * @brief initLibs：初始化SDeviceLib和SDeviceDoip
 */
void initLibs()
{
    doIpInit();
    cout<<"doIpInit"<<endl;

    SDev_LibInit();
    cout<<"SDev_LibInit"<<endl;
}


//Demo实现的功能：展示使用SDeviceLib和SDeviceDoip的API开发doip诊断的流程,用户可基于此DEMO流程，开发自己的业务逻辑
int main()
{
    //@.初始化两个库
    initLibs();

    //@.创建诊断实体，并设定doip层相关参数
    Instance doip1;
    createDoipInstance(&doip1);
    cout<<"createDoipInstance:"<<endl;
    auto ret{setDoipParameter(doip1)};

    //开始诊断
    if(ret==DOIP_SUCCESS)
    {
        thread keepAliveThread(keepAlive,doip1);//@.启动socket保持连接功能线程
        runDiagnosticWork(doip1);
        g_stopKeepAlive=true;
        if(keepAliveThread.joinable())
            keepAliveThread.join();
    }

    exitDemo(doip1);
    return 0;
}

