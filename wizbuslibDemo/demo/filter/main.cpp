#include "wizbus_basic.h"
#include "wizbus_lin.h"
#include <iostream>
#include <thread>
#include <string>
#include <iomanip>
#include <atomic>

/*
运行条件：
1.连接上鼎煜汽车Wizbus盒子并打开iEngine
2.有名称为CAN1和CAN2的两个端口，且可互相通信
*/
wb_int8_t can1[] = "CAN1";
wb_int8_t can2[] = "CAN2";
wb_int8_t lin1[] = "LIN1";
wb_int8_t lin3[] = "LIN3";

std::atomic<bool> stop_flag(false); // 线程安全的标志位
//发送消息线程
void sendData()
{
    using namespace std;
    int ret;
    //wbSendMsg往CAN1端口发送消息
    TxDataMessage message;
    MessageID ID;
    ID.canId = 2;

    wb_uint8_t data[] = {0x2,0x13,0x11,0x01,0xe2,0xf3};
    wb_uint16_t dataLeng =sizeof(data);
    OPTION op;
    op.CanOption.option = 0;
    op.CanOption.frameType = 0;
    message.m_Id = ID;
    message.dataLen = dataLeng;
    message.data = data;
    message.option = op;
    for(int i = 0;i < 5 ;i++)//发送数据
    {
        ret = wbSendMsg(can1,&message);
    }

    message.m_Id.canId=3;
    data[0]=0x3;
    message.data = data;
    for(int i = 0;i < 5 ;i++)//发送数据
    {
        ret = wbSendMsg(can1,&message);
    }

    message.m_Id.canId=4;
    data[0]=0x4;
    message.data = data;
    for(int i = 0;i < 5 ;i++)//发送数据
    {
        ret = wbSendMsg(can1,&message);
    }

    message.m_Id.canId=5;
    data[0]=0x5;
    message.data = data;
    for(int i = 0;i < 5 ;i++)//发送数据
    {
        ret = wbSendMsg(can1,&message);
    }

    message.m_Id.canId=6;
    data[0]=0x6;
    message.data = data;
    for(int i = 0;i < 5 ;i++)//发送数据
    {
        ret = wbSendMsg(can1,&message);
    }

    data[0]=0x7;
    for(int i = 0;i < 5 ;i++)//发送数据
    {
        wbLinMasterSendHeadWithData(lin1,7,data,dataLeng,true);
    }

    data[0]=0x8;
    for(int i = 0;i < 5 ;i++)//发送数据
    {
        wbLinMasterSendHeadWithData(lin1,8,data,dataLeng,true);
    }

    data[0]=0x9;
    for(int i = 0;i < 5 ;i++)//发送数据
    {
        wbLinMasterSendHeadWithData(lin1,9,data,dataLeng,true);
    }

    data[0]=0xa;
    for(int i = 0;i < 5 ;i++)//发送数据
    {
        wbLinMasterSendHeadWithData(lin1,10,data,dataLeng,true);
    }

    data[0]=0xb;
    for(int i = 0;i < 5 ;i++)//发送数据
    {
        wbLinMasterSendHeadWithData(lin1,11,data,dataLeng,true);
    }
    std::this_thread::sleep_for(std::chrono::seconds(1));
    stop_flag=true;
}

//接收消息线程（单个端口接收消息）
void recvData()
{
    using namespace std;
    wb_uint32_t maxWaitTime = 0;//最大等待时间，0默认为10ms
    while(1)
    {
        if(stop_flag)
            break;
        wb_uint32_t bufferLen{100};
        RxDataMessage message[100];//接收帧数组
        auto ret = wbRecvMsg(can2,message,&bufferLen,maxWaitTime);
        if(ret==0)
        {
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

        bufferLen=100;
        maxWaitTime = 100;
        ret = wbRecvMsg(lin3,message,&bufferLen,maxWaitTime);
        if(ret==0)
        {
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
        //清除接收缓冲区所有数据
    }
    wbClearRecvQueue(can2);
    wbClearRecvQueue(lin3);
}

int main(int argc, char *argv[])
{
    using namespace std;

    int ret{0};
    ret=wbLibInit(); //初始化库
    cout<<"wbLibInit:"<<ret<<endl;

    wb_int8_t chns[100];
    ret = wbGetAvaliableChns(chns,sizeof (chns));//获取当前总线的所有接口
    cout<<"wbGetAvaliableChns:"<<ret<<endl;
    string names{chns};
    cout<<"names:"<<names;//打印出所有的端口名

    //假设获取到的端口名有CAN1 CAN2 LIN1 LIN2
    wb_uint16_t queueSize = 3000; //设置端口接收缓冲区大小
    ret = wbOpenChn(can1,queueSize);// 打开端口CAN1
    cout<<"wbOpenChn CAN1:"<<ret<<endl;
    ret = wbEnableRecvByChn(can1,true); //使能端口接收数据
    cout<<"wbEnableRecvByChn CAN1:"<<ret<<endl;

    ret = wbOpenChn(can2,queueSize); // 打开端口CAN2
    cout<<"wbOpenChn CAN2:"<<ret<<endl;
    ret = wbEnableRecvByChn(can2,true);//使能端口接收数据
    cout<<"wbEnableRecvByChn CAN2:"<<ret<<endl;

    ret = wbOpenChn(lin1,queueSize); // 打开端口LIN1
    cout<<"wbOpenChn LIN1:"<<ret<<endl;
    ret = wbEnableRecvByChn(lin1,true);//使能端口接收数据
    cout<<"wbEnableRecvByChn LIN1:"<<ret<<endl;

    ret = wbOpenChn(lin3,queueSize); // 打开端口LIN3
    cout<<"wbOpenChn LIN3:"<<ret<<endl;
    ret = wbEnableRecvByChn(lin3,true);//使能端口接收数据
    cout<<"wbEnableRecvByChn LIN3:"<<ret<<endl;

    //添加消息过滤
    wbMessageFilter filter;
    wbGetRecvFilter(can2,&filter);
    filter.filterMode=FilterMode::Black;//黑名单模式
    MessageID idBlacklist[2];//被添加到黑名单的id
    idBlacklist[0].canId=0x03;
    idBlacklist[1].canId=0x05;
    filter.idList=idBlacklist;
    wbSetRecvFilter(can2,&filter);

    wbGetRecvFilter(lin3,&filter);
    idBlacklist[0].linId.linId=0x08;
    idBlacklist[1].linId.linId=0x0a;
    filter.idList=idBlacklist;
    wbSetRecvFilter(lin3,&filter);

    //发送消息线程和接收消息线程
    std::thread sendthread(sendData);
    std::thread recvthread(recvData);
    while(1)
    {
        if(stop_flag)
            break;
    }
    sendthread.join();
    recvthread.join();
    wbCloseChn(can1);
    wbCloseChn(can2);
    wbCloseChn(lin1);
    wbCloseChn(lin3);
    wbLibExit();
    return 0;
}

