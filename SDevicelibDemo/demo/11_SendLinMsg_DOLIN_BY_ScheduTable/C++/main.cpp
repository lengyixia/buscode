#include "SDev_Common.h"
#include "SDev_LIN.h"
#include <iostream>
#include <string>
#include <thread>

/*
 * Demo功能：
1.展示发送和接收ldf数据库中的LIN消息
2.初始化库并启动驱动程序
3.打开lin1 lin3两个通道,并设置通信参数
4.使能两个通道接收消息
5.加载数据库到两个通道
6.将数据库中的消息使用master发送报头和slave发送数据的模式收发，循环收发一遍数据库中所有消息
7.将数据库中的消息使用master发送报头和数据的模式，循环收发一遍数据库中所有消息
8.卸载通道上加载好的数据库
9.关闭lin1 lin3,退出库

运行条件：
1.连接上鼎煜汽车仿真设备并打开SDeviceManager
2.有名称为lin1和lin3的两个通道，且可互相通信
3.编译条件：C++11及以上
*/

using namespace std;

/**
 * @brief initLibAndStartSDeviceManager 初始化SDeviceManager库函数并启动SDeviceManager
 * @return 0=成功，其他=失败
 */
int initLibAndStartSDeviceManager()
{
    //根据dll所在路径获取SDeviceManager路径，实际使用需根据SDeviceLib.dll和SDeviceManager相对路径改为SDeviceManager实际的路径
    char SDeviceManagerPathBuffer[1000]{0};//缓冲区
    c_uint16_t SDeviceManagerPathBufferLen{1000};//缓冲区长度
    auto ret{getDllPath(SDeviceManagerPathBuffer,SDeviceManagerPathBufferLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"getDllPath:"<<ret<<endl;
        return ret;
    }
    std::string SDeviceManagerPath{SDeviceManagerPathBuffer};
    SDeviceManagerPath.append("\\..\\..\\..\\demodatabase\\DemoGenerateKey.dll");//SDeviceManager相对路径

    bool hideSDeviceManagerGui{true};//以后台服务的形式启动SDeviceManager
    ret = SDev_LibInitExt(SDeviceManagerPath.c_str(),hideSDeviceManagerGui);//初始化库并启动驱动SDeviceManager，调用其他函数前必须先调用这个函数
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_LibInitExt:"<<ret<<endl;
        return ret;
    }

    return FunctionReturnCode::SUCCESS;
}


/**
 * @brief openAndConfigureLinChannel 打开LIN通道并配置参数
 * @param channelName LIN通道名称
 * @return 成功返回0，失败返回其他
 */
int openAndConfigureLinChannel(const vector<string> &channelNames)
{
    c_uint16_t bufferSize{1000};//通道可缓存1000帧消息
    for(auto &channelName:channelNames)
    {
        auto &&ret{SDev_OpenLinChn(channelName.c_str(),bufferSize)};//打开”LIN1“通道
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"SDev_OpenLinChn:"<<ret<<endl;
            return ret;
        }

        //设置LIN总线波特率：范围1K-20Kbps,出厂默认19.2Kbps
        ret = SDev_SetLinBaudrate(channelName.c_str(),19200);//设置LIN总线波特率为19200bps
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"SDev_SetLinBaudrate:"<<ret<<endl;
            return ret;
        }
        //设置LIN总线协议版本，支持1.3和2.x版本，出厂默认版本是2.0
        LinVersion versionn{LinVersion::VERSION2_0};
        ret = SDev_SetLinVersion(channelName.c_str(),versionn);//设置LIN总线协议为2.0版本
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"SDev_SetLinVersion:"<<ret<<endl;
            return ret;
        }
    }
    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief exitDemo 退出应用
 * @param channelNames LIN通道名称
 */
void exitDemo(const vector<string> &channelNames)
{
    for(const auto &channelName:channelNames)
    {
        auto ret{SDev_CloseLinChn(channelName.c_str())};//关闭通道
        cout<<"continue:"<<std::dec<<ret<<endl;
    }
    auto ret{SDev_LibExit()};//清除连接、结束后台线程等
    cout<<"SDev_LibExit:"<<std::dec<<ret<<endl;
}

/**
 * @brief enableChannelReceive 使能通道接收消息
 * @param channelNames 通道名称
 * @return 成功返回0，失败返回其他
 */
int enableChannelReceive(const vector<string> &channelNames)
{
    c_int8_t enableReceive{true};//使能接收消息
    for(const auto &channelName:channelNames)
    {
        auto &&ret{SDev_EnableRecvByChn(channelName.data(),enableReceive)}; //使能通道接收数据
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"SDev_EnableRecvByChn:"<<ret<<endl;
            return ret;
        }
    }
    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief unloadldf 卸载已经加载的数据库
 * @param channel1 被卸载通道1名称
 * @param channel2 被卸载通道2名称
 */
void unloadLdf(const string &channel1,const string &channel2)
{
    auto ret{SDev_UnloadLinDbFile(channel1.c_str())};
    cout<<"SDev_UnloadLinDbFile:"<<ret<<endl;

    ret=SDev_UnloadLinDbFile(channel2.c_str());
    cout<<"SDev_UnloadLinDbFile:"<<ret<<endl;
}

/**
 * @brief printFrameAllSignalsRawValue 打印某一帧消息里所有信号的原始值
 * @param channelName FR通道名
 * @param frameName 帧名称
 * @return 0=成功，其他=失败
 */
int printFrameAllSignalsRawValue(const char *channelName,const char *frameName)
{
    string frameNameStr{frameName};
    if(frameNameStr.empty())
        return -1;
    char signalsNameBuffer[500][120]{0};
    int signalsNameBufferLen{500};
    auto &&ret{SDev_GetLinSignalsInFrame(channelName,frameName,signalsNameBuffer,&signalsNameBufferLen)};//获取帧里所有信号名称
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_GetLinSignalsInFrame:"<<dec<<ret<<endl;
        return ret;
    }
    if(signalsNameBufferLen>0)
    {
        c_uint64_t signalRawValue{0};
        for(int i{0};i!=signalsNameBufferLen-1;++i)
        {
            ret=SDev_GetLinSignalRawValue(channelName,frameName,signalsNameBuffer[i],&signalRawValue);//获取信号值
            if(ret!=FunctionReturnCode::SUCCESS)
            {
                cout<<"SDev_GetLinSignalRawValue:"<<dec<<ret<<endl;
                continue;
            }
            cout<<string{signalsNameBuffer[i]}<<":"<<dec<<signalRawValue<<endl;
        }
    }
    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief sendAndReceiveFrame 从一个通道发送消息并从另一个通道接收消息并显示消息数据
 * @param channel1 发送通道名
 * @param channel2 接收通道名
 * @param frameName 帧消息
 * @return 0=成功，其他=失败
 */
int sendAndReceiveMasterFrame(const char *channel1,const char *channel2,const char *frameName)
{
    auto &&ret{SDev_LinMasterSendFrame(channel1,frameName)};//使用消息在数据库中的名称发送一帧消息
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_LinMasterSendFrameId:"<<ret<<endl;
        return ret;
    }

    c_uint8_t flag{0};//用于获取接收到的消息标志， bit0: =1传输方向为发送
    c_uint8_t id{0};
    c_uint8_t data[64];
    c_uint8_t dataLen{sizeof(data)};
    c_uint8_t checkSum{0};
    c_uint64_t timeStamp{0};//时间戳
    c_uint16_t errCode{0};//用于获取接收消息时是否发生错误，0没有发生，其他见SDev_Types.h tagErrCode
    c_int8_t   msgNameBuffer[120]{0} ;
    c_uint32_t maxWaitTime{5000};//当接收缓冲区没有数据时最长等待5秒然后返回
    ret=SDev_RecvLinMsgExt(channel2,&flag,&id,data,&dataLen,&checkSum,&timeStamp,&errCode,msgNameBuffer,maxWaitTime);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_RecvLinMsgExt:"<<dec<<ret<<endl;
        return ret;
    }
    //打印接收到的帧名和数据
    cout<<"msgNameBuffer:"<<string{msgNameBuffer}<<endl;
    printFrameAllSignalsRawValue(channel2,msgNameBuffer);
    cout<<endl;
    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief sendAndReceiveFrame 从一个通道发送消息并从另一个通道接收消息并显示消息数据
 * @param masterChannel 主节点通道名
 * @param frameName 帧消息
 * @return 0=成功，其他=失败
 */
int sendAndReceiveSlaveFrame(const char *masterChannel,const char *frameName)
{
    auto &&ret{SDev_LinMasterSendFrameId(masterChannel,frameName)};//使用消息在数据库中的名称发送一帧消息
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_LinMasterSendFrameId:"<<ret<<endl;
        return ret;
    }

    c_uint8_t flag{0};//用于获取接收到的消息标志，bit0: =1传输方向为发送)
    c_uint8_t id{0};
    c_uint8_t data[64];
    c_uint8_t dataLen{sizeof(data)};
    c_uint8_t checkSum{0};
    c_uint64_t timeStamp{0};//时间戳
    c_uint16_t errCode{0};//用于获取接收消息时是否发生错误，0没有发生，其他见SDev_Types.h tagErrCode
    c_int8_t   msgNameBuffer[120]{0} ;
    c_uint32_t maxWaitTime{5000};//当接收缓冲区没有数据时最长等待5秒然后返回
    ret=SDev_RecvLinMsgExt(masterChannel,&flag,&id,data,&dataLen,&checkSum,&timeStamp,&errCode,msgNameBuffer,maxWaitTime);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_RecvLinMsgExt:"<<dec<<ret<<endl;
        return ret;
    }
    //打印接收到的帧名和数据
    cout<<"msgNameBuffer:"<<string{msgNameBuffer}<<endl;
    printFrameAllSignalsRawValue(masterChannel,msgNameBuffer);
    cout<<endl;
    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief changeFirstSignalInFrame 修改帧的第一个信号值
 * @param slaveChannel 通道名称
 * @param frameName 帧名
 * @return 0=成功，其他=失败
 */
int changeAllSignalsInFrame(const char *slaveChannel,const char *frameName)
{
    char signalsName[500][120]{{0}};//ldf数据库中所有消息的帧名称缓冲区，帧名称最长为120字节
    int signalsNameLen{500};//缓冲长度
    auto &&ret{SDev_GetLinSignalsInFrame(slaveChannel,frameName,signalsName,&signalsNameLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_GetLinSignalsInFrame:"<<ret<<endl;
        return ret;
    }
    if(signalsNameLen>0)
    {
        c_int64_t newRawValue{1};
        for(int i{0};i!=signalsNameLen-1;++i)
        {
            ret=SDev_ChangeLinSignalRawValue(slaveChannel,frameName,signalsName[i],newRawValue);
            if(ret!=FunctionReturnCode::SUCCESS)
            {
                cout<<"SDev_ChangeLinSignalRawValue:"<<ret<<endl;
                return ret;
            }
        }
    }
    else
    {
        cout<<"There no signal in frame:"<<frameName<<endl;
    }
    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief sendAndRecvLdfMasterMsg 使用主节点发报头和数据的方式收发数据库中的消息
 * @param channel1 发送数据的通道名称
 * @param channel2 接收数据的通道名
 */
void sendAndRecvLdfMasterMsg(const string &channel1,const string &channel2)
{
    char msgsName[1000][120]{{0}};//ldf数据库中所有消息的帧名称缓冲区，帧名称最长为120字节
    int msgNumber{1000};//缓冲长度
    auto ret{SDev_GetAllLinFrameNames(channel1.c_str(),msgsName,&msgNumber)};//获取帧名
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_GetAllLINFrameNames:"<<ret<<endl;
        return;
    }

    ret=SDev_ClearRecvQueue(channel1.c_str());//收发前清空通道2，即接收通道的接收缓冲区
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_ClearRecvQueue:"<<ret<<endl;
        return;
    }

    for(int i{0};i!=msgNumber-1;++i)
    {
        //先发信号值没被修改前的帧
        ret=sendAndReceiveMasterFrame(channel1.c_str(),channel2.c_str(),msgsName[i]);
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"sendAndReceiveMasterFrame:"<<dec<<ret<<endl;
            continue;
        }
        //修改帧里的每一个信号
        ret=changeAllSignalsInFrame(channel1.c_str(),msgsName[i]);
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"sendAndReceiveFrame:"<<dec<<ret<<endl;
            continue;
        }
        //再发送一次修改信号后的帧
        ret=sendAndReceiveMasterFrame(channel1.c_str(),channel2.c_str(),msgsName[i]);
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"sendAndReceiveFrame:"<<dec<<ret<<endl;
            continue;
        }
        cout<<endl;
    }
}

/**
 * @brief sendAndRecvLdfSlaveMsg 使用主从节点的方式收发数据库中的消息
 * @param channel1 发送数据的通道名称
 * @param channel2 接收数据的通道名
 */
void sendAndRecvLdfSlaveMsg(const string &channel1,const string &channel2)
{
    char msgsName[1000][120]{{0}};//ldf数据库中所有消息的帧名称缓冲区，帧名称最长为120字节
    int msgNumber{1000};//缓冲长度
    auto ret{SDev_GetAllLinFrameNames(channel1.c_str(),msgsName,&msgNumber)};//获取帧名
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_GetAllLINFrameNames:"<<ret<<endl;
        return;
    }

    ret=SDev_ClearRecvQueue(channel1.c_str());//收发前清空通道2，即接收通道的接收缓冲区
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_ClearRecvQueue:"<<ret<<endl;
        return;
    }

    for(int i{0};i!=msgNumber-1;++i)
    {
        auto &&ret{SDev_LinSlaveSetFrame(channel2.c_str(),msgsName[i])};//配置从节点帧
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"SDev_LinSlaveSetFrame:"<<ret<<endl;
            continue;
        }

        // ret=sendAndReceiveSlaveFrame(channel1.c_str(),msgsName[i]);
        // if(ret!=FunctionReturnCode::SUCCESS)
        // {
        //     cout<<"sendAndReceiveSlaveFrame:"<<dec<<ret<<endl;
        //     continue;
        // }

        // ret=SDev_LinSlaveDelFrame(channel2.c_str(),msgsName[i]);//收发完成后删除配置好的从节点帧
        // if(ret!=FunctionReturnCode::SUCCESS)
        // {
        //     cout<<"SDev_LinSlaveDelFrame:"<<ret<<endl;
        //     continue;
        // }
    }
}

/**
 * @brief loadldf 两个通道加载数据库
 * @param channelNames 通道名称
 * @return 成功返回0，失败返回其他
 */
int loadLdf(const vector<string> &channelNames)
{
    c_int8_t dllPathBuffer[500]{0};//SDeviceLib.dll路径缓冲
    c_uint16_t dllPathBufferLen{sizeof(dllPathBuffer)};//缓冲大小
    auto ret{getDllPath(dllPathBuffer,dllPathBufferLen)};//获取路径
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"getDllPath:"<<ret<<endl;
        return ret;
    }

    string dllPath{dllPathBuffer};
    auto ldfPath{dllPath+"\\..\\..\\..\\demodatabase\\demoLDF.ldf"};//使用SDeviceLib.dll路径获取ldf数据库路径
    for(auto &channel:channelNames)
    {
        ret=SDev_LoadLinDbFile(channel.c_str(),ldfPath.c_str());//通道1加载数据库
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"SDev_LoadLinDbFile:"<<ret<<endl;
            return ret;
        }
    }
    return FunctionReturnCode::SUCCESS;
}

int transmissionFrameByScheduleTable(const char* chnName,const char* scheduleTableName)
{
    auto &&ret{SDev_CreateScheduleTable(chnName,scheduleTableName)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_CreateScheduleTable:"<<ret<<endl;
        return ret;
    }

    char msgsName[1000][120]{{0}};//ldf数据库中所有消息的帧名称缓冲区，帧名称最长为120字节
    int msgNumber{1000};//缓冲长度
    ret=SDev_GetAllLinFrameNames(chnName,msgsName,&msgNumber);//获取帧名
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_GetAllLINFrameNames:"<<ret<<endl;
        return ret;
    }

    for(int i{0};i!=msgNumber-1;++i)
    {
        cout<<"msgsName[i]:"<<string{msgsName[i]}<<endl;
        ret=SDev_AddScheduleLdfFrame(chnName,scheduleTableName,msgsName[i]);
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"SDev_AddScheduleLdfFrame:"<<ret<<endl;
            return ret;
        }
    }
    bool enableScheduleTanble{true};
    ret=SDev_SetScheduleEnabled(chnName,scheduleTableName,enableScheduleTanble);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetScheduleEnabled:"<<ret<<endl;
        return ret;
    }
    ret=SDev_StartScheduleTable(chnName);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_StartScheduleTable:"<<ret<<endl;
        return ret;
    }
    return FunctionReturnCode::SUCCESS;
}


/**
 * @brief setDoLinParameters 设置LIN诊断相关参数
 * @param channelName LIN通道名称
 * @return 0=成功，其他=失败
 */
int setDoLinParameters(const string &channelName)
{
    c_uint8_t enableDoLin{true};
    auto &&ret{SDev_EnableDoLin(channelName.c_str(),enableDoLin)};//使能LIN1通道DoLin功能
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_EnableDoLin:"<<ret<<endl;
        return ret;
    }

    c_uint8_t enablePadding{true};//使能诊断帧填充
    c_uint8_t paddingData{0xcc};//填充值
    ret = SDev_SetDoLinPadding(channelName.c_str(),enablePadding,paddingData);//帧填充=cc，可选
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetDoLinPadding:"<<ret<<endl;
        return ret;
    }

    //设定LIN诊断模式，默认运行在Master模式，除非有Slave模式需求，否则不需要设置
    // c_uint8_t mode{0};//1:slave 0:master
    // ret  = SDev_SetDoLinMode(channelName.c_str(),mode);//设置下位机在使用dolin时的工作模式,默认为master,可选
    // if(ret!=FunctionReturnCode::SUCCESS)
    // {
    //     cout<<"SDev_SetDoLinMode:"<<ret<<endl;
    //     return SDev__FAIL;
    // }

    //设置发送DoLin数据使用的NAD
    c_uint8_t nadValue{0x2};
    ret = SDev_SetDoLinMasterNad(channelName.c_str(),nadValue);//设置Nad
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetDoLinMasterNad:"<<ret<<endl;
        return ret;
    }

    return FunctionReturnCode::SUCCESS;
}


void doLinByScheduleTableCallback(LinDiagScheduleRespData* responseData)
{
    cout<<"responseData->diagName:"<<string{responseData->diagName}<<endl;
    cout<<"responseData:";
    for(int i{0};i!=responseData->respDataLen;++i)
    {
        cout<<hex<<(int)responseData->respData[i];
    }
    cout<<endl;

}
int doLinByScheduleTable(const char *requestChannel,const char *scheduleTableName)
{
    auto &&ret{SDev_CreateScheduleTable(requestChannel,scheduleTableName)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_CreateScheduleTable:"<<ret<<endl;
        return ret;
    }

    LinDiagScheduleTableMsg diagMsg;
    c_uint8_t requestData[]{0x10,0x03};
    diagMsg.reqData=requestData;
    diagMsg.reqDataLen=sizeof(requestData);
    diagMsg.useNad7f=true;
    diagMsg.maxSendReqTime=1000;
    diagMsg.needResp=true;
    diagMsg.recvRespDelay=200;
    diagMsg.maxRecvRespTime=3000;
    diagMsg.maxTimeIfNRC78=5000;
    diagMsg.delay=15;
    diagMsg.respCallBack=doLinByScheduleTableCallback;
    const char *diag1003{"1003"};
    ret=SDev_AddDiagnosticReqToSchedule(requestChannel,scheduleTableName,diag1003,&diagMsg);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_AddDiagnosticReqToSchedule:"<<ret<<endl;
        return ret;
    }

    bool enableScheduleTanble{true};
    ret=SDev_SetScheduleEnabled(requestChannel,scheduleTableName,enableScheduleTanble);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetScheduleEnabled:"<<ret<<endl;
        return ret;
    }
    ret=SDev_StartScheduleTable(requestChannel);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_StartScheduleTable:"<<ret<<endl;
        return ret;
    }
    return FunctionReturnCode::SUCCESS;
}
//1.展示发送和接收ldf数据库中的LIN消息
int main(int argc, char *argv[])
{
    int ret{-1};//接口返回值，0为成功，其他请详细查阅SDev_Types.h
    //2.初始化库并启动驱动程序
    ret=initLibAndStartSDeviceManager();
    if(ret)
    {
        cout<<"启动SDeviceManager失败，请检查路径是否有误"<<endl;
        return 1;
    }

    //3.打开lin1 lin3两个通道,并设置通信参数
    //假设收发的两个通道名称为lin1 lin3，实际使用时需改为实际通道名称，
    //实际通道名称见SDeviceManager界面，也可右击名称修改通道名
    string lin1{"LIN1"};
    string lin3{"LIN3"};
    vector<string> channelNames{lin1,lin3};
    ret=openAndConfigureLinChannel(channelNames);
    if(ret)
    {
        cout<<"打开端口失败，请检查端口是否存在"<<endl;
        exitDemo(channelNames);
        return 2;
    }

    //4.使能两个通道接收消息
    ret=enableChannelReceive(channelNames);
    if(ret)
    {
        cout<<"enableChannelReceive:"<<ret<<endl;
        exitDemo(channelNames);
        return 3;
    }

    //5.加载数据库到两个通道
    ret=loadLdf(channelNames);
    if(ret)
    {
        cout<<"loadLdf:"<<ret<<endl;
        exitDemo(channelNames);
        return 4;
    }
    //6.将数据库中的消息使用master发送报头和slave发送数据的模式收发，循环收发一遍数据库中所有消息
    sendAndRecvLdfSlaveMsg(lin1,lin3);

    const char* scheduleTableName{"scheduleTable"};
    transmissionFrameByScheduleTable(lin1.c_str(),scheduleTableName);

    //3.设定诊断传输层相关的参数
    ret=setDoLinParameters(lin1);
    if(ret)
    {
        cout<<"设置诊断参数失败，请检查设备连接状态"<<endl;;
        return 3;
    }
    const char* doLinScheduleTableName{"doLinScheduleTable"};
    doLinByScheduleTable(lin1.c_str(),doLinScheduleTableName);
    this_thread::sleep_for(chrono::seconds(50));

    ret=SDev_StopScheduleTable(lin1.c_str());
    if(ret)
    {
        cout<<"SDev_StopScheduleTable:"<<ret<<endl;;
    }

    ret=SDev_DestroyScheduleTable(lin1.c_str(),scheduleTableName);
    if(ret)
    {
        cout<<"enableChannelReceive:"<<ret<<endl;;
    }
    // //7.将数据库中的消息使用master发送报头和数据的模式，循环收发一遍数据库中所有消息
    // sendAndRecvLdfMasterMsg(lin1,lin3);
    //8.卸载通道上加载好的数据库
    unloadLdf(lin1,lin3);

    //9.关闭lin1 lin3,退出库
    exitDemo(channelNames);
    return 0;
}

