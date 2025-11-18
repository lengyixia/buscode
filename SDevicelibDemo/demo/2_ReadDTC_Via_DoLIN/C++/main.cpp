#include "SDev_Common.h"
#include "SDev_LIN.h"
#include <iostream>
#include <string>
#include <thread>
#include <atomic>
#include <memory>
#include <mutex>

/*
 * 本Demo演示使用SDK的API开发LIN诊断的流程。用户可基于此DEMO流程，添加自己的业务逻辑。
具体实现功能：
1.初始化库并启动驱动程序
2.初始化设备：打开LIN通道，设定通信参数
3.设定诊断传输层相关的参数
4.请求进入扩展会话.请求密钥，计算key并发送，解锁扩展会话
5.启动子线程：在诊断空闲时周期性发送保持会话命令（3E 00）
6.读取一百次DTC数据.(19服务)
7.结束诊断，退出程序

Demo运行条件：
1.连接上鼎煜汽车仿真设备并打开SDeviceManager
2.其中一个通道的名称为LIN1
3.LIN1通道连接着被诊断ECU(如无实际ECU可使用鼎煜汽车模拟ECU代替)
4.编译条件：C++11及以上版本
*/

using  namespace std;
std::atomic<bool> diagFinished{false};//诊断结束标志位
std::atomic<bool> g_enableTesterPresent{false};//是否使能发送Tester present 命令
//保存最新的通信时间或者最新一次的保持会话命令发送时间
std::chrono::steady_clock::time_point g_lastTesterPresentTimePoint{std::chrono::steady_clock::now()};
std::mutex g_timePointMutex;

/**
 * @brief sendDoLinData 发送诊断数据
 * @param channelName LIN 通道名
 * @param requestData 诊断请求数据
 * @return 接收到的诊断回复数据
 */
vector<c_uint8_t> sendDoLinData(const string channelName,vector<c_uint8_t> &requestData)
{
    {
        std::unique_lock<std::mutex> guard{g_timePointMutex};
        g_lastTesterPresentTimePoint=std::chrono::steady_clock::now();
    }

    c_uint8_t enableNad7f{true};//发送请求时使用NAD 7f功能
    c_uint32_t  maxSendReqTime{1000};//如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    c_uint8_t   needResp{true};//需要ECU回复切换成功的消息
    c_uint16_t recvRespDelay{200};//ms，发送完3C数据到发送3D等待的时间
    c_uint32_t  maxRecvRespTime{3000};//等待诊断响应的最长时间
    c_uint32_t  maxTimeIfNRC78{5000};//收到78命令后最长的等待时间，超时则判定为诊断失败
    c_uint8_t  recvNRC78Times{0};//在函数内部收到0x78的次数，即等待响应的次数
    c_uint8_t respNad{0};
    c_uint8_t  respData[64]{0};//响应数据缓冲区
    c_uint16_t respDataLen{64};//响应数据长度
    //请求进入扩展会话
    auto ret{SDev_SendDoLinDataWaitResp(channelName.c_str(),requestData.data(),requestData.size(),enableNad7f,maxSendReqTime,needResp,recvRespDelay,maxRecvRespTime,maxTimeIfNRC78,&recvNRC78Times,&respNad,respData,&respDataLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"DoLin error.error code="<<std::dec<<ret<<endl;
        return vector<c_uint8_t>();
    }
    else
    {
        return vector<c_uint8_t>(respData,respData+respDataLen);
    }
}

/**
 * @brief openAndConfigureLinChannel 打开LIN通道并配置参数
 * @param channelName LIN通道名称
 * @return 成功返回0，失败返回其他
 */
int openAndConfigureLinChannel(const string &channelName)
{
    c_uint16_t bufferSize{1000};//通道可缓存1000帧消息
    auto &&ret{SDev_OpenLinChn(channelName.c_str(),bufferSize)};//打开”LIN1“通道
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_OpenLinChn:"<<ret<<endl;
        return ret;
    }

    //设置LIN总线波特率：范围1K-20Kbps,出厂默认19.2Kbps
    ret = SDev_SetLinBaudrate(channelName.c_str(),19200);//设置LIN总线波特率为19200bps
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetLinBaudrate:"<<ret<<endl;
        return ret;
    }
    //设置LIN总线协议版本，支持1.3和2.x版本，出厂默认版本是2.0
    LinVersion versionn{LinVersion::VERSION2_0};
    ret = SDev_SetLinVersion(channelName.c_str(),versionn);//设置LIN总线协议为2.0版本
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetLinVersion:"<<ret<<endl;
        return ret;
    }

    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief exitDemo 关闭通道，退出SDeviceManager库
 * @param channelName LIN通道
 */
void exitDemo(const string &channelName)
{
    c_uint8_t enableDoLin{false};
    auto ret{SDev_EnableDoLin(channelName.c_str(),enableDoLin)};
    cout<<"SDev_EnableDoLin:"<<ret<<endl;

    ret=SDev_CloseLinChn(channelName.c_str());//关闭通道
    cout<<"SDev_CloseLinChn:"<<ret<<endl;

    ret=SDev_LibExit();//清除连接、结束后台线程等
    cout<<"SDev_LibExit:"<<ret<<endl;
}

/**
 * @brief initLibAndStartSDeviceManager 初始化SDeviceManager库函数并启动Wizbus的驱动程序SDeviceManager
 * @return 0=成功，其他=失败
 */
int initLibAndStartSDeviceManager()
{
    //根据dll所在路径获取SDeviceManager路径，
    //实际使用需根据SDeviceLib.dll和SDeviceManager相对路径改为SDeviceManager实际的目录
    //用户也可以直接传入软件安装目录下的SDeviceManager 路径
    char SDeviceManagerPathBuffer[1000]{0};
    c_uint16_t SDeviceManagerPathBufferLen{1000};
    auto &&ret{getDllPath(SDeviceManagerPathBuffer,SDeviceManagerPathBufferLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"getDllPath:"<<ret<<endl;
        return ret;
    }
    std::string SDeviceManagerPath{SDeviceManagerPathBuffer};
    SDeviceManagerPath.append("\\..\\..\\SDeviceManager\\SDeviceManager.exe");//SDeviceManager相对路径
    //-------------------------------------------

    bool hideSDeviceManagerGui{true};//以后台服务的形式启动SDeviceManager
    ret = SDev_LibInitExt(SDeviceManagerPath.c_str(),hideSDeviceManagerGui);//初始化库并启动驱动SDeviceManager，调用其他函数前必须先调用这个函数
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_LibInitExt:"<<ret<<endl;
        return ret;
    }

    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief setDoLinParameters 设置LIN诊断相关参数
 * @param channelName LIN通道名称
 * @return 0=成功，其他=失败
 */
int setDoLinParameters(const string &channelName)
{
    c_uint8_t enableDoLin{true};
    auto &&ret{SDev_EnableDoLin(channelName.c_str(),enableDoLin)};//使能LIN1通道DoLin功能
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_EnableDoLin:"<<ret<<endl;
        return ret;
    }

    c_uint8_t enablePadding{true};//使能诊断帧填充
    c_uint8_t paddingData{0xcc};//填充值
    ret = SDev_SetDoLinPadding(channelName.c_str(),enablePadding,paddingData);//帧填充=cc，可选
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetDoLinPadding:"<<ret<<endl;
        return ret;
    }

    //设定LIN诊断模式，默认运行在Master模式，除非有Slave模式需求，否则不需要设置
    // c_uint8_t mode{0};//1:slave 0:master
    // ret  = SDev_SetDoLinMode(channelName.c_str(),mode);//设置下位机在使用dolin时的工作模式,默认为master,可选
    // if(ret!=FunctionReturnCode::SUCCESS)
    // {
    //     cout<<"SDev_SetDoLinMode:"<<ret<<endl;
    //     return SDev__FAIL;
    // }

    //设置发送DoLin数据使用的NAD
    c_uint8_t nadValue{0x2};
    ret = SDev_SetDoLinMasterNad(channelName.c_str(),nadValue);//设置Nad
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetDoLinMasterNad:"<<ret<<endl;
        return ret;
    }

    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief unlock 解锁功能
 * @param channelName LIN通道名
 * @param dllPath 计算Key的dll路径
 * @return true=解锁成功，false=解锁失败
 */
bool unlock(const string &channelName,const string &dllPath)
{
    c_uint8_t data[]{0x27,0x01};//诊断数据,切换到扩展会话
    const c_uint16_t &dataLen{sizeof(data)};
    c_uint8_t enableNad7f{true};//启用NAD 7F功能，即在SDev_SendDoLinDataWaitResp里自动处理等待命令
    c_uint32_t  maxSendReqTime{1000};//如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    c_uint8_t   needResp{true};//需要ECU回复切换成功的消息
    c_uint16_t recvRespDelay{200};//ms，发送万3C数据到发送3D等待的时间
    c_uint32_t  maxRecvRespTime{3000};//等待诊断响应的最长时间
    c_uint32_t  maxTimeIfNRC78{5000};//收到78命令后最长的等待时间，超时则判定为诊断失败
    c_uint8_t  recvNRC78Times{0};//在函数内部收到0x78的次数，即等待响应的次数
    c_uint8_t respNad{0};
    c_uint8_t  respData[64]{0};//响应数据缓冲区
    c_uint16_t respDataLen{64};//响应数据长度
    //请求进入扩展会话
    auto ret{SDev_SendDoLinDataWaitResp(channelName.c_str(),data,dataLen,enableNad7f,maxSendReqTime,needResp,recvRespDelay,maxRecvRespTime,maxTimeIfNRC78,&recvNRC78Times,&respNad,respData,&respDataLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        //处理诊断错误
        cout<<"Reqest seed failed.error code="<<ret<<endl;
        return false;
    }
    else if(respDataLen>2)//处理请求种子结果
    {
        if(respData[0]==0x67)//正响应，获取种子成功
        {
            vector<c_uint8_t> seed{respData+2,respData+respDataLen};

            cout<<"Seed:";//打印种子
            for(const auto &data:seed)
            {
                cout<<hex<<(int)data;
            }
            cout<<dec<<endl;

            //调用dll计算Key
            c_uint16_t keyBufferLen{64};
            c_uint8_t keyBuffer[64]{0};
            c_int32_t calRet{0};
            c_uint16_t keyLen{0};
            c_uint32_t acctype{0};
            ret=calcUdsKeyFromSeed(dllPath.c_str(),seed.data(),seed.size(),acctype,nullptr,&calRet,keyBuffer,keyBufferLen,&keyLen);
            if(ret!=FunctionReturnCode::SUCCESS)
            {
                cout<<"calcUdsKeyFromSeed:"<<ret<<endl;
                return false;
            }
            if(keyLen<=0||calRet!=0)//Key为空或者dll返回计算失败
            {
                cout<<"keyLen<=0"<<endl;
                return false;
            }

            cout<<"Key:";//打印计算得到的Key
            for(int i{0};i!=keyLen;++i)
            {
                cout<<hex<<(int)keyBuffer[i];
            }
            cout<<dec<<endl;

            vector<c_uint8_t> sendKeyData{0x27,0x02};//发送Key命令
            sendKeyData.resize(keyLen+2);
            for(int i{0};i!=keyLen;++i)
            {
                sendKeyData[i+2]=keyBuffer[i];
            }
            respDataLen=64;//重置buffer的长度
            //发送Key
            ret=SDev_SendDoLinDataWaitResp(channelName.c_str(),sendKeyData.data(),sendKeyData.size(),enableNad7f,maxSendReqTime,needResp,recvRespDelay,maxRecvRespTime,maxTimeIfNRC78,&recvNRC78Times,&respNad,respData,&respDataLen);
            if(ret!=FunctionReturnCode::SUCCESS)
            {
                cout<<"Send seed failed.error code="<<ret<<endl;
                return false;
            }
            else if(respDataLen>1)//发送Key有响应数据
            {
                if(respData[0]==0x67&&respData[1]==0x02)//正响应，解锁成功
                {
                    return true;
                }
                else
                {
                    return false;//解锁失败
                }
            }
        }
        else//请求种子负响应，请求种子失败
        {
            return false;//进入扩展会话失败
        }
    }
    return false;
}

/**
 * @brief enterExtendedDiagnosticSession 进入扩展会话，解锁
 * @param channelName 通道名称
 * @return true=进入成功，false=进入失败
 */
bool enterExtendedDiagnosticSession(const string &channelName)//回复数据返回出去
{
    c_uint8_t data[]{0x10,0x03};//诊断数据,切换到扩展会话
    const c_uint16_t &dataLen{sizeof(data)};
    c_uint8_t enableNad7f{false};//是否使用NAD 7F发次此诊断请求，使用场景较少，一般为false
    c_uint32_t  maxSendReqTime{1000};//如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    c_uint8_t   needResp{true};//需要ECU回复正响应数据是为true，如果抑制正响应，此值要设为false
    c_uint16_t recvRespDelay{200};//ms，从发送完3C数据到发送3D之间间隔的时间(P2Time)
    c_uint32_t  maxRecvRespTime{3000};//等待诊断响应的最长时间
    c_uint32_t  maxTimeIfNRC78{5000};//如果收到否定响应78后继续等待的时间，超时则判定为诊断失败
    c_uint8_t  recvNRC78Times{0};//在函数内部收到0x78的次数，即等待响应的次数
    c_uint8_t respNad{0};        //ECU的NAD
    c_uint8_t  respData[4095]{0};//响应数据缓冲区，UDS一包最长为4095字节，所以此处一次性申请足够的空间存储
    c_uint16_t respDataLen{4095};//响应数据长度，必须和respData数组长度一致
    //请求进入扩展会话
    auto &&ret{SDev_SendDoLinDataWaitResp(channelName.c_str(),data,dataLen,enableNad7f,maxSendReqTime,needResp,recvRespDelay,maxRecvRespTime,maxTimeIfNRC78,&recvNRC78Times,&respNad,respData,&respDataLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        //处理诊断错误
        cout<<"Enter extended diagnostic session failed.error code="<<ret<<endl;
        return false;
    }
    else
    {
        //判断肯定或者否定响应
        if(respDataLen>0&&respData[0]==0x50)//肯定响应
        {
            return true;//进入扩展会话成功
        }
        else if(respDataLen>2&&((respData[0]==0x7f)&&(respData[1]==0x10)&&(respData[2]==0x33)))//否定响应，明确返回需要解锁才能进入扩展会话
        {
            char dllPathBuffer[1000]{0};
            c_uint16_t dllPathLen{1000};
            auto ret{getDllPath(dllPathBuffer,dllPathLen)};//获取SDeviceLib.dll路径
            if(ret!=FunctionReturnCode::SUCCESS)
            {
                cout<<"getDllPath:"<<ret<<endl;
                return false;
            }
            std::string seedAndKeyDllPath{dllPathBuffer};
            seedAndKeyDllPath.append("\\..\\..\\..\\demodatabase\\DemoGenerateKey.dll");
            return unlock(channelName,seedAndKeyDllPath);
        }
        else//只是返回普通否定响应则判断为进入扩展会话失败
        {
            return false;
        }
    }
}

/**
 * @brief getLastTime 加锁获取上一次发送诊断消息时间
 * @return Unix时间戳
 */
std::chrono::steady_clock::time_point getLastTime()
{
    std::unique_lock<std::mutex> lock{g_timePointMutex};
    return  g_lastTesterPresentTimePoint;
}

/**
 * @brief setLastTime 加锁更新最新发送的诊断消息时间
 */
void setLastTime()
{
    std::unique_lock<std::mutex> lock{g_timePointMutex};
    g_lastTesterPresentTimePoint=std::chrono::steady_clock::now();
}

/**
 * @brief testerPresent 保持扩展会话，间隔一秒钟发送一次保持数据
 * @param channelName LIN 通道名
 */
void testerPresent(const string channelName)
{
    c_uint8_t requestData[]{0x3E,0x00};//诊断数据,切换到扩展会话
    const c_uint16_t &dataLen{sizeof(requestData)};
    c_uint8_t enableNad7f{false};//是否使用NAD 7F发次此诊断请求，使用场景较少，一般为false
    c_uint32_t  maxSendReqTime{1000};//如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    c_uint8_t   needResp{true};//需要ECU回复正响应数据是为true，如果抑制正响应，此值要设为false
    c_uint16_t recvRespDelay{200};//ms，从发送完3C数据到发送3D之间间隔的时间(P2Time)
    c_uint32_t  maxRecvRespTime{3000};//等待诊断响应的最长时间
    c_uint32_t  maxTimeIfNRC78{5000};//如果收到否定响应78后继续等待的时间，超时则判定为诊断失败
    c_uint8_t  recvNRC78Times{0};//在函数内部收到0x78的次数，即等待响应的次数
    c_uint8_t respNad{0};        //ECU的NAD
    c_uint8_t  respData[4095]{0};//响应数据缓冲区，UDS一包最长为4095字节，所以此处一次性申请足够的空间存储
    c_uint16_t respDataLen{4095};//响应数据长度，必须和respData数组长度一致
    while(!diagFinished)
    {
        if((std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-getLastTime()).count()>3800))
        {
            //请求进入扩展会话
            auto &&ret{SDev_SendDoLinDataWaitResp(channelName.c_str(),requestData,dataLen,enableNad7f,maxSendReqTime,needResp,recvRespDelay,maxRecvRespTime,maxTimeIfNRC78,&recvNRC78Times,&respNad,respData,&respDataLen)};
            if(ret!=FunctionReturnCode::SUCCESS)
            {
                cout<<"Send tester present failed.error code="<<ret<<endl;
            }
            else
            {
                setLastTime();
            }
        }
        else
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));//线程休眠100毫秒
        }
    }
}

/**
 * @brief startTesterPresent 启动会话保持子线程
 * @param channelName 会话保持命令发送LIN通道
 * @return 指向子线程对象的智能指针
 */
shared_ptr<thread> startTesterPresent(const string &channelName)
{
    shared_ptr<thread> testerPresentThread{new thread(testerPresent,channelName)};//在子线程中周期性发送保持会话
    return testerPresentThread;
}

/**
 * @brief startReadDtc 读取DTC
 * @param channelName 通道名称
 */
void startReadDtc(const string &channelName)
{
    int cycleCount{100};//读取100次DTC
    vector<c_uint8_t> readDtcCmd{0x19,0x03,0x08};//诊断数据,读取DTC
    while (cycleCount>0)
    {
        auto ret{sendDoLinData(channelName,readDtcCmd)};
        if(ret.empty())
        {
            cout<<"Read DTC Failed."<<endl;
        }
        else
        {
            if(ret[0]==0x59)
            {
                cout<<"Read DTC success.DTC=";
                for(auto i{ret.cbegin()+2};i!=ret.cend();++i)
                {
                    cout<<std::hex<<(int)*i;
                }
                cout<<endl;
            }
            else
            {
                cout<<"Read DTC failed.response=";
                for(auto i{ret.cbegin()};i!=ret.cend();++i)
                {
                    cout<<std::hex<<(int)*i;
                }
                cout<<endl;
            }
        }
        //std::this_thread::sleep_for(std::chrono::milliseconds(5000));
        --cycleCount;
    }
    //如果还要继续诊断则继续调用 SDev_SendDoLinDataWaitResp
}

/**
 * @brief runDiagnosticWork 开始诊断部分
 * @param channelName 进行诊断的LIN 通道
 */
void runDiagnosticWork(const string &channelName)
{
    c_int8_t enableReceive{true};//使能通道接收数据
    auto ret{SDev_EnableRecvByLinChn(channelName.c_str(),enableReceive)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_EnableRecvByLinChn:"<<ret<<endl;
        return;
    }
    //4.请求进入扩展会话.请求密钥，计算key并发送，解锁扩展会话
    if(enterExtendedDiagnosticSession(channelName))//进入扩展会话
    {
        cout<<"Enter extended diagnostics session success."<<endl;
        //5.启动子线程：在诊断空闲时周期性发送保持会话命令（3E 00）
        auto &&testerPresentThread{startTesterPresent(channelName)};

        //6.读取一百次DTC数据.(19服务)
        startReadDtc(channelName);//读取DTC

        diagFinished=true;//设置标志位，结束会话保持子线程
        testerPresentThread->join();//等待子线程执行完成
    }
    else
    {
        cout<<"Enter extended diagnostics session failed."<<endl;
    }
}

//本Demo演示使用SDK的API开发LIN诊断的流程。用户可基于此DEMO流程，添加自己的业务逻辑。
int main()
{
    int ret{-1};//接口返回值，0为成功，其他请详细查阅SDev_Types.h
    //1.初始化库并启动驱动程序
    ret=initLibAndStartSDeviceManager();
    if(ret)
    {
        cout<<"启动SDeviceManager失败，请检查路径是否有误"<<endl;
        return 1;
    }

    //2.初始化设备：打开LIN通道，设定通信参数。
    string lin1{"LIN1"};
    ret=openAndConfigureLinChannel(lin1);
    if(ret)
    {
        cout<<"打开端口失败，请检查端口是否存在"<<endl;
        exitDemo(lin1);
        return 2;
    }

    //3.设定诊断传输层相关的参数
    ret=setDoLinParameters(lin1);
    if(ret)
    {
        cout<<"设置诊断参数失败，请检查设备连接状态"<<endl;
        exitDemo(lin1);
        return 3;
    }

    //开始诊断
    runDiagnosticWork(lin1);

    //7.结束诊断，退出程序
    exitDemo(lin1);
    return 0;
}

