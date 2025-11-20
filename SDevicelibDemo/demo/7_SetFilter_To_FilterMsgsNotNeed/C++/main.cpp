#include "SDev_Common.h"
#include "SDev_CAN.h"
#include "SDev_Types.h"
#include <iostream>
#include <string>
#include <iomanip>

/*
 * Demo功能：
1.展示对CAN通道接收到的消息使用ID进行过滤
2.初始化库并启动驱动程序
3.向总线安装消息过滤器
4.清空接收队列
5.接收1000帧消息，从Console中查看是否实现了过滤效果
6.关闭通道，退出库

运行条件：
1.连接上鼎煜汽车仿真设备并打开SDeviceManager
2.有名称为CAN1和CAN2的两个通道，且可互相通信
3.先运行cyclicMessage demo从CAN1发送周期性消息
4.CAN和LIN的消息过滤方式一样，以CAN为例
5.编译条件：MSVC2019或者MSVC2022
*/

using namespace std;

/**
 * @brief initLibAndStartSDeviceManager 初始化SDeviceManager库函数并启动SDeviceManager
 * @return 0=成功，其他=失败
 */
int initLibAndStartSDeviceManager()
{
    //根据dll所在路径获取SDeviceManager路径，实际使用需根据SDeviceLib.dll和SDeviceManager相对路径改为SDeviceManager实际的目录
    char SDeviceManagerPathBuffer[1000]{0};
    c_uint16_t SDeviceManagerPathBufferLen{1000};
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
 * @brief openCanChannel 打开用于诊断的端口并设置总线参数
 * @param channelName 通道名
 * @return 成功返回0，失败返回其他
 */
int openAndConfigureCanChannel(const string &channelName)
{
    c_uint16_t bufferSize{2000};//CAN1通道可缓存2000帧消息
    //打开CAN通道
    auto ret{SDev_OpenCanChn(channelName.c_str(),bufferSize)};
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_OpenCanChn:"<<ret<<endl;
        return ret;
    }

    //设定是否启用CAN FD和BRS.设备出厂时默认启动CANFD和BRS
    c_uint8_t enableCanfd{true};//启用CAN FD功能
    c_uint8_t enableCanfdBrs{true};//启用可变波特率功能
    ret=SDev_SetCanfdOption(channelName.c_str(),enableCanfd,enableCanfdBrs);//使能CAN1 CANFD功能，启用数据域可变波特率
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_EnableRecvByCanChn:"<<ret<<endl;
        return ret;
    }
    //设置CAN总线仲裁段波特率,设备出厂时默认值500Kbps，如果波特率与ECU不匹配将导致通信失败可选
    ret=SDev_SetCanBaudrate(channelName.c_str(),BAUDRATE_500000);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetCanBaudrate:"<<ret<<endl;
        return ret;
    }
    //设置CAN FD数据段波特率，默认2Mbps
    ret=SDev_SetCanDataBaudrate(channelName.c_str(),BAUDRATE_2000000);
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetCanDataBaudrate:"<<ret<<endl;
        return ret;
    }

    //设置采样点的过程为可选，如被诊断ECU和仿真设备总线已经可正常通信，可跳过这一步，
    //也可使用BusSimulyzer设置采样点,如采样点设置错误可能会无法通信或者通信不稳定
    //如默认值不符合需求，到BusSimulyzer->Hardware Setting->CAN Settings获取相应参数
    //设备出厂时仲裁段默认采样点85%，数据段默认采样点85%

    //设置仲裁段采样点为80%
    SamplePoint samplePoint;
    samplePoint.baudrate=BAUDRATE_500000;//1，按自己的需求修改仲裁段波特率和采样点
    samplePoint.sample=80.0;
    samplePoint.pro_seg=0;
    samplePoint.phase_seg1=14;
    samplePoint.phase_seg2=3;
    samplePoint.preDivider=3;
    samplePoint.rJumpwidth=1;
    c_uint8_t userCustomSamplePoint{true};//使用用户自定义的采样点
    c_uint8_t isDataField{false};//设置仲裁段

    samplePoint.baudrate=BAUDRATE_500000;
    ret=SDev_SetCanSamplePoint(channelName.c_str(),&samplePoint,userCustomSamplePoint,isDataField);//2，设置总线仲裁段波特率和采样点
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetCanSamplePoint:"<<ret<<endl;
        return ret;
    }
    //设置数据段采样点为80%
    isDataField=true;
    samplePoint.baudrate=BAUDRATE_2000000;//1，按自己的需求修改数据域波特率和采样点
    samplePoint.sample=80.0;
    samplePoint.pro_seg=0;
    samplePoint.phase_seg1=14;
    samplePoint.phase_seg2=3;
    samplePoint.preDivider=0;
    samplePoint.rJumpwidth=1;
    ret=SDev_SetCanSamplePoint(channelName.c_str(),&samplePoint,userCustomSamplePoint,isDataField);//2，设置总线仲裁段波特率和采样点
    if(ret!=FunctionReturnCode::SUCCESS)
    {
        cout<<"SDev_SetCanSamplePoint:"<<ret<<endl;
        return ret;
    }

    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief exitDemo 退出库
 * @param channelName CAN通道名称
 */
void exitDemo(const char *channelName)
{
    auto ret{SDev_CloseCanChn(channelName)};//关闭通道
    cout<<"SDev_CloseCanChn:"<<std::dec<<ret<<endl;

    ret=SDev_LibExit();//清除连接、结束后台线程等
    cout<<"SDev_LibExit:"<<std::dec<<ret<<endl;
}

/**
 * @brief setFilter 安装过滤器
 * @param channelName 被安装过滤器的通道名称
 * @return
 */
int setFilter(const char *channelName)
{
    //添加消息过滤
    SDevMessageFilter filter;
    filter.idFilterMode=IdFilterMode::Black;//黑名单模式，ID名单中的不接收
    filter.directionFilter=FilterDirection::BothRxAndTx;//RX和TX都可以通过
    MessageID idBlacklist[2];
    c_uint8_t filterType{2};//0=id段过滤，1=mask过滤，2=用户指定id列表过滤
    switch (filterType)
    {
    case 0://id段过滤
    {
        cout<<"IdSegment"<<endl;
        filter.idFilterType=IdFilterType::IdSegment;
        idBlacklist[0].canId=0x03;
        idBlacklist[1].canId=0x06;//过滤掉ID为0x03到0x06帧
        filter.idList=idBlacklist;
        break;
    }
    case 1://mask过滤
    {
        //掩码和模板计算规则：掩码为1的bit，则比较被过滤的ID和模板的位是不是相同，如相同为真
        //掩码为0的bit位对应的ID的bit位不作比较
        //下面有些例子可做参考
        cout<<"IdMask"<<endl;
        filter.idFilterType=IdFilterType::IdMask;
        idBlacklist[0].canId=0x03;//模板
        idBlacklist[1].canId=0x0F;//掩码，此组合过滤掉ID为0x3的帧（因为是黑名单）

        // idBlacklist[0].canId=0x03;//模板
        // idBlacklist[1].canId=0x03;//掩码，此组合过滤掉0x03-0xf3的帧（因为是黑名单）

        // idBlacklist[0].canId=0x05;//模板
        // idBlacklist[1].canId=0x04;//掩码，此组合过滤掉ID的bit2为1的所有帧

        // idBlacklist[0].canId=0x05;//模板
        // idBlacklist[1].canId=0x05;//掩码，此组合过滤掉ID的bit2和bit0为1的所有帧

        // idBlacklist[0].canId=0x05;//模板
        // idBlacklist[1].canId=0x0D;//掩码，此组合过滤掉ID的bit2和bit0为1,bit3为0的所有帧

        filter.idList=idBlacklist;
        break;
    }
    case 2://id列表过滤
    {
        cout<<"IdList"<<endl;
        filter.idFilterType=IdFilterType::IdList;
        idBlacklist[0].canId=0x03;
        idBlacklist[1].canId=0x05;//过滤掉ID为0x03和0x05的帧
        filter.idLeng=sizeof(idBlacklist);
        filter.idList=idBlacklist;
        break;
    }
    default:
        break;
    }
    auto ret{SDev_SetRecvFilter(channelName,&filter)};//过滤器设置到总线上
    if(ret)
    {
        cout<<"SDev_SetRecvFilter:"<<ret<<endl;
        return ret;
    }
    //4.清空接收队列
    ret=SDev_ClearRecvQueue(channelName);//清空CAN2接收队列
    if(ret)
    {
        cout<<"SDev_ClearRecvQueue:"<<ret<<endl;
        return ret;
    }
    return FunctionReturnCode::SUCCESS;
}

/**
 * @brief checkFilterResult 检验过滤效果，即查看是否接收到周期性消息demo配置好的0x03 和0x05消息
 * @param channelName 安装了过滤器的通道
 * @return 0=安装过滤器成功，其他失败
 */
int checkFilterResult(const char *channelName)
{
    c_uint8_t enableReceive{true};
    auto ret{SDev_EnableRecvByChn(channelName,enableReceive)};//使能通道接收数据
    if(ret)
    {
        cout<<"SDev_EnableRecvByChn:"<<ret<<endl;
        return ret;
    }

    int frameCount{0};
    int maxWaitTime{500};
    c_uint32_t bufferLen{500};
    RxDataMessage message[500];//接收帧数组
    while(frameCount<1000)//循环接收1000帧消息
    {
        bufferLen=500;
        auto ret = SDev_RecvMsg(channelName,message,&bufferLen,maxWaitTime);//读取存在缓存队列里的所有帧
        if(ret==0)
        {
            frameCount+=bufferLen;
            for (auto i = 0; i < bufferLen; ++i)//打印消息
            {
                cout << "message "<<hex<<"0x"<<message[i].m_Id.canId<<": ";
                for (auto j = 0; j < message[i].dataLeng; ++j)
                {
                    cout << hex << setw(2) << setfill('0') << (int)message[i].data[j];
                    if (j < (message[i].dataLeng - 1) && message[i].data[j + 1] != '\0') cout << " ";
                }
                cout << endl;
            }
        }
    }
    return FunctionReturnCode::SUCCESS;
}

//1.展示对CAN通道接收到的消息使用ID进行过滤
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

    c_int8_t can2[]{"CAN2"};//假设获取到的通道名有CAN2
    ret=openAndConfigureCanChannel(can2);
    if(ret)
    {
        cout<<"打开端口失败，请检查端口是否存在"<<endl;
        exitDemo(can2);
        return 2;
    }

    //3.向总线安装消息过滤器
    ret=setFilter(can2);
    if(ret)
    {
        cout<<"setFilter:"<<ret<<endl;
        exitDemo(can2);
        return 3;
    }

    //5.接收1000帧消息，从Console中查看是否实现了过滤效果
    ret=checkFilterResult(can2);
    if(ret)
    {
        cout<<"setFilter:"<<ret<<endl;
        exitDemo(can2);
        return 4;
    }

    //6.关闭通道，退出库
    exitDemo(can2);
    return 0;
}

