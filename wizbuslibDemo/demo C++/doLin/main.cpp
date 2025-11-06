#include "wizbus_basic.h"
#include "wizbus_lin.h"
#include "wizbus_dolin.h"
#include <iostream>
#include <string>
#include <thread>

/*
运行条件：
1.连接上鼎煜汽车Wizbus盒子并打开iEngine
2.其中一个通道的名称为LIN1
3.LIN1通道连接着被诊断ECU(如无实际ECU可使用鼎煜汽车模拟ECU代替)
4.编译条件：MSVC2019或者MSVC2022
Demo功能：
1.使用Wizbus SDK进行LIN诊断
2.进入扩展会话
3.子线程中周期性发送保持会话命令
4.读取一百次DTC
5.结束保持会话子线程
6.退出库
*/

using namespace std;

std::atomic<bool> g_docanFinished{false};

/**
 * @brief sendDoLinData 发送诊断数据
 * @param channel LIN 通道名
 * @param data 诊断数据指针
 * @param dataLen 诊断数据长度，即字节数
 * @return true=发送成功，false=发送失败
 */
bool sendDoLinData(const wb_int8_t *channel,wb_uint8_t *data,const wb_uint16_t &dataLen)
{
    wb_uint8_t  recvNRC78Times{0};
    wb_uint8_t  respNad{0};
    wb_uint8_t  respData[64]{0};
    wb_uint16_t respDataLen{64};
    auto ret{wbSendDoLinDataWaitResp(channel,
                                data,
                                dataLen,
                                1,//启用NAD 7f功能
                                1000,//发送3C或者其他数据时超过1000毫秒还没发送成功视为发送失败
                                1,//需要回复响应数据
                                100,//3C 3D间隔100毫秒
                                3000,//诊断发送成功后超过3秒没收到响应视为诊断失败
                                5000,//收到NRC78后超过5秒没收到进一步响应视为诊断失败
                                &recvNRC78Times,//获取收到NRC78的次数，最多5次
                                &respNad,//响应的Nad值
                                respData,//响应的诊断数据
                                &respDataLen)};//诊断数据的长度
    cout<<"wbSendDoLinDataWaitResp:"<<ret<<endl;
    if(ret!=0)//处理错误
    {
        cout<<"DoLin error.error code="<<ret<<endl;
        return false;
    }
    else//诊断成功，处理诊断结果
    {
        for(int i{0};i!=respDataLen;++i)
        {
            cout<<"respData["<<i<<"]="<<std::hex<<(int)respData[i]<<endl;
        }
        return true;
    }
}

/**
 * @brief testerPresent 保持扩展会话，间隔一秒钟发送一次保持数据
 * @param channel LIN 通道名
 * @param data 诊断数据指针
 * @param dataLen 诊断数据长度，即字节数
 */
void testerPresent(const wb_int8_t *channel,wb_uint8_t *data,const wb_uint16_t &dataLen)
{
    while(!g_docanFinished)//读取完DTC后退出会话保持
    {
        sendDoLinData(channel,data,dataLen);//发送会话保持数据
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
    ret=wbGetPortCommWithIengine(&port,&state);//可选，获取当前进程与iEngine_Pro进程之间的Socket通信通道和连接状态
    cout<<"wbGetPortCommWithIengine:"<<ret<<endl;
    cout <<"port:" << (int)port << " state:" << (int)state << endl;

    wb_int8_t linChns[1000];
    ret=wbGetAvaliableLinChns(linChns,sizeof (linChns));//获取总线上所有的LIN通道,返回"LIN1,LIN2,LIN3"
    cout<<"wbGetAvaliableLinChns:"<<ret<<endl;
    string portNames{linChns};
    cout<<"portNames:"<<portNames<<endl;

    wb_int8_t lin1[] = "LIN1";//假设打印出的通道名中有LIN1通道，通道名可在iEngine_Pro上修改
    wb_uint16_t bufferSize = 1000;//通道可缓存1000帧消息
    ret = wbOpenLinChn(lin1,bufferSize);//打开”LIN1“通道
    cout<<"wbOpenLinChn:"<<ret<<endl;

    ret = wbSetLinBaudrate(lin1,19200);//设置LIN总线波特率为19200
    cout<<"wbSetLinBaudrate:"<<ret<<endl;

    ret = wbSetLinVersion(lin1,1);//设置LIN总线协议为2.0版本
    cout<<"wbSetLinVersion:"<<ret<<endl;

    wb_int8_t enable = 1;
    ret = wbEnableRecvByLinChn(lin1,enable);//使能通道接收数据
    cout<<"wbEnableRecvByLinChn:"<<ret<<endl;

    ret = wbEnableDoLin(lin1,enable);//使能LIN1通道DoLin功能
    cout<<"wbEnableDoLin:"<<ret<<endl;

    ret = wbSetDoLinPadding(lin1,true,0xcc);//帧填充=cc，可选
    cout<<"wbSetDoLinPadding:"<<ret<<endl;

    ret = wbSetDoLinStMin(lin1,0);//设置lin stmin,可选
    cout<<"wbSetDoLinStMin:"<<ret<<endl;

    wb_uint8_t mode = 0;//1:slave 0:master
    ret  = wbSetDoLinMode(lin1,mode);//设置下位机在使用dolin时的工作模式,默认为master,可选
    cout<<"wbSetDoLinMode:"<<ret<<endl;

    wb_uint8_t nadValue = 0x2;
    ret = wbSetDoLinMasterNad(lin1,nadValue);//设置Nad
    cout<<"wbSetDoLinMasterNad:"<<ret<<endl;

    wb_uint8_t data[] = {0x10,0x03};//诊断请求数据
    wb_uint16_t dataLen = sizeof(data);//请求数据长度
    if(sendDoLinData(lin1,data,dataLen))//发送诊断数据
    {
        //在子线程运行保持会话
        wb_uint8_t testerPresentCmd[] = {0x3E,0x00};//诊断数据,保持会话
        wb_uint16_t testerPresentCmdLen = sizeof (testerPresentCmd);
        thread testerPresentThread(testerPresent,lin1,testerPresentCmd,testerPresentCmdLen);//在子线程中周期性发送保持会话

        int cycleCount{100};
        wb_uint8_t readDtcCmd[] = {0x19,0x03,0x08};//诊断数据,读取DTC
        wb_uint16_t readDtcCmdLen = sizeof (readDtcCmd);
        while (cycleCount>0)//读100次DTC
        {
            sendDoLinData(lin1,readDtcCmd,readDtcCmdLen);
            std::this_thread::sleep_for(std::chrono::seconds(1));//线程休眠一秒钟
            --cycleCount;
        }
        g_docanFinished=true;//设置标志位，结束会话保持子线程
        testerPresentThread.join();//等待子线程执行完成
        //如果还要继续诊断则继续调用 wbSendDoLinDataWaitResp
    }
    ret=wbCloseLinChn(lin1);//关闭通道
    cout<<"wbCloseLinChn:"<<ret<<endl;

    ret=wbLibExit();//清除连接、结束后台线程等
    cout<<"wbLibExit:"<<ret<<endl;

    return 0;
}

