#include "SDevXcplib.h"
#include <iostream>
#include <thread>
#include <string>
#include <atomic>
#include <sstream>
#include <list>
//#define DAQ_MODE

/*
 * Demo功能：
1.展示使用SDevXcpLib库实现测量和标定功能
2.启动SDeviceManager并加载a2l数据库
3.显示当前a2l包含的ECU名称和设置需要标定的ECU
4.获取标定量和测量量名称
5.创建句柄并绑定具体的标定通道到句柄
6.连接到ECU
7.在子线程中启动测量和标定
8.断开连接
9.释放资源，退出库

运行条件：
1.连接上鼎煜汽车仿真设备并打开SDeviceManager
2.有名称为CAN1通道并连接上需要标定的ECU（也可以使用鼎煜汽车的UDS ECU Simulation模拟ECU）
3.编译条件：C++11及以上
*/
using namespace std;

vector<string> g_characteristicNames;
vector<string> g_measurementNames;
EcuParamit g_canParameter;
atomic<bool> g_quit{false};

/**
 * @brief splitStr：input按separateChar拆成多个子字符串放到splistResult里
 * @param input：被拆字符串
 * @param splistResult：拆分得到的子字符串
 * @param separateChar：分界标记字符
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

/**
 * @brief readMeasurementByPollingInThread：在子线程中使用polling的方式进行周期性测量
 * @param handle：代表一个标定ECU的句柄
 * @return 0=成功，其他=失败
 */
int readMeasurementByPollingInThread(const XCPHandle &handle)
{
    const vector<string> &measurementNames{g_measurementNames};//测量量名称const引用
    Variant measurementValue;//测量得到的值
    MeasuredInfo measurementInformation;//测量量信息
    int count{0};//测量的个数
    auto lastTime{chrono::high_resolution_clock::now()};//上次发起测量的时间

    while(!g_quit)
    {
        //测量周期为1000毫秒
        if(chrono::duration_cast<chrono::milliseconds>(chrono::high_resolution_clock::now()-lastTime).count()>1000)
        {
            count=0;//重置测量个数
            for(auto &measurementName:measurementNames)
            {
                //读取测量量的值
                auto &&ret{readMeasurementValue(handle,measurementName.c_str(),&measurementValue)};
                if(ret!=XCP_SUCCESS)
                {
                    cout<<"readMeasurementValue:"<<ret<<endl;
                    return ret;
                }
                cout<<"pollling "<<measurementName<<":"<<measurementValue.value()<<endl;

                //获取测量量信息
                ret=viewMeasureOptionExt(measurementName.c_str(),&measurementInformation);
                if(ret!=XCP_SUCCESS)
                {
                    cout<<"viewMeasureOptionExt:"<<ret<<endl;
                    return ret;
                }
                //使用测量量地址读取测量量的值
                ret=readMeasurementValueByAddr(handle,measurementInformation.address,measurementInformation.extAddress,&measurementValue);
                if(ret!=XCP_SUCCESS)
                {
                    cout<<"readMeasurementValueByAddr:"<<ret<<endl;
                    return ret;
                }
                cout<<"pollling "<<measurementName<<":"<<measurementValue.value()<<endl<<endl;
                ++count;
                if(count>49)//读取50个测量量
                    break;

                lastTime=chrono::high_resolution_clock::now();
            }
        }
        else
        {
            this_thread::sleep_for(chrono::milliseconds(10));//如果未到测量时间，测线程休眠10毫秒
        }
    }

    return XCP_SUCCESS;
}

/**
 * @brief readMeasurementByPolling：创建polling线程
 * @param handle：代表标定ECU的句柄
 * @return ：polling线程
 */
std::thread readMeasurementByPolling(const XCPHandle &handle)
{
    return thread{readMeasurementByPollingInThread,handle};
}

/**
 * @brief readMeasurementByDaqInThread：在子线程中实现daq测量
 * @param handle：代表标定ECU的句柄
 * @return ：0=成功，其他=失败
 */
int readMeasurementByDaqInThread(const XCPHandle &handle)
{
    int channelCount{0};//daq通道数量
    auto &&ret{getDaqChannels(&channelCount)};//获取daq通道数量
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

    //打印每个daq通道信息
    vector<char> channelNameBuffer(100,0);
    char channelNumber{-1};
    uint64_t cycle{0};
    for(int i{0};i!=channelCount;++i)
    {
        //获取某个daq通道信息
        ret=getDaqChannelInfoExt(i,channelNameBuffer.data(),channelNameBuffer.size(),&channelNumber,&cycle);
        if(ret!=XCP_SUCCESS)
        {
            cout<<"getDaqChannelInfoExt:"<<ret<<endl;
            return ret;
        }
        cout<<string{channelNameBuffer.data()}<<":"<<" channelNumber="<<(int)channelNumber<<" cycle="<<cycle<<endl;
    }

    bool stopAllDaq{true};//清空daq列表的同时停止测量
    clearAndStopAllDaq(handle,stopAllDaq);

    const vector<string> &measurementNames{g_measurementNames};//测量量名称
    int count{0};//添加到daq列表中的测量量个数
    int daqChannelNumber{0};//当前的daq通道
    MeasuredInfo measurementInfo;//测量量信息
    for(auto &measurementName:measurementNames)
    {
        ret=viewMeasureOptionExt(measurementName.c_str(),&measurementInfo);//获取测量量信息
        if(ret!=XCP_SUCCESS)
        {
            cout<<"viewMeasureOptionExt:"<<ret<<endl;
            return ret;
        }
        if(1==measurementInfo.arraySize)//不是数组类型
        {
            ret=addMeasuredToDaqByName(handle,daqChannelNumber,measurementName.data());
            if(ret!=XCP_SUCCESS)
            {
                cout<<"addMeasuredToDaqByName0:"<<ret<<endl;
                return ret;
            }
        }
        else//数组类型
        {
            for(uint32_t i{0};i!=measurementInfo.arraySize;++i)//根据数组的长度逐个添加到daq列表中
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
        if(count>4)//添加五个测量量到daq列表
            break;
    }

    bool startNow{true};//配置好就立即启动测量
    ret=configDaqConfigToDevice(handle,startNow);//往ECU配置测量信息并启动测量
    if(ret!=XCP_SUCCESS)
    {
        cout<<"configDaqConfigToDevice:"<<ret<<endl;
        return ret;
    }

    uint32_t daqDataCountInQueue{0};//接收队列里待接收的测量量个数
    vector<DaqMeasuredValue> valuesBuffer(500);//接收到的测量量缓冲
    int daqDataCount{(int)valuesBuffer.size()};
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
            daqDataCount=(int)valuesBuffer.size();//重置为缓冲区实际大小
            ret=readDaqMeasuredValue(handle,valuesBuffer.data(),&daqDataCount);//读取测量结果
            if(ret!=XCP_SUCCESS)
            {
                cout<<"readDaqMeasuredValue:"<<ret<<endl;
                return ret;
            }
            for(int i{0};i!=daqDataCount;++i)//打印读取到的测量量值
            {
                const auto &measuredValue{valuesBuffer[i]};
                cout<<"channelName:"<<measuredValue.elementName<<" daqChannel:"<<measuredValue.daqChannel<<" time:"<<measuredValue.time
                   <<" value:"<<measuredValue.value.value()<<endl;
            }
        }
    }
    ret=stopAllDaqList(handle);//停止测量
    if(ret!=XCP_SUCCESS)
    {
        cout<<"stopAllDaqList:"<<ret<<endl;
        return ret;
    }

    //    ret=stopDaqlist(handle,channelNumber);//也可以仅停止某一个列表
    //    if(ret!=XCP_SUCCESS)
    //    {
    //        cout<<"stopDaqlist:"<<ret<<endl;
    //        return ret;
    //    }
    return XCP_SUCCESS;

}

/**
 * @brief readMeasurementByDaq：创建daq测量子线程
 * @param handle：代表标定ECU的句柄
 * @return ：daq测量子线程
 */
std::thread readMeasurementByDaq(const XCPHandle &handle)
{
    return thread{readMeasurementByDaqInThread,handle};
}

/**
 * @brief calibrationInthread：在子线程中实现标定
 * @param handle：代表标定ECU的句柄
 * @return ：0=成功，其他=失败
 */
int calibrationInthread(const XCPHandle &handle)
{
    const vector<string> &characteristicNames{g_characteristicNames};//标定量名称
    CalibrationValueDimention dimention;//存储标定量类型和元素个数，比如MAP CURVE VALUE,
    vector<Variant> characteristicValueBuffer{300};
    uint32_t characteristicValueBufferLen{(uint32_t)characteristicValueBuffer.size()};
    int count{0};//标定个数

    for(auto &characteristicName:characteristicNames)
    {
        auto &&ret{getElementDemitition(characteristicName.c_str(),&dimention)};//获取标定量类型和元素个数
        if(ret!=XCP_SUCCESS)
        {
            cout<<"getElementDemitition:"<<ret<<endl;
            return ret;
        }
        //读取标定量值
        characteristicValueBufferLen=(uint32_t)characteristicValueBuffer.size();
        ret=readCalibrationValueExt(handle,characteristicName.c_str(),characteristicValueBuffer.data(),&characteristicValueBufferLen,&dimention);
        if(ret!=XCP_SUCCESS)
        {
            cout<<"readCalibrationValueExt0:"<<ret<<endl;
            return ret;
        }
        //readCalibrationValueByAddr//也可以使用标定量的内存地址读取标定量的值
        for(uint32_t i{0};i!=characteristicValueBufferLen;++i)
        {
            cout<<characteristicName<<"["<<i<<"]="<<characteristicValueBuffer[i].value()<<endl;
            characteristicValueBuffer[i].setValue(9);//修改所有标定量的值为9
        }
        //将修改后的值写入ECU
        ret=setCalibrationValue(handle,characteristicName.c_str(),characteristicValueBuffer.data(),characteristicValueBufferLen);
        if(ret!=XCP_SUCCESS)
        {
            cout<<"setCalibrationValue:"<<ret<<endl;
            uint8_t mode{0x83};//选中所有段，逻辑段序号segmentNumber不起作用，并且生ECU和XCP驱动都可以访问所有段
            uint8_t segmentNumber{0x00};//段序号
            uint8_t pageNumber{0x01};//页序号
            ret=setXcpCalPage(handle,mode,segmentNumber,pageNumber);//切换到标定页
            if(ret!=XCP_SUCCESS)
            {
                cout<<"setXcpCalPage:"<<ret<<endl;
                return ret;
            }
        }
        //再次读取标定量值，以检验写值是否成功
        ret=readCalibrationValueExt(handle,characteristicName.c_str(),characteristicValueBuffer.data(),&characteristicValueBufferLen,&dimention);
        if(ret!=XCP_SUCCESS)
        {
            cout<<"readCalibrationValueExt1:"<<ret<<endl;
            return ret;
        }
        for(uint32_t i{0};i!=characteristicValueBufferLen;++i)
        {
            cout<<characteristicName<<"["<<i<<"]*="<<characteristicValueBuffer[i].value()<<endl;
        }
        ++count;
        if(count>5)
            break;
    }
    return XCP_SUCCESS;
}

/**
 * @brief calibration ：创建标定子线程
 * @param handle：代表ECU的句柄
 * @return ：标定子线程
 */
std::thread calibration(const XCPHandle &handle)
{
    return thread {calibrationInthread,handle};
}

/**
 * @brief startDeviceManagerAndOpenA2l：启动SDeviceManager并加载a2l数据库
 * @return：0=成功，其他=失败
 */
int startDeviceManagerAndOpenA2l()
{
    char xcpDllPathBuffer[200]{0};
    uint8_t xcpDllPathBufferLen{200};
    auto &&ret{getXcpDllPath(xcpDllPathBuffer,xcpDllPathBufferLen)};//获取SDevXcpLib.dll文件路径
    if(ret!=XCP_SUCCESS)
    {
        cout<<"getXcpDllPath:"<<ret<<endl;
        return ret;
    }
    string xcpDllPath{xcpDllPathBuffer};

    auto sDeviceManagerPath{xcpDllPath+"\\SDeviceManager\\SDeviceManager.exe"};//根据SDevXcpLib.dll路径获取SDeviceManager.exe路径
    bool hideSDeviceManagerGui{false};//启动SDeviceManager.exe时显示GUI并且最小化后放在托盘
    ret=xcpDllInitExt(sDeviceManagerPath.c_str(),hideSDeviceManagerGui);
    if(ret!=XCP_SUCCESS)
    {
        cout<<"getXcpDllPath:"<<ret<<endl;
        return ret;
    }

    auto a2lPath{xcpDllPath+"\\..\\..\\..\\demodatabase\\demoA2L.a2l"};//根据SDevXcpLib.dll路径获取demoA2L.a2l路径
    ret=openA2LFile(a2lPath.c_str());//加载a2l数据库
    if(ret!=XCP_SUCCESS)
    {
        cout<<"openA2LFile:"<<ret<<endl;
        return ret;
    }

    return XCP_SUCCESS;
}

/**
 * @brief setCurrentEcu：显示当前a2l包含的ECU名称和设置需要标定的ECU
 * @return ：0=成功，其他=失败
 */
int setCurrentEcu()
{
    vector<char> ecuListBuffer(500,0);
    //获取a2l文件里的ECU名称，如果有多个则以"ECU1;ECU2;ECU3"形式返回
    auto ret{getECUListInA2L(ecuListBuffer.data(),ecuListBuffer.size())};
    if(ret!=XCP_SUCCESS)
    {
        cout<<"getECUListInA2L:"<<ret<<endl;
        return ret;
    }
    string ecuNames{ecuListBuffer.data()};
    vector<string> ecuNameVec;
    splitStr(ecuNames,ecuNameVec);

    cout<<"ECU name:";
    for(const auto &name:ecuNameVec)
    {
        cout<<name<<",";
    }
    cout<<endl;

    if(ecuNameVec.size()>1)//只有a2l里有多个ECU时需要设定
    {
        ret=setA2LUsedEcuName(ecuNameVec[0].c_str());//设置标定的ECU
        if(ret!=XCP_SUCCESS)
        {
            cout<<"setA2LUsedEcuName:"<<ret<<endl;
            return ret;
        }
    }
    return XCP_SUCCESS;
}

/**
 * @brief getMeasurementNamesAndCharacteristicNames：获取测量量个标定量名称
 * @return ：0=成功，其他=失败
 */
int getMeasurementNamesAndCharacteristicNames()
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

/**
 * @brief setBusParameterAndBindHandle：根据a2l设置CAN总线，并将句柄绑定到具体的端口
 * @param can1Handle：代表ECU的句柄
 * @return ：0=成功，其他=失败
 */
int setBusParameterAndBindHandle(XCPHandle &can1Handle)
{
    vector<char> canChannelNameBuffer(520*120);
    auto ret{getXcpCanChannels(canChannelNameBuffer.data(),canChannelNameBuffer.size())};//获取可用的标定CAN通道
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

    ret=getECUInfoOfCANExt(&g_canParameter);//获取某个ECU的总线参数
    if(ret!=XCP_SUCCESS)
    {
        cout<<"getECUInfoOfCANExt:"<<ret<<endl;
        return ret;
    }

    string can1{"CAN1"};//假设使用CAN1标定
    bool enableCanFd{true};//使用CAN FD
    bool enableBrs{true};//启动可变波特率
    ret=setXcpCommParamitExt(can1Handle,can1.c_str(),enableCanFd,enableBrs,&g_canParameter);//handle和端口绑定
    if(ret!=XCP_SUCCESS)
    {
        cout<<"setXcpCommParamitExt:"<<ret<<endl;
        return ret;
    }
    return XCP_SUCCESS;
}

/**
 * @brief waitForExit：等待用户输入'q'结束应用
 */
void waitForExit()
{
    vector<char> userInput(100,0);
    while(cin.getline(userInput.data(),userInput.size()))
    {
        string userInputStr{userInput.data()};
        if(!userInput.empty()&&userInput[0]=='q')
        {
            cout<<"exit"<<endl;
            g_quit=true;
            break;
        }
    }
}

/**
 * @brief exitDemo：退出demo
 * @param can1Handle：代表ECU的句柄
 */
void exitDemo(XCPHandle &can1Handle)
{
    auto ret{destroyXcpHandle(can1Handle)};//释放句柄
    if(ret!=XCP_SUCCESS)
    {
        cout<<"destroyXcpHandle:"<<ret<<endl;
    }

    ret=xcpDllExit();//退出库
    if(ret!=XCP_SUCCESS)
    {
        cout<<"xcpDllExit:"<<ret<<endl;
    }
}

int main()
{
    //1.启动SDeviceManager并加载标定所使用的a2l数据库
    std::thread measurementThread;
    std::thread calibrationThread;
    auto ret{startDeviceManagerAndOpenA2l()};
    if(ret!=XCP_SUCCESS)
    {
        cout<<"startDeviceManagerAndOpenA2l:"<<ret<<endl;
        xcpDllExit();//如果启动失败，则退出库
        return ret;
    }

    //2.显示当前a2l包含的ECU名称和设置需要标定的ECU，
    ret=setCurrentEcu();
    if(ret!=XCP_SUCCESS)
    {
        cout<<"setCurrentEcu:"<<ret<<endl;
        xcpDllExit();
        return ret;
    }

    //3.获取A2L中标定量和测量量名称，在有A2L的情况下，尽量使用A2L中的名称来进行标定和测量，
    //避免直接使用地址进行（SDK中提供了直接使用地址读取和标定参数的接口，仅推荐在没有A2L文件但是知道变量的具体地址和类型时使用），
    //以防输入不正确的地址，导致测量值或标定出错。
    ret=getMeasurementNamesAndCharacteristicNames();
    if(ret!=XCP_SUCCESS)
    {
        cout<<"getMeasurementNamesAndCharacteristicNames:"<<ret<<endl;
        xcpDllExit();
        return ret;
    }

    //4.创建句柄并绑定将要使用的CAN通道，并根据A2L中CAN参数设定总线参数
    //SDK支持多路CAN同时进行标定和测量工作，用户可以创建多个handle，并绑定到不同的CAN通道
    //以进行多个设备的同时测量和标定
    //注意:避免多个handle绑定相同的通道
    XCPHandle can1Handle{nullptr};
    ret=createXcpHandle(&can1Handle);
    if(ret!=XCP_SUCCESS)
    {
        cout<<"createXcpHandle:"<<ret<<endl;
        xcpDllExit();
        return ret;
    }
    ret=setBusParameterAndBindHandle(can1Handle);
    if(ret!=XCP_SUCCESS)
    {
        cout<<"setBusParameterAndBindHandle:"<<ret<<endl;
        exitDemo(can1Handle);
        return ret;
    }

    //5.连接到ECU
    //进行标定和测量前，必须使用XCP协议链接ECU
    //在链接ECU过程中，如果检测到有些功能被加锁保护了（如DAQ或标定），需要解密
    //用户需要提前调用 setXcpCalcKeyDllPath设定计算key的dll路径
    ret=connectXcpDevice(can1Handle);
    if(ret!=XCP_SUCCESS)
    {
        cout<<"connectXcpDevice:"<<ret<<endl;
        exitDemo(can1Handle);
        return ret;
    }

    //6.开始测量线程
    //SDK支持通过DAQ或Polling方式读取测量量数据，在本demo中可以通过DAQ_MODE宏切换
    //在正常生产环境，在ECU支持DAQ的情形下，推荐用DAQ读取测量数据，效率更高。
    //在本demo中演示了读取5个测量量，其中几个测量量为数组。
#ifdef DAQ_MODE
    measurementThread=readMeasurementByDaq(can1Handle);
#else
    measurementThread=readMeasurementByPolling(can1Handle);//启动polling测量
#endif

    //7.启动标定线程
    //在有UI的程序中，标定功能可以和UI放在同一个线程。
    //标定量的类型有多种，如单个值，Array，Curve，Map，Cube等
    //当为Map、cube等复杂类型时，用户需自己计算需要读取的值的index，根据起始index和读取个数，读取标定量的值
    //尽量避免一次性读取大量值，比如一个10*10*10的map类型标定量，如果数值类型为float型数据
    //则把这个标定量的值一次性读取出来需要至少4500字节以上（算上XCP协议开销，对于不支持块传输的ECU开销更大）
    calibrationThread=calibration(can1Handle);//启动标定流程

    //8.等待用户退出程序:输入q
    waitForExit();//等待用户输入'q'结束测量和标定

    if(measurementThread.joinable())
        measurementThread.join();
    if(calibrationThread.joinable())
        calibrationThread.join();

    //9.断开连接
    ret=disConnectXcpDevice(can1Handle);//
    if(ret!=XCP_SUCCESS)
    {
        cout<<"disConnectXcpDevice:"<<ret<<endl;
    }
    //10.释放资源，退出库
    exitDemo(can1Handle);
}






















