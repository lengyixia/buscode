#include "Debus_A2B.h"
#include "Debus_Common.h"
#include <iostream>
#include <list>
#include <string>
#include <sstream>
using namespace std;

/*
 * Demo实现的功能：展示使用DebusCommLib调用A2BAPI完成A2B参数配置功能
具体实现：
1.初始化Debus Dll
2.发现A2B设备
3.打开A2B1
4.设置A2B工作模式为主机模式
5.设置设备工作参数
6.设置respcycle
7.发现从机
8.配置从节点参数
9.配置注入源

Demo运行条件：
@.连接上鼎煜汽车A2B仿真设备
@.有一个从机与仿真设备A2B1接口连接
4.编译条件：C++11及以上版本
*/

void splitStr(const string& input,vector<string> &splistResult,const char separateChar=';')
{
    list<string> result;
    stringstream ss(input);
    string token;
    while (getline(ss, token, separateChar))
    {
        result.push_back(token);
    }
    vector<string> tmp(result.cbegin(),result.cend());
    splistResult.swap(tmp);
}

// 获取当前在线A2B通道
bool getAvailableA2BChns(vector<string> &a2bChns)
{
    vector<char> a2bChannelBuffer(4096, 0);
    int ret = GetA2BChns(a2bChannelBuffer.data(), 4096);
    if (ret)
    {
        return false;
    }
    splitStr(a2bChannelBuffer.data(), a2bChns, ';');
    return true;
}

int main()
{
    // 1.初始化Debus Dll
    int ret = DebusLibInit();
    if (ret)
    {
        cout << "Dll init Error" << ret << endl;
        return -1;
    }

    // 2.发现A2B设备
    vector<string> a2bList;
    if (!getAvailableA2BChns(a2bList))
    {
        cout << "Find A2B channel failed!" << endl;
        return -2;
    }
    cout << "Available Channels:" << endl;
    for (const auto &a2bChn: a2bList)
    {
        cout << a2bChn << " ";
    }
    cout << endl;

    // 3.打开A2B1
    ret = OpenA2BChn("A2B1", 3000);
    if (ret)
    {
        cout << "Open A2B channel failed" << endl;
        return -3;
    }

    // 4.设置A2B工作模式为主机模式
    ret = setA2BWorkMode("A2B1", 1);
    if (ret)
    {
        cout << "A2B work mode config failed"<< endl;
        return -4;
    }

    // 5.设置设备工作参数
    ret = setTDMPara("A2B1", 1, 4, 1);
    if (ret)
    {
        cout << "Tdm para config failed!" << endl;
        return -5;
    }
    ret = setSlotBitSize("A2B1", 4, 4);
    if (ret)
    {
        cout << "Slot size config failed!" << endl;
        return -6;
    }
    ret = setSlotsNumber("A2B1", 32, 0);
    if (ret)
    {
        cout << "Slot number config failed!" << endl;
        return -7;
    }

    // 6.设置respcycle
    ret = setRespCycle("A2B1", 0xe1);
    if (ret)
    {
        cout << "Resp Cycle config failed!" << endl;
        return -8;
    }

    // 7.发现从机
    c_uint8_t slaveNumber = 0;
    ret = findSlaveNodes("A2B1", &slaveNumber);
    if (ret)
    {
        cout << "Slave nodes find failed!" << endl;
        return -9;
    }

    // 8.配置从节点参数
    A2BSlaveNodePara para;
    para.slaveIndex = 0;
    para.i2sCfg = 0x3b;
    para.dnMask0 = 0xff;
    para.dnMask1 = 0xff;
    para.dnMask2 = 0xff;
    para.dnMask3 = 0xff;
    para.fmtSlot = 0x44;
    para.i2sgCfg = 0x64;
    para.idnSlots = 0x80;
    para.dnSlots = 0x20;
    para.i2cCfg = 0;
    para.upMask0 = 0;
    para.upMask1 = 0;
    para.upMask2 = 0;
    para.upMask3 = 0;
    para.upSlots = 0;
    para.dnOffset = 0;
    para.iupSlots = 0;
    para.upOffset = 0;
    ret = setSlavePara("A2B1", &para, 1);
    if (ret)
    {
        cout << "Slave para config failed!" << endl;
        return -10;
    }
    ret = configSlaveParaToNodes("A2B1");
    if (ret)
    {
        cout << "Slave para save failed!" << endl;
        return -11;
    }

    // 9.配置注入源
//    // 设置注入源为AUX
//    ret = setAudioInputSource("A2B1", 0);
//    if (ret)
//    {
//        cout << "Audio input source failed!" << endl;
//        return -12;
//    }
//    // 设置注入源音量
//    ret = setAudioInputVolume("A2B1", 0, 20);
//    if (ret)
//    {
//        cout << "Audio input volume failed!" << endl;
//        return -13;
//    }

    // 设置注入源为内置音频可以设置其频率
    ret = setAudioInputSource("A2B1", 0);
    if (ret)
    {
        cout << "Audio input source failed!" << endl;
        return -12;
    }
    // 设置注入源音量
    ret = setAudioInputVolume("A2B1", 0, 20);
    if (ret)
    {
        cout << "Audio input volume failed!" << endl;
        return -13;
    }
    // 设置注入源频率内置音频特有
    ret = setInsideAudioSourceFrequency("A2B1", 2000);
    if (ret)
    {
        cout << "Inside audio frequency config failed!" << endl;
        return -14;
    }
    // 设置注入源通道映射关系
    vector<c_uint8_t> lefts, rights;
    lefts.push_back(0);
    lefts.push_back(2);
    lefts.push_back(4);
    lefts.push_back(6);
    lefts.push_back(8);

    rights.push_back(1);
    rights.push_back(3);
    rights.push_back(5);
    rights.push_back(7);
    rights.push_back(9);
    ret = setAudioInputSlotsMapping("A2B1", lefts.data(), lefts.size(), rights.data(), rights.size());
    if (ret)
    {
        cout << "Audio input volume failed!" << endl;
        return -15;
    }


}
