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
        static void Main(string[] args)
        {

        }

        public static bool SendDocanData(DebusDoCAN docan, byte[] data, out byte[] response)
        {
            const ulong maxSendReqTime = 1000;
            const byte needResp = 1;
            const ulong maxRecvRespTime = 3000;
            const ulong maxTimeIfNRC78 = 5000;

            byte recvNRC78 = 0;
            byte[] respBuffer = new byte[1];

            FUNCRESULT result = docan.sendDoCanDataWaitResp(
                data,
                maxSendReqTime,
                needResp,
                maxRecvRespTime,
                maxTimeIfNRC78,
                ref recvNRC78,
                ref respBuffer
            );
            
            if (result != FUNCRESULT.SUCCESS)
            {
                Console.WriteLine($"SendDocanData: {result}");
                response = Array.Empty<byte>();
                return false;
            }
            else
            {
                response = respBuffer;
            }
            return true;
        }

        public static bool OpenAndConfigureCanChannel(string channelName, out DebusCAN chnCan1)
        {
            short bufferSize = 2000;
            chnCan1 = new DebusCAN(ref channelName, bufferSize);
            FUNCRESULT ret = chnCan1.open();
            if (ret != FUNCRESULT.SUCCESS)
            {
                Console.WriteLine("open: {ret}");
                return false;
            }

            byte enableCanfd = 1;
            byte enableBrs = 1;
            ret = chnCan1.setCanfdOption(enableCanfd, enableBrs);
            if (ret != FUNCRESULT.SUCCESS)
            {
                Console.WriteLine("setCanfdOption: {ret}");
                return false;
            }

            ret = chnCan1.setCanBaudrate(CanBaudrate.BAUDRATE_500K);
            if (ret != FUNCRESULT.SUCCESS)
            {
                Console.WriteLine("setCanBaudrate: {ret}");
                return false;
            }

            ret = chnCan1.setCanDataBaudrate(((UInt64)CanBaudrate.BAUDRATE_2000K));
            if (ret != FUNCRESULT.SUCCESS)
            {
                Console.WriteLine("setCanDataBaudrate: {ret}");
                return false;
            }

            SamplePoint samplePoint = new()
            {
                baudrate = (UInt64)CanBaudrate.BAUDRATE_500K,
                sample = 80,
                pro_seg = 0,
                phase_seg1 = 14,
                phase_seg2 = 3,
                preDivider = 3,
                rJumpwidth = 1
            };

            bool isDataField = false;

            ret = chnCan1.setCanSamplePoint(ref samplePoint, isDataField);
            if (ret != FUNCRESULT.SUCCESS)
            {
                Console.WriteLine("setCanSamplePoint: {ret}");
                return false;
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
                return false;
            }
            return true;
        }

        public static bool Unlock(DebusDoCAN docan, string dllPath)
        {
            ulong maxSendReqTime = 1000;
            byte needResp = 1;
            ulong maxRecvRespTime = 3000;
            ulong maxTimeIfNRC78 = 5000;
            byte recvNrc78 = 0;
            byte[] respData = new byte[1];
            byte[] requestSeedData = { 0x27, 0x01 };
            FUNCRESULT ret = docan.sendDoCanDataWaitResp(requestSeedData, maxSendReqTime, needResp,
               maxRecvRespTime, maxTimeIfNRC78, ref recvNrc78, ref respData);
            if (ret != FUNCRESULT.SUCCESS)
            {
                Console.WriteLine($"Request seed failed.error code={ret}");
                return false;
            }
            else if (respData.Length > 2)
            {
                if (respData[0] == 0x67)
                {
                    byte[] seed = [.. respData.Skip(2)];
                    Console.WriteLine($"Seed: {seed}");
                    // 调用 DLL 计算 Key
                    byte[] keyBuffer = new byte[1]; // 初始全 0
                    int calRet = 0;
                    uint acctype = 0;

                    ret = DebusGlobal.CalcUdsKeyFromSeed(
                        dllPath,
                        seed,
                        acctype,
                        [],   // 不能传 null！
                        [],   // 不能传 null！
                        ref calRet,
                        ref keyBuffer
                    );

                    // 判断 DLL 调用是否失败
                    if (ret != FUNCRESULT.SUCCESS)
                    {
                        Console.WriteLine($"calcUdsKeyFromSeed: {ret}");
                        return false;
                    }

                    // Key 为空 或者 计算返回失败
                    if (keyBuffer.Length <= 0 || calRet != 0)
                    {
                        Console.WriteLine("keyLen<=0");
                        return false;
                    }

                    // 打印计算得到的 Key（十六进制）
                    string hex = BitConverter.ToString(keyBuffer).Replace("-", " ");
                    Console.WriteLine($"key: {hex}");

                    // 组装发送 Key 命令 0x27 0x02 + 密钥
                    byte[] sendKeyData = new byte[] { 0x27, 0x02 }.Concat(keyBuffer).ToArray();

                    ret = docan.sendDoCanDataWaitResp(sendKeyData, maxSendReqTime, needResp, maxRecvRespTime,
                        maxTimeIfNRC78, ref recvNrc78, ref respData);

                    // 判断发送是否失败
                    if (ret != FUNCRESULT.SUCCESS)
                    {
                        Console.WriteLine($"Send seed failed.error code={ret}");
                        return false;
                    }
                    // 发送Key有响应数据
                    else if (respData.Length > 1)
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

        public static bool EnterExtendedDiagnosticSession(DebusDoCAN docan, bool enableCanFdBrs)
        {
            // 诊断数据：切换到扩展会话 0x10 03
            byte[] data = { 0x10, 0x03 };

            // 超时参数（和C++完全一致）
            ulong maxSendReqTime = 1000;
            byte needResp = 1;
            ulong maxRecvRespTime = 3000;
            ulong maxTimeIfNRC78 = 5000;
            byte recvNRC78 = 0;

            // 响应缓冲区（C++: respData[64]）
            byte[] respData = new byte[1];

            // 调用发送诊断请求（和C++ SendDoCanDataWaitResp 完全对应）
            FUNCRESULT ret = docan.sendDoCanDataWaitResp(
                data,
                maxSendReqTime,
                needResp,
                maxRecvRespTime,
                maxTimeIfNRC78,
                ref recvNRC78,
                ref respData
            );

            if (ret != FUNCRESULT.SUCCESS)
            {
                Console.WriteLine($"Enter extended diagnostic session failed.error code={ret}");
                return false;
            }
            else
            {
                // 肯定响应 0x50
                if (respData.Length > 0 && respData[0] == 0x50)
                {
                    return true;
                }
                // 否定响应 0x7F 10 33 → 需要解锁
                else if (respData.Length >= 3 && respData[0] == 0x7F && respData[1] == 0x10 && respData[2] == 0x33)
                {
                    // 获取 Dll 路径（对应C++ getDebusDllPath）
                    string dllPath = GetDebusDllPath();
                    if (string.IsNullOrEmpty(dllPath))
                    {
                        Console.WriteLine("getDllPath failed");
                        return false;
                    }

                    // 拼接密钥DLL路径（和C++相对路径逻辑一样）
                    string seedKeyDllPath = Path.Combine(dllPath, @"..\..\..\demodatabase\DemoGenerateKey.dll");
                    // 规范化路径
                    seedKeyDllPath = Path.GetFullPath(seedKeyDllPath);

                    Console.WriteLine($"seedAndKeyDllPath:{seedKeyDllPath}");

                    // 调用解锁
                    return Unlock(channelName, seedKeyDllPath, enableCanFdBrs);
                }
                else
                {
                    // 普通否定响应
                    return false;
                }
            }
        }

    }