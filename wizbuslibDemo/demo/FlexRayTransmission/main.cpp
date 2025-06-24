#include "wizbus_basic.h"
#include "wizbus_flexray.h"
#include <iostream>
#include <thread>
#include <string>
#include <iomanip>

/*
运行条件：
1.连接上鼎煜汽车Wizbus盒子并打开iEngine
2.有可用的fr1通道，样例已在CFR5282-S上测试通过
*/

using namespace std;

//发送消息线程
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
    wb_int8_t frameName[] = "CemBackBoneFr02";
    auto &&ret = wbStartSendFrFrame(fr1,frameName,1);
    cout << "wbStartSendFrFrame:" <<ret << endl;
    std::this_thread::sleep_for(std::chrono::seconds(2));

    ret = wbStopSendFrFrame(fr1,frameName);
    cout << "wbStopSendFrFrame:" <<ret << endl;
}

//接收消息线程（单个端口接收消息）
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
        wb_uint8_t data[100];
        wb_uint8_t dataLen = 100;
        wb_uint64_t timeStamp;
        wb_uint16_t errcode;
        wb_int8_t   msgName[120];
        wb_uint32_t maxWaitTime = 1000;
        auto ret = wbRecvFrMsg(fr1,&flag,&id,&offset,&repetition,&cycleCount,data,&dataLen,&timeStamp,&errcode,msgName,maxWaitTime);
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
        //清除接fr通道收缓冲区所有数据
        ret=wbClearFrRecvQueue(fr1);
        cout << "wbClearFrRecvQueue:" <<ret << endl;
    }
}

int main()
{
    int ret;//接口返回值，一般0为成功，其他请详细查阅wizbus_error.h

    ret=wbLibInit();//初始化库
    cout << "wbLibInit:" <<ret << endl;

    wb_uint16_t port;
    wb_uint8_t state;
    ret=wbGetPortCommWithIengine(&port,&state);//获取iengine通信端口和连接状态
    cout << "wbGetPortCommWithIengine:" <<ret << endl;
    cout <<" port :" << (int)port << " state :" << (int)state << endl;

    wb_int8_t Libversion[10];
    ret = wbGetLibVersion(Libversion, sizeof(Libversion));//获取SDK当前版本
    cout << "wbGetLibVersion:" <<ret << endl;
    cout << "libversion :" << Libversion << endl;

    wb_int8_t portinfo[100];
    ret = wbGetAvaliableFrChns(portinfo,sizeof (portinfo));
    cout << "wbGetAvaliableFrChns:" <<ret << endl;
    string frChannelNames{portinfo};
    cout<<"frChannelNames:"<<frChannelNames;

    //上方打印出的端口名中，假设有fr1和fr2两个端口名
    wb_int8_t fr1[] = "fr1";

    wb_uint16_t bufferSize = 1000;
    ret = wbOpenFrChn(fr1,bufferSize);
    cout << "wbOpenFrChn:" <<ret << endl;

    //wbEnableRecvByFrChn 启用根据该FLEXRAY通道名接收数据功能，默认为关闭，如果不启用，wbRecvMsg函数将读取不到该通道消息。
    wb_int8_t enable = 1;
    ret = wbEnableRecvByFrChn(fr1,enable);
    cout << "wbEnableRecvByFrChn:" <<ret << endl;
    //实际运行时需要替换路径，数据在样例路径下
    wb_int8_t fibexPath[] = "C:/Users/lai/Desktop/BusInsight_Pro/businsight4/wizbuslibDemo/demo/FlexRayTransmission/FlexRayDataBase.xml";
    ret = wbLoadFibexFile(fr1,fibexPath);//加载数据库文件
    cout << "wbLoadFibexFile:" <<ret << endl;

    wb_int8_t ecuNames[100];
    ret = wbGetFibexEcuList(fr1,ecuNames,sizeof (ecuNames));//打印解析出的数据节点名
    cout << "wbGetFibexEcuList:" <<ret << endl;
    string ecuNamesStr{ecuNames};
    cout<<"ecuNamesStr:"<<ecuNamesStr;

    wb_int8_t ecuName[] = "CEM";//假设解析出的数据库节点中有CEM和VGM两个冷启动节点
    wb_int8_t ecuName2[] = "VGM";
    //wb_uint8_t toSlave = 0;
    //0：设定主机参数，1：设定从机参数
    //设定主从节点，唤醒flexray通道
    ret = wbSetFrProtocolPara(fr1,ecuName,0);
    cout << "wbSetFrProtocolPara1:" <<ret << endl;
    ret = wbSetFrProtocolPara(fr1,ecuName2,1);
    cout << "wbSetFrProtocolPara2:" <<ret << endl;

    //启用读写线程进行消息的收发
    std::thread recvthread(recvData);
    std::thread sendthread(sendData);
    recvthread.join();
    sendthread.join();

    ret=wbCloseChn(fr1);//关闭一个已经打开的Fr通道，关闭后将无法使用该通道发送消息
    cout << "wbCloseChn1:" <<ret << endl;

    ret=wbLibExit();//清除连接、结束后台线程
    cout << "wbLibExit:" <<ret << endl;

    return 0;
}



