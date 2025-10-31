#include "wizbus_basic.h"
#include "wizbus_can.h"
#include "wizbus_docan.h"
#include <iostream>
#include <string>
#include <chrono>
#include <thread>

/*
运行条件：
1.连接上鼎煜汽车Wizbus盒子并打开iEngine
2.其中一个端口的名称为CAN1
3.CAN1端口连接着被诊断ECU(如无实际ECU可使用鼎煜汽车模拟ECU代替)
4.编译条件：MSVC2019或者MSVC2022
Demo功能：
1.展示使用Wizbus SDK进行CAN诊断
2.进入扩展会话
3.子线程中周期性发送保持会话命令
4.读取一百次DTC
5.结束保持会话子线程
6.退出库
*/

using  namespace std;
std::atomic<bool> g_docanFinished{false};//诊断结束标志位

/**
 * @brief sendDocanData 发送诊断数据
 * @param channel CAN 通道名
 * @param data 诊断数据指针
 * @param dataLen 诊断数据长度，即字节数
 * @return true=发送成功，false=发送失败
 */
bool sendDocanData(const wb_int8_t *channel,wb_uint8_t *data,const wb_uint16_t &dataLen)
{
    wb_uint8_t option = 0;//不使用CAN FD的可变波特率
    wb_uint8_t  recvNRC78{0};//在函数内部收到0x78的次数，即等待响应的次数
    wb_uint8_t  respData[64]{0};//相应数据缓冲区
    wb_uint16_t respDataLen{64};//响应数据长度
    auto ret{wbSendDoCanDataWaitResp(channel,data,dataLen,option,1000/*如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败*/,true,3000/*等待诊断响应的最长时间*/,5000/*收到78命令后最长的等待时间，超时则判定为诊断失败*/,&recvNRC78,respData,&respDataLen)};
    cout<<"wbSendDoCanDataWaitResp:"<<ret<<endl;
    if(ret!=0)
    {
        //处理诊断错误
        cout<<"Send and recive DoCan data failed.error code="<<ret<<endl;
        return false;
    }
    else
    {
        //处理诊断结果
        for(int i{0};i!=respDataLen;++i)
        {
            //cout << hex << setw(2) << setfill('0') << (int)data[i];
            cout<<"data["<<i<<"]="<<std::hex<<(int)respData[i]<<endl;
        }
        return true;
    }
}

/**
 * @brief testerPresent 保持扩展会话，间隔一秒钟发送一次保持数据
 * @param channel CAN 通道名
 * @param data 诊断数据指针
 * @param dataLen 诊断数据长度，即字节数
 */
void testerPresent(const wb_int8_t *channel,wb_uint8_t *data,const wb_uint16_t &dataLen)
{
    while(!g_docanFinished)//读取完DTC后退出会话保持
    {
        sendDocanData(channel,data,dataLen);//发送会话保持数据
        std::this_thread::sleep_for(std::chrono::seconds(1));//线程休眠一秒钟
    }
}

int main()
{
    int ret{-1};//接口返回值，一般0为成功，其他请详细查阅wizbus_error.h
    ret = wbLibInit();//初始化库，调用其他函数前必须先调用这个函数
    cout<<"wbLibInit:"<<ret<<endl;

    wb_uint16_t port{0};//Socket端口号
    wb_uint8_t state{0};//1：已经建立连接；0：未连接。
    std::this_thread::sleep_for(std::chrono::seconds(1));//线程休眠一秒钟等待建立连接
    ret=wbGetPortCommWithIengine(&port,&state);//可选，获取当前进程与iEngine_Pro进程之间的Socket通信端口和连接状态，刚调用完wbLibInit就调用该接口会显示未连接
    cout<<"wbGetPortCommWithIengine:"<<ret<<endl;
    cout <<"port :" << (unsigned int)port << " state :" << (unsigned int)state << endl;

    wb_int8_t canChns[100];
    ret=wbGetAvaliableCanChns(canChns,sizeof (canChns));//获取下位机盒子上所有可用的CAN通道，返回"CAN1,CAN2,CAN3"
    cout<<"wbGetAvaliableCanChns:"<<ret<<endl;
    string canChannelNames{canChns};
    cout<<"canChannelNames:"<<canChannelNames<<endl;

    wb_int8_t can1[] = "CAN1";//假设打印出的通道名中有CAN1通道
    wb_uint16_t bufferSize = 2000;//CAN1通道可缓存2000帧消息
    ret = wbOpenCanChn(can1,bufferSize);//打开"CAN1"通道,即使能该通道
    cout<<"wbOpenCanChn:"<<ret<<endl;

    wb_int8_t enable = 1;
    ret = wbEnableDoCanByChn(can1,enable);//使能”CAN1”DoCan功能
    cout<<"wbEnableDoCanByChn:"<<ret<<endl;

    ret = wbEnableRecvByCanChn(can1,enable);//使能通道接收数据
    cout<<"wbEnableRecvByCanChn:"<<ret<<endl;

    bool enableDoCanfd{false};//使用can fd 通信时设置为true
    ret=wbSetCanfdOption(can1,enableDoCanfd,true);//使能CAN1 CANFD功能，并且启用数据域可变波特率
    cout<<"wbSetCanfdOption:"<<ret<<endl;

    ret=wbSetCanDataBaudrate(can1,BAUDRATE_2000000);//设置CAN FD数据域波特率
    cout<<"wbSetCanDataBaudrate:"<<ret<<endl;

    ret=wbEnableDoCanCanfd(can1,enableDoCanfd,64);//使能CAN FD诊断功能，并且设置一帧CAN FD的数据长度为64字节
    cout<<"wbEnableDoCanCanfd:"<<ret<<endl;

    ret=wbSetCanBaudrate(can1,BAUDRATE_500000);//设置CAN总线仲裁域波特率，可选
    cout<<"wbSetCanBaudrate:"<<ret<<endl;

    //整个获取和设置采样点的过程为可选，如被诊断ECU和WIZBUS总线已经可正常通信，可跳过这一步，也可使用BusInsight_Pro设置采样点
    SamplePoint can1SamplePoint;
    wb_uint8_t option{0};
    ret=wbGetCanSamplePoint(can1,&option,&can1SamplePoint,0);//1，为了设置总线采样点先获取现总线采样点参数
    cout<<"wbGetCanSamplePoint:"<<ret<<endl;
    can1SamplePoint.baudrate=BAUDRATE_500000;//2，按自己的需求修改仲裁段波特率和采样点
    ret=wbSetCanSamplePoint(can1,&can1SamplePoint,option,0);//3，设置总线波特率和采样点
    cout<<"wbSetCanBaudrate:"<<ret<<endl;

    /**************检查总线是否通路，发送一千帧消息，然后检测是否有错误帧，如果没有错误帧则总线连接正常********************/
    wb_uint8_t data1[]{0x11,0x22,0x33};
    for(int frameCount{0};frameCount!=1000;++frameCount)
    {
        ret=wbSendCanDataMsg(can1,0x11,data1,sizeof(data1),0);//发送一个普通CAN消息
        cout<<"wbSendCanDataMsg "<<frameCount<<":"<<ret<<endl;
        if(frameCount%100==0)//每发送一百帧就休眠一百毫秒，等下位机将缓存里的数据发送出去
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
    wb_uint8_t flag{0};
    wb_uint32_t id{0};
    wb_uint8_t data0[100]{0};
    wb_uint8_t dataLen0{100};
    wb_uint64_t timeStamp{0};
    wb_uint16_t errCode{0};
    wb_uint32_t maxWaitTime{1000};
    for(int frameCount{0};frameCount!=1000;++frameCount)
    {
        ret=wbRecvCanMsg(can1,&flag,&id,data0,&dataLen0,&timeStamp,&errCode,maxWaitTime);//接收普通CAN消息
        cout<<"wbRecvCanMsg "<<frameCount<<":"<<ret<<endl;
        if(errCode!=0)//检测是否发生错误
        {
            cout<<"send can frame err.errCode="<<errCode<<endl;
            cout<<"Check hardware connection and bus parameter please."<<endl;
            return 0;
        }
    }
    /**************检查总线是否通路********************/

    wb_uint32_t reqId = 0x1;//诊断请求id为0x1
    wb_uint32_t resId = 0x2;//诊断回复id为0x2
    ret = wbSetDoCanIds(can1,reqId,resId);//设置ID,必须与ECU对应
    cout<<"wbSetDoCanIds:"<<ret<<endl;

    ret=wbSetDoCanReqExtId(can1,0x11,false);//设置请求扩展ID，可选
    cout<<"wbSetDoCanReqExtId:"<<ret<<endl;

    ret=wbSetDoCanReqPaddingData(can1,0xcc,false);//设置帧填充，可选，是否需要填充，填充内容由ECU决定
    cout<<"wbSetDoCanReqPaddingData:"<<ret<<endl;

    ret=wbSetDoCanRespExtId(can1,0x22,false);//设置回复扩展ID，可选
    cout<<"wbSetDoCanRespExtId:"<<ret<<endl;

    ret=wbSetDoCanFlowControlSTmin(can1,0);//设置流控帧使用的STMin，可选，默认设置0即可，接收性能很好，在需要多帧传输时需要
    cout<<"wbSetDoCanFlowControlSTmin:"<<ret<<endl;

    ret=wbSetDoCanFlowControlBlockSize(can1,0xff);//设置流控帧使用的BlockSize，可选，多帧传输时需要
    cout<<"wbSetDoCanFlowControlBlockSize:"<<ret<<endl;

    ret=wbSetDoCanFlowControlPaddingData(can1,0xcc,false);//设置流控帧填充，可选，根据ECU具体决定填充值
    cout<<"wbSetDoCanFlowControlPaddingData:"<<ret<<endl;

    wb_uint8_t data[] = {0x10,0x03};//诊断数据,切换到扩展会话
    wb_uint16_t dataLen = sizeof (data);
    if(sendDocanData(can1,data,dataLen))
    {
        //在子线程运行保持会话
        wb_uint8_t testerPresentCmd[] = {0x3E,0x00};//诊断数据,保持会话
        wb_uint16_t testerPresentCmdLen = sizeof (testerPresentCmd);
        thread testerPresentThread(testerPresent,can1,testerPresentCmd,testerPresentCmdLen);//在子线程中周期性发送保持会话

        int cycleCount{100};
        wb_uint8_t readDtcCmd[] = {0x19,0x03,0x08};//诊断数据,读取DTC
        wb_uint16_t readDtcCmdLen = sizeof (readDtcCmd);
        while (cycleCount>0)//读100次DTC
        {
            sendDocanData(can1,readDtcCmd,readDtcCmdLen);
            std::this_thread::sleep_for(std::chrono::seconds(1));
            --cycleCount;
        }
        g_docanFinished=true;//设置标志位，结束会话保持子线程
        testerPresentThread.join();//等待子线程执行完成
        //如果还要继续诊断则继续调用 wbSendDoCanDataWaitResp
    }
    else
    {
        cout<<"Enter extended diagnostics session failed. "<<endl;
    }
    ret=wbCloseCanChn(can1);//关闭通道
    cout<<"wbCloseCanChn:"<<ret<<endl;

    ret=wbLibExit();//清除连接、结束后台线程等
    cout<<"wbLibExit:"<<ret<<endl;
    return 0;
}

