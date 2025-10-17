using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using WizbusCan;
using System.Runtime.InteropServices;
using WizbusBasic;

namespace WizbusForUds
{
    using CANID = UInt32;
    class WizbusDoCAN
    {
        private readonly WizbusCAN CANChannel;

        private bool useBrsDiagnostic = false;

        public void setUseBrsDiagnostic(bool b)
        {
            useBrsDiagnostic = b;
        }

        public WizbusDoCAN(ref WizbusCAN canChn)
        {
            CANChannel = canChn;
            
            CANRESULT ret= enableDoCan(true);
            Console.WriteLine("Enable doCAN ret:{0}", ret);
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbEnableDoCanByChn(byte* chnName, byte enable);

        unsafe private CANRESULT enableDoCan(bool enable)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            CANRESULT ret;
            byte v = (byte)(enable ? 1 : 0);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbEnableDoCanByChn(pCSArray, v);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbClearDoCanConfig(byte* chnName);

        unsafe public CANRESULT clearDOCanConfig()
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            CANRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbClearDoCanConfig(pCSArray);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbEnableDoCanCanfd(byte* chnName,byte enable,byte dlc);

        unsafe public CANRESULT enableCanfdForDoCAN(byte enable, byte dlc)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            CANRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbEnableDoCanCanfd(pCSArray, enable,dlc);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetDoCanIds(byte* chnName, CANID reqID, CANID respID);
        unsafe public CANRESULT setDoCANIds(CANID reqID, CANID respID)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            CANRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetDoCanIds(pCSArray, reqID, respID);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetDoCanReqExtId(byte* chnName, byte reqExtID, byte enable);
        unsafe public CANRESULT setDoCANExtId(byte reqExtID, byte enable)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            CANRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetDoCanReqExtId(pCSArray, reqExtID, enable);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetDoCanReqPaddingData(byte* chnName, byte reqPadding, bool enable);
        unsafe public CANRESULT setDoCanReqPaddingData(byte reqPadding, bool enable)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            CANRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetDoCanReqPaddingData(pCSArray, reqPadding, enable);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetDoCanRespExtId(byte* chnName, byte respExtId, byte enable);
        unsafe public CANRESULT setDoCanRespExtId(byte respExtId, byte enable)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            CANRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetDoCanRespExtId(pCSArray, respExtId, enable);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetDoCanFlowControlSTmin(byte* chnName, byte stMin);
        unsafe public CANRESULT setDoCanFlowControlSTmin(byte stMin)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            CANRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetDoCanFlowControlSTmin(pCSArray, stMin);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetDoCanFlowControlBlockSize(byte* chnName, byte blockSize);
        unsafe public CANRESULT setDoCanFlowControlBlockSize(byte blockSize)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            CANRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetDoCanFlowControlBlockSize(pCSArray, blockSize);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetDoCanFlowControlPaddingData(byte* chnName, byte padding, byte enable);
        unsafe public CANRESULT setDoCanFlowControlPaddingData(byte padding, byte enable)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            CANRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetDoCanFlowControlPaddingData(pCSArray, padding, enable);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSendDoCanData(byte* chnName, byte* data, ushort dataLen,byte option, ushort maxTime);
        unsafe public CANRESULT sendDoCanData(ref byte[] data, ushort maxTime)
        {
            ushort len = (ushort)data.Length;
            if (len == 0)
                return CANRESULT.ERR_FUNCTION_WRONG_PARAMIT;
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            byte useBrs =(byte)(useBrsDiagnostic ? 1 : 0);


            CANRESULT ret;
            fixed (byte* pCSArray = &nm[0],pData=&data[0])
            {
                ret = (CANRESULT)wbSendDoCanData(pCSArray, pData, len, useBrs, maxTime);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbRecvDoCanData(byte* chnName, byte* data, ushort* dataLen, ushort maxTime);
        unsafe public CANRESULT recvDoCANData(ref byte[] data, ushort maxTime)
        {
            ushort len = 4096 ;
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            byte[] rx = new byte[len];
            CANRESULT ret;
            fixed (byte* pCSArray = &nm[0], pData = &rx[0])
            {
                ret = (CANRESULT)wbRecvDoCanData(pCSArray, pData, &len, maxTime);
            }
            if (ret == CANRESULT.SUCCESS)
            {
                data = rx.Take(len).ToArray();
            }
            return ret;
        }

        //rx Diagnostic msg by callback
        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        unsafe public delegate void CallbackDelegate(byte* data,ushort datalen, int error);

        [DllImport("wizbus_lib.dll", EntryPoint = "wbSetRecvDoCanDataCallBack", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetRecvDoCanDataCallBack(byte* chnName, CallbackDelegate callback);

        /**
        * \brief Register a callback function to read msgs .
        * \paramit cb: A callback function which defined by the user.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT setRecvDoCanDataCallBack(CallbackDelegate cb)
        {
            CANRESULT ret;
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);

            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetRecvDoCanDataCallBack(pCSArray, cb);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbClearRecvDoCanDataCallBack(byte* chnName);

        /**
        * \brief Clear the callback for reading msgs .
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT clearRecvDoCanDataCallBack()
        {
            CANRESULT ret;
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);

            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbClearRecvDoCanDataCallBack(pCSArray);
            }
            return ret;
        }
    }
}
