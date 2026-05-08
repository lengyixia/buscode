using DebusBasic;
using DebusCan;
using DebusForUds;
using System;
using System.Linq;

/*
 * Demo实现的功能：展示使用SDeviceLib的API开发CAN诊断的流程。
 * 用户可基于此DEMO流程，开发自己的业务逻辑
 * 具体实现：
 * 1. 初始化库并启动驱动程序
 * 2. 初始化设备：打开CAN通道，设定通信参数
 * 3. 检查总线通信状态（如果用户通过其他途径确认总线正常，此步可忽略）
 * 4. 设定诊断传输层ISO15765-2相关的参数
 * 5. 请求进入扩展会话（如果用户通过其他途径确认总线正常，此步可忽略）
 * 6. 启动子线程：在诊断空闲时周期性发送保持会话命令（3E 00）
 * 7. 读取一百次DTC数据(19服务)
 * 8. 结束诊断，退出程序
 * 
 * Demo运行条件：
 * 1. 连接上鼎煜汽车仿真设备并打开SDeviceManager
 * 2. 其中一个端口的名称为CAN1
 * 3. 运行环境：.NET Framework / .NET 6+（需安装对应的依赖库）
 */

namespace ReadDtcViaDoCan
{ 
    class ReadDtcDemo
    {
        static void main(string[] args)
        {

        }

        unsafe static void SendDocanData(DebusDoCAN docan, byte[] data, out byte[] responseData)
        {
            responseData = null;
            ulong maxSendReqTime = 1000;
            byte needResp = 1;
            ulong maxRecvRespTime = 3000;
            ulong maxTimeIfNRC78 = 5000;
            byte recvNRC78 = 0;
            byte[] respData = new byte[1];

            FUNCRESULT ret = docan.sendDoCanDataWaitResp(
                                data,
                                maxSendReqTime,
                                needResp,
                                maxRecvRespTime,
                                maxTimeIfNRC78,
                                ref recvNRC78,
                                ref respData);


            if (ret == FUNCRESULT.SUCCESS)
            {
                responseData = respData;  // 输出响应数据
            }
            else
            {
                Console.WriteLine($"Send and receive DoCan data failed. Result: {ret}");
            }
        }

        static int OpenAndConfigureCanChannel(string channelName, out DebusCAN chnCan1)
        {
            short bufferSize = 2000;
            chnCan1 = new DebusCAN(ref channelName, bufferSize);
            FUNCRESULT ret = chnCan1.open();
            if (ret != FUNCRESULT.SUCCESS)
            {
                Console.WriteLine("open: {ret}");
                return (int)ret;
            }

            byte enableCanfd = 1;
            byte enableBrs = 1;
            ret = chnCan1.setCanfdOption(enableCanfd, enableBrs);
            if (ret != FUNCRESULT.SUCCESS)
            {
                Console.WriteLine("setCanfdOption: {ret}");
                return (int)ret;
            }

            ret = chnCan1.setCanBaudrate(CanBaudrate.BAUDRATE_500K);
            if (ret != FUNCRESULT.SUCCESS)
            {
                Console.WriteLine("setCanBaudrate: {ret}");
                return (int)ret;
            }

            ret = chnCan1.setCanDataBaudrate(((UInt64)CanBaudrate.BAUDRATE_2000K));
            if (ret != FUNCRESULT.SUCCESS)
            {
                Console.WriteLine("setCanDataBaudrate: {ret}");
                return (int)ret;
            }

            SamplePoint samplePoint = new SamplePoint();
            samplePoint.baudrate = (UInt64)CanBaudrate.BAUDRATE_500K;
            samplePoint.sample = 80;
            samplePoint.pro_seg = 0;
            samplePoint.phase_seg1 = 14;
            samplePoint.phase_seg2 = 3;
            samplePoint.preDivider = 3;
            samplePoint.rJumpwidth = 1;

            bool isDataField = false;

            ret = chnCan1.setCanSamplePoint(ref samplePoint, isDataField);
            if (ret != FUNCRESULT.SUCCESS)
            {
                Console.WriteLine("setCanSamplePoint: {ret}");
                return (int)ret;
            }

            isDataField = true;
            samplePoint.baudrate = (UInt64)CanBaudrate.BAUDRATE_2000K;
            samplePoint.sample = 80;
            samplePoint.pro_seg = 0;
            samplePoint.phase_seg1 = 14;
            samplePoint.phase_seg2 = 3;
            samplePoint.preDivider = 0;
            samplePoint.rJumpwidth = 1;
            ret = chnCan1.setCanSamplePoint(ref samplePoint, isDataField);
            if (ret != FUNCRESULT.SUCCESS)
            {
                Console.WriteLine("setCanSamplePoint: {ret}");
                return (int)ret;
            }
            return (int)FUNCRESULT.SUCCESS;
        }

        static bool unlock(DebusDoCAN docan, string dllPath)
        {
            ulong maxSendReqTime = 1000;
            byte needResp = 1;
            ulong maxRecvRespTime = 3000;
            ulong maxTimeIfNRC78 = 5000;
            byte recvNrc78 = 0;
            byte[] respData = new byte[4095];
            byte[] requestSeedData = { 0x27, 0x01 };
            FUNCRESULT ret = docan.sendDoCanDataWaitResp(requestSeedData, maxSendReqTime, needResp,
               maxRecvRespTime, maxTimeIfNRC78, ref recvNrc78, ref respData);
            if (ret != FUNCRESULT.SUCCESS)
            {
                Console.WriteLine("Request seed failed.error code={ret}");
                return false;
            }
            else if (respData.Length > 2)
            {
                if (respData[0] == 0x67)
                {
                    byte[] seed = respData.Skip(2).ToArray();
                    Console.WriteLine("Seed: {seed}");
                    // 调用 DLL 计算 Key
                    ushort keyBufferLen = 64;
                    byte[] keyBuffer = new byte[64]; // 初始全 0
                    UInt32 calRet = 0;
                    ushort keyLen = 0;
                    uint acctype = 0;

                    // 调用 DLL（你之前的 unsafe 方法）
                    ret = DebusGlobal.CalcUdsKeyFromSeed(
                        ref dllPath,
                        ref seed,
                        acctype,
                        null,        // C++ nullptr → C# null
                        null,        // C++ nullptr → C# null
                        ref calRet,
                        ref keyBuffer,
                        keyBufferLen,
                        ref keyLen
                    );

                    // 判断 DLL 调用是否失败
                    if (ret != FUNCRESULT.SUCCESS)
                    {
                        Console.WriteLine($"calcUdsKeyFromSeed: {ret}");
                        return false;
                    }

                    // Key 为空 或者 计算返回失败
                    if (keyLen <= 0 || calRet != 0)
                    {
                        Console.WriteLine("keyLen<=0");
                        return false;
                    }

                    // 打印计算得到的 Key（十六进制）
                    Console.Write("Key:");
                    for (int i = 0; i < keyLen; i++)
                    {
                        Console.Write($"{keyBuffer[i]:X2}");
                    }
                    Console.WriteLine();

                    // 组装发送 Key 命令 0x27 0x02 + 密钥
                    List<byte> sendKeyData = new List<byte> { 0x27, 0x02 };
                    sendKeyData.AddRange(keyBuffer.Take(keyLen)); // 直接把密钥加进去

                    // 如果你一定要用 Resize 方式（和 C++ 完全一样）
                    // List<byte> sendKeyData = new List<byte> { 0x27, 0x02 };
                    // sendKeyData.Capacity = keyLen + 2;
                    // sendKeyData.Count = keyLen + 2;
                    // for (int i = 0; i < keyLen; i++)
                    // {
                    //     sendKeyData[i + 2] = keyBuffer[i];
                    // }

                    // 最后一句 C++: respDataLen=64;
                    // 发送密钥并等待响应
                    ret = docan.sendDoCanDataWaitResp(
                        sendKeyData.ToArray(),  // List<byte> 转 byte[]
                        maxSendReqTime,
                        needResp,
                        maxSendReqTime,
                        maxRecvRespTime,
                        maxTimeIfNRC78,
                        ref recvNrc78,
                        ref respData
                    );

                    // 判断发送是否失败
                    if (ret != ReturnCode.SUCCESS)
                    {
                        Console.WriteLine($"Send seed failed.error code={ret}");
                        return false;
                    }
                    // 发送Key有响应数据
                    else if (respDataLen > 1)
                    {
                        // 正响应 0x67 02，解锁成功
                        if (respData[0] == 0x67 && respData[1] == 0x02)
                        {
                            return true;
                        }
                        else
                        {
                            return false; // 解锁失败
                        }
                    }
                    else
                    {
                        return false; // 无响应数据
                    }
                }
            }
            return true;
        }
    }
}