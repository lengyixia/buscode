#include "SDev_Common.h"
#include "SDev_CAN.h"
#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <mutex>
#include <atomic>
#include <memory>

/*
 * Demo实现的功能：展示使用SDeviceLib的API开发CAN诊断的流程。
 * 用户可基于此DEMO流程，开发自己的业务逻辑。
具体实现：
1.初始化库并启动驱动程序
2.初始化设备：打开CAN通道，设定通信参数
3.检查总线通信状态（如果用户通过其他途径确认总线正常，此步可忽略）
4.设定诊断传输层ISO15765-2相关的参数
5.请求进入扩展会话.请求密钥，计算key并发送，解锁扩展会话
6.启动子线程：在诊断空闲时周期性发送保持会话命令（3E 00）
7.读取一百次DTC数据(19服务)
8.结束诊断，退出程序

Demo运行条件：
1.连接上鼎煜汽车Wizbus设备
2.其中一个端口的名称为CAN1
3.CAN1端口连接着被诊断ECU(如无实际ECU可使用鼎煜汽车模拟ECU代替)
4.编译条件：C++11及以上版本
*/

using  namespace std;
std::atomic<bool> g_DiagFinished{false};//诊断结束标志位
std::atomic<bool> g_enableTesterPresent{false};//是否使能发送Tester present 命令
std::chrono::steady_clock::time_point g_lastTesterPresentTimePoint{std::chrono::steady_clock::now()};
std::mutex g_timePointMutex;

/**
 * @brief sendDocanData 发送诊断数据
 * @param channelName CAN 通道名称
 * @param requestData 请求数据
 * @param enableDoCanFdBrs 使用CAN FD诊断时是否使能可变波特率
 * @return 诊断响应数据，诊断失败时返回空内容
 */
vector<c_uint8_t> sendDocanData(const string &channelName,vector<c_uint8_t> &requestData,const bool &enableDoCanFdBrs)
{
    {
        std::unique_lock<std::mutex> guard{g_timePointMutex};
        g_lastTesterPresentTimePoint=std::chrono::steady_clock::now();
    }
    c_uint8_t enableBrs{enableDoCanFdBrs};//使用CAN FD时是否使用可变波特率
    c_uint32_t  maxSendReqTime{1000};//如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    c_uint8_t   needResp{true};//需要ECU回复响应时设为true，不需要响应时设为false（如抑制正响应）。
    c_uint32_t  maxRecvRespTime{3000};//等待收到第一个诊断响应的最长时间
    c_uint32_t  maxTimeIfNRC78{5000};//如果收到ECU第一个响应是否定响应0x78后继续等待的时间，超时则判定为诊断失败
    c_uint8_t  recvNRC78{0};//在函数内部收到0x78的次数，即等待响应的次数
    c_uint8_t  respData[4095]{0};//响应数据缓冲区
    c_uint16_t respDataLen{4095};//响应数据长度
    auto ret{SDev_SendDoCanDataWaitResp(channelName.c_str(),requestData.data(),requestData.size(),enableBrs,maxSendReqTime,needResp,maxRecvRespTime,maxTimeIfNRC78,&recvNRC78,respData,&respDataLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        CodeString errstring;
        parseReturnCodeToString(ret,errstring);
        cout<<"Send and recive DoCan data failed.error code="<<string(errstring)<<endl;
        return vector<c_uint8_t>();
    }
    else
    {
        return vector<c_uint8_t>(respData,respData+respDataLen);
    }
}

/**
 * @brief getLastTime 加锁获取上一次发送CAN 消息时间
 * @return 取上一次发送CAN 消息时间
 */
std::chrono::steady_clock::time_point getLastTime()
{
    std::unique_lock<std::mutex> lock{g_timePointMutex};
    return  g_lastTesterPresentTimePoint;
}

/**
 * @brief setLastTime 加锁更新时间
 */
void setLastTime()
{
    std::unique_lock<std::mutex> lock{g_timePointMutex};
    g_lastTesterPresentTimePoint=std::chrono::steady_clock::now();
}

/**
 * @brief testerPresent 保持扩展会话，间隔一秒钟发送一次保持数据
 * @param channel CAN 通道名
 * @param enableDoCanFdBrs 是否使能CAN FD可变波特率
 */
void testerPresent(const string channelName,const bool enableDoCanFdBrs)//改成定时器
{
    vector<c_uint8_t> requestData{0x3E,0x00};//诊断数据,保持会话
    c_uint8_t enableBrs{enableDoCanFdBrs};//使用CAN FD时是否使用可变波特率
    c_uint32_t  maxSendReqTime{1000};//如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    c_uint8_t   needResp{true};//需要ECU回复响应时设为true，不需要响应时设为false（如抑制正响应）。
    c_uint32_t  maxRecvRespTime{3000};//等待收到第一个诊断响应的最长时间
    c_uint32_t  maxTimeIfNRC78{5000};//如果收到ECU第一个响应是否定响应0x78后继续等待的时间，超时则判定为诊断失败
    c_uint8_t  recvNRC78{0};//在函数内部收到0x78的次数，即等待响应的次数
    c_uint8_t  respData[4095]{0};//响应数据缓冲区
    c_uint16_t respDataLen{4095};//响应数据长度

    while(!g_DiagFinished)//读取完DTC后退出会话保持
    {
        if((std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-getLastTime()).count()>3800))
        {
            auto &&ret{SDev_SendDoCanDataWaitResp(channelName.c_str(),requestData.data(),requestData.size(),enableBrs,maxSendReqTime,needResp,maxRecvRespTime,maxTimeIfNRC78,&recvNRC78,respData,&respDataLen)};
            if(ret!=0)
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
 * @brief openCanChannel 打开用于诊断的端口并设置总线参数
 * @param channelName 通道名
 * @return 成功返回0，失败返回1
 */
int openAndConfigureCanChannel(const string &channelName)
{
    c_uint16_t bufferSize{2000};//CAN1通道可缓存2000帧消息
    //打开CAN通道
    auto &&ret{SDev_OpenCanChn(channelName.c_str(),bufferSize)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_OpenCanChn:"<<ret<<endl;
        return ret;
    }

    //设定是否启用CAN FD和BRS.设备出厂时默认启动CANFD和BRS
    c_uint8_t enableCanfd{true};//启用CAN FD功能
    c_uint8_t enableCanfdBrs{true};//启用可变波特率功能
    ret=SDev_SetCanfdOption(channelName.c_str(),enableCanfd,enableCanfdBrs);//使能CAN1 CANFD功能，启用数据域可变波特率
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_EnableRecvByCanChn:"<<ret<<endl;
        return ret;
    }
    //设置CAN总线仲裁段波特率,设备出厂时默认值500Kbps，如果波特率与ECU不匹配将导致通信失败可选
    ret=SDev_SetCanBaudrate(channelName.c_str(),BAUDRATE_500000);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetCanBaudrate:"<<ret<<endl;
        return ret;
    }
    //设置CAN FD数据段波特率，默认2Mbps
    ret=SDev_SetCanDataBaudrate(channelName.c_str(),BAUDRATE_2000000);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetCanDataBaudrate:"<<ret<<endl;
        return ret;
    }

    //设置采样点的过程为可选，如被诊断ECU和WIZBUS总线已经可正常通信，可跳过这一步，
    //也可使用BusSimulyzer设置采样点,如采样点设置错误可能会无法通信或者通信不稳定
    //如默认值不符合需求，到BusSimulyzer->Hardware Setting->CAN Settings获取相应参数
    //设备出厂时仲裁段默认采样点85%，数据段默认采样点85%

    //设置仲裁段采样点为80%
    SamplePoint samplePoint;
    samplePoint.baudrate=BAUDRATE_500000;//按自己的需求修改仲裁段波特率和采样点
    samplePoint.sample=80.0;
    samplePoint.pro_seg=0;
    samplePoint.phase_seg1=14;
    samplePoint.phase_seg2=3;
    samplePoint.preDivider=3;
    samplePoint.rJumpwidth=1;
    c_uint8_t userCustomSamplePoint{true};//使用用户自定义的采样点
    c_uint8_t isDataField{false};//设置仲裁段

    samplePoint.baudrate=BAUDRATE_500000;
    ret=SDev_SetCanSamplePoint(channelName.c_str(),&samplePoint,userCustomSamplePoint,isDataField);//2，设置总线仲裁段波特率和采样点
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetCanSamplePoint:"<<ret<<endl;
        return ret;
    }
    //设置数据段采样点为80%
    isDataField=true;
    samplePoint.baudrate=BAUDRATE_2000000;//1，按自己的需求修改数据域波特率和采样点
    samplePoint.sample=80.0;
    samplePoint.pro_seg=0;
    samplePoint.phase_seg1=14;
    samplePoint.phase_seg2=3;
    samplePoint.preDivider=0;
    samplePoint.rJumpwidth=1;
    ret=SDev_SetCanSamplePoint(channelName.c_str(),&samplePoint,userCustomSamplePoint,isDataField);//2，设置总线仲裁段波特率和采样点
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetCanSamplePoint:"<<ret<<endl;
        return ret;
    }

    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief checkBusState 检查总线是否通路，发送一千帧消息，然后检测是否有错误帧，如果没有错误帧则总线连接正常
 * @param channelName 通道名，比如CAN1
 * @param isCanfd 是否检验CAN FD
 * @return 0=总线连接正常，1=总线连接异常
 */
// int checkCanBusState(const string &channelName,const bool &isCanfd)
// {
//     SDev_MessageFilter filter;
//     c_uint32_t messageId{0x11};
//     filter.filterMode=FilterMode::White;//白名单模式
//     MessageID idWhitelist;
//     idWhitelist.canId=messageId;
//     filter.protocol=CanAndCanfd;
//     filter.directionFilter=OnlyTx;
//     filter.filterType=FilterType::IdList;
//     filter.idLeng=1;
//     filter.idList=&idWhitelist;
//     auto ret{SDev_SetRecvFilter(channelName.c_str(),&filter)};//总线添加过滤器，使其只接收到id为0x11的帧
//     if(ret!=FunctionReturnCode::SUCCESS)
//     {
//         cout<<"SDev_SetRecvFilter:"<<ret<<endl;
//         return SDev__FAIL;
//     }
//     ret=SDev_ClearRecvQueue(channelName.c_str());//清空通道原有消息
//     if(ret!=FunctionReturnCode::SUCCESS)
//     {
//         cout<<"SDev_ClearRecvQueue:"<<ret<<endl;
//         return SDev__FAIL;
//     }
//     c_uint8_t data1[]{0x11,0x22,0x33};
//     c_uint8_t sendCanfd{isCanfd};//是否发送CAN FD消息

//     c_uint8_t flag{0};
//     c_uint32_t id{0};
//     c_uint8_t data0[100]{0};
//     c_uint8_t dataLen0{100};
//     c_uint64_t timeStamp{0};
//     c_uint16_t errCode{0};
//     c_uint32_t maxWaitTime{3000};

//     int isSuccess{FunctionReturnCode::SUCCESS};
//     for(int frameCount{0};frameCount!=1000;++frameCount)
//     {
//         ret=SDev_SendCanDataMsg(channelName.c_str(),messageId,data1,sizeof(data1),sendCanfd);//发送一个消息，sendCanfd=1，发送CAN FD，sendCanfd=0发送CAN
//         if(ret!=FunctionReturnCode::SUCCESS)
//         {
//             cout<<"SDev_SendCanDataMsg "<<ret<<endl;
//             isSuccess=SDev__FAIL;
//             break;
//         }
//         ret=SDev_RecvCanMsg(channelName.c_str(),&flag,&id,data0,&dataLen0,&timeStamp,&errCode,maxWaitTime);//接收消息
//         if(ret!=FunctionReturnCode::SUCCESS)
//         {
//             cout<<"SDev_RecvCanMsg "<<ret<<endl;
//             isSuccess=SDev__FAIL;
//             break;
//         }
//         if(id!=messageId||errCode!=0||data0[0]!=0x11)//检测是否发生错误
//         {
//             cout<<"send can frame errCode="<<errCode<<endl;
//             cout<<"Check hardware connection and bus parameter please."<<endl;
//             isSuccess=SDev__FAIL;
//             break;
//         }
//     }
//     ret=SDev_ClearRecvFilter(channelName.c_str());//检验完成后清空总线过滤器
//     if(ret!=FunctionReturnCode::SUCCESS)
//     {
//         cout<<"SDev_ClearRecvFilter:"<<ret<<endl;
//         return SDev__FAIL;
//     }
//     return isSuccess;
// }

/**
 * @brief unlock 解锁ECU
 * @param channelName 通信CAN通道名称
 * @param dllPath 计算Key的dll路径
 * @param enableCanFdBrs 是否使用CAN FD可变波特率
 * @return true=解锁成功，false=解锁失败
 */
bool unlock(const string &channelName,const string &dllPath,const bool &enableCanFdBrs)
{
    c_uint8_t enableBrs{enableCanFdBrs};//使用CAN FD时是否使用可变波特率
    c_uint32_t  maxSendReqTime{1000};//如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    c_uint8_t   needResp{true};//需要ECU回复切换成功的消息
    c_uint32_t  maxRecvRespTime{3000};//等待诊断响应的最长时间
    c_uint32_t  maxTimeIfNRC78{5000};//收到78命令后最长的等待时间，超时则判定为诊断失败
    c_uint8_t  recvNRC78{0};//在函数内部收到0x78的次数，即等待响应的次数
    c_uint8_t  respData[64]{0};//响应数据缓冲区
    c_uint16_t respDataLen{64};//响应数据长度

    c_uint8_t requestSeedData[]{0x27,0x01};//请求种子
    c_uint16_t requestSeedDataLen{sizeof(requestSeedData)};
    //发送请求种子请求
    auto &&ret{SDev_SendDoCanDataWaitResp(channelName.c_str(),requestSeedData,requestSeedDataLen,enableBrs,maxSendReqTime,needResp,maxRecvRespTime,maxTimeIfNRC78,&recvNRC78,respData,&respDataLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"Request seed failed.error code="<<ret<<endl;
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
            ret=SDev_SendDoCanDataWaitResp(channelName.c_str(),sendKeyData.data(),sendKeyData.size(),enableBrs,maxSendReqTime,needResp,maxRecvRespTime,maxTimeIfNRC78,&recvNRC78,respData,&respDataLen);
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
            return false;
        }
    }
    return false;
}

/**
 * @brief enterExtendedDiagnosticSession 进入扩展会话，解锁
 * @param channelName 通道名称
 * @param enableCanFdBrs 是否使能CAN FD可变波特率
 * @return
 */
bool enterExtendedDiagnosticSession(const string &channelName,const bool &enableCanFdBrs)//回复数据返回出去
{
    c_uint8_t data[]{0x10,0x03};//诊断数据,切换到扩展会话
    const c_uint16_t &dataLen{sizeof(data)};
    c_uint8_t enableBrs{enableCanFdBrs};//使用CAN FD时是否使用可变波特率
    c_uint32_t  maxSendReqTime{1000};//如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    c_uint8_t   needResp{true};//需要ECU回复切换成功的消息
    c_uint32_t  maxRecvRespTime{3000};//等待诊断响应的最长时间
    c_uint32_t  maxTimeIfNRC78{5000};//收到78命令后最长的等待时间，超时则判定为诊断失败
    c_uint8_t  recvNRC78{0};//在函数内部收到0x78的次数，即等待响应的次数
    c_uint8_t  respData[64]{0};//响应数据缓冲区
    c_uint16_t respDataLen{64};//响应数据长度
    //请求进入扩展会话
    auto &&ret{SDev_SendDoCanDataWaitResp(channelName.c_str(),data,dataLen,enableBrs,maxSendReqTime,needResp,maxRecvRespTime,maxTimeIfNRC78,&recvNRC78,respData,&respDataLen)};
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
            //----------在demo程序中计算密钥的DemoGenerateKey.dll放在SDL路径的上一层，
            //在demo中使用的相对路径去查找dll，用户在使用时,需替换成自己的密钥dll，
            //也可以直接指定绝对路径
            char dllPathBuffer[1000]{0};
            c_uint16_t dllPathLen{1000};
            auto ret{getDllPath(dllPathBuffer,dllPathLen)};//获取SDeviceLib.dll路径
            if(ret!=FunctionReturnCode::SUCCESS)
            {
                cout<<"getDllPath:"<<ret<<endl;
                return false;
            }
            std::string seedAndKeyDllPath{dllPathBuffer};
            //根据SDeviceLib.dll和DemoGenerateKey.dll相对路径获取DemoGenerateKey.dll的绝对路径
            seedAndKeyDllPath.append("\\..\\..\\..\\demodatabase\\DemoGenerateKey.dll");
            cout<<"seedAndKeyDllPath:"<<seedAndKeyDllPath<<endl;
            //---------------------------
            return unlock(channelName,seedAndKeyDllPath,enableCanFdBrs);
        }
        else//只是返回普通否定响应则判断为进入扩展会话失败
        {
            return false;
        }
    }
}

/**
 * @brief setDoCanParameters 设置诊断数据
 * @param channelName 通道名称
 * @return 0=都设置成功，其他=设置失败
 */
int setDoCanParameters(const string &channelName)
{
    //使能端口诊断功能并设置是否使用CANFD诊断
    c_uint8_t enableDoCan{true};
    c_uint8_t enableDoCanFd{true};
    //DLC:设定在发送诊断帧时每帧帧的DLC，CAN通常为8，CAN FD时设定需符合CAN FD帧长度规则
    c_uint8_t dataLengthCode{64};
    auto &&ret{SDev_EnableDoCanByChn2(channelName.c_str(),enableDoCan,enableDoCanFd,dataLengthCode)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_EnableDoCanByChn2:"<<ret<<endl;
        return ret;
    }

    //设置诊断通信的CAN ID
    c_uint32_t reqId = 0x1;
    c_uint32_t resId = 0x2;
    ret = SDev_SetDoCanIds(channelName.c_str(),reqId,resId);//设置ID,必须与ECU对应
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetDoCanIds:"<<ret<<endl;
        return ret;
    }

    //设置诊断通信中的padding
    c_uint8_t requestFramePaddingData{0xcc};
    c_uint8_t enableRequestFramePadding{false};
    c_uint8_t flowControlPaddingData{0xcc};
    c_uint8_t enableFlowControlPadding{false};
    ret=SDev_SetDoCanPadding2(channelName.c_str(),enableRequestFramePadding,requestFramePaddingData,enableFlowControlPadding,flowControlPaddingData);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"DySetDoCANPadding:"<<ret<<endl;
        return ret;
    }

    //如需设置扩展ID
    // c_uint8_t reqExtId{0x11};//请求扩展ID
    // c_uint8_t enableReqExtId{false};//不使能
    // ret=SDev_SetDoCanReqExtId(channelName.c_str(),reqExtId,enableReqExtId);//设置请求扩展ID，可选
    // if(ret!=SDev__SUCCESS)
    // {
    //     cout<<"SDev_SetDoCanReqExtId:"<<ret<<endl;
    //     return SDev__FAIL;
    // }

    // c_uint8_t respExtId{0x22};//回复扩展ID
    // c_uint8_t enableRespExtId{false};//不使能
    // ret=SDev_SetDoCanRespExtId(channelName.c_str(),0x22,false);//设置回复扩展ID，可选
    // if(ret!=SDev__SUCCESS)
    // {
    //     cout<<"SDev_SetDoCanRespExtId:"<<ret<<endl;
    //     return SDev__FAIL;
    // }

    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief exitDemo 退出应用
 * @param channelName CAN通道名称
 */
void exitDemo(const string &channelName)
{
    //结束诊断流程
    c_uint8_t dataLengthCode{64};//一帧消息的字节数
    bool openDoCanfd{false};//关闭CAN FD诊断功能
    auto &&ret{SDev_EnableDoCanCanfd(channelName.c_str(),openDoCanfd,dataLengthCode)};
    cout<<"SDev_EnableDoCanCanfd:"<<std::dec<<(c_int32_t)ret<<endl;

    c_uint8_t enableDoCan{false};
    ret=SDev_EnableDoCanByChn(channelName.c_str(),enableDoCan);//关闭通道DoCan功能
    cout<<"SDev_EnableDoCanByChn:"<<std::dec<<(c_int32_t)ret<<endl;

    ret=SDev_CloseCanChn(channelName.c_str());//关闭通道
    cout<<"SDev_CloseCanChn:"<<std::dec<<ret<<endl;

    ret=SDev_LibExit();//清除连接、结束后台线程等
    cout<<"SDev_LibExit:"<<std::dec<<ret<<endl;
}

/**
 * @brief startTesterPresent 启动会话保持子线程
 * @param channelName 会话保持命令发送CAN通道
 * @param enableDoCanFdBrs 是否使能CAN FD可变波特率
 * @return
 */
shared_ptr<thread> startTesterPresent(const string &channelName,const bool &enableDoCanFdBrs)
{
    shared_ptr<thread> testerPresentThread{new thread(testerPresent,channelName,enableDoCanFdBrs)};//在子线程中周期性发送保持会话
    return testerPresentThread;
}

/**
 * @brief startReadDtc 读取DTC
 * @param channelName 通道名称
 * @param enableDoCanFdBrs 是否启用CAN FD可变波特率
 */
void startReadDtc(const string &channelName,const bool &enableDoCanFdBrs)
{
    int cycleCount{100};//读取100次DTC
    vector<c_uint8_t> readDtcCmd{0x19,0x03,0x08};//诊断数据,读取DTC
    while (cycleCount>0)
    {
        auto &&ret{sendDocanData(channelName,readDtcCmd,enableDoCanFdBrs)};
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
    //如果还要继续诊断则继续调用 SDev_SendDoCanDataWaitResp
}

/**
 * @brief runDiagnosticWork 开始诊断部分
 * @param channelName 进行诊断的CAN 通道
 */
void runDiagnosticWork(const string &channelName)
{
    c_int8_t enableReceive{true};
    auto &&ret{SDev_EnableRecvByCanChn(channelName.c_str(),enableReceive)};//使能通道接收数据
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_EnableRecvByCanChn:"<<ret<<endl;
        return;
    }

    bool enableDoCanFdBrs{true};//针对CAN FD诊断时是否启用可变波特率
    //5.请求进入扩展会话.请求密钥，计算key并发送，解锁扩展会话
    if(enterExtendedDiagnosticSession(channelName,enableDoCanFdBrs))//进入扩展会话
    {
        cout<<"Enter extended diagnostics session success."<<endl;
        //6.启动子线程：在诊断空闲时周期性发送保持会话命令（3E 00）
        auto testerPresentThread=startTesterPresent(channelName,enableDoCanFdBrs);

        //7.读取一百次DTC数据(19服务)
        startReadDtc(channelName,enableDoCanFdBrs);

        g_DiagFinished=true;//设置标志位，结束会话保持子线程
        if(testerPresentThread->joinable())
            testerPresentThread->join();//等待子线程执行完成
    }
    else
    {
        cout<<"Enter extended diagnostics session failed."<<endl;
    }
}

/**
 * @brief initLibAndStartSDeviceManager 初始化SDeviceManager库函数并启动SDeviceManager
 * @return 0=成功，其他=失败
 */
int initLibAndStartSDeviceManager()
{
    //根据dll所在路径获取SDeviceManager路径，实际使用需根据SDeviceLib.dll和SDeviceManager相对路径改为SDeviceManager实际的目录
    //也可以直接使用BusSimulyzer目录下的SDeviceManager程序
    char SDeviceManagerPathBuffer[1000]{0};
    c_uint16_t SDeviceManagerPathBufferLen{1000};
    auto &&ret{getDllPath(SDeviceManagerPathBuffer,SDeviceManagerPathBufferLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"getDllPath:"<<ret<<endl;
        return ret;
    }
    std::string SDeviceManagerPath{SDeviceManagerPathBuffer};
    cout<<"SDeviceManagerPath:"<<SDeviceManagerPath<<endl;
    SDeviceManagerPath.append("\\..\\..\\SDeviceManager\\SDeviceManager.exe");//SDeviceManager相对路径
    cout<<"SDeviceManagerPath:"<<SDeviceManagerPath<<endl;
    bool hideSDeviceManagerGui{true};//以后台服务的形式启动SDeviceManager
    ret = SDev_LibInitExt(SDeviceManagerPath.c_str(),hideSDeviceManagerGui);//初始化库并启动驱动SDeviceManager，调用其他函数前必须先调用这个函数
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_LibInitExt:"<<ret<<endl;
        return ret;
    }

    return FunctionReturnCode::SUCCESS;
}

//Demo实现的功能：展示使用SDeviceLib的API开发CAN诊断的流程,用户可基于此DEMO流程，开发自己的业务逻辑。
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

    //2.初始化设备：打开CAN通道，设定通信参数
    string can1{"CAN1"};
    ret=openAndConfigureCanChannel(can1);
    if(ret)
    {
        cout<<"打开端口失败，请检查端口是否存在"<<endl;
        exitDemo(can1);
        return 2;
    }

    //3.检查总线通信状态（如果用户通过其他途径确认总线正常，此步可忽略）
    // bool ifUseCanfdToDiag{false};//如果用户需使用CAN FD诊断，请将此值设为true
    // ret=checkCanBusState(can1,ifUseCanfdToDiag);
    // if(ret)
    // {
    //     cout<<"检测到通信不正常，请确认总线参数是否和被诊断设备一致"<<endl;
    //     exitDemo(can1);
    //     return 3;
    // }

    //4.设定诊断传输层ISO15765-2相关的参数
    ret=setDoCanParameters(can1);
    if(ret)
    {
        cout<<"设置诊断参数失败，请检查设备连接状态"<<endl;
        exitDemo(can1);
        return 4;
    }

    //开始诊断
    runDiagnosticWork(can1);

    //8.结束诊断，退出程序
    exitDemo(can1);
    return 0;
}

