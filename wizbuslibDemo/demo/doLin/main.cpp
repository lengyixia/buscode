#include "wizbus_basic.h"
#include "wizbus_lin.h"
#include "wizbus_dolin.h"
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
bool  DoLinRecvTriggered = false;

using namespace std;

//DOLINRECVFUNC_
//接收DoLin消息的回调函数
void DOLINRECVFUNC_(wb_uint8_t linId,wb_uint8_t nad,wb_uint8_t* data,wb_uint16_t datalen)
{
    std::cout << "rxDoCan dataLen : "<< (int)datalen << std::endl;
    std::cout << "Linid : "<<(int)linId << " nad :" << (int)nad << std::endl;
    for(auto i = 0;i < datalen; ++i)
    {
        std::cout << "recv message : ";
        if(data[i] == '\0')break;
        std::cout << hex << setw(2) << setfill('0') << (int)data[i];
        if (i < (datalen- 1) && data[i+1] != '\0') {std::cout << " ";}
        std::cout << std::endl;
    }
    //打印出接收到的数据
    //根据下位机回复的数据，进行相应的解析判断与处理
    std::lock_guard<std::mutex> lock(mtx);
    DoLinRecvTriggered = true;
    cv.notify_all();
}

int main()
{
    int ret;
    //接口返回值，一般0为成功，其他请详细查阅wizbus_error.h
    ret = wbLibInit();
    //初始化库
    wb_uint16_t port;
    wb_uint8_t state;
    wbGetPortCommWithIengine(&port,&state);
        //获取iengine通信端口和连接状态
    cout <<" port :" << (int)port << " state :" << (int)state << endl;
    wb_int8_t Linchns[100];
    wbGetAvaliableLinChns(Linchns,sizeof (Linchns));
    //获取总线上所有的lin端口
    for (size_t i = 0;
         i < sizeof(Linchns); ++i){if (Linchns[i] == '\0')break;
        char linname = static_cast<char>(Linchns[i]);
        cout << linname;
            //打印出端口名}
        //假设打印出的端口名中有LIN1端口
        wb_int8_t LinName[] = "LIN1";
        wb_uint16_t bufferSize = 1000;
        ret = wbOpenLinChn(LinName,bufferSize);
        //打开”LIN1“端口
        wb_int8_t enable = 1;
        ret = wbEnableRecvByLinChn(LinName,enable);
        //使能端口接收数据
        cout << "wbEnableRecvByLinChnret :"<< ret << endl;
        ret = wbEnableDoLinByChn(LinName,enable);
        //使能”LIN1”DoLin功能
        cout << "wbEnableDoLinByChnret : "<< ret << endl;
        wb_uint8_t mode = 1;
        //1:slave 0:master ret  = wbSetDoLinMode(chnName,mode);
        //设置下位机在使用dolin时的工作模式,默认未master std::cout << "wbSetDoLinMode ret : "<< ret << std::endl;
        {//可以继续设置dolin的设置...//例如使用wbSetDoLinPadding接口设置数据填充，//使用wbSetDoLinStMin设置stmin等
        }
            //注册接收诊断消息的回调函数
            ret = wbSetRecvDoLinDataCallBack(chnName,DOCANRECVFUNC_);
            cout << "wbSetRecvDoLinDataCallBack ret :"<< ret << endl;
            //设置Nadwb_uint8_t nadValue = 0x13;
            wb_uint8_t nadValue_slave = 0x14;
            ret = wbSetDoLinMasterNad(chnName,nadValue);
            std::cout << "wbSetDoLinMasterNad ret : "<< ret << std::endl;
            ret = wbSetDoLinSlaveNad(chnName,nadValue_slave);
            std::cout << "wbSetDoLinSlaveNad ret : "<< ret << std::endl;
            //发送诊断数据
            {
                wb_int8_t chnName[] = "LIN1";
                wb_uint8_t data[] = {0x01,0x02,0x03};
                wb_uint16_t dataLen = sizeof (data);
                wbSendDoLinData(chnName,data,dataLen);
                    //发送3ccout << "wbSendDoLinData 3C ret : "<< ret << endl;
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                wb_uint8_t data2[] = {};
                wb_uint16_t datalen2 = 0;
                ret = wbSendDoLinData(chnName,data2,datalen2);
                //发送3Dcout << "wbSendDoLinData 3D ret : "<< ret << endl;}
                //等待回调函数被触发
                while(!DoLinRecvTriggered){std::unique_lock<std::mutex> lock(mtx);
                    cv.wait(lock, [&] { return DoLinRecvTriggered; });}
                wbClearRecvDoLinDataCallBack(chnName)
                    //删除注册的回调函数
                    wbLibExit();
                //清除连接、结束后台线程
                return 0;
            }

