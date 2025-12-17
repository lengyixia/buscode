#include "SDev_Common.h"
#include "SDev_CAN.h"
#include <iostream>
#include <thread>
#include <string>
#include <iomanip>
#include <atomic>


/*
 * Demo功能：
1.展示一个线程发送CAN消息，并在另一个线程使用通道名或者句柄方式接收消息。2个线程并行执行。
  使用一个句柄可以同时接收多个通道的消息，
  用户可以根据实际需求选择使用哪种方式,本例中通过RECVMSG_BY_HANDLE宏控制使用哪种方式。
2.初始化库并启动驱动程序
3.打开CAN1 CAN2两个通道,并设置通信参数
4.将CAN1 CAN2绑定到一个句柄上
5.启动使用句柄接收消息的子线程
6.启动发送消息的子线程
7.启动使用通道名接收消息的子线程
8.等待发送和接收完成
9.等待子线程结束
10.关闭CAN1 CAN2,退出库

运行条件：
1.连接上鼎煜汽车仿真设备并打开SDeviceManager
2.有名称为CAN1和CAN2的两个通道，且可互相通信
3.编译条件：C++11及以上
*/

#define  RECVMSG_BY_HANDLE
using namespace std;
std::atomic<bool> stop_flag(false); // 线程安全的标志位


 /**
  * @brief sendData 在子线程中执行发送消息的功能
  * @param channelName 通道名称
  */
 void sendData(const string &channelName)
 {
     //用户自定义的消息：
     TxDataMessage message;
     MessageID ID; //CAN消息的ID
     ID.canId = 10;//发送ID=0x0a的CAN消息

     c_uint8_t data[]{0x12,0x13,0x11,0x01,0xe2,0xf3};
     c_uint16_t dataLeng =sizeof(data);
     OPTION op;
     //option:bit7:是否使用CANFD，为1时使用，bit6：当使用CANFD时是否使用brs
     op.CanOption.option = 0;//不启用CAN FD
     //帧类型：一般保持为0
     op.CanOption.frameType = 0;//发送数据帧
     message.m_Id = ID;
     message.dataLen = dataLeng;
     message.data = data;
     message.option = op;
     int ret{-1};
     for(int i = 0;i < 50 ;i++)
     {
         ret = SDev_SendMsg(channelName.c_str(),&message);//发送数据
         if(ret != ReturnCode::SUCCESS)
         {
             cout<<"SDev_SendMsg:"<<ret<<endl;
             return;
         }
         //每次发送间隔1ms
         std::this_thread::sleep_for(std::chrono::microseconds(1));
     }

     //等待接收线程接受完数据
     std::this_thread::sleep_for(std::chrono::seconds(1));
     stop_flag=true;//设置发送完标志，结束接收线程
 }



 /**
  * @brief initLibAndStartSDeviceManager 初始化SDeviceManager库函数并启动SDeviceManager
  * @return 0=成功，1=失败
  */
 int initLibAndStartSDeviceManager()
 {
     //根据dll所在路径获取SDeviceManager路径，实际使用需根据SDeviceLib.dll和SDeviceManager相对路径改为SDeviceManager实际的路径
     char SDeviceManagerPathBuffer[1000]{0};//缓冲区
     c_uint16_t SDeviceManagerPathBufferLen{1000};//缓冲大小
     auto ret{getDllPath(SDeviceManagerPathBuffer,SDeviceManagerPathBufferLen)};
     if(ret!=ReturnCode::SUCCESS)
     {
         cout<<"getDllPath:"<<ret<<endl;
         return ret;
     }
     std::string SDeviceManagerPath{SDeviceManagerPathBuffer};
     SDeviceManagerPath.append("\\SDeviceManager\\SDeviceManager.exe");//SDeviceManager相对路径

     bool hideSDeviceManagerGui{true};//以后台服务的形式启动SDeviceManager
     ret = SDev_LibInitExt(SDeviceManagerPath.c_str(),hideSDeviceManagerGui);//初始化库并启动驱动SDeviceManager，调用其他函数前必须先调用这个函数
     if(ret!=ReturnCode::SUCCESS)
     {
         cout<<"SDev_LibInitExt:"<<ret<<endl;
         return ret;
     }

     return ReturnCode::SUCCESS;
 }

 /**
  * @brief openCanChannel 打开用于诊断的端口并设置总线参数
  * @param channelNames 通道名
  * @return 成功返回0，失败返回其他
  */
 int openAndConfigureCanChannel(const vector<string> &channelNames)
 {
     c_uint16_t bufferSize{2000};//CAN1通道可缓存2000帧消息
     for(const auto &channelName:channelNames)
     {
         //打开CAN通道
         auto &&ret{SDev_OpenCanChn(channelName.c_str(),bufferSize)};
         if(ret!=ReturnCode::SUCCESS)
         {
             cout<<"SDev_OpenCanChn:"<<ret<<endl;
             return ret;
         }

         //设定是否启用CAN FD和BRS.设备出厂时默认启动CANFD和BRS
         c_uint8_t enableCanfd{true};//启用CAN FD功能
         c_uint8_t enableCanfdBrs{true};//启用可变波特率功能
         ret=SDev_SetCanfdOption(channelName.c_str(),enableCanfd,enableCanfdBrs);//使能CAN1 CANFD功能，启用数据域可变波特率
         if(ret!=ReturnCode::SUCCESS)
         {
             cout<<"SDev_EnableRecvByCanChn:"<<ret<<endl;
             return ret;
         }

         //设置CAN总线仲裁段波特率,设备出厂时默认值500Kbps，如果波特率与ECU不匹配将导致通信失败可选
         ret=SDev_SetCanBaudrate(channelName.c_str(),BAUDRATE_500000);
         if(ret!=ReturnCode::SUCCESS)
         {
             cout<<"SDev_SetCanBaudrate:"<<ret<<endl;
             return ret;
         }
         //设置CAN FD数据段波特率，默认2Mbps
         ret=SDev_SetCanDataBaudrate(channelName.c_str(),BAUDRATE_2000000);
         if(ret!=ReturnCode::SUCCESS)
         {
             cout<<"SDev_SetCanDataBaudrate:"<<ret<<endl;
             return ret;
         }

         //设置采样点的过程为可选，如被诊断ECU和WIZBUS总线已经可正常通信，可跳过这一步，
         //也可使用BusSimulyzer设置采样点,如采样点设置错误可能会无法通信或者通信不稳定
         //如默认值不符合需求，到BusSimulyzer->Hardware Setting->CAN Settings获取相应参数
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
         c_uint8_t userCustomSamplePoint{true};//使用用户自定义的采样点
         c_uint8_t isDataField{false};//设置仲裁段

         samplePoint.baudrate=BAUDRATE_500000;
         ret=SDev_SetCanSamplePoint(channelName.c_str(),&samplePoint,userCustomSamplePoint,isDataField);//2，设置总线仲裁段波特率和采样点
         if(ret!=ReturnCode::SUCCESS)
         {
             cout<<"SDev_SetCanSamplePoint:"<<ret<<endl;
             return ret;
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
         ret=SDev_SetCanSamplePoint(channelName.c_str(),&samplePoint,userCustomSamplePoint,isDataField);//2，设置总线仲裁段波特率和采样点
         if(ret!=ReturnCode::SUCCESS)
         {
             cout<<"SDev_SetCanSamplePoint:"<<ret<<endl;
             return ret;
         }
     }
     return ReturnCode::SUCCESS;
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
  * @brief enableChannelReceive 使能通道接收
  * @param channelNames 通道名称
  * @return 成功返回0，失败返回其他
  */
 int enableChannelReceive(const vector<string> &channelNames)
 {
     for(const auto &channelName:channelNames)
     {
         c_int8_t enableReceive{true};//使能接收消息
         auto ret{SDev_EnableRecvByChn(channelName.data(),enableReceive)}; //使能通道接收数据
         if(ret!=ReturnCode::SUCCESS)
         {
             cout<<"SDev_EnableRecvByChn:"<<ret<<endl;
             exitDemo(channelNames);
         }
     }

     return ReturnCode::SUCCESS;
 }

 std::thread startRecvByHandle(std::vector<std::string>& chns){

     auto f=[chns](){
         C_HANDLE  handle;
         c_uint16_t maxbuffer{1000}; //handle接收缓冲区大小
         auto ret{SDev_CreateRecvHandle(&handle,maxbuffer)}; //创建Handle用于接收消息
         if(ret != ReturnCode::SUCCESS)
         {
             cout<<"SDev_CreateRecvHandle:"<<ret<<endl;
             return;
         }
         for(auto& ch:chns)
         {
             ret=SDev_BindChnToHandle(handle,ch.c_str());//绑定通道1到handle上
             if(ret != ReturnCode::SUCCESS)
             {
                 cout<<"SDev_BindChnToHandle:"<<ret<<endl;
                 return;
             }
         }

         RxDataMessage message[100]{0};//接收消息缓冲数组
         c_uint32_t maxWaitTime{2000};//接收消息最长等待时间为2000ms，若为0则默认为10ms
         while(1)
         {
             if(stop_flag)//一直接收，直到该标志位被置位
                 break;
             c_uint32_t bufferLen{100};
             ret = SDev_RecvMsgByHandle(handle,message,&bufferLen,maxWaitTime);//接收绑定到该句柄上的所有消息，一次性接收多帧消息
             if(ret == ReturnCode::NO_MESSAGE_RECIEVED)//未接收到消息则继续循环，使用枚举
             {
                 continue;
             }
             if(ret != ReturnCode::SUCCESS)
             {
                 cout<<"SDev_RecvMsgByHandle:"<<ret<<endl;
                 return;
             }
             //打印接收到的消息
             for (auto i = 0; i!= bufferLen; i++)
             {
                 cout << "handle receive message,"<<"chn:"<<message[i].chnName<<",data:";
                 for (auto j = 0; j < message[i].dataLeng; ++j)
                 {
                     cout << hex << setw(2) << setfill('0') << (int)message[i].data[j];
                     if (j < (message[i].dataLeng - 1) && message[i].data[j + 1] != '\0')
                         cout << " ";
                 }
                 cout << endl;
             }
         }

     };

     return std::thread(f);

 }

 std::thread startRecvByChn(std::string& chn)
 {
     SDev_EnableRecvByChn(chn.c_str(),true);
     auto f=[chn](){
         c_uint32_t maxWaitTime{0};//最大等待时间，0默认为10ms
         while(1)
         {
             if(stop_flag)//一直循环接收，直到标志位被置位
                 break;
             c_uint32_t bufferLen{100};
             RxDataMessage message[100];//接收帧数组
             //maxWaitTime：如果接收缓冲区没数据，最长等待的时间
             //bufferLen： 传入用户分配的接收数据大小，传出实际接收到的数据的个数
             auto ret = SDev_RecvMsg(chn.c_str(),message,&bufferLen,maxWaitTime);
             if(ret == ReturnCode::NO_MESSAGE_RECIEVED)//未接收到消息则继续循环，使用枚举
             {
                 continue;
             }
             if(ret != ReturnCode::SUCCESS)
             {
                 cout<<"SDev_RecvMsg by channel:"<<ret<<endl;
                 return;
             }

             for (auto i = 0; i < bufferLen; i++)
             {
                 cout << "channel receive message : ";
                 for (auto j = 0; j < message[i].dataLeng; j++)
                 {
                     cout << hex << setw(2) << setfill('0') << (int)message[i].data[j];
                     if (j < (message[i].dataLeng - 1) && message[i].data[j + 1] != '\0') cout << " ";
                 }
                 cout << endl;
             }
         }
     };
     return std::thread(f);

 }

 std::thread startSendThread(const string& chn){
     return std::thread(sendData,chn);
 }

 /*
  * 1.展示发送CAN消息，并使用通道名或者句柄方式接收消息。使用一个句柄可以同时接收多个通道的消息，
   用户可以根据实际需求选择使用哪种方式。
 */
int main(int argc, char *argv[])
{
    cout<<"llllllllllllll"<<endl;
    int ret{-1};//接口返回值，0为成功，其他请详细查阅SDev_Types.h
    std::thread recvThread;
    std::thread sendThread;

     //2.初始化库并启动驱动程序
     ret=initLibAndStartSDeviceManager();
     if(ret)
     {
         cout<<"启动SDeviceManager失败，请检查路径是否有误"<<endl;
         return 1;
     }

     //3.打开CAN1 CAN2两个通道,并设置通信参数
     //假设有CAN1和CAN2两个通道名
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

 #ifdef RECVMSG_BY_HANDLE//使用宏定义控制是否使用端口接收消息
     recvThread=startRecvByHandle(channelNames);
 #else
     //开始接收CAN2上的数据
     recvThread=startRecvByChn(can2);
     //如果有需要，用户还可以创建一个线程接收CAN1上的数据
     //auto can1RecvThread=startRecvByChn(can1);
 #endif
     sendThread=startSendThread(can1);

     //等待发送和接收完毕
     sendThread.join();
     recvThread.join();
     //can1RecvThread.join();

     //10.关闭CAN1 CAN2,退出库
     exitDemo(channelNames);
    return 0;
}

