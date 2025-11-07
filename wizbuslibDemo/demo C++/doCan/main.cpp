#include "wizbus_basic.h"
#include "wizbus_can.h"
#include "wizbus_docan.h"
#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <mutex>
#include <atomic>
/*
运行条件：
1.连接上鼎煜汽车Wizbus盒子并打开iEngine
2.其中一个端口的名称为CAN1
3.CAN1端口连接着被诊断ECU(如无实际ECU可使用鼎煜汽车模拟ECU代替)
4.编译条件：MSVC2019或者MSVC2022
Demo功能：
1.展示使用Wizbus SDK进行CAN诊断
2.进入扩展会话
3.子线程中周期性发送保持会话命令
4.读取一百次DTC
5.结束保持会话子线程
6.退出库
*/

using  namespace std;
std::atomic<bool> g_docanFinished{false};//诊断结束标志位
std::atomic<bool> g_enableTesterPresent{false};//是否使能发送Tester present 命令
std::chrono::steady_clock::time_point g_lastTesterPresentTimePoint{std::chrono::steady_clock::now()};
std::mutex g_timePointMutex;

/**
 * @brief sendDocanData 发送诊断数据
 * @param channelName CAN 通道名称
 * @param requestData 请求数据
 * @param enableDoCanFdBrs 使用CAN FD诊断时是否使能可变波特率
 * @return 诊断响应数据，诊断失败时返回空内容
 */
vector<wb_uint8_t> sendDocanData(const string &channelName,vector<wb_uint8_t> &requestData,const bool &enableDoCanFdBrs)
{
    {
        std::unique_lock<std::mutex> guard{g_timePointMutex};
        g_lastTesterPresentTimePoint=std::chrono::steady_clock::now();
    }
    wb_uint8_t enableBrs{enableDoCanFdBrs};//使用CAN FD时是否使用可变波特率
    wb_uint32_t  maxSendReqTime{1000};//如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    wb_uint8_t   needResp{true};//需要ECU回复切换成功的消息
    wb_uint32_t  maxRecvRespTime{3000};//等待诊断响应的最长时间
    wb_uint32_t  maxTimeIfNRC78{5000};//收到78命令后最长的等待时间，超时则判定为诊断失败
    wb_uint8_t  recvNRC78{0};//在函数内部收到0x78的次数，即等待响应的次数
    wb_uint8_t  respData[64]{0};//响应数据缓冲区
    wb_uint16_t respDataLen{64};//响应数据长度
    auto ret{wbSendDoCanDataWaitResp(channelName.c_str(),requestData.data(),requestData.size(),enableBrs,maxSendReqTime,needResp,maxRecvRespTime,maxTimeIfNRC78,&recvNRC78,respData,&respDataLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"Send and recive DoCan data failed.error code="<<std::hex<<ret<<endl;
        return vector<wb_uint8_t>();
    }
    else
    {
        return vector<wb_uint8_t>(respData,respData+respDataLen);
    }
}


/**
 * @brief testerPresent 保持扩展会话，间隔一秒钟发送一次保持数据
 * @param channel CAN 通道名
 * @param data 诊断数据指针
 * @param dataLen 诊断数据长度，即字节数
 */
void testerPresent(const string &channelName,vector<wb_uint8_t> &requestData,const bool &enableDoCanFdBrs)//改成定时器
{
    while(!g_docanFinished)//读取完DTC后退出会话保持
    {
        std::unique_lock<std::mutex> lock{g_timePointMutex};
        if((std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-g_lastTesterPresentTimePoint).count()>3800))
        {
            lock.unlock();
            wb_uint8_t enableBrs{enableDoCanFdBrs};//使用CAN FD时是否使用可变波特率
            wb_uint32_t  maxSendReqTime{1000};//如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
            wb_uint8_t   needResp{true};//需要ECU回复切换成功的消息
            wb_uint32_t  maxRecvRespTime{3000};//等待诊断响应的最长时间
            wb_uint32_t  maxTimeIfNRC78{5000};//收到78命令后最长的等待时间，超时则判定为诊断失败
            wb_uint8_t  recvNRC78{0};//在函数内部收到0x78的次数，即等待响应的次数
            wb_uint8_t  respData[64]{0};//响应数据缓冲区
            wb_uint16_t respDataLen{64};//响应数据长度
            auto ret{wbSendDoCanDataWaitResp(channelName.c_str(),requestData.data(),requestData.size(),enableBrs,maxSendReqTime,needResp,maxRecvRespTime,maxTimeIfNRC78,&recvNRC78,respData,&respDataLen)};
            if(ret!=0)
            {
                cout<<"Send tester present failed.error code="<<ret<<endl;
            }
            else
            {
                g_lastTesterPresentTimePoint=std::chrono::steady_clock::now();
            }
        }
        else
        {
            lock.unlock();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));//线程休眠100毫秒
        }
    }
}

/**
 * @brief setBusParameter 打开通道和设置波特率采样点
 * @param channelName 通道名
 * @return 成功返回0，失败返回1
 */
int setBusParameter(const string &channelName)
{
    wb_uint16_t bufferSize{2000};//CAN1通道可缓存2000帧消息
    auto ret{wbOpenCanChn(channelName.c_str(),bufferSize)};//使能通道
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbOpenCanChn:"<<ret<<endl;
        return WB_FAIL;
    }

    wb_int8_t enableReceive{1};
    ret = wbEnableRecvByCanChn(channelName.c_str(),enableReceive);//使能通道接收数据
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbEnableRecvByCanChn:"<<ret<<endl;
        return WB_FAIL;
    }

    bool enableCanfd{false};//不启用CAN FD功能
    bool enableCanfdBrs{false};//不启用可变波特率功能
    ret=wbSetCanfdOption(channelName.c_str(),enableCanfd,enableCanfdBrs);//不使能CAN1 CANFD功能，不启用数据域可变波特率
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbEnableRecvByCanChn:"<<ret<<endl;
        return WB_FAIL;
    }

    ret=wbSetCanBaudrate(channelName.c_str(),BAUDRATE_500000);//设置CAN总线仲裁域波特率，可选
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbSetCanBaudrate:"<<ret<<endl;
        return WB_FAIL;
    }

    //整个获取和设置采样点的过程为可选，如被诊断ECU和WIZBUS总线已经可正常通信，可跳过这一步，也可使用BusInsight_Pro设置采样点
    SamplePoint samplePoint;
    wb_uint8_t userCustomSamplePoint{0};//使用设备预定义好的采样点
    wb_uint8_t isDataField{0};//设置仲裁段
    ret=wbGetCanSamplePoint(channelName.c_str(),&userCustomSamplePoint,&samplePoint,isDataField);//1，为了设置总线采样点先获取总线仲裁段采样点参数
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbGetCanSamplePoint:"<<ret<<endl;
        return WB_FAIL;
    }

    samplePoint.baudrate=BAUDRATE_500000;//2，按自己的需求修改仲裁段波特率和采样点
    ret=wbSetCanSamplePoint(channelName.c_str(),&samplePoint,userCustomSamplePoint,isDataField);//3，设置总线仲裁段波特率和采样点
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbSetCanSamplePoint:"<<ret<<endl;
        return WB_FAIL;
    }

    isDataField=1;//切换到数据域
    ret=wbGetCanSamplePoint(channelName.c_str(),&userCustomSamplePoint,&samplePoint,isDataField);//1，为了设置总线采样点先获取总线数据域采样点参数
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbGetCanSamplePoint:"<<ret<<endl;
        return WB_FAIL;
    }

    samplePoint.baudrate=BAUDRATE_2000000;//2，按自己的需求修改数据域波特率和采样点
    ret=wbSetCanSamplePoint(channelName.c_str(),&samplePoint,userCustomSamplePoint,isDataField);//3，设置总线仲裁段波特率和采样点
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbSetCanSamplePoint:"<<ret<<endl;
        return WB_FAIL;
    }

    ret=wbSetCanDataBaudrate(channelName.c_str(),BAUDRATE_2000000);//设置CAN FD数据域波特率
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbSetCanDataBaudrate:"<<ret<<endl;
        return WB_FAIL;
    }
    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief checkBusState 检查总线是否通路，发送一千帧消息，然后检测是否有错误帧，如果没有错误帧则总线连接正常
 * @param channelName 通道名，比如CAN1
 * @param isCanfd 是否检验CAN FD
 * @return true=总线连接正常，false=总线连接异常
 */
int checkBusState(const string &channelName,const bool &isCanfd)
{
    wbMessageFilter filter;
    wb_uint32_t messageId{0x11};
    filter.filterMode=FilterMode::White;//白名单模式
    MessageID idWhitelist;
    idWhitelist.canId=messageId;
    filter.protocol=CanAndCanfd;
    filter.directionFilter=OnlyTx;
    filter.filterType=FilterType::IdList;
    filter.idLeng=1;
    filter.idList=&idWhitelist;
    auto ret{wbSetRecvFilter(channelName.c_str(),&filter)};//总线添加过滤器，使其只接收到id为0x11的帧
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbSetRecvFilter:"<<ret<<endl;
        return WB_FAIL;
    }
    ret=wbClearRecvQueue(channelName.c_str());//清空通道原有消息
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbClearRecvQueue:"<<ret<<endl;
        return WB_FAIL;
    }
    wb_uint8_t data1[]{0x11,0x22,0x33};
    wb_uint8_t sendCanfd{isCanfd};//是否发送CAN FD消息

    wb_uint8_t flag{0};
    wb_uint32_t id{0};
    wb_uint8_t data0[100]{0};
    wb_uint8_t dataLen0{100};
    wb_uint64_t timeStamp{0};
    wb_uint16_t errCode{0};
    wb_uint32_t maxWaitTime{3000};

    int isSuccess{FunctionReturnCode::SUCCESS};
    for(int frameCount{0};frameCount!=100;++frameCount)
    {
        ret=wbSendCanDataMsg(channelName.c_str(),messageId,data1,sizeof(data1),sendCanfd);//发送一个消息，sendCanfd=1，发送CAN FD，sendCanfd=0发送CAN
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"wbSendCanDataMsg "<<ret<<endl;
            isSuccess=WB_FAIL;
            break;
        }
        ret=wbRecvCanMsg(channelName.c_str(),&flag,&id,data0,&dataLen0,&timeStamp,&errCode,maxWaitTime);//接收消息
        if(ret!=FunctionReturnCode::SUCCESS)
        {
            cout<<"wbRecvCanMsg "<<ret<<endl;
            isSuccess=WB_FAIL;
            break;
        }
        if(id!=messageId||errCode!=0||data0[0]!=0x11)//检测是否发生错误
        {
            cout<<"send can frame errCode="<<errCode<<endl;
            cout<<"Check hardware connection and bus parameter please."<<endl;
            isSuccess=WB_FAIL;
            break;
        }
    }
    ret=wbClearRecvFilter(channelName.c_str());//检验完成后清空总线过滤器
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbClearRecvFilter:"<<ret<<endl;
        return WB_FAIL;
    }
    return isSuccess;
}

/**
 * @brief enterExtendedDiagnosticSession 进入扩展会话，解锁
 * @param channelName 通道名称
 * @param data 诊断请求数据
 * @param dataLen 诊断请求数据长度
 * @param isDoCanfd 是否进行CAN FD诊断
 * @return
 */
bool enterExtendedDiagnosticSession(const string &channelName,wb_uint8_t *data,const wb_uint16_t &dataLen,const bool &enableCanFdBrs)//回复数据返回出去
{
    wb_uint8_t enableBrs{enableCanFdBrs};//使用CAN FD时是否使用可变波特率
    wb_uint32_t  maxSendReqTime{1000};//如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    wb_uint8_t   needResp{true};//需要ECU回复切换成功的消息
    wb_uint32_t  maxRecvRespTime{3000};//等待诊断响应的最长时间
    wb_uint32_t  maxTimeIfNRC78{5000};//收到78命令后最长的等待时间，超时则判定为诊断失败
    wb_uint8_t  recvNRC78{0};//在函数内部收到0x78的次数，即等待响应的次数
    wb_uint8_t  respData[64]{0};//响应数据缓冲区
    wb_uint16_t respDataLen{64};//响应数据长度
    //请求进入扩展会话
    auto ret{wbSendDoCanDataWaitResp(channelName.c_str(),data,dataLen,enableBrs,maxSendReqTime,needResp,maxRecvRespTime,maxTimeIfNRC78,&recvNRC78,respData,&respDataLen)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        //处理诊断错误
        cout<<"Enter extended diagnostic session failed.error code="<<ret<<endl;
        return false;
    }
    else
    {
        //判断肯定或者否定响应
        if(respDataLen>0&&respData[0]==0x50)//肯定响应
        {
            return true;//进入扩展会话成功
        }
        else//否定响应，继续执行解锁
        {
            wb_uint8_t requestSeedData[]{0x27,0x01};//请求种子
            wb_uint16_t requestSeedDataLen{sizeof(requestSeedData)};
            respDataLen=64;
            //发送请求种子请求
            ret=wbSendDoCanDataWaitResp(channelName.c_str(),requestSeedData,requestSeedDataLen,enableBrs,maxSendReqTime,needResp,maxRecvRespTime,maxTimeIfNRC78,&recvNRC78,respData,&respDataLen);
            if(ret!=FunctionReturnCode::SUCCESS)
            {
                cout<<"Request seed failed.error code="<<ret<<endl;
                return false;
            }
            else if(respDataLen>2)//处理请求种子结果
            {
                if(respData[0]==0x67)//正响应，获取种子成功
                {
                    vector<wb_uint8_t> seed{respData+2,respData+respDataLen};

                    cout<<"Seed:";//打印种子
                    for(const auto &data:seed)
                    {
                        cout<<hex<<(int)data;
                    }
                    cout<<dec<<endl;

                    //调用dll计算Key
                    string dllPath{"C:/Users/lai/Desktop/BusInsight_Pro/businsight4/wizbuslibDemo/demo C++/doCan/seedAndKey.dll"};
                    wb_uint16_t keyBufferLen{64};
                    wb_uint8_t keyBuffer[64]{0};
                    wb_uint8_t calRet{0};
                    wb_uint16_t keyLen{0};
                    ret=calcUdsKeyFromSeed(dllPath.c_str(),seed.data(),seed.size(),&calRet,keyBuffer,keyBufferLen,&keyLen);
                    if(ret!=FunctionReturnCode::SUCCESS)
                    {
                        cout<<"calcUdsKeyFromSeed:"<<ret<<endl;
                        return false;
                    }
                    if(keyLen<=0||calRet!=0)//Key为空或者dll返回计算失败
                    {
                        cout<<"keyLen<=0"<<endl;
                        return false;
                    }

                    cout<<"Key:";//打印计算得到的Key
                    for(int i{0};i!=keyLen;++i)
                    {
                        cout<<hex<<(int)keyBuffer[i];
                    }
                    cout<<dec<<endl;

                    vector<wb_uint8_t> sendSeedData{0x27,0x02};//发送Key命令
                    sendSeedData.resize(keyLen+2);
                    for(int i{0};i!=keyLen;++i)
                    {
                        sendSeedData[i+2]=keyBuffer[i];
                    }
                    respDataLen=64;//充值buffer的长度
                    //发送Key
                    ret=wbSendDoCanDataWaitResp(channelName.c_str(),sendSeedData.data(),sendSeedData.size(),enableBrs,maxSendReqTime,needResp,maxRecvRespTime,maxTimeIfNRC78,&recvNRC78,respData,&respDataLen);
                    if(ret!=FunctionReturnCode::SUCCESS)
                    {
                        cout<<"Send seed failed.error code="<<ret<<endl;
                        return false;
                    }
                    else if(respDataLen>1)//发送Key有响应数据
                    {
                        if(respData[0]==0x67&&respData[1]==0x02)//正响应，解锁成功
                        {
                            return true;
                        }
                        else
                        {
                            return false;//解锁失败
                        }
                    }
                }
                else//请求种子负响应，请求种子失败
                {
                    return false;//进入扩展会话失败
                }
            }
            return false;
        }
    }
}

/**
 * @brief setUdsParameter 设置诊断数据
 * @param channelName 通道名称
 * @param enableDoCanfd 是否使用CAN FD诊断
 * @return WB_SUCCESS=都设置成功，WB_FAIL=设置失败
 */
int setUdsParameter(const string &channelName,const bool &enableDoCanfd)
{
    wb_uint8_t enableDoCan{1};
    auto ret{wbEnableDoCanByChn(channelName.c_str(),enableDoCan)};//使能通道DoCan功能
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbEnableDoCanByChn:"<<ret<<endl;
        return WB_FAIL;
    }

    wb_uint8_t dataLengthCode{64};//一帧消息的字节数
    ret=wbEnableDoCanCanfd(channelName.c_str(),enableDoCanfd,dataLengthCode);//使能CAN FD诊断功能，并且设置一帧CAN FD的数据长度为64字节
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbEnableDoCanCanfd:"<<ret<<endl;
        return WB_FAIL;
    }

    wb_uint32_t reqId = 0x1;//诊断请求id为0x1
    wb_uint32_t resId = 0x2;//诊断回复id为0x2
    ret = wbSetDoCanIds(channelName.c_str(),reqId,resId);//设置ID,必须与ECU对应
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbSetDoCanIds:"<<ret<<endl;
        return WB_FAIL;
    }


    wb_uint8_t requestFramePaddingData{0xcc};
    wb_uint8_t enableRequestFramePadding{false};
    ret=wbSetDoCanReqPaddingData(channelName.c_str(),requestFramePaddingData,enableRequestFramePadding);//设置帧填充，可选，是否需要填充，填充内容由ECU决定
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbSetDoCanReqPaddingData:"<<ret<<endl;
        return WB_FAIL;
    }

    wb_uint8_t flowControlPaddingData{0xcc};
    wb_uint8_t enableFlowControlPadding{false};
    ret=wbSetDoCanFlowControlPaddingData(channelName.c_str(),flowControlPaddingData,enableFlowControlPadding);//设置发送方流控帧填充，可选，根据ECU具体决定填充值
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"wbSetDoCanFlowControlPaddingData:"<<ret<<endl;
        return WB_FAIL;
    }
    //如需设置扩展ID
    // wb_uint8_t reqExtId{0x11};//请求扩展ID
    // wb_uint8_t enableReqExtId{false};//不使能
    // ret=wbSetDoCanReqExtId(channelName.c_str(),reqExtId,enableReqExtId);//设置请求扩展ID，可选
    // if(ret!=WB_SUCCESS)
    // {
    //     cout<<"wbSetDoCanReqExtId:"<<ret<<endl;
    //     return WB_FAIL;
    // }

    // wb_uint8_t respExtId{0x22};//回复扩展ID
    // wb_uint8_t enableRespExtId{false};//不使能
    // ret=wbSetDoCanRespExtId(channelName.c_str(),0x22,false);//设置回复扩展ID，可选
    // if(ret!=WB_SUCCESS)
    // {
    //     cout<<"wbSetDoCanRespExtId:"<<ret<<endl;
    //     return WB_FAIL;
    // }

    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief startTesterPresentAndReadDtc 启动诊断仪在线报文和读取DTC
 * @param channelName 通道名称
 */
void startTesterPresentAndReadDtc(const string &channelName)
{
    vector<wb_uint8_t> testerPresentCmd{0x3E,0x00};//诊断数据,保持会话
    bool enableDoCanFd{false};//不启用CAN FD可变波特率
    thread testerPresentThread(testerPresent,std::ref(channelName),std::ref(testerPresentCmd),std::ref(enableDoCanFd));//在子线程中周期性发送保持会话

    int cycleCount{10};
    vector<wb_uint8_t> readDtcCmd{0x19,0x03,0x08};//诊断数据,读取DTC
    while (cycleCount>0)//读100次DTC
    {
        auto ret{sendDocanData(channelName,readDtcCmd,enableDoCanFd)};
        if(ret.empty())
        {
            cout<<"Read DTC Failed."<<endl;
        }
        else
        {
            if(ret[0]==0x59)
            {
                cout<<"Read DTC success.DTC=";
                for(auto i{ret.cbegin()+2};i!=ret.cend();++i)
                {
                    cout<<std::hex<<(int)*i;
                }
                cout<<endl;
            }
            else
            {
                cout<<"Read DTC failed.response=";
                for(auto i{ret.cbegin()};i!=ret.cend();++i)
                {
                    cout<<std::hex<<(int)*i;
                }
                cout<<endl;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        --cycleCount;
    }
    g_docanFinished=true;//设置标志位，结束会话保持子线程
    testerPresentThread.join();//等待子线程执行完成
    //如果还要继续诊断则继续调用 wbSendDoCanDataWaitResp
}


int main()
{
    int ret{-1};//接口返回值，0为成功，其他请详细查阅wizbus_error.h
    //iEngine_pro路径
    std::string iEnginePath{"C:/Users/lai/Desktop/BusInsight_Pro/businsight4/wizbuslibDemo/lib/IEngine_Pro/iEngine_Pro.exe"};
    bool hideIengineGui{true};//以后台服务的形式启动iEngine_Pro
    ret = wbLibInitAndStartIengine(iEnginePath.c_str(),hideIengineGui);//初始化库并启动驱动iEngine_Pro，调用其他函数前必须先调用这个函数
    cout<<"wbLibInitAndStartIengine:"<<ret<<endl;
    if(ret==FunctionReturnCode::SUCCESS)
    {
        wb_int8_t canChns[100];
        ret=wbGetAvaliableCanChns(canChns,sizeof(canChns));//获取下位机盒子上所有可用的CAN通道，返回"CAN1,CAN2,CAN3"
        cout<<"wbGetAvaliableCanChns:"<<ret<<endl;
        string can1{"CAN1"};//假设打印出的通道名中有CAN1通道
        if(ret==FunctionReturnCode::SUCCESS)
        {
            string canChannelNames{canChns};
            cout<<"canChannelNames:"<<canChannelNames<<endl;
            ret=setBusParameter(can1);
            cout<<"setBusParameter:"<<ret<<endl;
            if(ret==FunctionReturnCode::SUCCESS)
            {
                bool checkCanfd{false};//设置检验CAN FD总线还是CAN总线
                ret=checkBusState(can1,checkCanfd);
                cout<<"checkBusState:"<<endl;
                if(ret==FunctionReturnCode::SUCCESS)
                {
                    bool enableDoCanfd{false};//不使用CAN FD诊断
                    ret=setUdsParameter(can1,enableDoCanfd);
                    cout<<"setUdsParameter:"<<ret<<endl;
                    if(ret==FunctionReturnCode::SUCCESS)
                    {
                        wb_uint8_t data[] = {0x10,0x03};//诊断数据,切换到扩展会话
                        wb_uint16_t dataLen = sizeof (data);
                        bool enableCanFdBrs{false};//针对CAN FD诊断时是否启用可变波特率
                        if(enterExtendedDiagnosticSession(can1,data,dataLen,enableCanFdBrs))//进入扩展会话
                        {
                            cout<<"Enter extended diagnostics session success. "<<endl;
                            startTesterPresentAndReadDtc(can1);
                        }
                        else
                        {
                            cout<<"Enter extended diagnostics session failed. "<<endl;
                        }
                    }
                }
            }
        }
        //退出诊断
        wb_uint8_t dataLengthCode{64};//一帧消息的字节数
        bool openDoCanfd{false};//关闭CAN FD诊断功能
        ret=wbEnableDoCanCanfd(can1.c_str(),openDoCanfd,dataLengthCode);
        cout<<"wbEnableDoCanCanfd:"<<std::dec<<(wb_int32_t)ret<<endl;

        wb_uint8_t enableDoCan{0};
        ret=wbEnableDoCanByChn(can1.c_str(),enableDoCan);//关闭通道DoCan功能
        cout<<"wbEnableDoCanByChn:"<<std::dec<<(wb_int32_t)ret<<endl;

        ret=wbCloseCanChn(can1.c_str());//关闭通道
        cout<<"wbCloseCanChn:"<<std::dec<<ret<<endl;

        ret=wbLibExit();//清除连接、结束后台线程等
        cout<<"wbLibExit:"<<std::dec<<ret<<endl;
    }
    return 0;
}

