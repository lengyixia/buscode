#include "wizbus_basic.h"
#include "wizbus_flexray.h"
#include <iostream>
#include <thread>
#include <string>
#include <iomanip>
#include <atomic>

/*
运行条件：
1.连接上鼎煜汽车Wizbus盒子并打开iEngine
2.有可用的fr1通道
3.编译条件：MSVC2019或者MSVC2022
Demo功能：
1.展示使用Wizbus SDK发送数据中和自定义的FlexRay消息
2.获取可用的FlexRay通道
3.使能通道fr1
4.fr1通道加载数据库
5.设置主机节点和从机节点
6.启动接收线程
7.启动发送线程发送自定义消息和数据库中的消息
8.发送完成后结束线程
9.关闭端口
10.退出库
*/

using namespace std;
atomic<bool> g_sendFinished{false};

/**
 * @brief sendData 发送消息线程,发送20帧自定义消息和数据库中的消息
 */
void sendData(string channelName)
{
    wb_uint8_t  option = 1;
    wb_uint16_t slotid = 0x13;
    wb_uint8_t offset = 4;
    wb_uint8_t repetition = 16;
    wb_uint8_t data[] = {0x11,0x12,0x13,0x14};
    wb_uint8_t datalen = sizeof (data);
    //发送自定义消息
    for(auto i = 0;i < 20;++i)
    {
        auto &&ret = wbSendFrMsg(channelName.c_str(),option,slotid,offset,repetition,data,datalen);
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    //发送数据库中的消息
    wb_int8_t frameName[] = "CemBackBoneFr02";//数据库中消息名称
    auto &&ret = wbStartSendFrFrame(channelName.c_str(),frameName,1);//发送冷启动帧
    cout << "wbStartSendFrFrame:" <<ret << endl;

    std::this_thread::sleep_for(std::chrono::seconds(2));//线程休眠两秒

    ret = wbStopSendFrFrame(channelName.c_str(),frameName);//停止发送消息
    cout << "wbStopSendFrFrame:" <<ret << endl;
    g_sendFinished=true;
}


/**
 * @brief recvData 接收消息线程（单个通道接收消息）
 */
void recvData(string channelName)
{
    wb_uint8_t flag{0};
    wb_uint16_t id{0};
    wb_uint8_t offset{0};
    wb_uint8_t repetition{0};
    wb_uint8_t cycleCount{0};
    wb_uint8_t data[100];//接收数据的缓冲区
    wb_uint8_t dataLen{100};//缓冲字节数
    wb_uint64_t timeStamp{0};//接收到消息时的时间戳
    wb_uint16_t errcode{0};//如果发生错误，则用于传出错误码
    wb_int8_t   msgName[120]{0};//接收到的消息在数据库中的名称
    wb_uint32_t maxWaitTime{1000};//接收消息时最长的等待时间
    while(1)
    {
        //std::this_thread::sleep_for(std::chrono::seconds(2));
        dataLen=100;
        auto ret = wbRecvFrMsg(channelName.data(),&flag,&id,&offset,&repetition,&cycleCount,data,&dataLen,&timeStamp,&errcode,msgName,maxWaitTime);//主动接收消息

        if(ret==FunctionReturnCode::NO_MESSAGE_RECIEVED)
        {
            if(g_sendFinished)
            {
                break;
            }
            continue;
        }
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout << "wbRecvFrMsg:" <<std::dec<<ret << endl;
            break;
        }

        std::cout << "recv message:";
        for(auto i = 0;i < dataLen; ++i)
        {
            std::cout << hex << setw(2) << setfill('0') << (int)data[i];
        }
        std::cout << std::endl;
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
        return ret;
    }
    std::string iEnginePath{iEnginePathBuffer};
    iEnginePath.append("\\..\\IEngine_Pro\\iEngine_Pro.exe");//iEngine_Pro相对路径

    bool hideIengineGui{true};//以后台服务的形式启动iEngine_Pro
    ret = wbLibInitAndStartIengine(iEnginePath.c_str(),hideIengineGui);//初始化库并启动驱动iEngine_Pro，调用其他函数前必须先调用这个函数
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbLibInitAndStartIengine:"<<ret<<endl;
        return ret;
    }
    return FunctionReturnCode::SUCCESS;
}

int openAndConfigureFrChannel(const char* channelName)
{
    wb_uint16_t bufferSize{1000};//通道可缓存1000帧消息
    auto ret{wbOpenFrChn(channelName,bufferSize)};//打开"CAN1"通道,即使能该通道
    if(ret)
    {
        cout << "wbOpenFrChn:" <<ret << endl;
        return ret;
    }

    //实际运行时需要替换路径，数据库在样例路径下
    //wb_int8_t fibexPath[] = "C:/Users/lai/Desktop/BusInsight_Pro/businsight4/wizbuslibDemo/demo/FlexRayTransmission/C++/FlexRayDataBase.xml";
    wb_int8_t dllPathBuffer[500]{0};
    wb_uint16_t dllPathBufferLen{sizeof(dllPathBuffer)};
    ret=getDllPath(dllPathBuffer,dllPathBufferLen);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"getDllPath:"<<ret<<endl;
        return ret;
    }

    string dllPath{dllPathBuffer};
    auto fibexPath{dllPath+"\\..\\db\\FlexRayDataBase.xml"};

    ret = wbLoadFibexFile(channelName,fibexPath.c_str());//加载数据库文件
    if(ret)
    {
        cout << "wbLoadFibexFile:" <<ret << endl;
        return ret;
    }

    wb_int8_t ecusNameBuffer[1000]{0};
    wb_uint16_t bufferLen{sizeof(ecusNameBuffer)};
    ret = wbGetFibexEcuList(channelName,ecusNameBuffer,bufferLen);//获取数据库中的ECU名称
    if(ret)
    {
        cout << "wbGetFibexEcuList:" <<ret << endl;
        return ret;
    }
    string ecusNames{ecusNameBuffer};//向控制台打印ECU名称
    cout<<"ecusNames:"<<ecusNames;

    wb_int8_t ecuName0[]{"CEM"};//假设解析出的数据库节点中有CEM和VGM两个冷启动节点
    wb_int8_t ecuName1[]{"VGM"};


    wb_uint8_t setToMasterNode{0};//0：设定主机参数，1：设定从机参数

    //设定主从节点，唤醒flexray通道
    ret = wbSetFrProtocolPara(channelName,ecuName0,setToMasterNode);
    if(ret)
    {
        cout << "wbSetFrProtocolPara0:" <<ret << endl;
        return ret;
    }
    wb_uint8_t setToSlaveNode{1};//0：设定主机参数，1：设定从机参数
    ret = wbSetFrProtocolPara(channelName,ecuName1,setToSlaveNode);
    if(ret)
    {
        cout << "wbSetFrProtocolPara1:" <<ret << endl;
        return ret;
    }

    char framesBuffer[1000][120]{0};
    int framesBufferLen{1000};
    wbGetAllFrFrameNamesInEcu(channelName,ecuName0,framesBuffer,&framesBufferLen,true);
    for(int i{0};i!=framesBufferLen;++i)
    {
        string frame{framesBuffer[i]};
        cout<<"frame:"<<frame<<endl;
    }
    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief exitDemo 退出应用
 * @param channelNames CAN通道名称
 */
void exitDemo(const char *channelName)
{
    auto ret{wbCloseFrChn(channelName)};//关闭通道
    cout<<"wbCloseFrChn:"<<std::dec<<ret<<endl;

    ret=wbLibExit();//清除连接、结束后台线程等
    cout<<"wbLibExit:"<<std::dec<<ret<<endl;
}

void transmissionFrDbMessage(const char *channelName)
{
    wb_int8_t enableReceive{true};
    auto ret{wbEnableRecvByFrChn(channelName,enableReceive)};//启用根据该FLEXRAY通道名接收数据功能，默认为关闭，如果不启用，wbRecvMsg函数将读取不到该通道消息
    if(ret)
    {
        cout<<"wbEnableRecvByFrChn:"<<ret<<endl;
        return ;
    }
    //启用读写线程进行消息的收发
    std::thread recvthread(recvData,string{channelName});
    std::thread sendthread(sendData,string{channelName});
    recvthread.join();//等待线程结束
    sendthread.join();
}

int main()
{
    int ret{-1};//接口返回值，0为成功，其他请详细查阅wizbus_error.h
    //1.初始化库并启动驱动程序
    ret=initLibAndStartIengine();
    if(ret)
    {
        cout<<"启动iEngine_Pro失败，请检查路径是否有误"<<endl;
        return 1;
    }

    wb_int8_t fr1[]{"fr1"};//上方打印出的通道名中，假设有fr1通道名
    ret=openAndConfigureFrChannel(fr1);
    if(ret)
    {
        cout<<"openAndConfigureFrChannel:"<<ret<<endl;
        exitDemo(fr1);
        return 2;
    }

    transmissionFrDbMessage(fr1);

    exitDemo(fr1);

    return 0;
}



