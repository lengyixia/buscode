#include "wizbus_basic.h"
#include "wizbus_devsetting.h"
#include <iostream>
#include <string>

/*
运行条件：
1.连接上鼎煜汽车Wizbus盒子并打开iEngine
2.有名称为CAN1的端口
3.在BusInsight_Pro 的Trace上查看发送的周期性消息
4.CAN和LIN的周期性消息配置方法一致，以CAN为例
*/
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

    //假设获取到的端口名有CAN1
    wb_int8_t can1[] = "CAN1";
    wb_uint16_t queueSize = 3000; //设置端口接收缓冲区大小
    ret = wbOpenChn(can1,queueSize);// 打开端口CAN1
    cout<<"wbOpenChn:"<<ret<<endl;

    wbDelCycleMsgInHw(can1,-1);
    cout<<"wbDelCycleMsgInHw:"<<ret<<endl;

    TxDataMessage message;
    MessageID ID;
    ID.canId = 2;
    wb_uint8_t data[] = {0x2,0x13,0x11,0x01,0xe2,0xf3};
    wb_uint16_t dataLeng =sizeof(data);
    OPTION op;
    op.CanOption.option = 0;
    op.CanOption.frameType = 0;
    message.m_Id = ID;
    message.dataLen = dataLeng;
    message.data = data;
    message.option = op;

    ret=wbSetCycleMsgInHw(can1,0,500,15,&message);
    cout<<"wbSetCycleMsgInHw:"<<ret<<endl;
    wbEnableCycleMsgInHw(can1,0,true);

    message.m_Id.canId=2;
    data[0]=0x02;
    ret=wbSetCycleMsgInHw(can1,1,500,15,&message);
    cout<<"wbSetCycleMsgInHw:"<<ret<<endl;
    wbEnableCycleMsgInHw(can1,1,true);

    message.m_Id.canId=3;
    data[0]=0x03;
    ret=wbSetCycleMsgInHw(can1,2,500,15,&message);
    cout<<"wbSetCycleMsgInHw:"<<ret<<endl;
    wbEnableCycleMsgInHw(can1,2,true);

    message.m_Id.canId=4;
    data[0]=0x04;
    ret=wbSetCycleMsgInHw(can1,3,500,15,&message);
    cout<<"wbSetCycleMsgInHw:"<<ret<<endl;
    wbEnableCycleMsgInHw(can1,3,true);

    message.m_Id.canId=5;
    data[0]=0x05;
    ret=wbSetCycleMsgInHw(can1,4,500,15,&message);
    cout<<"wbSetCycleMsgInHw:"<<ret<<endl;
    wbEnableCycleMsgInHw(can1,4,true);

    message.m_Id.canId=6;
    data[0]=0x06;
    ret=wbSetCycleMsgInHw(can1,5,500,15,&message);
    cout<<"wbSetCycleMsgInHw:"<<ret<<endl;
    wbEnableCycleMsgInHw(can1,5,true);

    message.m_Id.canId=7;
    data[0]=0x07;
    ret=wbSetCycleMsgInHw(can1,6,500,15,&message);
    cout<<"wbSetCycleMsgInHw:"<<ret<<endl;
    wbEnableCycleMsgInHw(can1,6,true);

    message.m_Id.canId=8;
    data[0]=0x08;
    ret=wbSetCycleMsgInHw(can1,7,500,15,&message);
    cout<<"wbSetCycleMsgInHw:"<<ret<<endl;
    wbEnableCycleMsgInHw(can1,7,true);

    message.m_Id.canId=9;
    data[0]=0x09;
    ret=wbSetCycleMsgInHw(can1,8,500,15,&message);
    cout<<"wbSetCycleMsgInHw:"<<ret<<endl;
    wbEnableCycleMsgInHw(can1,8,true);

    char deviceName[100];
    ret=wbGetDeviceNameByChn(can1,deviceName,sizeof(deviceName));
    cout<<"wbGetDeviceNameByChn:"<<ret<<endl;
    ret=wbSaveUserConfig(deviceName);//周期性消息永久保存
    cout<<"wbSaveUserConfig:"<<ret<<endl;

    wbCloseChn(can1);
    wbLibExit();
    return 0;
}

