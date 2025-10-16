#include "wizbus_basic.h"
#include <iostream>
#include <string>
#include <iomanip>

/*
运行条件：
1.连接上鼎煜汽车Wizbus盒子并打开iEngine
2.有名称为CAN1和CAN2的两个端口，且可互相通信
3.先运行cyclicMessage demo从CAN1发送周期性消息
4.CAN和LIN的消息过滤方式一样，以CAN为例
*/
wb_int8_t can2[] = "CAN2";
int main(int argc, char *argv[])
{
    using namespace std;

    int ret{0};
    ret=wbLibInit(); //初始化库
    cout<<"wbLibInit:"<<ret<<endl;

    wb_int8_t chns[100];
    ret = wbGetAvaliableChns(chns,sizeof (chns));//获取当前总线的所有接口
    cout<<"wbGetAvaliableChns:"<<ret<<endl;
    string names{chns};
    cout<<"names:"<<names;//打印出所有的端口名

    //假设获取到的端口名有CAN2
    int queueSize{1000};
    ret = wbOpenChn(can2,queueSize); // 打开端口CAN2
    cout<<"wbOpenChn CAN2:"<<ret<<endl;
    ret = wbEnableRecvByChn(can2,true);//使能端口接收数据
    cout<<"wbEnableRecvByChn CAN2:"<<ret<<endl;
    //添加消息过滤
    wbMessageFilter filter;
    wbGetRecvFilter(can2,&filter);
    filter.filterMode=FilterMode::Black;//黑名单模式
    MessageID idBlacklist[2];
    uint8_t filterType{2};//id段过滤，1时为mask过滤，2时为 按用户指定地址列表list过滤
    switch (filterType)
    {
    case 0:
    {
        cout<<"IdSegment"<<endl;
        filter.filterType=FilterType::IdSegment;
        idBlacklist[0].canId=0x03;
        idBlacklist[1].canId=0x06;//过滤掉ID为0x03到0x06帧
        filter.idList=idBlacklist;
        break;
    }
    case 1:
    {
        cout<<"IdMask"<<endl;
        filter.filterType=FilterType::IdMask;
        idBlacklist[0].canId=0x03;//模板
        idBlacklist[1].canId=0x0F;//掩码，过滤掉第二位为3的id
        filter.idList=idBlacklist;
        break;
    }
    case 2:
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
    wbSetRecvFilter(can2,&filter);
    wbClearRecvQueue(can2);

    int frameCount{0};
    int maxWaitTime{500};
    while(frameCount<1000)
    {
        wb_uint32_t bufferLen{500};
        RxDataMessage message[500];//接收帧数组
        auto ret = wbRecvMsg(can2,message,&bufferLen,maxWaitTime);
        if(ret==0)
        {
            frameCount+=bufferLen;
            for (auto i = 0; i < bufferLen; i++)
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
    wbCloseChn(can2);
    wbLibExit();
    return 0;
}

