#include "wizbus_basic.h"
#include "wizbus_flexray.h"
#include <iostream>
#include <thread>
#include <string>
#include <iomanip>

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

/**
 * @brief sendData 发送消息线程,发送20帧自定义消息和数据库中的消息
 */
void sendData()
{
    wb_int8_t fr1[] = "fr1";
    wb_uint8_t  option = 1;
    wb_uint16_t slotid = 0x13;
    wb_uint8_t offset = 4;
    wb_uint8_t repetition = 16;
    wb_uint8_t data[] = {0x11,0x12,0x13,0x14};
    wb_uint8_t datalen = sizeof (data);
    //发送自定义消息
    for(auto i = 0;i < 20;++i)
    {
        auto &&ret = wbSendFrMsg(fr1,option,slotid,offset,repetition,data,datalen);
        cout << "wbSendFrMsg:" <<ret << endl;
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
    //发送数据库中的消息
    wb_int8_t frameName[] = "CemBackBoneFr02";//数据库中消息名称
    auto &&ret = wbStartSendFrFrame(fr1,frameName,1);//发送冷启动帧
    cout << "wbStartSendFrFrame:" <<ret << endl;
    std::this_thread::sleep_for(std::chrono::seconds(2));//线程休眠两秒

    ret = wbStopSendFrFrame(fr1,frameName);//停止发送消息
    cout << "wbStopSendFrFrame:" <<ret << endl;
}


/**
 * @brief recvData 接收消息线程（单个通道接收消息）
 */
void recvData()
{
    while(1)
    {
        std::this_thread::sleep_for(std::chrono::seconds(2));
        wb_int8_t fr1[] = "fr1";
        wb_uint8_t flag;
        wb_uint16_t id;
        wb_uint8_t offset;
        wb_uint8_t repetition;
        wb_uint8_t cycleCount;
        wb_uint8_t data[100];//接收数据的缓冲区
        wb_uint8_t dataLen = 100;//缓冲字节数
        wb_uint64_t timeStamp;//接收到消息时的时间戳
        wb_uint16_t errcode;//如果发生错误，则用于传出错误码
        wb_int8_t   msgName[120];//接收到的消息在数据库中的名称
        wb_uint32_t maxWaitTime = 1000;//接收消息时最长的等待时间
        auto ret = wbRecvFrMsg(fr1,&flag,&id,&offset,&repetition,&cycleCount,data,&dataLen,&timeStamp,&errcode,msgName,maxWaitTime);//主动接收消息
        cout << "wbRecvFrMsg:" <<std::dec<<ret << endl;
        if(ret!=0)
        {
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

int main()
{
    int ret;//接口返回值，一般0为成功，其他请详细查阅wizbus_error.h

    ret=wbLibInit();//初始化库，调用其他函数前必须先调用这个函数
    cout << "wbLibInit:" <<ret << endl;

    wb_uint16_t port{0};//Socket端口号
    wb_uint8_t state{0};//1：已经建立连接；0：未连接。
    std::this_thread::sleep_for(std::chrono::seconds(1));//线程休眠一秒钟等待建立连接
    ret=wbGetPortCommWithIengine(&port,&state);//可选，获取当前进程与iEngine_Pro进程之间的Socket通信通道和连接状态，刚调用完wbLibInit就调用该接口会显示未连接
    cout << "wbGetPortCommWithIengine:" <<ret << endl;
    cout <<" port :" << (int)port << " state :" << (int)state << endl;

    wb_int8_t Libversion[10];//SDK版本号
    ret = wbGetLibVersion(Libversion, sizeof(Libversion));//获取SDK当前版本
    cout << "wbGetLibVersion:" <<ret << endl;
    cout << "libversion :" << Libversion << endl;

    wb_int8_t portInfo[100];
    ret = wbGetAvaliableFrChns(portInfo,sizeof (portInfo));//获取下位机盒子上所有可用的FlexRay通道，例如返回"fr1,fr2"
    cout << "wbGetAvaliableFrChns:" <<ret << endl;
    string frChannelNames{portInfo};
    cout<<"frChannelNames:"<<frChannelNames;

    //上方打印出的通道名中，假设有fr1通道名
    wb_int8_t fr1[] = "fr1";
    wb_uint16_t bufferSize = 1000;//通道可缓存1000帧消息
    ret = wbOpenFrChn(fr1,bufferSize);//打开"CAN1"通道,即使能该通道
    cout << "wbOpenFrChn:" <<ret << endl;

    wb_int8_t enable = 1;
    ret = wbEnableRecvByFrChn(fr1,enable);//启用根据该FLEXRAY通道名接收数据功能，默认为关闭，如果不启用，wbRecvMsg函数将读取不到该通道消息
    cout << "wbEnableRecvByFrChn:" <<ret << endl;
    //实际运行时需要替换路径，数据库在样例路径下
    wb_int8_t fibexPath[] = "C:/Users/lai/Desktop/BusInsight_Pro/businsight4/wizbuslibDemo/demo/FlexRayTransmission/C++/FlexRayDataBase.xml";
    ret = wbLoadFibexFile(fr1,fibexPath);//加载数据库文件
    cout << "wbLoadFibexFile:" <<ret << endl;

    wb_int8_t ecuNames[100];
    ret = wbGetFibexEcuList(fr1,ecuNames,sizeof (ecuNames));//获取数据库中的ECU名称
    cout << "wbGetFibexEcuList:" <<ret << endl;
    string ecuNamesStr{ecuNames};//向控制台打印ECU名称
    cout<<"ecuNamesStr:"<<ecuNamesStr;

    wb_int8_t ecuName[] = "CEM";//假设解析出的数据库节点中有CEM和VGM两个冷启动节点
    wb_int8_t ecuName2[] = "VGM";
    //设定主从节点，唤醒flexray通道
    ret = wbSetFrProtocolPara(fr1,
                              ecuName,
                              0//0：设定主机参数，1：设定从机参数
                              );
    cout << "wbSetFrProtocolPara1:" <<ret << endl;
    ret = wbSetFrProtocolPara(fr1,
                              ecuName2,
                              1//0：设定主机参数，1：设定从机参数
                              );
    cout << "wbSetFrProtocolPara2:" <<ret << endl;

    //启用读写线程进行消息的收发
    std::thread recvthread(recvData);
    std::thread sendthread(sendData);
    recvthread.join();//等待线程结束
    sendthread.join();

    ret=wbCloseChn(fr1);//关闭一个已经打开的Fr通道，关闭后将无法使用该通道发送消息
    cout << "wbCloseChn1:" <<ret << endl;

    ret=wbLibExit();//清除连接、结束后台线程等
    cout << "wbLibExit:" <<ret << endl;

    return 0;
}



