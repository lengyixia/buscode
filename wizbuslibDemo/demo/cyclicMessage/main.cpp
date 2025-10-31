#include "wizbus_basic.h"
#include "wizbus_devsetting.h"
#include <iostream>
#include <string>

/*
运行条件：
1.连接上鼎煜汽车Wizbus盒子并打开iEngine
2.有名称为CAN1的通道
3.在BusInsight_Pro 的Trace上查看发送的周期性消息
4.CAN和LIN的周期性消息配置方法一致，以CAN为例
5.编译条件：MSVC2019或者MSVC2022
Demo功能：
1.展示使用Wizbus SDK永久设置盒子的CAN周期性消息
2.先清空原有周期性消息
3.逐个设置周期性消息，从0到8
4.周期性消息永久保存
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
    cout<<"names:"<<names<<endl;//打印出所有的通道名

    wb_int8_t can1[] = "CAN1";//假设获取到的通道名有CAN1
    wb_uint16_t queueSize = 3000; //设置CAN1通道可缓存3000帧消息
    ret = wbOpenChn(can1,queueSize);// 打开"CAN1"通道,即使能该通道
    cout<<"wbOpenChn:"<<ret<<endl;

    wbDelCycleMsgInHw(can1,-1);//清空CAN1通道所有周期性消息
    cout<<"wbDelCycleMsgInHw:"<<ret<<endl;

    TxDataMessage message;
    MessageID ID;
    ID.canId = 1;//CAN ID=0X01
    wb_uint8_t data[] = {0x1,0x13,0x11,0x01,0xe2,0xf3};
    wb_uint16_t dataLeng =sizeof(data);
    OPTION op;
    op.CanOption.option = 0;//不使用CAN FD
    op.CanOption.frameType = 0;//发送数据帧
    message.m_Id = ID;
    message.dataLen = dataLeng;
    message.data = data;
    message.option = op;

    ret=wbSetCycleMsgInHw(can1,0,500,15,&message);//设置第0帧周期性消息，周期为500毫秒，延时为15毫秒
    cout<<"wbSetCycleMsgInHw:"<<ret<<endl;
    wbEnableCycleMsgInHw(can1,0,true);//使能第0帧周期性消息

    message.m_Id.canId=2;//修改CAN ID
    data[0]=0x02;//修改第一个字节
    ret=wbSetCycleMsgInHw(can1,1,500,15,&message);//设置第1帧周期性消息，周期为500毫秒，延时为15毫秒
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
    wbEnableCycleMsgInHw(can1,8,true);//每个通道最多可设置16帧周期性消息

    char deviceName[100];
    ret=wbGetDeviceNameByChn(can1,deviceName,sizeof(deviceName));//获取CAN1通道所属设备名
    cout<<"wbGetDeviceNameByChn:"<<ret<<endl;
    ret=wbSaveUserConfig(deviceName);//将内存中设备的所有参数都永久保存到flash中，周期性消息也会永久保存
    cout<<"wbSaveUserConfig:"<<ret<<endl;

    wbCloseChn(can1);//关闭通道
    wbLibExit();//清除连接、结束后台线程等
    return 0;
}

