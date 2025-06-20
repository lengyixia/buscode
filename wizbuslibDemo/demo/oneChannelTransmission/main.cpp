// #include "wizbus_basic.h"
// #include <iostream>
// #include <thread>
// #include <string>
// #include <iomanip>
// #include <atomic>

// /*
// 运行条件：
// 1.连接上鼎煜汽车Wizbus盒子并打开iEngine
// 2.有名称为CAN1和CAN2的两个端口，且可互相通信
// */

// std::atomic<bool> stop_flag(false); // 线程安全的标志位

// void handleRecv(const WB_HANDLE handle)//handle接收线程，一个Handle可以同时接收多个通道的消息
// {
//     using namespace std;
//     int ret;
//     RxDataMessage message[100];
//     wb_uint32_t bufferLen = 100;
//     wb_uint32_t maxWaitTime = 2000;//2000ms，若为0则默认为10ms
//     while(1)
//     {
//         if(stop_flag)
//             break;
//         ret = wbRecvMsgByHandle(handle,message,&bufferLen,maxWaitTime);
//         cout<<"wbRecvMsgByHandle:"<<ret<<endl;
//         if(ret == -5)
//         {
//             continue;
//         }
//         //打印数据
//         for (auto i = 0; i!= bufferLen; i++)
//         {
//             cout << "handle recv message : ";
//             for (auto j = 0; j < message[i].dataLeng; ++j)
//             {
//                 cout << hex << setw(2) << setfill('0') << (int)message[i].data[j];
//                 if (j < (message[i].dataLeng - 1) && message[i].data[j + 1] != '\0')
//                     cout << " ";
//             }
//             cout << endl;
//         }
//         ret=wbClearRecvQueueByHandle(handle);//清除handle接收缓冲区数据
//         cout<<"wbClearRecvQueueByHandle:"<<ret<<endl;
//     }
// }

// //发送消息线程
// void sendData()
// {
//     using namespace std;
//     int ret;
//     //wbSendMsg往CAN1端口发送消息
//     wb_int8_t can1[] = "CAN1";
//     TxDataMessage message;
//     MessageID ID;
//     ID.canId = 10;

//     wb_uint8_t data[] = {0x12,0x13,0x11,0x01,0xe2,0xf3};
//     wb_uint16_t dataLeng =sizeof(data);
//     OPTION op;
//     op.CanOption.option = 0;
//     op.CanOption.frameType = 0;
//     message.m_Id = ID;
//     message.dataLen = dataLeng;
//     message.data = data;
//     message.option = op;
//     for(int i = 0;i < 5 ;i++)//发送数据
//     {
//         ret = wbSendMsg(can1,&message);
//         cout<<"wbSendMsg1:"<<ret<<endl;
//     }
//     std::this_thread::sleep_for(std::chrono::seconds(2));
//     stop_flag=true;
// }

// //接收消息线程（单个端口接收消息）
// void recvData()
// {
//     using namespace std;
//     wb_int8_t can2[] = "CAN2";
//     wb_uint32_t maxWaitTime = 0;//最大等待时间，0默认为10ms
//     while(1)
//     {
//         if(stop_flag)
//             break;
//         wb_uint32_t bufferLen{100};
//         RxDataMessage message[bufferLen];//接收帧数组
//         auto ret = wbRecvMsg(can2,message,&bufferLen,maxWaitTime);
//         cout<<"wbRecvMsg++:"<<dec<<ret<<endl;
//         if(ret == -5)//返回值-5，为没有接收到数据
//         {
//             std::this_thread::sleep_for(std::chrono::milliseconds(200));
//             continue;
//         }

//         for (auto i = 0; i < bufferLen; i++)
//         {
//             cout << "recvData recv message : ";
//             for (auto j = 0; j < message[i].dataLeng; j++)
//             {
//                 cout << hex << setw(2) << setfill('0') << (int)message[i].data[j];
//                 if (j < (message[i].dataLeng - 1) && message[i].data[j + 1] != '\0') cout << " ";
//             }
//             cout << endl;
//         }
//         //清除接收缓冲区所有数据
//         wbClearRecvQueue(can2);
//         cout<<"wbClearRecvQueue:"<<ret<<endl;
//     }
// }

// int main(int argc, char *argv[])
// {
//     using namespace std;

//     int ret{0};
//     ret=wbLibInit(); //初始化库
//     cout<<"wbLibInit:"<<ret<<endl;

//     //获取iengine通信端口和连接状态
//     wb_uint16_t port;
//     wb_uint8_t state;
//     ret=wbGetPortCommWithIengine(&port,&state);
//     cout<<"wbGetPortCommWithIengine:"<<ret<<endl;
//     cout <<"port:" <<(int)port<<" state:" <<(int)state<<endl;

//     wb_int8_t Libversion[10];
//     ret = wbGetLibVersion(Libversion, sizeof(Libversion)); //获取SDK当前版本
//     cout<<"wbGetLibVersion:"<<ret<<endl;
//     cout << "libversion :" << Libversion << endl;


//     wb_int8_t chns[100];
//     ret = wbGetAvaliableChns(chns,sizeof (chns));//获取当前总线的所有接口
//     cout<<"wbGetAvaliableChns:"<<ret<<endl;

//     string names{chns};
//     cout<<"names:"<<names;//打印出所有的端口名

//     //上方打印出的端口名中，假设有CAN1和CAN2两个端口名
//     wb_int8_t can1[] = "CAN1";
//     wb_int8_t can2[] = "CAN2";
//     wb_uint16_t queueSize = 3000; //设置端口接收缓冲区大小

//     ret = wbOpenChn(can1,queueSize);// 打开端口CAN1
//     cout<<"wbOpenChn:"<<ret<<endl;

//     wb_int8_t value = 1;//1:接收 0：不接收
//     ret = wbEnableRecvByChn(can1,value); //使能端口接收数据
//     cout<<"wbEnableRecvByChn:"<<ret<<endl;

//     ret = wbOpenChn(can2,queueSize); // 打开端口CAN2
//     cout<<"wbOpenChn2:"<<ret<<endl;

//     ret = wbEnableRecvByChn(can2,value);//使能端口接收数据
//     cout<<"wbEnableRecvByChn2:"<<ret<<endl;

//     WB_HANDLE  handle;
//     wb_uint16_t maxbuffer = 1000; //handle接收缓冲区大小
//     ret = wbCreateRecvHandle(&handle,maxbuffer); //创建Handle用于接收消息
//     cout<<"wbCreateRecvHandle:"<<ret<<endl;

//     ret=wbBindChnToHandle(handle,can1);//绑定CAN1到handle上
//     cout<<"wbBindChnToHandle1:"<<ret<<endl;

//     ret=wbBindChnToHandle(handle,can2);//绑定CAN2到handle上
//     cout << "AddChnToHandle2: " << ret <<endl;

//     //起线程用handle接收消息
//     std::thread handlethread([handle]() {handleRecv(handle);});
//     //handlethread.detach();

//     //发送消息线程和接收消息线程
//     std::thread sendthread(sendData);
//     //sendthread.detach();

//     std::thread recvthread(recvData);
//     //recvthread.detach();

//     while(1)
//     {
//         if(stop_flag)
//             break;
//     }
//     handlethread.join();
//     sendthread.join();
//     recvthread.join();
//     ret=wbCloseChn(can1);
//     cout<<"wbCloseChn1:"<<ret<<endl;
//     ret=wbCloseChn(can2);
//     cout<<"wbCloseChn2:"<<ret<<endl;
//     ret=wbLibExit();
//     cout<<"wbLibExit:"<<ret<<endl;
//     return 0;
// }

#include "printer.h"
#include <iostream>

int main(int argc, char *argv[])
{
    //printArea("lala",3.12);
    std::cout<<"lala"<<std::endl;
    return 0;
}

