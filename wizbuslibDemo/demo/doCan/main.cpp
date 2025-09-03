#include "wizbus_basic.h"
#include "wizbus_can.h"
#include "wizbus_docan.h"
#include <iostream>
#include <string>
#include <iomanip>
#include <mutex>
#include <condition_variable>

/*
运行条件：
1.连接上鼎煜汽车Wizbus盒子并打开iEngine
2.其中一个端口的名称为CAN1
3.CAN1端口连接着被诊断ECU(如无实际ECU可使用鼎煜汽车模拟ECU代替)
*/

std::mutex mtx;
std::condition_variable cv;
bool  DoCanRecvTriggered = false;
using  namespace std;

//DOCANRECVFUNC_接收DoCan消息的回调函数
void DOCANRECVFUNC_(const wb_uint8_t* data,wb_uint16_t datalen,int error)
{
    cout << "rxDoCandataLen : "<< (int)datalen <<"error:"<<error<< endl;
    cout << "recv message : "<<endl;
    for(auto i = 0;i < datalen; ++i)
    {
        if(data[i] == '\0')
            break;
        cout << hex << setw(2) << setfill('0') << (int)data[i];
    }
    //打印接收到的docan诊断数据，可以对接收数据进行处理解析和回复。
    wb_int8_t can1[] = "CAN1";
    wb_uint8_t doCandata[] = {0x01,0x02,0x03};
    wb_uint16_t dataLen = sizeof (data);
    wb_uint8_t option = 0;
    auto ret=wbSendDoCanData(can1,doCandata,dataLen,option); //回复诊断response数据
    cout<<"wbSendDoCanData:"<<ret<<endl;
    std::lock_guard<std::mutex> lock(mtx);
    DoCanRecvTriggered = true;
    cv.notify_all();
}

int main()
{
    int ret{-1};//接口返回值，一般0为成功，其他请详细查阅wizbus_error.h
    ret = wbLibInit();//初始化库
    cout<<"wbLibInit:"<<ret<<endl;

    wb_uint16_t port;
    wb_uint8_t state;
    ret=wbGetPortCommWithIengine(&port,&state);//获取iengine通信端口和连接状态
    cout<<"wbGetPortCommWithIengine:"<<ret<<endl;
    cout <<" port :" << (int)port << " state :" << (int)state << endl;

    wb_int8_t canChns[100];
    ret=wbGetAvaliableCanChns(canChns,sizeof (canChns));//获取can总线上所有的端口
    cout<<"wbGetAvaliableCanChns:"<<ret<<endl;
    string canChannelNames{canChns};
    cout<<"canChannelNames:"<<canChannelNames<<endl;

    wb_int8_t can1[] = "CAN1";//假设打印出的端口名中有CAN1端口
    wb_uint16_t bufferSize = 1000;
    ret = wbOpenCanChn(can1,bufferSize);//打开”CAN1“端口
    cout<<"wbOpenCanChn:"<<ret<<endl;

    wb_int8_t enable = 1;
    ret = wbEnableRecvByCanChn(can1,enable);//使能端口接收数据
    cout<<"wbEnableRecvByCanChn:"<<ret<<endl;

    ret = wbEnableDoCanByChn(can1,enable);//使能”CAN1”DoCan功能
    cout<<"wbEnableDoCanByChn:"<<ret<<endl;

    ret=wbEnableDoCanCanfd(can1,true,64);
    cout<<"wbEnableDoCanCanfd:"<<ret<<endl;

    wb_uint32_t reqId = 0x1;//设置诊断请求id为0x11
    wb_uint32_t resId = 0x2;//设置诊断回复id为0x13

    ret = wbSetDoCanIds(can1,reqId,resId);
    cout<<"wbSetDoCanIds:"<<ret<<endl;



    //注册接收诊断消息的回调函数
    ret = wbSetRecvDoCanDataCallBack(can1,DOCANRECVFUNC_);
    cout<<"wbSetRecvDoCanDataCallBack:"<<ret<<endl;

    //可以继续设置docan的设置...//例如使用wbEnableDoCanCanfd接口使能CANFD功能，//使用wbSetDoCanReqExtId设置发送请求扩展id等}
    //发送诊断数据
    wb_uint8_t data[] = {0x10,0x01};
    wb_uint16_t dataLen = sizeof (data);
    wb_uint8_t option = 1;
    ret=wbSendDoCanData(can1,data,dataLen,option);
    cout<<"wbSendDoCanData:"<<ret<<endl;

    //等待回调函数被触发
    while(!DoCanRecvTriggered)
    {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [&] { return DoCanRecvTriggered; });
    }

    ret=wbClearRecvDoCanDataCallBack(can1);//删除注册的回调函数
    cout<<"wbClearRecvDoCanDataCallBack:"<<ret<<endl;

    ret=wbCloseCanChn(can1);
    cout<<"wbCloseCanChn:"<<ret<<endl;

    ret=wbLibExit();//清除连接、结束后台线程
    cout<<"wbLibExit:"<<ret<<endl;
    return 0;
}




