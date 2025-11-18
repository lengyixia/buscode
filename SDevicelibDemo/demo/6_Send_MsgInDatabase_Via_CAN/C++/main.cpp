#include "SDev_Common.h"
#include "SDev_CAN.h"
#include <iostream>
#include <string>
/*
 * Demo功能：
1.展示发送和接收dbc数据库中的CAN消息
2.初始化库并启动驱动程序
3.打开CAN1 CAN2两个通道,并设置通信参数
4.使能两个通道接收消息
5.加载数据库到两个通道
6.将数据库中的消息边发边收，循环发送一遍数据库中所有消息
7.卸载通道上加载好的数据库
8.关闭CAN1 CAN2,退出库

运行条件：
1.连接上鼎煜汽车Wizbus盒子并打开iEngine_Pro
2.有名称为CAN1和CAN2的两个通道，且可互相通信
3.编译条件：C++11及以上
*/

using namespace std;

/**
 * @brief initLibAndStartIengine 初始化wizbus_lib库函数并启动iEngine_Pro
 * @return 0=成功，其他=失败
 */
int initLibAndStartIengine()
{
    //根据dll所在路径获取iEngine_pro路径，实际使用需根据wizbus_lib.dll和iEngine_Pro相对路径改为iengine_pro实际的路径
    char iEnginePathBuffer[1000]{0};//缓冲区
    c_uint16_t iEnginePathBufferLen{1000};//缓冲区长度
    auto ret{getDllPath(iEnginePathBuffer,iEnginePathBufferLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"getDllPath:"<<ret<<endl;
        return ret;
    }
    std::string iEnginePath{iEnginePathBuffer};
    iEnginePath.append("\\..\\..\\..\\demodatabase\\DemoGenerateKey.dll");//iEngine_Pro相对路径

    bool hideIengineGui{true};//以后台服务的形式启动iEngine_Pro
    ret = SDev_LibInitExt(iEnginePath.c_str(),hideIengineGui);//初始化库并启动驱动iEngine_Pro，调用其他函数前必须先调用这个函数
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
        //也可使用BusInsight_Pro设置采样点,如采样点设置错误可能会无法通信或者通信不稳定
        //如默认值不符合需求，到BusInsight_Pro->Hardware Setting->CAN Settings获取相应参数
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

int sendAndReceiveFrame(const string &channel1,const string &channel2,const char *frameName)
{
    c_uint8_t enableCanFdAndBrs{0xc0};//bit7: =1表示使用了canfd传输, bit6: =1 表示使用了可变波特率
    auto &&ret{SDev_SendCanFrame(channel1.c_str(),frameName/*帧名称*/,enableCanFdAndBrs)};//使用消息在数据库中的名称发送一帧消息
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SendCanFrame:"<<ret<<endl;
        return ret;
    }

    c_uint8_t flag{0};//用于获取接收到的消息标志，bit7: =1表示使用了canfd传输, bit6: =1 表示使用了可变波特率, bit0: =1传输方向为发送)
    c_uint32_t id{0};
    c_uint8_t data[64];
    c_uint8_t dataLen{sizeof(data)};
    c_uint64_t timeStamp{0};//时间戳
    c_uint16_t errCode{0};//用于获取接收消息时是否发生错误，0没有发生，其他见wizbus_error.h tagErrCode
    c_int8_t   msgNameBuffer[120]{0} ;
    c_uint32_t maxWaitTime{5000};//当接收缓冲区没有数据时最长等待5秒然后返回
    ret=SDev_RecvCanMsgExt(channel2.c_str(),&flag,&id,data,&dataLen,&timeStamp,&errCode,msgNameBuffer,maxWaitTime);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_RecvCanMsgExt:"<<dec<<ret<<endl;
        return ret;
    }
    //打印接收到的帧名和数据
    string msgName{msgNameBuffer};
    cout<<"--------------------------------Received msgName:"<<msgName<<",";
    cout<<"data:";
    for(int i{0};i!=dataLen;++i)
    {
        cout<<hex<<(int)data[i];
    }
    cout<<endl;
    return FunctionReturnCode::SUCCESS;
}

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
        c_int64_t signalNewRawValue{10};
        cout<<"signalsName[0]:"<<string{signalsName[0]}<<endl;
        ret=SDev_ChangeCanSignalRawValue(channel1.c_str(),frameName,signalsName[0],signalNewRawValue);
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"SDev_ChangeCanSignalRawValue:"<<dec<<ret<<endl;
            return ret;
        }
        // c_uint64_t signalRawValue{0};
        // ret=SDev_GetCanSignalRawValue(channel1.c_str(),frameName,signalsName[0],&signalRawValue);
        // if(ret!=FunctionReturnCode::SUCCESS)
        // {
        //     cout<<"SDev_ChangeCanSignalRawValue:"<<dec<<ret<<endl;
        //     return ret;
        // }
        // cout<<"signalRawValue:"<<signalRawValue<<endl;
    }
    else
    {
        cout<<"Empty frame:"<<frameName<<endl;
    }
    return FunctionReturnCode::SUCCESS;
}
/**
 * @brief sendAndRecvDbcMsg 收发数据中的消息
 * @param channel1 发送数据的通道名称
 * @param channel2 接收数据的通道名
 */
void sendAndRecvDbcMsg(const string &channel1,const string &channel2)
{
    char msgsName[1000][120]{{0}};//dbc数据库中所有消息的帧名称缓冲区，帧名称最长为120字节
    int msgNumber{1000};//缓冲长度
    auto ret{SDev_GetAllCanFrameNames(channel1.c_str(),msgsName,&msgNumber)};//获取帧名
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_GetAllCanFrameNames:"<<ret<<endl;
        return;
    }

    ret=SDev_ClearRecvQueue(channel2.c_str());//收发前清空通道2，即接收通道的接收缓冲区
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_ClearRecvQueue:"<<ret<<endl;
        return;
    }

    for(int i{0};i!=msgNumber-1;++i)
    {
        ret=sendAndReceiveFrame(channel1,channel2,msgsName[i]);
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"sendAndReceiveFrame:"<<dec<<ret<<endl;
            return;
        }
        ret=changeFirstSignalInFrame(channel1,msgsName[i]);
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"sendAndReceiveFrame:"<<dec<<ret<<endl;
            return;
        }
        ret=sendAndReceiveFrame(channel1,channel2,msgsName[i]);
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"sendAndReceiveFrame:"<<dec<<ret<<endl;
            return;
        }
    }
}

/**
 * @brief loadDbc 两个通道加载数据库
 * @param channel1 被加载数据的通道1名称
 * @param channel2 被加载数据的通道2名称
 * @return 成功返回0，失败返回其他
 */
int loadDbc(const string &channel1,const string &channel2)
{
    c_int8_t dllPathBuffer[500]{0};//wizbus_lib.dll路径缓冲
    c_uint16_t dllPathBufferLen{sizeof(dllPathBuffer)};//缓冲大小
    auto ret{getDllPath(dllPathBuffer,dllPathBufferLen)};//获取路径
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"getDllPath:"<<ret<<endl;
        return ret;
    }

    string dllPath{dllPathBuffer};
    auto dbcPath{dllPath+"\\..\\..\\..\\demodatabase\\demoDBC.dbc"};//使用wizbus_lib.dll路径获取dbc数据库路径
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


//1.展示发送和接收dbc数据库中的CAN消息
int main(int argc, char *argv[])
{
    int ret{-1};//接口返回值，0为成功，其他请详细查阅wizbus_error.h
    //2.初始化库并启动驱动程序
    ret=initLibAndStartIengine();
    if(ret)
    {
        cout<<"启动iEngine_Pro失败，请检查路径是否有误"<<endl;
        return 1;
    }

    //3.打开CAN1 CAN2两个通道,并设置通信参数
    //假设收发的两个通道名称为CAN1 CAN2，实际使用时需改为实际通道名称，
    //实际通道名称见iEngine_Pro界面，也可右击名称修改通道名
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

    //4.使能两个通道接收消息
    ret=enableChannelReceive(channelNames);
    if(ret)
    {
        cout<<"enableChannelReceive:"<<ret<<endl;
        exitDemo(channelNames);
        return 3;
    }

    //5.加载数据库到两个通道
    ret=loadDbc(can1,can2);
    if(ret)
    {
        cout<<"loadDbc:"<<ret<<endl;
        exitDemo(channelNames);
        return 4;
    }

    //6.将数据库中的消息边发边收，循环发送一遍数据库中所有消息
    sendAndRecvDbcMsg(can1,can2);

    //7.卸载通道上加载好的数据库
    unloadDbc(can1,can2);

    //8.关闭CAN1 CAN2,退出库
    exitDemo(channelNames);
    return 0;
}

