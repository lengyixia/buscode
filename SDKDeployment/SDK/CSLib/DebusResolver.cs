using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using DebusCan;
using DebusBasic;

namespace Resolver
{
  
    class DebusResolver
    {
        DebusCAN commChanel;
        byte DevNumber = 0x50;
        byte resolverChannel = 1;


        public DebusResolver(ref DebusCAN chn)
        {
            commChanel = chn;
        }

        public void setDevNumber(byte newDevNumber)
        {
            DevNumber = newDevNumber;
        }

        public void setResolverChannel(byte usedChannel)
        {
            resolverChannel = usedChannel;
        }
        UInt32 getChannelCanId(byte offset)
        {
            switch(resolverChannel){
                case 1:return 0x510+ (UInt32)offset;
                case 2:return 0x610+ (UInt32)offset;
                case 3:return 0x710+ (UInt32)offset;
                default:return 0x510+ (UInt32)offset;
            }
        }

        UInt32 getChannelCanIdExt(byte offset)
        {
            switch (resolverChannel)
            {
                case 1: return 0x550 + (UInt32)offset;
                case 2: return 0x650 + (UInt32)offset;
                case 3: return 0x750 + (UInt32)offset;
                default: return 0x550 + (UInt32)offset;
            }
        }

        byte[] objectToByteArr(short t)
        {
            byte[] arr = BitConverter.GetBytes(t);
            Array.Reverse(arr);
            return arr;
        }

        byte[] spedToByteArr(short t)
        {
            bool isNeg = t < 0;
            byte[] arr = BitConverter.GetBytes(Math.Abs(t));
            Array.Reverse(arr);
            if(isNeg)
               arr[0] = (byte)(arr[0] |0x80);
            return arr;
        }
        byte[] objectToByteArr(ushort t)
        {
            byte[] arr = BitConverter.GetBytes(t);
            Array.Reverse(arr);
            return arr;
        }
        byte[] objectToByteArr(UInt32 t)
        {
            byte[] arr = BitConverter.GetBytes(t);
            Array.Reverse(arr);
            return arr;
        }
        public FUNCRESULT setResolverParameter(short speed, byte polarPair,short ratio)
        {
            List<byte> data = new List<byte>();
            data.Add(DevNumber);
            byte[] sp = spedToByteArr(speed);
            data.AddRange(sp);
            data.Add(polarPair);
            sp= BitConverter.GetBytes(ratio);
            Array.Reverse(sp);
            data.AddRange(sp);

            byte[] txData = data.ToArray();
            return commChanel.sendCanMsg(getChannelCanId(0x1), ref txData, 0);

        }

        public FUNCRESULT setFaultInjection(byte sinConnection,byte cosConnection,short phaseDeviation)
        {
            List<byte> data = new List<byte>();
            data.Add(DevNumber);
            data.Add(0xa0);
            data.Add(sinConnection);
            data.Add(cosConnection);
            data.AddRange(objectToByteArr(phaseDeviation));
            byte[] txData = data.ToArray();
            return commChanel.sendCanMsg(getChannelCanId(0x2), ref txData, 0);
        }

        public FUNCRESULT setTempOutput(short temp1,short temp2)
        {
            List<byte> data = new List<byte>();
            data.Add(DevNumber);
            data.AddRange(objectToByteArr(temp1));
            data.AddRange(objectToByteArr(temp2));
            byte[] txData = data.ToArray();
            return commChanel.sendCanMsg(getChannelCanId(0x3), ref txData, 0);
        }
        public FUNCRESULT setElectricalAngle(short angle)
        {
            List<byte> data = new List<byte>();
            data.Add(DevNumber);
            data.AddRange(objectToByteArr(angle));
            byte[] txData = data.ToArray();
            return commChanel.sendCanMsg(getChannelCanId(0x4), ref txData, 0);
        }

        public FUNCRESULT setAcceleration(short rate)
        {
            List<byte> data = new List<byte>();
            data.Add(DevNumber);
            data.AddRange(objectToByteArr(rate));
            byte[] txData = data.ToArray();
            return commChanel.sendCanMsg(getChannelCanId(0x5), ref txData, 0);
        }

        public FUNCRESULT setChannelEnable(bool enable)
        {
            List<byte> data = new List<byte>();
            data.Add(DevNumber);
            data.Add(Convert.ToByte(enable));
            byte[] txData = data.ToArray();
            return commChanel.sendCanMsg(getChannelCanId(0xA), ref txData, 0);
        }

        public FUNCRESULT setRotateSpeed(int speed)
        {
            List<byte> data = new List<byte>();
            data.Add(DevNumber);
            if (speed >= 0)
                data.Add(0x00);
            else
                data.Add(0x80);
            ushort usped = (ushort)Math.Abs(speed);
            data.AddRange(objectToByteArr(usped));
            byte[] txData = data.ToArray();
            return commChanel.sendCanMsg(getChannelCanIdExt(0x0), ref txData, 0);
        }


        public FUNCRESULT setPolarPair(byte polarPair)
        {
            List<byte> data = new List<byte>();
            data.Add(DevNumber);
            data.Add(polarPair);
            byte[] txData = data.ToArray();
            return commChanel.sendCanMsg(getChannelCanIdExt(0x1), ref txData, 0);
        }

        public FUNCRESULT setRatio(short ratio)
        {
            List<byte> data = new List<byte>();
            data.Add(DevNumber);
            data.AddRange(objectToByteArr(ratio));
            byte[] txData = data.ToArray();
            return commChanel.sendCanMsg(getChannelCanIdExt(0x2), ref txData, 0);
        }

    }
}
