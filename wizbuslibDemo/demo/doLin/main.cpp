#include "wizbus_basic.h"
#include "wizbus_lin.h"
#include "wizbus_dolin.h"
#include <iostream>
#include <string>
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

// //doLinRecvCallback
// //接收DoLin消息的回调函数
// void doLinRecvCallback(wb_uint8_t linId,wb_uint8_t nad,wb_uint8_t* data,wb_uint16_t datalen,int error)
// {
//     std::cout << "dataLen:"<< (int)datalen << std::endl;
//     std::cout << "linId:"<<(int)linId << " nad:" << (int)nad << std::endl;
//     std::cout << "recv message : ";
//     for(auto i = 0;i < datalen; ++i)//打印出接收到的数据
//     {
//         std::cout << hex << setw(2) << setfill('0') << (int)data[i];
//     }
//     std::cout << std::endl;
//     //根据下位机回复的数据，进行相应的解析判断与处理
//     std::lock_guard<std::mutex> lock(mtx);
//     g_doLinRecvTriggered = true;
//     cv.notify_all();
// }

int main()
{
    int ret{-1};//接口返回值，一般0为成功，其他请详细查阅wizbus_error.h

    ret = wbLibInit();//初始化库
    cout<<"wbLibInit:"<<ret<<endl;

    wb_uint16_t port;
    wb_uint8_t state;
    ret=wbGetPortCommWithIengine(&port,&state);//获取iengine通信端口和连接状态，可选
    cout<<"wbGetPortCommWithIengine:"<<ret<<endl;
    cout <<"port:" << (int)port << " state:" << (int)state << endl;

    wb_int8_t linChns[1000];
    ret=wbGetAvaliableLinChns(linChns,sizeof (linChns));//获取总线上所有的lin端口
    cout<<"wbGetAvaliableLinChns:"<<ret<<endl;
    string portNames{linChns};
    cout<<"portNames:"<<portNames;

    wb_int8_t lin1[] = "LIN1";//假设打印出的端口名中有LIN1端口
    wb_uint16_t bufferSize = 1000;
    ret = wbOpenLinChn(lin1,bufferSize);//打开”LIN1“端口
    cout<<"wbOpenLinChn:"<<ret<<endl;

    ret = wbSetLinBaudrate(lin1,19200);//打开”LIN1“端口
    cout<<"wbSetLinBaudrate:"<<ret<<endl;

    ret = wbSetLinVersion(lin1,1);//打开”LIN1“端口
    cout<<"wbSetLinVersion:"<<ret<<endl;

    wb_int8_t enable = 1;
    ret = wbEnableRecvByLinChn(lin1,enable);//使能端口接收数据
    cout<<"wbEnableRecvByLinChn:"<<ret<<endl;

    ret = wbEnableDoLin(lin1,enable);//使能”LIN1”DoLin功能
    cout<<"wbEnableDoLin:"<<ret<<endl;

    ret = wbSetDoLinPadding(lin1,true,0xcc);//帧填充=cc，可选
    cout<<"wbSetDoLinPadding:"<<ret<<endl;

    ret = wbSetDoLinStMin(lin1,0);//设置lin stmin,可选
    cout<<"wbSetDoLinStMin:"<<ret<<endl;

    wb_uint8_t mode = 0;//1:slave 0:master
    ret  = wbSetDoLinMode(lin1,mode);//设置下位机在使用dolin时的工作模式,默认为master,可选
    cout<<"wbSetDoLinMode:"<<ret<<endl;

    if(mode==0)//master 模式
    {
        wb_uint8_t nadValue = 0x2;
        ret = wbSetDoLinMasterNad(lin1,nadValue);//设置Nad
        cout<<"wbSetDoLinMasterNad:"<<ret<<endl;

        //发送诊断数据
        wb_uint8_t data[] = {0x10,0x01};
        wb_uint16_t dataLen = sizeof(data);
        wb_uint8_t  recvNRC78Times{0};
        wb_uint8_t  respNad;
        wb_uint8_t  respData[64]{0};
        wb_uint16_t respDataLen{64};
        ret=wbSendDoLinDataWaitResp(lin1,data,dataLen,1,1000,1,100,3000,5000,&recvNRC78Times,&respNad,respData,&respDataLen);//发送3c
        cout<<"wbSendDoLinDataWaitResp:"<<ret<<endl;
        if(ret!=0)//处理错误
        {
            cout<<"DoLin error.error code="<<ret<<endl;
        }
        else//诊断成功，处理诊断结果
        {
            for(int i{0};i!=respDataLen;++i)
            {
                cout<<"respData["<<i<<"]="<<std::hex<<(int)respData[i]<<endl;
            }
        }
        //如需继续其他诊断，则继续调用wbSendDoLinDataWaitResp即可
    }
    else
    {
       //模拟被诊断端，略过
    }
    // ret = wbSetRecvDoLinDataCallBack(lin1,doLinRecvCallback);//注册接收诊断消息的回调函数
    // cout<<"wbSetRecvDoLinDataCallBack:"<<ret<<endl;

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    ret=wbCloseLinChn(lin1);//删除注册的回调函数
    cout<<"wbCloseLinChn:"<<ret<<endl;

    ret=wbLibExit();//清除连接、结束后台线程
    cout<<"wbLibExit:"<<ret<<endl;

    return 0;
}

