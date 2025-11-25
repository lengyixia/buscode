#include "SDev_Common.h"
#include "SDev_LIN.h"
#include <iostream>
#include <string>
#include <thread>

/*
 * Demo功能：
1.展示使用调度表发送LIN消息的同时进行LIN诊断
2.初始化库并启动驱动程序
3.打开LIN1 通道,并设置通信参数
4.使能LIN1通道接收消息
5.加载数据库到LIN通道
6.创建2个调度表，分别用于发送普通帧和诊断数据
7.数据库中所有帧添加到普通帧调度表中
8.设定诊断传输层相关的参数，添加诊断数据到诊断调度表
9.运行调度表60秒
10.卸载通道上加载好的数据库
11.关闭LIN1,退出库

运行条件：
1.连接上鼎煜汽车仿真设备并打开SDeviceManager
2.有名称为LIN1，且可和被诊断设备通信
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
    SDeviceManagerPath.append("\\..\\..\\SDeviceManager\\SDeviceManager.exe");//SDeviceManager相对路径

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
        cout<<"close ret:"<<std::dec<<ret<<endl;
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
void unloadLdf(const string &channel1)
{
    auto ret{SDev_UnloadLinDbFile(channel1.c_str())};
    cout<<"SDev_UnloadLinDbFile:"<<ret<<endl;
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

/**
 * @brief configureLdfFrameScheduleTable 数据库中所有帧都添加到调度表中
 * @param chnName 调度表所在通道
 * @param scheduleTableName 调度表名称
 * @return 0=成功，其他=失败
 */
int configureLdfFrameScheduleTable(const char* chnName,const char* scheduleTableName)
{
    //创建调度表，后续根据scheduleTableName来操作该调度表
    auto &&ret{SDev_CreateScheduleTable(chnName,scheduleTableName)};//根据调度表名称创建一个调度表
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
        ret=SDev_AddScheduleLdfFrame(chnName,scheduleTableName,msgsName[i]);//ldf数据库中的帧添加到调度表
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"SDev_AddScheduleLdfFrame:"<<ret<<endl;
            return ret;
        }
    }

    bool enableScheduleTanble{true};
    ret=SDev_SetScheduleEnabled(chnName,scheduleTableName,enableScheduleTanble);//使能调度表
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetScheduleEnabled:"<<ret<<endl;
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

/**
 * @brief configureDoLinScheduleTableCallback 从调度表中接收诊断回复的回调函数，打印诊断名称和回复数据
 * @param responseData 响应数据
 */
void configureDoLinScheduleTableCallback(LinDiagScheduleRespData* responseData)
{
    cout<<endl<<"-------------------------------------"<<endl;
    cout<<"responseData->diagName:"<<string{responseData->diagName}<<endl;
    cout<<"responseData:";
    for(int i{0};i!=responseData->respDataLen;++i)
    {
        cout<<hex<<(int)responseData->respData[i];
    }
    cout<<endl<<"-------------------------------------"<<endl;
}

/**
 * @brief configureDoLinScheduleTable 创建和配置用于诊断的调度表
 * @param requestChannel 诊断请求通达名
 * @param scheduleTableName 调度表名称
 * @return 0=成功，其他=失败
 */
int configureDoLinScheduleTable(const char *requestChannel,const char *scheduleTableName)
{
    auto &&ret{SDev_CreateScheduleTable(requestChannel,scheduleTableName)};//创建调度表
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_CreateScheduleTable:"<<ret<<endl;
        return ret;
    }

    LinDiagScheduleTableMsg diagMsg;
    c_uint8_t requestData[]{0x10,0x03};//诊断请求数据
    diagMsg.reqData=requestData;
    diagMsg.reqDataLen=sizeof(requestData);
    diagMsg.useNad7f=false;//是否使用NAD 7F发次此诊断请求，使用场景较少，一般为false
    diagMsg.maxSendReqTime=1000;//如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    diagMsg.needResp=true;//需要ECU回复正响应数据是为true，如果抑制正响应，此值要设为false
    diagMsg.recvRespDelay=200;//ms，从发送完3C数据到发送3D之间间隔的时间(P2Time)
    diagMsg.maxRecvRespTime=3000;//等待诊断响应的最长时间
    diagMsg.maxTimeIfNRC78=5000;//如果收到否定响应78后继续等待的时间，超时则判定为诊断失败
    diagMsg.delay=15;//调度表中两帧消息之间的时间间隔
    //回调函数指针，用于通知用户诊断的返回数据和执行结果，可以为nullptr，此时该诊断不会通知用户。
    //如不为空必须保证在调度表执行期间，该函数始终有效。
    diagMsg.respCallBack=configureDoLinScheduleTableCallback;//设置回调函数

    //添加一个诊断任务到调度表
    const char *diag1003{"1003"};//诊断名称，用户可以在回调函数中根据名称区分是哪个任务返回的数据
    ret=SDev_AddDiagnosticReqToSchedule(requestChannel,scheduleTableName,diag1003,&diagMsg);//诊断请求添加到调度表
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_AddDiagnosticReqToSchedule:"<<ret<<endl;
        return ret;
    }

    const char *diag1002{"1002"};
    (diagMsg.reqData)[1]=0x02;//修改诊断请求数据
    ret=SDev_AddDiagnosticReqToSchedule(requestChannel,scheduleTableName,diag1002,&diagMsg);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_AddDiagnosticReqToSchedule:"<<ret<<endl;
        return ret;
    }

    const char *diag1001{"1001"};
    (diagMsg.reqData)[1]=0x01;
    ret=SDev_AddDiagnosticReqToSchedule(requestChannel,scheduleTableName,diag1001,&diagMsg);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_AddDiagnosticReqToSchedule:"<<ret<<endl;
        return ret;
    }

    bool enableScheduleTanble{true};
    ret=SDev_SetScheduleEnabled(requestChannel,scheduleTableName,enableScheduleTanble);//使能调度表
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetScheduleEnabled666:"<<ret<<endl;
        return ret;
    }
    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief runScheduleTable20Seconds 运行调度表20秒然后清掉调度表
 * @param channelName 通道名
 * @param scheduleTable1 被清除调度表名称1
 * @param scheduleTable2 被清除调度表名称2
 */
void runScheduleTable20Seconds(const char *channelName,const char *scheduleTable1,const char *scheduleTable2)
{
    //开始该端口的调度表功能，会按照用户创建的调度表顺序执行调度表中的任务，如下方说明：
    //表1 任务1->表1 任务2->......->表1任务N(表1的最后一个任务)->表2任务1->表2任务2->
    //.....->表2任务M->表3任务->....->表P任务Q(最后一个表的最后一个任务)->表1任务1->重复循环
    //当一个调度表未使能时，跳过该表中的所有任务
    auto &&ret{SDev_StartScheduleTable(channelName)};
    if(ret)
    {
        cout<<"SDev_StartScheduleTable:"<<ret<<endl;;
    }

    this_thread::sleep_for(chrono::seconds(60));

    //停止调度表功能
    ret=SDev_StopScheduleTable(channelName);
    if(ret)
    {
        cout<<"SDev_StopScheduleTable:"<<ret<<endl;;
    }

    //销毁创建的调度表
    ret=SDev_DestroyScheduleTable(channelName,scheduleTable1);
    if(ret)
    {
        cout<<"SDev_DestroyScheduleTable:"<<ret<<endl;;
    }
    //销毁创建的调度表
    ret=SDev_DestroyScheduleTable(channelName,scheduleTable2);
    if(ret)
    {
        cout<<"SDev_DestroyScheduleTable:"<<ret<<endl;;
    }


}


//1.展示使用调度表发送LIN消息的同时进行LIN诊断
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
    string lin1{"LIN13"};
    vector<string> channelNames{lin1};
    ret=openAndConfigureLinChannel(channelNames);
    if(ret)
    {
        cout<<"打开端口失败，请检查端口是否存在"<<endl;
        exitDemo(channelNames);
        return 2;
    }

    //4.使能接收消息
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

    //6.数据库中所有帧添加到调度表中
    const char* scheduleTableName{"scheduleTable"};
    ret=configureLdfFrameScheduleTable(lin1.c_str(),scheduleTableName);
    if(ret)
    {
        cout<<"configureLdfFrameScheduleTable:"<<ret<<endl;
        exitDemo(channelNames);
        return 5;
    }

    //7.设定诊断传输层相关的参数
    ret=setDoLinParameters(lin1);
    if(ret)
    {
        cout<<"设置诊断参数失败，请检查设备连接状态"<<endl;;
        return 6;
    }
    const char* doLinScheduleTableName{"doLinScheduleTable"};
    ret=configureDoLinScheduleTable(lin1.c_str(),doLinScheduleTableName);
    if(ret)
    {
        cout<<"configureDoLinScheduleTable:"<<ret<<endl;;
        return 7;
    }
    //8.运行调度表20秒
    runScheduleTable20Seconds(lin1.c_str(),scheduleTableName,doLinScheduleTableName);

    //9.卸载通道上加载好的数据库
    unloadLdf(lin1);

    //10.关闭lin1 lin3,退出库
    exitDemo(channelNames);
    return 0;
}

