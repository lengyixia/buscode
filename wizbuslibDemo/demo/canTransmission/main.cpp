#include "wizbus_basic.h"
#include <iostream>
#include <thread>
#include <string>
#include <iomanip>
#include <atomic>

/*
运行条件：
1.连接上鼎煜汽车Wizbus盒子并打开iEngine
2.有名称为CAN1和CAN2的两个通道，且可互相通信
3.编译条件：MSVC2019或者MSVC2022
Demo功能：
1.展示发送CAN消息，并使用通道或者句柄两种方式接收消息
2.打开CAN1 CAN2两个通道
3.将CAN1 CAN2绑定到一个句柄上
4.启动使用句柄接收消息的子线程
5.启动发送消息的子线程
6.启动使用通道名接收消息的子线程
7.等待发送和接收完成
8.等待子线程结束
9.关闭CAN1 CAN2
10.退出库
*/

std::atomic<bool> stop_flag(false); // 线程安全的标志位
/**
 * @brief handleRecv 使用句柄接收消息
 * @param handle 绑定了通道的句柄
 */
void handleRecv(const WB_HANDLE handle)//handle接收线程，一个Handle可以同时接收多个通道的消息
{
    using namespace std;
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
void sendData()
{
    using namespace std;
    wb_int8_t can1[] = "CAN1";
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
        ret = wbSendMsg(can1,&message);//发送数据
        cout<<"wbSendMsg1:"<<ret<<endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds(2));//发送完5帧消息后线程休眠2秒
    stop_flag=true;//原子操作，设置发送完标志，结束接收线程
}

/**
 * @brief recvData 从某个通道接收消息,在子线程中执行
 */
void recvData()
{
    using namespace std;
    wb_int8_t can2[] = "CAN2";
    wb_uint32_t maxWaitTime = 0;//最大等待时间，0默认为10ms
    while(1)
    {
        if(stop_flag)//一直循环接收，直到标志位被置位
            break;
        wb_uint32_t bufferLen{100};
        RxDataMessage message[100];//接收帧数组
        auto ret = wbRecvMsg(can2,message,&bufferLen,maxWaitTime);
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

int main(int argc, char *argv[])
{
    using namespace std;

    int ret{0};//接口返回值，一般0为成功，其他请详细查阅wizbus_error.h
    ret=wbLibInit(); //初始化库，调用其他函数前必须先调用这个函数
    cout<<"wbLibInit:"<<ret<<endl;

    //获取iengine通信通道和连接状态，可选
    wb_uint16_t port{0};//Socket端口
    wb_uint8_t state{0};//1：已经建立连接；0：未连接。
    std::this_thread::sleep_for(std::chrono::seconds(1));//线程休眠一秒钟等待建立连接
    ret=wbGetPortCommWithIengine(&port,&state);//可选，获取当前进程与iEngine_Pro进程之间的Socket通信通道和连接状态，刚调用完wbLibInit就调用该接口会显示未连接
    cout<<"wbGetPortCommWithIengine:"<<ret<<endl;
    cout <<"port:" <<(int)port<<" state:" <<(int)state<<endl;

    wb_int8_t Libversion[10];
    ret = wbGetLibVersion(Libversion, sizeof(Libversion)); //获取SDK当前版本，可选
    cout<<"wbGetLibVersion:"<<ret<<endl;
    cout << "libversion :" << Libversion << endl;

    wb_int8_t chns[100];
    ret = wbGetAvaliableChns(chns,sizeof (chns));//获取下位机盒子上所有可用的CAN通道，返回"CAN1,CAN2,CAN3"
    cout<<"wbGetAvaliableChns:"<<ret<<endl;
    string names{chns};
    cout<<"names:"<<names;//打印出所有的通道名

    //上面打印出的通道名中，假设有CAN1和CAN2两个通道名
    wb_int8_t can1[] = "CAN1";
    wb_int8_t can2[] = "CAN2";
    wb_uint16_t queueSize = 3000; //设置通道接收缓冲区大小

    ret = wbOpenChn(can1,queueSize);// 打开通道CAN1,即使能该通道
    cout<<"wbOpenChn:"<<ret<<endl;

    wb_int8_t value = 1;//1:接收 0：不接收
    ret = wbEnableRecvByChn(can1,value); //使能通道接收数据
    cout<<"wbEnableRecvByChn:"<<ret<<endl;

    ret = wbOpenChn(can2,queueSize); // 打开通道CAN2
    cout<<"wbOpenChn2:"<<ret<<endl;

    ret = wbEnableRecvByChn(can2,value);//使能通道接收数据
    cout<<"wbEnableRecvByChn2:"<<ret<<endl;

    WB_HANDLE  handle;
    wb_uint16_t maxbuffer = 1000; //handle接收缓冲区大小
    ret = wbCreateRecvHandle(&handle,maxbuffer); //创建Handle用于接收消息
    cout<<"wbCreateRecvHandle:"<<ret<<endl;

    ret=wbBindChnToHandle(handle,can1);//绑定CAN1到handle上
    cout<<"wbBindChnToHandle1:"<<ret<<endl;

    ret=wbBindChnToHandle(handle,can2);//绑定CAN2到handle上
    cout << "AddChnToHandle2: " << ret <<endl;

    //启动线程用handle接收消息
    std::thread handlethread([handle]() {handleRecv(handle);});
    //启动发送消息线程
    std::thread sendthread(sendData);
    //启动接收消息线程
    std::thread recvthread(recvData);

    while(1)
    {
        if(stop_flag)//等待发送结束
            break;
    }
    //等待所有子线程结束
    handlethread.join();
    sendthread.join();
    recvthread.join();
    ret=wbCloseChn(can1);//关闭通道
    cout<<"wbCloseChn1:"<<ret<<endl;
    ret=wbCloseChn(can2);
    cout<<"wbCloseChn2:"<<ret<<endl;
    ret=wbLibExit();//清除连接、结束后台线程等
    cout<<"wbLibExit:"<<ret<<endl;
    return 0;
}

