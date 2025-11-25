#include "SDevXcplib.h"
#include <iostream>
#include <thread>
#include <string>
#include <iomanip>
#include <atomic>
#include <sstream>
#include <memory>
#include <list>
//#define DAQ_MODE

/*
 * Demo功能：
1.展示发送CAN消息，并使用通道名或者句柄方式接收消息。使用一个句柄可以同时接收多个通道的消息，
  用户可以根据实际需求选择使用哪种方式。
2.初始化库并启动驱动程序
3.打开CAN1 CAN2两个通道,并设置通信参数
4.将CAN1 CAN2绑定到一个句柄上
5.启动使用句柄接收消息的子线程
6.启动发送消息的子线程
7.启动使用通道名接收消息的子线程
8.等待发送和接收完成
9.等待子线程结束
10.关闭CAN1 CAN2,退出库

运行条件：
1.连接上鼎煜汽车仿真设备并打开SDeviceManager
2.有名称为CAN1和CAN2的两个通道，且可互相通信
3.编译条件：C++11及以上
*/
using namespace std;

vector<string> g_characteristicNames;
vector<string> g_measurementNames;
EcuParamit g_canParameter;
atomic<bool> g_quit{false};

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

int readMeasurementByPollingInThread(const XCPHandle &handle)
{
    const vector<string> &measurementNames{g_measurementNames};
    Variant measurementValue;
    MeasuredInfo measurementInformation;
    int count{0};
    auto lastTime{chrono::high_resolution_clock::now()};

    while(!g_quit)
    {
        if(chrono::duration_cast<chrono::milliseconds>(chrono::high_resolution_clock::now()-lastTime).count()>1000)
        {
            count=0;
            for(auto &measurementName:measurementNames)
            {
                auto &&ret{readMeasurementValue(handle,measurementName.c_str(),&measurementValue)};
                if(ret!=XCP_SUCCESS)
                {
                    cout<<"readMeasurementValue:"<<ret<<endl;
                    return ret;
                }
                cout<<measurementName<<":"<<measurementValue.value()<<endl;

                ret=viewMeasureOptionExt(measurementName.c_str(),&measurementInformation);
                if(ret!=XCP_SUCCESS)
                {
                    cout<<"viewMeasureOptionExt:"<<ret<<endl;
                    return ret;
                }
                ret=readMeasurementValueByAddr(handle,measurementInformation.address,measurementInformation.extAddress,&measurementValue);
                if(ret!=XCP_SUCCESS)
                {
                    cout<<"readMeasurementValueByAddr:"<<ret<<endl;
                    return ret;
                }
                cout<<measurementName<<":"<<measurementValue.value()<<endl<<endl;
                ++count;
                if(count>49)
                    break;

                lastTime=chrono::high_resolution_clock::now();
            }
        }
        else
        {
            this_thread::sleep_for(chrono::milliseconds(10));
        }
    }

    return XCP_SUCCESS;
}

std::shared_ptr<thread> readMeasurementByPolling(const XCPHandle &handle)
{
    auto pollingThread{std::make_shared<thread>(readMeasurementByPollingInThread,handle)};
    return pollingThread;
}

int readMeasurementByDaqInThread(const XCPHandle &handle)
{
    int channelCount{0};
    auto &&ret{getDaqChannels(&channelCount)};
    if(ret!=XCP_SUCCESS)
    {
        cout<<"getDaqChannels:"<<ret<<endl;
        return ret;
    }
    if(channelCount<=0)
    {
        cout<<"channelCount:"<<channelCount<<endl;
        return -1;
    }
    vector<char> channelNameBuffer(100,0);
    char channelNumber{-1};
    uint64_t cycle{0};
    for(int i{0};i!=channelCount;++i)
    {
        ret=getDaqChannelInfoExt(i,channelNameBuffer.data(),channelNameBuffer.size(),&channelNumber,&cycle);
        if(ret!=XCP_SUCCESS)
        {
            cout<<"getDaqChannelInfoExt:"<<ret<<endl;
            return ret;
        }
        cout<<string{channelNameBuffer.data()}<<":"<<" channelNumber="<<(int)channelNumber<<" cycle="<<cycle<<endl;
    }

    bool stopAllDaq{false};
    clearAndStopAllDaq(handle,stopAllDaq);

    const vector<string> &measurementNames{g_measurementNames};
    int count{0};
    count=0;
    int daqChannelNumber{0};
    for(auto &measurementName:measurementNames)
    {
        MeasuredInfo measurementInfo;
        ret=viewMeasureOptionExt(measurementName.c_str(),&measurementInfo);
        if(ret!=XCP_SUCCESS)
        {
            cout<<"viewMeasureOptionExt:"<<ret<<endl;
            return ret;
        }
        if(1==measurementInfo.arraySize)
        {
            ret=addMeasuredToDaqByName(handle,daqChannelNumber,measurementName.data());
            if(ret!=XCP_SUCCESS)
            {
                cout<<"addMeasuredToDaqByName0:"<<ret<<endl;
                return ret;
            }
        }
        else
        {
            for(uint32_t i{0};i!=measurementInfo.arraySize;++i)
            {
                ret=addMeasuredToDaqByName(handle,daqChannelNumber,measurementName.data(),i);
                if(ret!=XCP_SUCCESS)
                {
                    cout<<"addMeasuredToDaqByName1:"<<ret<<endl;
                    return ret;
                }
            }
        }
        ++count;
        if(count>5)
            break;
    }

    bool startNow{false};
    ret=configDaqConfigToDevice(handle,startNow);
    if(ret!=XCP_SUCCESS)
    {
        cout<<"configDaqConfigToDevice:"<<ret<<endl;
        return ret;
    }

    ret=startAllDaqList(handle);
    if(ret!=XCP_SUCCESS)
    {
        cout<<"startAllDaqList:"<<ret<<endl;
        return ret;
    }

    //    ret=startDaqlist(handle,daqChannelNumber);
    //    if(ret!=XCP_SUCCESS)
    //    {
    //        cout<<"startDaqlist:"<<ret<<endl;
    //        return ret;
    //    }
    uint32_t daqDataCountInQueue{0};
    vector<DaqMeasuredValue> values(100);
    int daqDataCount{(int)values.size()};
    while(!g_quit)
    {
        ret=getDaqReadValueCount(handle,&daqDataCountInQueue);
        if(ret!=XCP_SUCCESS)
        {
            cout<<"getDaqReadValueCount:"<<ret<<endl;
            return ret;
        }
        if(daqDataCountInQueue>0)
        {
            daqDataCount=(int)values.size();
            ret=readDaqMeasuredValue(handle,values.data(),&daqDataCount);
            if(ret!=XCP_SUCCESS)
            {
                cout<<"readDaqMeasuredValue:"<<ret<<endl;
                return ret;
            }
            for(int i{0};i!=daqDataCount;++i)
            {
                const auto &measuredValue{values[i]};
                cout<<"channelName:"<<measuredValue.chnName<<" daqChannel:"<<measuredValue.daqChannel<<" time:"<<measuredValue.time
                   <<" value:"<<measuredValue.value.value()<<endl;
            }
        }
    }
    ret=stopAllDaqList(handle);
    if(ret!=XCP_SUCCESS)
    {
        cout<<"stopAllDaqList:"<<ret<<endl;
        return ret;
    }

    //    ret=stopDaqlist(handle,channelNumber);
    //    if(ret!=XCP_SUCCESS)
    //    {
    //        cout<<"stopDaqlist:"<<ret<<endl;
    //        return ret;
    //    }
    return XCP_SUCCESS;

}

std::shared_ptr<thread> readMeasurementByDaq(const XCPHandle &handle)
{
    auto daqThread{std::make_shared<thread>(readMeasurementByDaqInThread,handle)};
    return daqThread;
}

int calibrationInthread(const XCPHandle &handle)
{
    const vector<string> &characteristicNames{g_characteristicNames};
    int count{0};
    CalibrationValueDimention dimention;
    vector<Variant> characteristicValueVec{300};
    uint32_t valueNumber{(uint32_t)characteristicValueVec.size()};

    for(auto &characteristicName:characteristicNames)
    {
        auto &&ret{getElementDemitition(characteristicName.c_str(),&dimention)};
        if(ret!=XCP_SUCCESS)
        {
            cout<<"stopAllDaqList:"<<ret<<endl;
            return ret;
        }

        ret=readCalibrationValueExt(handle,characteristicName.c_str(),characteristicValueVec.data(),&valueNumber,&dimention);
        if(ret!=XCP_SUCCESS)
        {
            cout<<"readCalibrationValueExt0:"<<ret<<endl;
            return ret;
        }
        //readCalibrationValueByAddr
        for(uint32_t i{0};i!=valueNumber;++i)
        {
            cout<<characteristicName<<"["<<i<<"]="<<characteristicValueVec[i].value()<<endl;
            characteristicValueVec[i].setValue(9);
        }
        ret=setCalibrationValue(handle,characteristicName.c_str(),characteristicValueVec.data(),valueNumber);
        if(ret!=XCP_SUCCESS)
        {
            cout<<"setCalibrationValue:"<<ret<<endl;
            ret=setXcpCalPage(handle,0x83,0x00,0x01);
            if(ret!=XCP_SUCCESS)
            {
                cout<<"setXcpCalPage:"<<ret<<endl;
                return ret;
            }
        }
        ret=readCalibrationValueExt(handle,characteristicName.c_str(),characteristicValueVec.data(),&valueNumber,&dimention);
        if(ret!=XCP_SUCCESS)
        {
            cout<<"readCalibrationValueExt1:"<<ret<<endl;
            return ret;
        }
        //readCalibrationValueByAddr 可使用标定量的内存地址读取值
        for(uint32_t i{0};i!=valueNumber;++i)
        {
            cout<<characteristicName<<"["<<i<<"]*="<<characteristicValueVec[i].value()<<endl;
        }
        ++count;
        if(count>5)
            break;
    }
    return XCP_SUCCESS;
}

std::shared_ptr<thread> calibration(const XCPHandle &handle)
{
    auto calibrationThread{std::make_shared<thread>(calibrationInthread,handle)};
    return calibrationThread;
}

int startDeviceManagerAndOpenA2l()
{
    char xcpDllPathBuffer[200]{0};
    uint8_t xcpDllPathBufferLen{200};
    auto &&ret{getXcpDllPath(xcpDllPathBuffer,xcpDllPathBufferLen)};
    if(ret!=XCP_SUCCESS)
    {
        cout<<"getXcpDllPath:"<<ret<<endl;
        return ret;
    }
    string xcpDllPath{xcpDllPathBuffer};

    auto sDeviceManagerPath{xcpDllPath+"\\..\\..\\SDK\\SDeviceManager\\SDeviceManager.exe"};
    bool hideSDeviceManagerGui{false};
    ret=xcpDllInitAndStartEngine(sDeviceManagerPath.c_str(),hideSDeviceManagerGui);
    if(ret!=XCP_SUCCESS)
    {
        cout<<"getXcpDllPath:"<<ret<<endl;
        return ret;
    }

    auto a2lPath{xcpDllPath+"\\..\\..\\demodatabase\\demoA2L.a2l"};
    //string a2lPath{"C:/Users/lai/Desktop/xcp/XCP_INCA_A2L.a2l"};
    //string a2lPath{"C:/Users/lai/Desktop/BusInsight_Pro/businsight4/SDevicelibDemo/demodatabase/demoA2L.a2l"};
    ret=openA2LFile(a2lPath.c_str());
    if(ret!=XCP_SUCCESS)
    {
        cout<<"openA2LFile:"<<ret<<endl;
        return ret;
    }

    return XCP_SUCCESS;
}

int setCurrentEcu()
{
    //设定标定ECU
    char ecuListBuffer[500]{0};
    uint32_t ecuListBufferLen{500};
    auto ret{getECUListInA2L(ecuListBuffer,ecuListBufferLen)};
    if(ret!=XCP_SUCCESS)
    {
        cout<<"getECUListInA2L:"<<ret<<endl;
        return ret;
    }
    string ecuNames{ecuListBuffer};
    vector<string> ecuNameVec;
    splitStr(ecuNames,ecuNameVec);
    cout<<"ecuNameVec.size():"<<ecuNameVec.size()<<endl;

    for(const auto &name:ecuNameVec)
    {
        cout<<name<<endl;
    }
    if(ecuNameVec.size()>=1)
    {
        ret=setA2LUsedEcuName(ecuNameVec[0].c_str());
        if(ret!=XCP_SUCCESS)
        {
            cout<<"setA2LUsedEcuName:"<<ret<<endl;
            return ret;
        }
    }
    return XCP_SUCCESS;
}

int getMeasurementsAndCharacteristics()
{
    vector<char> nameBuffer(10*1024*1024);
    auto ret{getCalibrationList(nameBuffer.data(),nameBuffer.size())};
    if(ret!=XCP_SUCCESS)
    {
        cout<<"getCalibrationList:"<<ret<<endl;
        return ret;
    }
    string characteristicNamesStr{nameBuffer.data()};
    splitStr(characteristicNamesStr,g_characteristicNames);

    ret=getMeasurementList(nameBuffer.data(),nameBuffer.size());
    if(ret!=XCP_SUCCESS)
    {
        cout<<"getMeasurementList:"<<ret<<endl;
        return ret;
    }
    string measurementNamesStr{nameBuffer.data()};
    splitStr(measurementNamesStr,g_measurementNames);

    return XCP_SUCCESS;
}

int setBusParameterAndBindHandle(XCPHandle &can1Handle)
{
    vector<char> canChannelNameBuffer(520*120);
    auto ret{getXcpCanChannels(canChannelNameBuffer.data(),canChannelNameBuffer.size())};
    if(ret!=XCP_SUCCESS)
    {
        cout<<"getXcpCanChannels:"<<ret<<endl;
        return ret;
    }

    string canChannelNamesStr{canChannelNameBuffer.data()};
    vector<string> canChannelNames;
    splitStr(canChannelNamesStr,canChannelNames,',');
    for(const auto &canChannelName:canChannelNames)
    {
        cout<<"canChannelName:"<<canChannelName<<endl;
    }

    ret=getECUInfoOfCANExt(&g_canParameter);
    if(ret!=XCP_SUCCESS)
    {
        cout<<"getECUInfoOfCANExt:"<<ret<<endl;
        return ret;
    }

    string can1{"CAN1"};//假设使用CAN1标定
    bool enableCanFd{false};
    bool enableBrs{false};
    ret=setXcpCommParamitExt(can1Handle,can1.c_str(),enableCanFd,enableBrs,&g_canParameter);//handle和端口绑定
    if(ret!=XCP_SUCCESS)
    {
        cout<<"setXcpCommParamitExt:"<<ret<<endl;
        return ret;
    }
    return XCP_SUCCESS;
}

void waitForExit()
{
    vector<char> userInput(100,0);
    while(cin.getline(userInput.data(),userInput.size()))
    {
        string userInputStr{userInput.data()};
        if(!userInput.empty()&&userInput[0]=='q')
        {
            cout<<"g_quit=true"<<endl;
            g_quit=true;
            break;
        }
    }
}


void exitDemo(XCPHandle &can1Handle)
{
    auto ret{destroyXcpHandle(can1Handle)};//
    if(ret!=XCP_SUCCESS)
    {
        cout<<"destroyXcpHandle:"<<ret<<endl;
    }

    ret=xcpDllExit();//
    if(ret!=XCP_SUCCESS)
    {
        cout<<"xcpDllExit:"<<ret<<endl;
    }
}

void measurementAndCalibration(XCPHandle &can1Handle)
{
#ifdef DAQ_MODE
    auto &&daqThread{readMeasurementByDaq(can1Handle)};//
    this_thread::sleep_for(chrono::seconds(1));
#else
    auto &&pollingThread{readMeasurementByPolling(can1Handle)};//
#endif
    auto &&calibrationThread{calibration(can1Handle)};//

    waitForExit();

#ifdef DAQ_MODE
    if(daqThread->joinable())
        daqThread->join();
#else
    if(pollingThread->joinable())
        pollingThread->join();
#endif
    if(calibrationThread->joinable())
        calibrationThread->join();
}

int main()
{
    //打开a2l数据库
    auto ret{startDeviceManagerAndOpenA2l()};
    if(ret!=XCP_SUCCESS)
    {
        cout<<"startDeviceManagerAndOpenA2l:"<<ret<<endl;
        xcpDllExit();
        return ret;
    }

    ret=setCurrentEcu();
    if(ret!=XCP_SUCCESS)
    {
        cout<<"setCurrentEcu:"<<ret<<endl;
        xcpDllExit();
        return ret;
    }

    //获取标定量和测量量名称
    ret=getMeasurementsAndCharacteristics();
    if(ret!=XCP_SUCCESS)
    {
        cout<<"getMeasurementsAndCharacteristics:"<<ret<<endl;
        xcpDllExit();
        return ret;
    }

    XCPHandle can1Handle{nullptr};
    ret=createXcpHandle(&can1Handle);
    if(ret!=XCP_SUCCESS)
    {
        cout<<"createXcpHandle:"<<ret<<endl;
        xcpDllExit();
        return ret;
    }

    ret=setBusParameterAndBindHandle(can1Handle);//
    if(ret!=XCP_SUCCESS)
    {
        cout<<"setBusParameterAndBindHandle:"<<ret<<endl;
        exitDemo(can1Handle);
        return ret;
    }

    ret=connectXcpDevice(can1Handle);//
    if(ret!=XCP_SUCCESS)
    {
        cout<<"connectXcpDevice:"<<ret<<endl;
        exitDemo(can1Handle);
        return ret;
    }

    measurementAndCalibration(can1Handle);

    ret=disConnectXcpDevice(can1Handle);//
    if(ret!=XCP_SUCCESS)
    {
        cout<<"disConnectXcpDevice:"<<ret<<endl;
    }
    exitDemo(can1Handle);
}






















