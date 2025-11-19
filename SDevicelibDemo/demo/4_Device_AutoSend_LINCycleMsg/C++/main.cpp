#include "SDev_Common.h"
#include "SDev_DeviceSetting.h"
#include "SDev_LIN.h"
#include <iostream>
#include <string>

/*
 * Demo功能：
1.展示使用SDeviceLib永久设置盒子的Lin周期性消息
2.初始化库并启动驱动程序
3.先清空原有周期性消息
4.逐个设置周期性消息，从0到8
5.周期性消息永久保存
6.关闭通道，退出库

运行条件：
1.连接上鼎煜汽车仿真设备并打开SDeviceManager
2.有名称为Lin1的通道
3.在BusSimulyzer 的Trace上查看发送的周期性消息
4.CAN和LIN的周期性消息配置方法一致，以Lin为例
5.编译条件：C++11及以上
*/
>>>>>>> 7cbd5056109c7e22ffbdc62a3e5468243215a6b7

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
 * @brief exitDemo 退出应用
 * @param channelName Lin通道名称
 */
void exitDemo(const c_int8_t *channelName)
{
    auto ret{SDev_CloseLinChn(channelName)};//关闭通道
    cout<<"SDev_CloseLinChn:"<<std::dec<<ret<<endl;

    ret=SDev_LibExit();//清除连接、结束后台线程等
    cout<<"SDev_LibExit:"<<std::dec<<ret<<endl;
}

/**
 * @brief setCycleMsg 配置周期性消息
 * @param channel 通道名称
 * @return true=配置成功，false=配置失败
 */
bool setCycleMsg(const c_int8_t *channel)
{
    //3.先清空原有周期性消息
    auto ret{SDev_DelCycleMsgInHw(channel,-1)};//清空Lin1通道所有周期性消息
    if(ret)
    {
        cout<<"SDev_DelCycleMsgInHw:"<<ret<<endl;
        return false;
    }

    TxDataMessage message;
    MessageID ID;
    ID.linId.linId= 1;//Lin ID=0X01
    c_uint8_t data[] = {0x1,0x13,0x11,0x01,0xe2,0xf3};
    c_uint16_t dataLeng =sizeof(data);
    OPTION op;
    op.LinOption.needAddChecksum = 0;//不使用自定义checksum值
    message.m_Id = ID;
    message.dataLen = dataLeng;
    message.data = data;
    message.option = op;

    //4.逐个设置周期性消息，从0到8
    ret=SDev_SetCycleMsgInHw(channel,0,500,15,&message);//设置第0帧周期性消息，周期为500毫秒，延时为15毫秒
    if(ret)
    {
        cout<<"SDev_SetCycleMsgInHw:"<<ret<<endl;
        return false;
    }
    ret=SDev_EnableCycleMsgInHw(channel,0,true);//使能第0帧周期性消息
    if(ret)
    {
        cout<<"SDev_DelCycleMsgInHw:"<<ret<<endl;
        return false;
    }

    message.m_Id.linId.linId=2;//修改Lin ID
    data[0]=0x02;//修改第一个字节
    ret=SDev_SetCycleMsgInHw(channel,1,500,15,&message);//设置第1帧周期性消息，周期为500毫秒，延时为15毫秒
    if(ret)
    {
        cout<<"SDev_SetCycleMsgInHw:"<<ret<<endl;
        return false;
    }
    ret=SDev_EnableCycleMsgInHw(channel,1,true);
    if(ret)
    {
        cout<<"SDev_DelCycleMsgInHw:"<<ret<<endl;
        return false;
    }

    message.m_Id.linId.linId=3;
    data[0]=0x03;
    ret=SDev_SetCycleMsgInHw(channel,2,500,15,&message);
    if(ret)
    {
        cout<<"SDev_SetCycleMsgInHw:"<<ret<<endl;
        return false;
    }
    ret=SDev_EnableCycleMsgInHw(channel,2,true);
    if(ret)
    {
        cout<<"SDev_DelCycleMsgInHw:"<<ret<<endl;
        return false;
    }

    message.m_Id.linId.linId=4;
    data[0]=0x04;
    ret=SDev_SetCycleMsgInHw(channel,3,500,15,&message);
    if(ret)
    {
        cout<<"SDev_SetCycleMsgInHw:"<<ret<<endl;
        return false;
    }
    ret=SDev_EnableCycleMsgInHw(channel,3,true);
    if(ret)
    {
        cout<<"SDev_DelCycleMsgInHw:"<<ret<<endl;
        return false;
    }

    message.m_Id.linId.linId=5;
    data[0]=0x05;
    ret=SDev_SetCycleMsgInHw(channel,4,500,15,&message);
    if(ret)
    {
        cout<<"SDev_SetCycleMsgInHw:"<<ret<<endl;
        return false;
    }
    ret=SDev_EnableCycleMsgInHw(channel,4,true);
    if(ret)
    {
        cout<<"SDev_DelCycleMsgInHw:"<<ret<<endl;
        return false;
    }

    message.m_Id.linId.linId=6;
    data[0]=0x06;
    ret=SDev_SetCycleMsgInHw(channel,5,500,15,&message);
    if(ret)
    {
        cout<<"SDev_SetCycleMsgInHw:"<<ret<<endl;
        return false;
    }
    ret=SDev_EnableCycleMsgInHw(channel,5,true);
    if(ret)
    {
        cout<<"SDev_DelCycleMsgInHw:"<<ret<<endl;
        return false;
    }

    message.m_Id.linId.linId=7;
    data[0]=0x07;
    ret=SDev_SetCycleMsgInHw(channel,6,500,15,&message);
    if(ret)
    {
        cout<<"SDev_SetCycleMsgInHw:"<<ret<<endl;
        return false;
    }
    ret=SDev_EnableCycleMsgInHw(channel,6,true);
    if(ret)
    {
        cout<<"SDev_DelCycleMsgInHw:"<<ret<<endl;
        return false;
    }

    message.m_Id.linId.linId=8;
    data[0]=0x08;
    ret=SDev_SetCycleMsgInHw(channel,7,500,15,&message);
    if(ret)
    {
        cout<<"SDev_SetCycleMsgInHw:"<<ret<<endl;
        return false;
    }
    ret=SDev_EnableCycleMsgInHw(channel,7,true);
    if(ret)
    {
        cout<<"SDev_DelCycleMsgInHw:"<<ret<<endl;
        return false;
    }

    message.m_Id.linId.linId=9;
    data[0]=0x09;
    ret=SDev_SetCycleMsgInHw(channel,8,500,15,&message);
    if(ret)
    {
        cout<<"SDev_SetCycleMsgInHw:"<<ret<<endl;
        return false;
    }
    ret=SDev_EnableCycleMsgInHw(channel,8,true);//每个通道最多可设置16帧周期性消息
    if(ret)
    {
        cout<<"SDev_DelCycleMsgInHw:"<<ret<<endl;
        return false;
    }
    return true;
}

/**
 * @brief saveCyclicMessageToHardware 永久保存周期性消息到下位机
 * @param channelName 通道名称
 */
void saveCyclicMessageToHardware(const char *channelName)
{
    char deviceName[100]{0};
    auto ret{SDev_GetDeviceNameByChn(channelName,deviceName,sizeof(deviceName))};//获取Lin1通道所属设备名
    cout<<"SDev_GetDeviceNameByChn:"<<ret<<endl;

    ret=SDev_SaveUserConfig(deviceName);//将内存中设备的所有参数都永久保存到flash中，周期性消息也会永久保存
    cout<<"SDev_SaveUserConfig:"<<ret<<endl;
}

//1.展示使用SDeviceLib永久设置盒子的Lin周期性消息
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

    const c_int8_t *lin1{"LIN1"};//假设获取到的通道名有Lin1
    c_uint16_t queueSize{3000}; //设置Lin1通道可缓存3000帧消息
    ret = SDev_OpenLinChn(lin1,queueSize);// 打开"Lin1"通道,即使能该通道
    if(ret)
    {
        cout<<"SDev_OpenLinChn:"<<ret<<endl;
        return 2;
    }

    if(!setCycleMsg(lin1))
    {
        exitDemo(lin1);
        cout<<"SDev_CloseLinChn:"<<ret<<endl;
    }

    //5.周期性消息永久保存
    saveCyclicMessageToHardware(lin1);

    //6.关闭通道，退出库
    exitDemo(lin1);

    return 0;
}

