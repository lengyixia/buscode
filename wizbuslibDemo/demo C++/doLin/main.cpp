#include "wizbus_basic.h"
#include "wizbus_lin.h"
#include "wizbus_dolin.h"
#include <iostream>
#include <string>
#include <thread>
#include <atomic>

/*
运行条件：
1.连接上鼎煜汽车Wizbus盒子并打开iEngine
2.其中一个通道的名称为LIN1
3.LIN1通道连接着被诊断ECU(如无实际ECU可使用鼎煜汽车模拟ECU代替)
4.编译条件：C++11及以上版本
SDK的API开发CAN诊断的流程。用户可基于此DEMO流程，开发自己的业务逻辑。
具体实现：
1.初始化设备：打开LIN通道，设定通信参数。
2.检查Wizbus设备和被诊断设备之间通信是否准确（LIN参数是否匹配）。如已通过其他方式确认，此步可忽略。
3.请求进入扩展会话.请求密钥，计算key并发送，解锁扩展会话。
4.启动子线程：在诊断空闲时周期性发送保持会话命令（3E 00）.
5.读取一百次DTC数据.(19服务)
6.结束诊断，退出程序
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


int openLinForDiag(const string &channelName)
{
    wb_uint16_t bufferSize = 1000;//通道可缓存1000帧消息
    auto ret{wbOpenLinChn(channelName.c_str(),bufferSize)};//打开”LIN1“通道
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbOpenLinChn:"<<ret<<endl;
        return WB_FAIL;
    }

    ret = wbSetLinBaudrate(channelName.c_str(),19200);//设置LIN总线波特率为19200
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbSetLinBaudrate:"<<ret<<endl;
        return WB_FAIL;
    }

    ret = wbSetLinVersion(channelName.c_str(),1);//设置LIN总线协议为2.0版本
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbSetLinVersion:"<<ret<<endl;
        return WB_FAIL;
    }

    wb_int8_t enable = 1;
    ret = wbEnableRecvByLinChn(channelName.c_str(),enable);//使能通道接收数据
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbEnableRecvByLinChn:"<<ret<<endl;
        return WB_FAIL;
    }
    return FunctionReturnCode::SUCCESS;
}


void exitDemo(const string &channelName)
{
    wb_uint8_t enableDoLin{false};
    auto ret{wbEnableDoLin(channelName.c_str(),enableDoLin)};
    cout<<"wbEnableDoLin:"<<ret<<endl;

    ret=wbCloseLinChn(channelName.c_str());//关闭通道
    cout<<"wbCloseLinChn:"<<ret<<endl;

    ret=wbLibExit();//清除连接、结束后台线程等
    cout<<"wbLibExit:"<<ret<<endl;
}


int checkLinBusState(const string &channelName)
{

}

int main()
{
    int ret{-1};//接口返回值，0为成功，其他请详细查阅wizbus_error.h
    //1.初始化库并检查可用的端口

    //根据dll所在路径获取iEngine_pro路径，实际使用需根据wizbus_lib.dll和iEngine_Pro相对路径改为iengine_pro实际的目录
    char iEnginePathBuffer[200]{0};
    wb_uint16_t iEnginePathBufferLen{200};
    ret=getDllPath(iEnginePathBuffer,iEnginePathBufferLen);
    if(ret||(iEnginePathBufferLen==0))
        return 1;
    std::string iEnginePath{iEnginePathBuffer};
    iEnginePath.append("\\..\\IEngine_Pro\\iEngine_Pro.exe");//iEngine_Pro相对路径

    bool hideIengineGui{true};//以后台服务的形式启动iEngine_Pro
    ret = wbLibInitAndStartIengine(iEnginePath.c_str(),hideIengineGui);//初始化库并启动驱动iEngine_Pro，调用其他函数前必须先调用这个函数
    cout<<"wbLibInitAndStartIengine:"<<ret<<endl;
    if(ret)
        return 1;

    wb_int8_t linChns[100];
    wbGetAvaliableLinChns(linChns,sizeof(linChns));//获取下位机盒子上所有可用的CAN通道，返回"CAN1,CAN2,CAN3"
    //2.使用通道名称为“LIN1”的通道进行诊断,打开将用于诊断的通道并设置通信参数
    cout<<"wbGetAvaliableLinChns:"<<ret<<endl;
    string portNames{linChns};
    cout<<"portNames:"<<portNames<<endl;

    string lin1{"LIN1"};//假设打印出的通道名中有LIN1通道，通道名可在iEngine_Pro上修改
    ret=openLinForDiag(lin1);
    if(ret)
    {
        cout<<"打开端口失败，请检查端口是否存在"<<endl;
        exitDemo(lin1);
        return 2;
    }
//3.检查总线通信状态（如果用户通过其他途径确认总线正常，此步可忽略）
    ret=checkLinBusState(lin1);
    if(ret)
    {
        cout<<"检测到通信不正常，请确认总线参数是否和被诊断设备一致"<<endl;
        exitDemo(lin1);
        return 3;
    }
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


    return 0;
}

