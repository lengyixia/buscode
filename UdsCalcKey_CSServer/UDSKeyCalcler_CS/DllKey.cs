using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;

namespace UDSKeyCalcler_CS
{
    public static class KeyDll
    {
        // 【全局静态】DLL 只会加载一次！
        [DllImport("kernel32.dll")]
        public static extern IntPtr LoadLibrary(string path);

        [DllImport("FordSeedKeyHarman2505191.dll",
            CallingConvention = CallingConvention.Cdecl,
            CharSet = CharSet.Ansi)]
        public static extern uint GenerateKeyExOpt(
            byte[] ipSeedArray,
            uint iSeedArraySize,
            uint iSecurityLevel,
            string ipVariant,
            string iPara,
            byte[] iopKeyArray,
            uint iMaxKeyArraySize,
            out uint oActualKeyArraySize
        );

        // 静态构造函数：【程序启动时只执行一次】
        static KeyDll()
        {
            // 🔥 提前加载 DLL（只做一次）
            LoadLibrary("FordSeedKeyHarman2505191.dll");

            // 🔥 预热一次（让DLL内部初始化完毕）
            byte[] dummySeed = new byte[16];
            byte[] dummyKey = new byte[128];
            byte[] seed = { 0xa2, 0xe2, 0xc0, 0xf9, 0xfb, 0xf5, 0xc5, 0x12, 0x7b, 0xe0, 0x61, 0x91, 0xe1, 0x44, 0x87, 0x2f };
            string arr = "363338353964346532303335343632613635336263646463";
            string var = "";
            GenerateKeyExOpt(dummySeed, 16, 1, var, arr, dummyKey, 128, out _);

            Console.WriteLine("DLL 预热完成！现在计算速度 = vFlash 速度！");
        }

        // 以后调用这个方法，速度 10~50ms
        public static uint CalculateKey(byte[] seed, uint level, string para, byte[] outKey, out uint realSize)
        {
            return GenerateKeyExOpt(seed, (uint)seed.Length, level, "", para, outKey, (uint)outKey.Length, out realSize);
        }
    }
}
