#include "wizbus_basic.h"
#include "wizbus_lin.h"
#include "wizbus_dolin.h"
#include <iostream>
#include <string>
#include <iomanip>
#include <mutex>
#include <condition_variable>
#include <thread>

/*
运行条件：
1.连接上鼎煜汽车Wizbus盒子并打开iEngine
2.其中一个端口的名称为LIN1
3.LIN1端口连接着被诊断ECU(如无实际ECU可使用鼎煜汽车模拟ECU代替)
*/

std::mutex mtx;
std::condition_variable cv;
bool  g_doLinRecvTriggered = false;

using namespace std;

//doLinRecvCallback
//接收DoLin消息的回调函数
void doLinRecvCallback(wb_uint8_t linId,wb_uint8_t nad,wb_uint8_t* data,wb_uint16_t datalen,int error)
{
    std::cout << "dataLen:"<< (int)datalen << std::endl;
    std::cout << "linId:"<<(int)linId << " nad:" << (int)nad << std::endl;
    std::cout << "recv message : ";
    for(auto i = 0;i < datalen; ++i)//打印出接收到的数据
    {
        std::cout << hex << setw(2) << setfill('0') << (int)data[i];
    }
    std::cout << std::endl;
    //根据下位机回复的数据，进行相应的解析判断与处理
    std::lock_guard<std::mutex> lock(mtx);
    g_doLinRecvTriggered = true;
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
    cout <<"port:" << (int)port << " state:" << (int)state << endl;

    wb_int8_t linChns[100];
    ret=wbGetAvaliableLinChns(linChns,sizeof (linChns));//获取总线上所有的lin端口
    cout<<"wbGetAvaliableLinChns:"<<ret<<endl;
    string portNames{linChns};
    cout<<"portNames:"<<portNames;

    wb_int8_t lin1[] = "LIN1";//假设打印出的端口名中有LIN1端口
    wb_uint16_t bufferSize = 1000;
    ret = wbOpenLinChn(lin1,bufferSize);//打开”LIN1“端口
    cout<<"wbOpenLinChn:"<<ret<<endl;

    wb_int8_t enable = 1;
    ret = wbEnableRecvByLinChn(lin1,enable);//使能端口接收数据
    cout<<"wbEnableRecvByLinChn:"<<ret<<endl;

    ret = wbEnableDoLin(lin1,enable);//使能”LIN1”DoLin功能
    cout<<"wbEnableDoLin:"<<ret<<endl;

    wb_uint8_t mode = 0;//1:slave 0:master
    ret  = wbSetDoLinMode(lin1,mode);//设置下位机在使用dolin时的工作模式,默认为master
    cout<<"wbSetDoLinMode:"<<ret<<endl;
    //可以继续设置dolin的设置，例如使用wbSetDoLinPadding接口设置数据填充，使用wbSetDoLinStMin设置stmin等

    ret = wbSetRecvDoLinDataCallBack(lin1,doLinRecvCallback);//注册接收诊断消息的回调函数
    cout<<"wbSetRecvDoLinDataCallBack:"<<ret<<endl;
    wb_uint8_t nadValue = 0x13;
    wb_uint8_t nadValue_slave = 0x14;
    ret = wbSetDoLinMasterNad(lin1,nadValue);//设置Nad
    cout<<"wbSetDoLinMasterNad:"<<ret<<endl;
    ret = wbSetDoLinSlaveNad(lin1,nadValue_slave);
    cout<<"wbSetDoLinSlaveNad:"<<ret<<endl;

    //发送诊断数据
    wb_uint8_t data[] = {0x10,0x01};
    wb_uint16_t dataLen = sizeof (data);
    ret=wbSendDoLinData(lin1,data,dataLen);//发送3c
    cout<<"wbSendDoLinData1:"<<ret<<endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    wb_uint8_t data2[] = {};
    wb_uint16_t datalen2=sizeof (data2);
    ret=wbSendDoLinData(lin1,data2,datalen2);//发送3D
    cout<<"wbSendDoLinData2:"<<ret<<endl;

    //等待回调函数被触发
    {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [&] { return g_doLinRecvTriggered; });
    }
    ret=wbClearRecvDoLinDataCallBack(lin1);
    cout<<"wbClearRecvDoLinDataCallBack:"<<ret<<endl;

    ret=wbCloseLinChn(lin1);//删除注册的回调函数
    cout<<"wbCloseLinChn:"<<ret<<endl;

    ret=wbLibExit();//清除连接、结束后台线程
    cout<<"wbLibExit:"<<ret<<endl;

    return 0;
}

