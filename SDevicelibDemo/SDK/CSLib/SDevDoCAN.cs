using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using SDevCan;
using System.Runtime.InteropServices;
using SDevBasic;

namespace SDevForUds
{
    using CANID = UInt32;
    class SDevDoCAN
    {
        private readonly SDevCAN CANChannel;

        private bool useBrsDiagnostic = false;

        public void setUseBrsDiagnostic(bool b)
        {
            useBrsDiagnostic = b;
        }

        public SDevDoCAN(ref SDevCAN canChn)
        {
            CANChannel = canChn;
            
            FUNCRESULT ret= enableDoCan(true);
            Console.WriteLine("Enable doCAN ret:{0}", ret);
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_EnableDoCanByChn(byte* chnName, byte enable);

        unsafe private FUNCRESULT enableDoCan(bool enable)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            byte v = (byte)(enable ? 1 : 0);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_EnableDoCanByChn(pCSArray, v);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_ClearDoCanConfig(byte* chnName);

        unsafe public FUNCRESULT clearDOCanConfig()
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_ClearDoCanConfig(pCSArray);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_EnableDoCanCanfd(byte* chnName,byte enable,byte dlc);

        unsafe public FUNCRESULT enableCanfdForDoCAN(byte enable, byte dlc)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_EnableDoCanCanfd(pCSArray, enable,dlc);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetDoCanIds(byte* chnName, CANID reqID, CANID respID);
        unsafe public FUNCRESULT setDoCANIds(CANID reqID, CANID respID)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_SetDoCanIds(pCSArray, reqID, respID);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetDoCanReqExtId(byte* chnName, byte reqExtID, byte enable);
        unsafe public FUNCRESULT setDoCANExtId(byte reqExtID, byte enable)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_SetDoCanReqExtId(pCSArray, reqExtID, enable);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetDoCanReqPaddingData(byte* chnName, byte reqPadding, bool enable);
        unsafe public FUNCRESULT setDoCanReqPaddingData(byte reqPadding, bool enable)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_SetDoCanReqPaddingData(pCSArray, reqPadding, enable);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetDoCanRespExtId(byte* chnName, byte respExtId, byte enable);
        unsafe public FUNCRESULT setDoCanRespExtId(byte respExtId, byte enable)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_SetDoCanRespExtId(pCSArray, respExtId, enable);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetDoCanFlowControlSTmin(byte* chnName, byte stMin);
        unsafe public FUNCRESULT setDoCanFlowControlSTmin(byte stMin)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_SetDoCanFlowControlSTmin(pCSArray, stMin);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetDoCanFlowControlBlockSize(byte* chnName, byte blockSize);
        unsafe public FUNCRESULT setDoCanFlowControlBlockSize(byte blockSize)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_SetDoCanFlowControlBlockSize(pCSArray, blockSize);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetDoCanFlowControlPaddingData(byte* chnName, byte padding, byte enable);
        unsafe public FUNCRESULT setDoCanFlowControlPaddingData(byte padding, byte enable)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_SetDoCanFlowControlPaddingData(pCSArray, padding, enable);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SendDoCanData(byte* chnName, byte* data, ushort dataLen,byte option, ushort maxTime);
        unsafe public FUNCRESULT sendDoCanData(ref byte[] data, ushort maxTime)
        {
            ushort len = (ushort)data.Length;
            if (len == 0)
                return FUNCRESULT.ERR_FUNCTION_WRONG_PARAMIT;
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            byte useBrs =(byte)(useBrsDiagnostic ? 1 : 0);


            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0],pData=&data[0])
            {
                ret = (FUNCRESULT)SDev_SendDoCanData(pCSArray, pData, len, useBrs, maxTime);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_RecvDoCanData(byte* chnName, byte* data, ushort* dataLen, ushort maxTime);
        unsafe public FUNCRESULT recvDoCANData(ref byte[] data, ushort maxTime)
        {
            ushort len = 4096 ;
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            byte[] rx = new byte[len];
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0], pData = &rx[0])
            {
                ret = (FUNCRESULT)SDev_RecvDoCanData(pCSArray, pData, &len, maxTime);
            }
            if (ret == FUNCRESULT.SUCCESS)
            {
                data = rx.Take(len).ToArray();
            }
            return ret;
        }

        //rx Diagnostic msg by callback
        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        unsafe public delegate void CallbackDelegate(byte* data,ushort datalen, int error);

        [DllImport("SDeviceLib.dll",CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetRecvDoCanDataCallBack(byte* chnName, CallbackDelegate callback);

        /**
        * \brief Register a callback function to read msgs .
        * \paramit cb: A callback function which defined by the user.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT setRecvDoCanDataCallBack(CallbackDelegate cb)
        {
            FUNCRESULT ret;
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);

            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_SetRecvDoCanDataCallBack(pCSArray, cb);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_ClearRecvDoCanDataCallBack(byte* chnName);

        /**
        * \brief Clear the callback for reading msgs .
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT clearRecvDoCanDataCallBack()
        {
            FUNCRESULT ret;
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);

            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_ClearRecvDoCanDataCallBack(pCSArray);
            }
            return ret;
        }
    }
}
