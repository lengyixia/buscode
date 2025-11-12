#include "wizbus_basic.h"
#include "wizbus_can.h"
#include <iostream>
#include <thread>
#include <string>
#include <iomanip>
#include <atomic>
#include <memory>

/*
 * Demo功能：
1.展示发送CAN消息，并使用通道名或者句柄方式接收消息。使用一个句柄可以同时接收多个通道的消息，
  用户可以根据实际需求选择使用哪种方式。
2.打开CAN1 CAN2两个通道,并设置通信参数
3.将CAN1 CAN2绑定到一个句柄上
4.启动使用句柄接收消息的子线程
5.启动发送消息的子线程
6.启动使用通道名接收消息的子线程
7.等待发送和接收完成
8.等待子线程结束
9.关闭CAN1 CAN2
10.退出库

运行条件：
1.连接上鼎煜汽车Wizbus盒子并打开iEngine
2.有名称为CAN1和CAN2的两个通道，且可互相通信
3.编译条件：MSVC2019或者MSVC2022

*/

#define  RECVMSG_BY_HANDLE

using namespace std;
std::atomic<bool> stop_flag(false); // 线程安全的标志位

/**
 * @brief handleRecv 使用句柄接收消息
 * @param handle 绑定了通道的句柄
 */
void handleRecv(const WB_HANDLE handle)//handle接收线程，一个Handle可以同时接收多个通道的消息
{
    int ret{0};
    RxDataMessage message[100];//接收消息缓冲数组
    wb_uint32_t bufferLen = 100;
    wb_uint32_t maxWaitTime = 2000;//接收消息最长等待时间为2000ms，若为0则默认为10ms
    while(1)
    {
        if(stop_flag)//一直接收，直到该标志位被置位
            break;
        ret = wbRecvMsgByHandle(handle,message,&bufferLen,maxWaitTime);//接收绑定到该句柄上的所有消息，一次性接收多帧消息
        cout<<"wbRecvMsgByHandle:"<<ret<<endl;
        if(ret == -5)//未接收到消息则继续循环，使用枚举
        {
            continue;
        }
        //打印接收到的消息
        for (auto i = 0; i!= bufferLen; i++)
        {
            cout << "handle recv message : ";
            for (auto j = 0; j < message[i].dataLeng; ++j)
            {
                cout << hex << setw(2) << setfill('0') << (int)message[i].data[j];
                if (j < (message[i].dataLeng - 1) && message[i].data[j + 1] != '\0')
                    cout << " ";
            }
            cout << endl;
        }
    }
}

/**
 * @brief sendData在子线程中执行发送消息的功能
 */
void sendData(const string &channelName)
{
    TxDataMessage message;
    MessageID ID;
    ID.canId = 10;//发送ID=0x0a的CAN消息

    wb_uint8_t data[]{0x12,0x13,0x11,0x01,0xe2,0xf3};
    wb_uint16_t dataLeng =sizeof(data);
    OPTION op;
    op.CanOption.option = 0;//不启用CAN FD
    op.CanOption.frameType = 0;//发送数据帧
    message.m_Id = ID;
    message.dataLen = dataLeng;
    message.data = data;
    message.option = op;
    int ret{0};
    for(int i = 0;i < 5 ;i++)
    {
        ret = wbSendMsg(channelName.c_str(),&message);//发送数据
        cout<<"wbSendMsg1:"<<ret<<endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds(2));//发送完5帧消息后线程休眠2秒
    stop_flag=true;//原子操作，设置发送完标志，结束接收线程
}

/**
 * @brief recvData 从某个通道接收消息,在子线程中执行
 */
void recvData(const string &channelName)
{
    wb_uint32_t maxWaitTime = 0;//最大等待时间，0默认为10ms
    while(1)
    {
        if(stop_flag)//一直循环接收，直到标志位被置位
            break;
        wb_uint32_t bufferLen{100};
        RxDataMessage message[100];//接收帧数组
        auto ret = wbRecvMsg(channelName.c_str(),message,&bufferLen,maxWaitTime);
        cout<<"wbRecvMsg++:"<<dec<<ret<<endl;
        if(ret == -5)//返回值-5，为没有接收到数据
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
            continue;
        }

        for (auto i = 0; i < bufferLen; i++)
        {
            cout << "recvData recv message : ";
            for (auto j = 0; j < message[i].dataLeng; j++)
            {
                cout << hex << setw(2) << setfill('0') << (int)message[i].data[j];
                if (j < (message[i].dataLeng - 1) && message[i].data[j + 1] != '\0') cout << " ";
            }
            cout << endl;
        }
    }
}

/**
 * @brief initLibAndStartIengine 初始化wizbus_lib库函数并启动iEngine_Pro
 * @return 0=成功，1=失败
 */
int initLibAndStartIengine()
{
    //根据dll所在路径获取iEngine_pro路径，实际使用需根据wizbus_lib.dll和iEngine_Pro相对路径改为iengine_pro实际的目录
    char iEnginePathBuffer[1000]{0};
    wb_uint16_t iEnginePathBufferLen{1000};
    auto ret{getDllPath(iEnginePathBuffer,iEnginePathBufferLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"getDllPath:"<<ret<<endl;
        return WB_FAIL;
    }
    std::string iEnginePath{iEnginePathBuffer};
    iEnginePath.append("\\..\\IEngine_Pro\\iEngine_Pro.exe");//iEngine_Pro相对路径

    bool hideIengineGui{true};//以后台服务的形式启动iEngine_Pro
    ret = wbLibInitAndStartIengine(iEnginePath.c_str(),hideIengineGui);//初始化库并启动驱动iEngine_Pro，调用其他函数前必须先调用这个函数
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbLibInitAndStartIengine:"<<ret<<endl;
        return WB_FAIL;
    }

    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief openCanChannel 打开用于诊断的端口并设置总线参数
 * @param channelNames 通道名
 * @return 成功返回0，失败返回1
 */
int openAndConfigureCanChannel(const vector<string> &channelNames)
{
    for(const auto &channelName:channelNames)
    {
        wb_uint16_t bufferSize{2000};//CAN1通道可缓存2000帧消息
        //打开CAN通道
        auto ret{wbOpenCanChn(channelName.c_str(),bufferSize)};
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"wbOpenCanChn:"<<ret<<endl;
            return WB_FAIL;
        }

        //设定是否启用CAN FD和BRS.设备出厂时默认启动CANFD和BRS
        wb_uint8_t enableCanfd{true};//启用CAN FD功能
        wb_uint8_t enableCanfdBrs{true};//启用可变波特率功能
        ret=wbSetCanfdOption(channelName.c_str(),enableCanfd,enableCanfdBrs);//使能CAN1 CANFD功能，启用数据域可变波特率
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"wbEnableRecvByCanChn:"<<ret<<endl;
            return WB_FAIL;
        }

        //设置CAN总线仲裁段波特率,设备出厂时默认值500Kbps，如果波特率与ECU不匹配将导致通信失败可选
        ret=wbSetCanBaudrate(channelName.c_str(),BAUDRATE_500000);
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"wbSetCanBaudrate:"<<ret<<endl;
            return WB_FAIL;
        }
        //设置CAN FD数据段波特率，默认2Mbps
        ret=wbSetCanDataBaudrate(channelName.c_str(),BAUDRATE_2000000);
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"wbSetCanDataBaudrate:"<<ret<<endl;
            return WB_FAIL;
        }

        //设置采样点的过程为可选，如被诊断ECU和WIZBUS总线已经可正常通信，可跳过这一步，
        //也可使用BusInsight_Pro设置采样点,如采样点设置错误可能会无法通信或者通信不稳定
        //如默认值不符合需求，到BusInsight_Pro->Hardware Setting->CAN Settings获取相应参数
        //设备出厂时仲裁段默认采样点85%，数据段默认采样点85%

        //设置仲裁段采样点为80%
        SamplePoint samplePoint;
        samplePoint.baudrate=BAUDRATE_500000;//1，按自己的需求修改仲裁段波特率和采样点
        samplePoint.sample=80.0;
        samplePoint.pro_seg=0;
        samplePoint.phase_seg1=14;
        samplePoint.phase_seg2=3;
        samplePoint.preDivider=3;
        samplePoint.rJumpwidth=1;
        wb_uint8_t userCustomSamplePoint{true};//使用用户自定义的采样点
        wb_uint8_t isDataField{false};//设置仲裁段

        samplePoint.baudrate=BAUDRATE_500000;
        ret=wbSetCanSamplePoint(channelName.c_str(),&samplePoint,userCustomSamplePoint,isDataField);//2，设置总线仲裁段波特率和采样点
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"wbSetCanSamplePoint:"<<ret<<endl;
            return WB_FAIL;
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
        ret=wbSetCanSamplePoint(channelName.c_str(),&samplePoint,userCustomSamplePoint,isDataField);//2，设置总线仲裁段波特率和采样点
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"wbSetCanSamplePoint:"<<ret<<endl;
            return WB_FAIL;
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
        auto ret{wbCloseCanChn(channelName.c_str())};//关闭通道
        cout<<"wbCloseCanChn:"<<std::dec<<ret<<endl;
    }
    auto ret{wbLibExit()};//清除连接、结束后台线程等
    cout<<"wbLibExit:"<<std::dec<<ret<<endl;
}

int enableChannelReceive(const vector<string> &channelNames)
{
    for(const auto &channelName:channelNames)
    {
        wb_int8_t enableReceive{true};//使能接收消息
        auto ret{wbEnableRecvByChn(channelName.data(),enableReceive)}; //使能通道接收数据
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"wbEnableRecvByChn:"<<ret<<endl;
            exitDemo(channelNames);
        }
    }

    return FunctionReturnCode::SUCCESS;
}

void sendAndRecvRawMsg(const string &channel1,const string &channel2)
{
    WB_HANDLE  handle;
    wb_uint16_t maxbuffer{1000}; //handle接收缓冲区大小
    auto ret{wbCreateRecvHandle(&handle,maxbuffer)}; //创建Handle用于接收消息
    cout<<"wbCreateRecvHandle:"<<ret<<endl;

    ret=wbBindChnToHandle(handle,channel1.c_str());//绑定CAN1到handle上
    cout<<"wbBindChnToHandle1:"<<ret<<endl;

    ret=wbBindChnToHandle(handle,channel2.c_str());//绑定CAN2到handle上
    cout << "AddChnToHandle2:" << ret <<endl;
    //启动线程用handle接收消息
    std::thread handlethread([handle]() {handleRecv(handle);});
    //启动发送消息线程
    std::thread sendthread(sendData,channel1);
    //启动接收消息线程
    std::thread recvthread(recvData,channel2);

    while(1)
    {
        if(stop_flag)//等待发送结束
            break;
    }
    //等待所有子线程结束
    handlethread.join();
    sendthread.join();
    recvthread.join();
}

void unloadDbc(const string &channel1,const string &channel2)
{
    auto ret{wbUnloadDbcFile(channel1.c_str())};
    cout<<"wbUnloadDbcFile1:"<<ret<<endl;
    wbUnloadDbcFile(channel2.c_str());
    cout<<"wbUnloadDbcFile2:"<<ret<<endl;
}

void sendAndRecvDbcMsg(const string &channel1,const string &channel2)
{
    wb_int8_t dllPathBuffer[500]{0};
    wb_uint16_t bufferLen{sizeof(dllPathBuffer)};
    auto ret{getDllPath(dllPathBuffer,bufferLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"getDllPath:"<<ret<<endl;
        return;
    }

    string dllPath{dllPathBuffer};
    auto dbcPath{dllPath+"\\..\\db\\demoDBC.dbc"};
    ret=wbLoadDbcFile(channel1.c_str(),dbcPath.c_str());
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbLoadDbcFile1:"<<ret<<endl;
        return;
    }

    ret=wbLoadDbcFile(channel2.c_str(),dbcPath.c_str());
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbLoadDbcFile2:"<<ret<<endl;
        wbUnloadDbcFile(channel1.c_str());
        return;
    }
    char msgsName[1000][120]{{0}};
    int msgNumber{1000};

    ret=wbGetAllCanFrameNames(channel1.c_str(),msgsName,&msgNumber);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbGetAllCanFrameNames:"<<ret<<endl;
        return unloadDbc(channel1,channel2);
    }
    for(int i{0};i!=msgNumber;++i)
    {
        string name{msgsName[i]};
        cout<<"Message Name"<<i<<":"<<name<<endl;
    }

    ret=wbClearRecvQueue(channel2.c_str());
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbClearRecvQueue:"<<ret<<endl;
        return unloadDbc(channel1,channel2);
    }

    ret=wbSendCanFrame(channel1.c_str(),msgsName[0],true);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbSendCanFrame:"<<ret<<endl;
        return unloadDbc(channel1,channel2);
    }

    wb_uint8_t flag{0};
    wb_uint32_t id{0};
    wb_uint8_t data[64];
    wb_uint8_t dataLen{sizeof(data)};
    wb_uint64_t timeStamp{0};
    wb_uint16_t errCode{0};
    wb_int8_t   msgNameBuffer[120]{0} ;
    wb_uint32_t maxWaitTime{5000};
    ret=wbRecvCanMsgExt(channel2.c_str(),&flag,&id,data,&dataLen,&timeStamp,&errCode,msgNameBuffer,maxWaitTime);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbRecvCanMsgExt:"<<ret<<endl;
        return unloadDbc(channel1,channel2);
    }

    string msgName{msgNameBuffer};
    cout<<"msgName:"<<msgName<<endl;

    cout<<"data:";
    for(int i{0};i!=dataLen;++i)
    {
        cout<<hex<<(int)data[i];
    }
    cout<<endl;

    unloadDbc(channel1,channel2);
}


int main(int argc, char *argv[])
{
    int ret{-1};//接口返回值，0为成功，其他请详细查阅wizbus_error.h
    //1.初始化库并启动驱动程序
    ret=initLibAndStartIengine();
    if(ret)
    {
        cout<<"启动iEngine_Pro失败，请检查路径是否有误"<<endl;
        return 1;
    }

    //上面打印出的通道名中，假设有CAN1和CAN2两个通道名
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

#ifdef RECVMSG_BY_HANDLE


#else

    ret=enableChannelReceive(channelNames);
    if(ret)
    {
        cout<<"enableChannelReceive:"<<ret<<endl;
        exitDemo(channelNames);
        return 3;
    }
#endif

    sendAndRecvRawMsg(can1,can2);

    sendAndRecvDbcMsg(can1,can2);

    exitDemo(channelNames);
    return 0;
}

