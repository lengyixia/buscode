#include "SDev_Common.h"
#include "SDev_FLEXRAY.h"
#include <iostream>
#include <thread>
#include <string>
#include <iomanip>
#include <atomic>

/*
 * Demo功能：
1.展示使用SDeviceLib发送数据中和自定义的FlexRay消息
2.初始化库并启动驱动程序
3.使能通道fr1
4.fr1通道加载数据库
5.设置主机节点和从机节点
6.启动接收线程
7.启动发送线程发送自定义消息和数据库中的消息
8.发送完成后结束线程
9.关闭端口，退出库

运行条件：
1.连接上鼎煜汽车仿真设备并打开SDeviceManager
2.有可用的fr1通道（需要5282盒子)
3.编译条件：C++11及以上
*/

using namespace std;
atomic<bool> g_sendFinished{false};//用于结束接收线程

/**
 * @brief changeFrameAllSignals 修改某一帧消息中的所有信号值
 * @param channelName FR通道名
 * @param frameName 帧名称
 * @return 0=成功，其他=失败
 */
int changeFrameAllSignals(const char *channelName,const char *frameName)
{
    char signalsNameBuffer[500][120]{0};
    int signalsNameBufferLen{500};
    auto &&ret{SDev_GetFrSignalsInFrame(channelName,frameName,signalsNameBuffer,&signalsNameBufferLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_GetFrSignalsInFrame:"<<dec<<ret<<endl;
        return ret;
    }
    if(signalsNameBufferLen>0)
    {
        c_int64_t newRawValue{1};
        for(int i{0};i!=signalsNameBufferLen-1;++i)
        {
            cout<<string{signalsNameBuffer[i]}<<"++++++++++++++++++++++++++++++++++++++++"<<endl;
            ret=SDev_ChangeFrSignalRawValue(channelName,frameName,signalsNameBuffer[i],newRawValue);
            if(ret!=FunctionReturnCode::SUCCESS)
            {
                cout<<string{signalsNameBuffer[i]}<<":"<<dec<<ret<<endl;
                //return ret;
            }
        }
    }
    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief printFrameAllSignalsRawValue 打印某一帧消息里所有信号的原始值
 * @param channelName FR通道名
 * @param frameName 帧名称
 * @return 0=成功，其他=失败
 */
int printFrameAllSignalsRawValue(const char *channelName,const char *frameName)
{
    string frameNameStr{frameName};
    if(frameNameStr.empty())
        return -1;
    char signalsNameBuffer[500][120]{0};
    int signalsNameBufferLen{500};
    auto &&ret{SDev_GetFrSignalsInFrame(channelName,frameName,signalsNameBuffer,&signalsNameBufferLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_GetFrSignalsInFrame:"<<dec<<ret<<endl;
        return ret;
    }
    if(signalsNameBufferLen>0)
    {
        c_uint64_t signalRawValue{0};
        for(int i{0};i!=signalsNameBufferLen-1;++i)
        {
            ret=SDev_GetFrSignalRawValue(channelName,frameName,signalsNameBuffer[i],&signalRawValue);
            if(ret!=FunctionReturnCode::SUCCESS)
            {
                cout<<"SDev_GetFrSignalRawValue:"<<dec<<ret<<endl;
                continue;
            }
            cout<<string{signalsNameBuffer[i]}<<":"<<dec<<signalRawValue<<endl;
        }
    }
    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief sendData 发送消息线程,发送20帧自定义消息和数据库中的消息
 * @param channelName 通道名称
 */
void sendData(string channelName)
{
    c_uint8_t  option{1};//bit0标记是否是启动帧
    c_uint16_t slotid{0x13};
    c_uint8_t offset{4};//base cycle
    c_uint8_t repetition{16};
    c_uint8_t data[]{0x11,0x12,0x13,0x14};
    c_uint8_t datalen{sizeof (data)};
    //发送数据库中的消息
    const c_int8_t *frameName="CemBackBoneFr02";//数据库中消息名称
    c_uint8_t sendColdStartFrame{true};
    auto &&ret{SDev_SendFrFrameOnce(channelName.c_str(),frameName,sendColdStartFrame)};//发送冷启动帧
    if(ret==FunctionReturnCode::SUCCESS)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));//线程休眠两秒
        cout<<"-----------------------------------------"<<endl;
        changeFrameAllSignals(channelName.c_str(),frameName);
        std::this_thread::sleep_for(std::chrono::milliseconds(5));//线程休眠两秒
        ret=SDev_SendFrFrameOnce(channelName.c_str(),frameName,sendColdStartFrame);
        // ret = SDev_StopSendFrFrame(channelName.c_str(),frameName);//停止发送消息
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout << "SDev_StopSendFrFrame:" <<std::dec<<ret << endl;
        }
    }
    else
    {
        cout << "SDev_StartSendFrFrame:" <<ret << endl;
    }
    g_sendFinished=true;
}

/**
 * @brief recvData 接收消息线程（单个通道接收消息）
 * @param channelName 通道名称
 */
void recvData(string channelName)
{
    c_uint8_t flag{0};//bit0: 为1表示发送，为0表示接收
    c_uint16_t id{0};
    c_uint8_t offset{0};
    c_uint8_t repetition{0};
    c_uint8_t cycleCount{0};
    c_uint8_t data[100];//接收数据的缓冲区
    c_uint8_t dataLen{100};//缓冲字节数
    c_uint64_t timeStamp{0};//接收到消息时的时间戳
    c_uint16_t errcode{0};//如果发生错误，则用于传出错误码
    c_int8_t   msgName[120]{0};//接收到的消息在数据库中的名称
    c_uint32_t maxWaitTime{1000};//接收消息时最长的等待时间
    while(1)
    {
        dataLen=100;//重置为缓冲区实际长度
        //主动接收消息
        auto &&ret{SDev_RecvFrMsg(channelName.data(),&flag,&id,&offset,&repetition,&cycleCount,data,&dataLen,&timeStamp,&errcode,msgName,maxWaitTime)};
        cout<<"@@@@@@ret:"<<ret<<endl;
        if(ret==FunctionReturnCode::NO_MESSAGE_RECIEVED)
        {
            if(g_sendFinished)//如果已经发送完成，结束接收
            {
                break;
            }
            continue;//未收到消息，则继续循环接收
        }
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout << "SDev_RecvFrMsg:" <<std::dec<<ret << endl;
            break;//如果接收发生错误，结束接收
        }
        for(auto i=0;i<dataLen;i++)
            cout<<"!!!!!!!"<<std::hex<<(int)data[i];
        cout<<endl;
        printFrameAllSignalsRawValue(channelName.c_str(),msgName);
    }
}

/**
 * @brief initLibAndStartSDeviceManager 初始化SDeviceManager库函数并启动SDeviceManager
 * @return 0=成功，其他=失败
 */
int initLibAndStartSDeviceManager()
{
    //根据dll所在路径获取SDeviceManager路径，实际使用需根据SDeviceLib.dll和SDeviceManager相对路径改为SDeviceManager实际的目录
    char SDeviceManagerPathBuffer[1000]{0};
    c_uint16_t SDeviceManagerPathBufferLen{1000};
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

int openAndConfigureFrChannel(const char* channelName)
{
    //3.使能通道fr1
    c_uint16_t bufferSize{1000};//通道可缓存1000帧消息
    auto ret{SDev_OpenFrChn(channelName,bufferSize)};//打开FlexRay通道,即使能该通道
    if(ret)
    {
        cout << "SDev_OpenFrChn:" <<ret << endl;
        return ret;
    }

    //4.fr1通道加载数据库
    //实际运行时需要替换路径，数据库在样例路径下
    c_int8_t dllPathBuffer[500]{0};//缓冲区
    c_uint16_t dllPathBufferLen{sizeof(dllPathBuffer)};//缓冲区长度
    ret=getDllPath(dllPathBuffer,dllPathBufferLen);//获取SDeviceLib.dll路径
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"getDllPath:"<<ret<<endl;
        return ret;
    }

    string dllPath{dllPathBuffer};
    auto fibexPath{dllPath+"\\..\\..\\..\\demodatabase\\FlexRayDataBase.xml"};//使用SDeviceLib.dll路径获取数据库路径

    ret = SDev_LoadFrDbFile(channelName,fibexPath.c_str());//加载数据库文件
    if(ret)
    {
        cout << "SDev_LoadFrDbFile:" <<ret << endl;
        return ret;
    }

    //5.设置主机节点和从机节点
    c_int8_t ecusNameBuffer[1000]{0};//缓冲区
    c_uint16_t bufferLen{sizeof(ecusNameBuffer)};//缓冲区大小
    ret = SDev_GetFrEcuListInDb(channelName,ecusNameBuffer,bufferLen);//获取数据库中的ECU名称
    if(ret)
    {
        cout << "SDev_GetFrEcuListInDb:" <<ret << endl;
        return ret;
    }

    string ecusNames{ecusNameBuffer};//向控制台打印ECU名称
    cout<<"ecusNames:"<<ecusNames;

    c_int8_t ecuName0[]{"CEM"};//假设解析出的数据库节点中有CEM和VGM两个冷启动节点
    c_int8_t ecuName1[]{"VGM"};
    c_uint8_t setToMasterNode{0};//0：设定主机参数，1：设定从机参数
    //设定主从节点，唤醒flexray通道
    ret = SDev_SetFrProtocolPara(channelName,ecuName0,setToMasterNode);
    if(ret)
    {
        cout << "SDev_SetFrProtocolPara0:" <<ret << endl;
        return ret;
    }
    c_uint8_t setToSlaveNode{1};//0：设定主机参数，1：设定从机参数
    ret = SDev_SetFrProtocolPara(channelName,ecuName1,setToSlaveNode);
    if(ret)
    {
        cout << "SDev_SetFrProtocolPara1:" <<ret << endl;
        return ret;
    }

    char framesBuffer[1000][120]{0};//缓冲区
    int framesBufferLen{1000};//缓冲区长度
    bool onlyOutputFrame{true};//只获取发送帧名
    ret=SDev_GetAllFrFrameNamesInEcu(channelName,ecuName0,framesBuffer,&framesBufferLen,onlyOutputFrame);
    if(ret)
    {
        cout << "SDev_GetAllFrFrameNamesInEcu:" <<ret << endl;
        return ret;
    }
    for(int i{0};i!=framesBufferLen;++i)
    {
        string frame{framesBuffer[i]};
        cout<<"frame:"<<frame<<endl;
    }
    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief exitDemo 退出应用
 * @param channelNames FlexRay通道名称
 */
void exitDemo(const char *channelName)
{
    auto ret{SDev_CloseFrChn(channelName)};//关闭通道
    cout<<"SDev_CloseFrChn:"<<std::dec<<ret<<endl;

    ret=SDev_LibExit();//清除连接、结束后台线程等
    cout<<"SDev_LibExit:"<<std::dec<<ret<<endl;
}

void transmissionFrDbMessage(const char *channelName)
{
    c_int8_t enableReceive{true};
    auto ret{SDev_EnableRecvByFrChn(channelName,enableReceive)};//启用根据该FLEXRAY通道名接收数据功能，默认为关闭，如果不启用，SDev_RecvMsg函数将读取不到该通道消息
    if(ret)
    {
        cout<<"SDev_EnableRecvByFrChn:"<<ret<<endl;
        return ;
    }

    //6.启动接收线程
    //启用读写线程进行消息的收发
    std::thread recvthread(recvData,string{channelName});

    //7.启动发送线程发送自定义消息和数据库中的消息
    std::thread sendthread(sendData,string{channelName});

    //8.发送完成后结束线程
    recvthread.join();//等待线程结束
    sendthread.join();
}

//1.展示使用SDeviceLib发送数据中和自定义的FlexRay消息
int main()
{
    int ret{-1};//接口返回值，0为成功，其他请详细查阅SDev_Types.h
    //2.初始化库并启动驱动程序
    ret=initLibAndStartSDeviceManager();
    if(ret)
    {
        cout<<"启动SDeviceManager失败，请检查路径是否有误"<<endl;
        return 1;
    }

    const c_int8_t *fr1="fr1";//假设有fr1通道名
    //配置通道
    ret=openAndConfigureFrChannel(fr1);
    if(ret)
    {
        cout<<"openAndConfigureFrChannel:"<<ret<<endl;
        exitDemo(fr1);
        return 2;
    }
    //收发数据
    transmissionFrDbMessage(fr1);

    //9.关闭端口，退出库
    exitDemo(fr1);

    return 0;
}



