#include "wizbus_basic.h"
#include "wizbus_can.h"
#include "wizbus_docan.h"
#include <iostream>
#include <string>
#include <iomanip>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <thread>

/*
运行条件：
1.连接上鼎煜汽车Wizbus盒子并打开iEngine
2.其中一个端口的名称为CAN1
3.CAN1端口连接着被诊断ECU(如无实际ECU可使用鼎煜汽车模拟ECU代替)
*/

std::mutex mtx;
std::condition_variable cv;
bool  doCanRecvTriggered = false;
using  namespace std;

//doCanRecvCallback接收DoCan消息的回调函数
void doCanRecvCallback(const wb_uint8_t* data,wb_uint16_t datalen,int error)
{
    if(error!=0)
    {
        cout<<"error:"<<error<<endl;
        return;
    }
    cout << "datalen:"<< (int)datalen <<endl;
    cout << "recv message:";
    for(auto i = 0;i < datalen; ++i)
    {
        if(data[i] == '\0')
            break;
        cout << hex << setw(2) << setfill('0') << (int)data[i];
    }
    cout<<endl;
    std::lock_guard<std::mutex> lock(mtx);
    doCanRecvTriggered = true;
    cv.notify_all();
}

int main()
{
    int ret{-1};//接口返回值，一般0为成功，其他请详细查阅wizbus_error.h
    ret = wbLibInit();//初始化库
    cout<<"wbLibInit:"<<ret<<endl;

    wb_uint16_t port;
    wb_uint8_t state;
    ret=wbGetPortCommWithIengine(&port,&state);//可选，获取iengine通信端口和连接状态
    cout<<"wbGetPortCommWithIengine:"<<ret<<endl;
    cout <<"port :" << (int)port << " state :" << (int)state << endl;

    wb_int8_t canChns[100];
    ret=wbGetAvaliableCanChns(canChns,sizeof (canChns));//获取can总线上所有的端口
    cout<<"wbGetAvaliableCanChns:"<<ret<<endl;
    string canChannelNames{canChns};
    cout<<"canChannelNames:"<<canChannelNames<<endl;

    wb_int8_t can1[] = "CAN1";//假设打印出的端口名中有CAN1端口
    wb_uint16_t bufferSize = 2000;//CAN1通道可缓存1000帧消息
    ret = wbOpenCanChn(can1,bufferSize);//打开”CAN1“端口
    cout<<"wbOpenCanChn:"<<ret<<endl;

    wb_int8_t enable = 1;
    ret = wbEnableDoCanByChn(can1,enable);//使能”CAN1”DoCan功能
    cout<<"wbEnableDoCanByChn:"<<ret<<endl;

    ret = wbEnableRecvByCanChn(can1,enable);//使能端口接收数据
    cout<<"wbEnableRecvByCanChn:"<<ret<<endl;

    bool enableDoCanfd{false};//使用can fd 通信时设置为true
    if(enableDoCanfd)
    {
        ret=wbSetCanfdOption(can1,enableDoCanfd,true);
        cout<<"wbSetCanfdOption:"<<ret<<endl;

        ret=wbSetCanDataBaudrate(can1,BAUDRATE_2000000);
        cout<<"wbSetCanDataBaudrate:"<<ret<<endl;

        ret=wbEnableDoCanCanfd(can1,enableDoCanfd,64);
        cout<<"wbEnableDoCanCanfd:"<<ret<<endl;
    }

    ret=wbSetCanBaudrate(can1,BAUDRATE_500000);//设置总线波特率，可选
    cout<<"wbSetCanBaudrate:"<<ret<<endl;

    //整个获取和设置采样点的过程为可选，如被诊断ECU和WIZBUS总线已经可正常通信，可跳过这一步
    SamplePoint can1SamplePoint;
    wb_uint8_t option{0};
    ret=wbGetCanSamplePoint(can1,&option,&can1SamplePoint,0);//1，为了设置总线采样点先获取现总线采样点参数
    cout<<"wbGetCanSamplePoint:"<<ret<<endl;
    can1SamplePoint.baudrate=BAUDRATE_500000;//2，按自己的需求修改波特率和采样点
    ret=wbSetCanSamplePoint(can1,&can1SamplePoint,option,0);//3，设置总线波特率
    cout<<"wbSetCanBaudrate:"<<ret<<endl;

    //检查总线是否通路
    wb_uint8_t data1[]{0x11,0x22,0x33};
    for(int frameCount{0};frameCount!=1000;++frameCount)
    {
        ret=wbSendCanDataMsg(can1,0x11,data1,sizeof(data1),0);
        cout<<"wbSendCanDataMsg "<<frameCount<<":"<<ret<<endl;
        if(frameCount%100==0)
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
        ret=wbRecvCanMsg(can1,&flag,&id,data0,&dataLen0,&timeStamp,&errCode,maxWaitTime);
        cout<<"wbRecvCanMsg "<<frameCount<<":"<<ret<<endl;
        if(errCode!=0)
        {
            cout<<"send can frame err.errCode="<<errCode<<endl;
            cout<<"Check hardware connection and bus parameter please."<<endl;
            return 0;
        }
    }

    wb_uint32_t reqId = 0x1;//设置诊断请求id为0x1
    wb_uint32_t resId = 0x2;//设置诊断回复id为0x2
    ret = wbSetDoCanIds(can1,reqId,resId);
    cout<<"wbSetDoCanIds:"<<ret<<endl;

    ret=wbSetDoCanReqExtId(can1,0x11,true);//设置请求扩展ID，可选
    cout<<"wbSetDoCanReqExtId:"<<ret<<endl;

    ret=wbSetDoCanReqPaddingData(can1,0xcc,true);//设置帧填充，可选
    cout<<"wbSetDoCanReqPaddingData:"<<ret<<endl;

    ret=wbSetDoCanRespExtId(can1,0x22,true);//设置帧填充，可选
    cout<<"wbSetDoCanRespExtId:"<<ret<<endl;

    ret=wbSetDoCanFlowControlSTmin(can1,0);//设置流控帧使用的STMin，可选
    cout<<"wbSetDoCanFlowControlSTmin:"<<ret<<endl;

    ret=wbSetDoCanFlowControlBlockSize(can1,0xff);//设置流控帧使用的BlockSize，可选
    cout<<"wbSetDoCanFlowControlBlockSize:"<<ret<<endl;

    ret=wbSetDoCanFlowControlPaddingData(can1,0xcc,true);//设置流控帧使用的BlockSize，可选
    cout<<"wbSetDoCanFlowControlPaddingData:"<<ret<<endl;

    bool callBackMode{false};
    if(callBackMode)
    {
        //注册接收诊断消息的回调函数
        ret = wbSetRecvDoCanDataCallBack(can1,doCanRecvCallback);
        cout<<"wbSetRecvDoCanDataCallBack:"<<ret<<endl;

        //可以继续设置docan的设置...//例如使用wbEnableDoCanCanfd接口使能CANFD功能，//使用wbSetDoCanReqExtId设置发送请求扩展id等}
        //发送诊断数据
        wb_uint8_t data[] = {0x10,0x01};
        wb_uint16_t dataLen = sizeof (data);
        wb_uint8_t option = 0;
        ret=wbSendDoCanData(can1,data,dataLen,option);
        cout<<"wbSendDoCanData:"<<ret<<endl;
        if(ret!=0)//发送失败，处理错误
        {
            cout<<"Send DoCan data failed.error code="<<ret<<endl;
        }
        else
        {
            //如果发送成功且有诊断返回则会触发doCanRecvCallback回调函数
        }
        //如果还要继续诊断则继续添加wbSendDoCanData即可
        //等待回调函数被触发
        while(!doCanRecvTriggered)
        {
            std::unique_lock<std::mutex> lock(mtx);
            cv.wait(lock, [&] { return doCanRecvTriggered; });
        }

        ret=wbClearRecvDoCanDataCallBack(can1);//删除注册的回调函数
        cout<<"wbClearRecvDoCanDataCallBack:"<<ret<<endl;
    }
    else
    {
        wb_uint8_t data[] = {0x10,0x01};
        wb_uint16_t dataLen = sizeof (data);
        wb_uint8_t option = 0;
        wb_uint8_t  recvNRC78{0};//在函数内部收到0x78，即等待响应的次数
        wb_uint8_t  respData[64]{0};
        wb_uint16_t respDataLen{64};
        ret=wbSendDoCanDataWaitResp(can1,data,dataLen,option,1000,true,3000,5000,&recvNRC78,respData,&respDataLen);
        cout<<"wbSendDoCanDataWaitResp:"<<ret<<endl;
        if(ret!=0)
        {
            //处理诊断错误
            cout<<"Send and recive DoCan data failed.error code="<<ret<<endl;
        }
        else
        {
            //处理诊断结果
            for(int i{0};i!=respDataLen;++i)
            {
                //cout << hex << setw(2) << setfill('0') << (int)data[i];
                cout<<"data["<<i<<"]="<<std::hex<<(int)respData[i]<<endl;
            }
        }
       //如果还要继续诊断则继续调用 wbSendDoCanDataWaitResp
    }

    ret=wbCloseCanChn(can1);
    cout<<"wbCloseCanChn:"<<ret<<endl;

    ret=wbLibExit();//清除连接、结束后台线程
    cout<<"wbLibExit:"<<ret<<endl;
    return 0;
}

