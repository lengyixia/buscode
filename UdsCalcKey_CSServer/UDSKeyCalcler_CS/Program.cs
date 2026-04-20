using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;

namespace UDSKeyCalcler_CS
{
    internal class Program
    {
        static void Main(string[] args)
        {
            Console.WriteLine("开始测试 C# 调用 C# DLL...");

            byte[] seed = { 0xa2, 0xe2, 0xc0, 0xf9, 0xfb, 0xf5, 0xc5, 0x12, 0x7b, 0xe0, 0x61, 0x91, 0xe1, 0x44, 0x87, 0x2f };
            string arr = "363338353964346532303335343632613635336263646463";
            byte[] key = new byte[128];

            // ==========================================
            // 🔥 这里速度和 vFlash 一样！10~50ms！
            // ==========================================
            for (int i = 1; i <= 4; i++)
            {
                var ts = DateTime.Now.Ticks;
                uint ret = KeyDll.CalculateKey(seed, 1, arr, key, out uint realSize);
                var ms = (DateTime.Now.Ticks - ts) / 10000.0;
                Console.WriteLine($"第 {i} 次调用：耗时 = {ms:F2} ms");
            }
        }
    }
}
