#include "SDev_Common.h"
#include "SDev_CAN.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <thread>
#include <atomic>
/*
 * Demo功能：
1.展示发送和接收dbc数据库中的CAN消息，接收消息可以通过handle合并多路通道接收，也可以通过chn通道名接收
  用户可以根据自己的场景选择。本例中通过RECV_MSG_BY_HANDLE宏控制
2.初始化库并启动驱动程序
3.打开CAN1 CAN2两个通道,并设置通信参数
4.使能两个通道接收消息
5.加载数据库到两个通道
6.将数据库中的消息边发边收，循环发送一遍数据库中所有消息
7.卸载通道上加载好的数据库
8.关闭CAN1 CAN2,退出库

运行条件：
1.连接上鼎煜汽车仿真设备并打开SDeviceManager
2.有名称为CAN1和CAN2的两个通道，且可互相通信
3.编译条件：C++11及以上
*/

#define RECV_MSG_BY_HANDLE
using namespace std;

std::atomic<bool> stop_flag(false); // 线程安全的标志位
/**
 * @brief initLibAndStartSDeviceManager 初始化SDeviceManager库函数并启动SDeviceManager
 * @return 0=成功，其他=失败
 */
int initLibAndStartSDeviceManager()
{
    //根据dll所在路径获取SDeviceManager路径，实际使用需根据SDeviceLib.dll和SDeviceManager相对路径改为SDeviceManager实际的路径
    char SDeviceManagerPathBuffer[1000]{0};//缓冲区
    c_uint16_t SDeviceManagerPathBufferLen{1000};//缓冲区长度
    auto ret{getDllPath(SDeviceManagerPathBuffer,SDeviceManagerPathBufferLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"getDllPath:"<<ret<<endl;
        return ret;
    }
    std::string SDeviceManagerPath{SDeviceManagerPathBuffer};
    SDeviceManagerPath.append("\\..\\..\\SDeviceManager\\SDeviceManager.exe");//SDeviceManager相对路径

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
 * @brief openCanChannel 打开用于诊断的端口并设置总线参数
 * @param channelNames 通道名
 * @return 成功返回0，失败返回其他
 */
int openAndConfigureCanChannel(const vector<string> &channelNames)
{
    c_uint16_t bufferSize{2000};//CAN通道接收缓冲区大小为2000帧消息
    for(const auto &channelName:channelNames)
    {
        auto ret{SDev_OpenCanChn(channelName.c_str(),bufferSize)};//打开CAN通道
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
        samplePoint.baudrate=BAUDRATE_500000;//1，按自己的需求修改仲裁段波特率和采样点
        samplePoint.sample=80.0;//采样点
        samplePoint.pro_seg=0;
        samplePoint.phase_seg1=14;
        samplePoint.phase_seg2=3;
        samplePoint.preDivider=3;
        samplePoint.rJumpwidth=1;
        c_uint8_t userCustomSamplePoint{true};//使用用户自定义的采样点
        c_uint8_t isDataField{false};//设置仲裁段

        samplePoint.baudrate=BAUDRATE_500000;//波特率
        ret=SDev_SetCanSamplePoint(channelName.c_str(),&samplePoint,userCustomSamplePoint,isDataField);//2，设置总线仲裁段波特率和采样点
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"SDev_SetCanSamplePoint:"<<ret<<endl;
            return ret;
        }
        //设置数据段采样点为80%
        isDataField=true;//设置CAN FD数据域采样点
        samplePoint.baudrate=BAUDRATE_2000000;//1，按自己的需求修改数据域波特率和采样点
        samplePoint.sample=80.0;//采样点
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
    }
    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief exitDemo 退出应用
 * @param channelNames CAN通道名称
 */
void exitDemo(const vector<string> &channelNames)
{
    for(const auto &channelName:channelNames)
    {
        auto ret{SDev_CloseCanChn(channelName.c_str())};//关闭通道
        cout<<"SDev_CloseCanChn:"<<std::dec<<ret<<endl;
    }
    auto ret{SDev_LibExit()};//清除连接、结束后台线程等
    cout<<"SDev_LibExit:"<<std::dec<<ret<<endl;
}

/**
 * @brief enableChannelReceive 使能通道接收消息
 * @param channelNames 通道名称
 * @return 成功返回0，失败返回其他
 */
int enableChannelReceive(const vector<string> &channelNames)
{
    c_int8_t enableReceive{true};//使能接收消息
    for(const auto &channelName:channelNames)
    {
        auto &&ret{SDev_EnableRecvByChn(channelName.data(),enableReceive)}; //使能通道接收数据
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"SDev_EnableRecvByChn:"<<ret<<endl;
            return ret;
        }
    }
    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief unloadDbc 卸载已经加载的数据库
 * @param channel1 被卸载通道1名称
 * @param channel2 被卸载通道2名称
 */
void unloadDbc(const string &channel1,const string &channel2)
{
    auto ret{SDev_UnloadCanDbFile(channel1.c_str())};
    cout<<"SDev_UnloadCanDbFile1:"<<ret<<endl;

    SDev_UnloadCanDbFile(channel2.c_str());
    cout<<"SDev_UnloadCanDbFile2:"<<ret<<endl;
}

/**
 * @brief sendAndReceiveFrame 从一个通道发送消息并从另一个通道接收消息并显示消息数据
 * @param channel1 发送通道名
 * @param channel2 接收通道名
 * @param frameName 帧消息
 * @return 0=成功，其他=失败
 */
int sendFrame(const string &channel,const char *frameName)
{
    c_uint8_t enableCanFdAndBrs{0xc0};//bit7: =1表示使用了canfd传输, bit6: =1 表示使用了可变波特率
    auto &&ret{SDev_SendCanFrame(channel.c_str(),frameName/*帧名称*/,enableCanFdAndBrs)};//使用消息在数据库中的名称发送一帧消息
    return ret;
}

/**
 * @brief changeFirstSignalInFrame 修改帧的第一个信号值
 * @param channel1 通道名称
 * @param frameName 帧名
 * @return 0=成功，其他=失败
 */
int changeFirstSignalInFrame(const string &channel1,const char *frameName)
{
    char signalsName[500][120]{{0}};//dbc数据库中所有消息的帧名称缓冲区，帧名称最长为120字节
    int signalsNameLen{500};//缓冲长度
    auto &&ret{SDev_GetCanSignalsInFrame(channel1.c_str(),frameName,signalsName,&signalsNameLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_GetCanSignalsInFrame:"<<dec<<ret<<endl;
        return ret;
    }
    if(signalsNameLen>0)
    {
        c_int64_t signalNewRawValue{1};
        ret=SDev_ChangeCanSignalRawValue(channel1.c_str(),frameName,signalsName[0],signalNewRawValue);
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            return ret;
        }
    }
    else
    {
        cout<<"Empty frame:"<<frameName<<endl;
    }
    return FunctionReturnCode::SUCCESS;
}


/**
 * @brief loadDbc 两个通道加载数据库
 * @param channel1 被加载数据的通道1名称
 * @param channel2 被加载数据的通道2名称
 * @return 成功返回0，失败返回其他
 */
int loadDbc(const string &channel1,const string &channel2)
{
    c_int8_t dllPathBuffer[500]{0};//SDeviceLib.dll路径缓冲
    c_uint16_t dllPathBufferLen{sizeof(dllPathBuffer)};//缓冲大小
    auto ret{getDllPath(dllPathBuffer,dllPathBufferLen)};//获取路径
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"getDllPath:"<<ret<<endl;
        return ret;
    }

    string dllPath{dllPathBuffer};
    auto dbcPath{dllPath+"\\..\\..\\..\\demodatabase\\demoDBC.dbc"};//使用SDeviceLib.dll路径获取dbc数据库路径
    ret=SDev_LoadCanDbFile(channel1.c_str(),dbcPath.c_str());//通道1加载数据库
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_LoadCanDbFile1:"<<ret<<endl;
        return ret;
    }

    ret=SDev_LoadCanDbFile(channel2.c_str(),dbcPath.c_str());//通道2加载数据库
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_LoadCanDbFile2:"<<ret<<endl;
        SDev_UnloadCanDbFile(channel1.c_str());
        return ret;
    }

    return FunctionReturnCode::SUCCESS;
}

std::thread startRecvByHandle(std::vector<std::string>& chns){

    auto f=[chns](){
        C_HANDLE  handle;
        c_uint16_t maxbuffer{1000}; //handle接收缓冲区大小
        auto ret{SDev_CreateRecvHandle(&handle,maxbuffer)}; //创建Handle用于接收消息
        if(ret != FunctionReturnCode::SUCCESS)
        {
            cout<<"SDev_CreateRecvHandle:"<<ret<<endl;
            return;
        }
        for(auto& ch:chns)
        {
            ret=SDev_BindChnToHandle(handle,ch.c_str());//绑定通道1到handle上
            if(ret != FunctionReturnCode::SUCCESS)
            {
                cout<<"SDev_BindChnToHandle:"<<ret<<endl;
                return;
            }
        }

        RxDataMessage message[100]{0};//接收消息缓冲数组
        c_uint32_t maxWaitTime{2000};//接收消息最长等待时间为2000ms，若为0则默认为10ms
        while(1)
        {
            if(stop_flag)//一直接收，直到该标志位被置位
                break;
            c_uint32_t bufferLen{100};
            ret = SDev_RecvMsgByHandle(handle,message,&bufferLen,maxWaitTime);//接收绑定到该句柄上的所有消息，一次性接收多帧消息
            if(ret == FunctionReturnCode::NO_MESSAGE_RECIEVED)//未接收到消息则继续循环，使用枚举
            {
                continue;
            }
            if(ret != FunctionReturnCode::SUCCESS)
            {
                cout<<"SDev_RecvMsgByHandle:"<<ret<<endl;
                return;
            }
            //打印接收到的消息
            for (auto i = 0; i!= bufferLen; i++)
            {
                cout << "handle receive message,"<<"chn:"<<message[i].chnName
                     <<",msg name:"<<message->frameName<<",data:";
                for (auto j = 0; j < message[i].dataLeng; ++j)
                {
                    cout << hex << setw(2) << setfill('0') << (int)message[i].data[j];
                }
                cout << endl;

            }
        }

    };

    return std::thread(f);
}

std::thread startRecvByChn(std::string& chn)
{
    SDev_EnableRecvByChn(chn.c_str(),true);
    auto f=[chn](){
        c_uint32_t maxWaitTime{0};//最大等待时间，0默认为10ms
        while(1)
        {
            if(stop_flag)//一直循环接收，直到标志位被置位
                break;
            c_uint32_t bufferLen{100};
            RxDataMessage message[100];//接收帧数组
            //maxWaitTime：如果接收缓冲区没数据，最长等待的时间
            //bufferLen： 传入用户分配的接收数据大小，传出实际接收到的数据的个数
            auto ret = SDev_RecvMsg(chn.c_str(),message,&bufferLen,maxWaitTime);
            if(ret == FunctionReturnCode::NO_MESSAGE_RECIEVED)//未接收到消息则继续循环，使用枚举
            {
                continue;
            }
            if(ret != FunctionReturnCode::SUCCESS)
            {
                cout<<"SDev_RecvMsg by channel:"<<ret<<endl;
                return;
            }

            for (auto i = 0; i < bufferLen; i++)
            {
                cout <<chn<< "receive message,msg name:"<<message[i].frameName<<"data:";
                for (auto j = 0; j < message[i].dataLeng; j++)
                {
                    cout << hex << setw(2) << setfill('0') << (int)message[i].data[j];
                }
                cout << endl;
            }
        }
    };
    return std::thread(f);
}

std::thread startSendMsgInDatabase(const string& chn){
    auto f=[chn]()
    {
        char msgsName[1000][120]{{0}};//dbc数据库中所有消息的帧名称缓冲区，帧名称最长为120字节
        int msgNumber{1000};//缓冲长度
        auto ret{SDev_GetAllCanFrameNames(chn.c_str(),msgsName,&msgNumber)};//获取帧名
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"SDev_GetAllCanFrameNames:"<<ret<<endl;
            return;
        }

        for(int i{0};i!=msgNumber-1;++i)
        {
            ret=sendFrame(chn,msgsName[i]);
            if(ret!=FunctionReturnCode::SUCCESS)
            {
                cout<<"send frame"<<msgsName[i]<< "fail:"<<dec<<ret<<endl;
                return;
            }
            //修改帧中的第一个信号的值
            ret=changeFirstSignalInFrame(chn,msgsName[i]);
            if(ret!=FunctionReturnCode::SUCCESS)
            {
                cout<<"change signal value fail:"<<dec<<ret<<endl;
                return;
            }

            ret=sendFrame(chn,msgsName[i]);
            if(ret!=FunctionReturnCode::SUCCESS)
            {
                cout<<"send frame"<<msgsName[i]<< "fail:"<<dec<<ret<<endl;
                return;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    };

    return std::thread(f);
}

//1.展示发送和接收dbc数据库中的CAN消息
int main(int argc, char *argv[])
{
    int ret{-1};//接口返回值，0为成功，其他请详细查阅SDev_Types.h
    std::thread recvThread;
    std::thread txThread;
    //2.初始化库并启动驱动程序
    ret=initLibAndStartSDeviceManager();
    if(ret)
    {
        cout<<"启动SDeviceManager失败，请检查路径是否有误"<<endl;
        return 1;
    }

    //3.打开CAN1 CAN2两个通道,并设置通信参数
    //假设收发的两个通道名称为CAN1 CAN2，实际使用时需改为实际通道名称，
    //实际通道名称见SDeviceManager界面，也可右击名称修改通道名
    string can1{"CAN1"};
    string can2{"CAN2"};
    vector<string> channelNames{can1,can2};
    ret=openAndConfigureCanChannel(channelNames);
    if(ret)
    {
        cout<<"打开端口失败，请检查端口是否存在"<<endl;
        exitDemo(channelNames);
        return 2;
    }

    //3.加载数据库到两个通道
    ret=loadDbc(can1,can2);
    if(ret)
    {
        cout<<"loadDbc:"<<ret<<endl;
        exitDemo(channelNames);
        return 4;
    }

    //开始接收线程
#ifdef RECV_MSG_BY_HANDLE
    recvThread=startRecvByHandle(channelNames);
#else
    recvThread=startRecvByChn(can2);

#endif
    //4.通过CAN1发送数据库中的帧，每帧发送2次，第二次发送前修改其中的信号值
    txThread=startSendMsgInDatabase(can1);

    //5.等待发送和接收完毕
    txThread.join();
    std::this_thread::sleep_for(std::chrono::seconds(1));
    stop_flag=true;
    recvThread.join();

    //6.卸载通道上加载的数据库
    unloadDbc(can1,can2);

    //7.关闭CAN1 CAN2,退出库
    exitDemo(channelNames);
    return 0;
}

