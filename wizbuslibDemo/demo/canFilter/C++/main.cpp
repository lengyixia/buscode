#include "wizbus_basic.h"
#include "wizbus_error.h"
#include <iostream>
#include <string>
#include <iomanip>

/*
运行条件：
1.连接上鼎煜汽车Wizbus盒子并打开iEngine
2.有名称为CAN1和CAN2的两个通道，且可互相通信
3.先运行cyclicMessage demo从CAN1发送周期性消息
4.CAN和LIN的消息过滤方式一样，以CAN为例
5.编译条件：MSVC2019或者MSVC2022
Demo功能：
1.展示对CAN通道接收到的消息使用ID进行过滤
2.向总线安装消息过滤器
3.清空接收队列
4.接收1000帧消息，从Console中查看是否实现了过滤效果
5.退出库
*/

int main(int argc, char *argv[])
{
    using namespace std;

    int ret{0};//接口返回值，一般0为成功，其他请详细查阅wizbus_error.h
    ret=wbLibInit(); //初始化库，调用其他函数前必须先调用这个函数
    cout<<"wbLibInit:"<<ret<<endl;

    wb_int8_t chns[100];
    ret = wbGetAvaliableChns(chns,sizeof (chns));//获取下位机盒子上所有可用的CAN通道，返回"CAN1,CAN2,CAN3"
    cout<<"wbGetAvaliableChns:"<<ret<<endl;
    string names{chns};
    cout<<"names:"<<names;//打印出所有的通道名

    wb_int8_t can2[] = "CAN2";//假设获取到的通道名有CAN2
    int queueSize{1000};//设置CAN2通道可缓存1000帧消息
    ret = wbOpenChn(can2,queueSize); // 打开通道CAN2,即使能该通道
    cout<<"wbOpenChn CAN2:"<<ret<<endl;
    ret = wbEnableRecvByChn(can2,true);//使能通道接收数据
    cout<<"wbEnableRecvByChn CAN2:"<<ret<<endl;
    //添加消息过滤
    wbMessageFilter filter;
    ret=wbGetRecvFilter(can2,&filter);//先获取CAN2的过滤规则，然后再修改成自己的想要的规则
    cout<<"wbGetRecvFilter CAN2:"<<ret<<endl;
    filter.filterMode=FilterMode::Black;//黑名单模式
    MessageID idBlacklist[2];
    wb_uint8_t filterType{2};//0=id段过滤，1=mask过滤，2=用户指定id列表过滤
    switch (filterType)
    {
    case 0://id端过滤
    {
        cout<<"IdSegment"<<endl;
        filter.filterType=FilterType::IdSegment;
        idBlacklist[0].canId=0x03;
        idBlacklist[1].canId=0x06;//过滤掉ID为0x03到0x06帧
        filter.idList=idBlacklist;
        break;
    }
    case 1://mask过滤
    {
        cout<<"IdMask"<<endl;
        filter.filterType=FilterType::IdMask;
        idBlacklist[0].canId=0x03;//模板
        idBlacklist[1].canId=0x0F;//掩码，过滤掉第二位为3的id
        filter.idList=idBlacklist;
        break;
    }
    case 2://id列表过滤
    {
        cout<<"IdList"<<endl;
        filter.filterType=FilterType::IdList;
        idBlacklist[0].canId=0x03;
        idBlacklist[1].canId=0x05;
        filter.idLeng=sizeof(idBlacklist);
        filter.idList=idBlacklist;
        break;
    }
    default:
        break;
    }
    wbSetRecvFilter(can2,&filter);//过滤器设置到总线上
    wbClearRecvQueue(can2);//清空CAN2接收队列

    int frameCount{0};
    int maxWaitTime{500};
    while(frameCount<1000)//循环接收1000帧消息
    {
        wb_uint32_t bufferLen{500};
        RxDataMessage message[500];//接收帧数组
        auto ret = wbRecvMsg(can2,message,&bufferLen,maxWaitTime);//读取存在缓存队列里的所有帧
        if(ret==0)
        {
            frameCount+=bufferLen;
            for (auto i = 0; i < bufferLen; i++)//打印消息
            {
                cout << "recvData recv message : ";
                for (auto j = 0; j < message[i].dataLeng; j++)
                {
                    cout << hex << setw(2) << setfill('0') << (int)message[i].data[j];
                    if (j < (message[i].dataLeng - 1) && message[i].data[j + 1] != '\0') cout << " ";
                }
                cout << endl;
            }
        }
    }
    wbCloseChn(can2);//关闭通道
    wbLibExit();//清除连接、结束后台线程等
    return 0;
}

