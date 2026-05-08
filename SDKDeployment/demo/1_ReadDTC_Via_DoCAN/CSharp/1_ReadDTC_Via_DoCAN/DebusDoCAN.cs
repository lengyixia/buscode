using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using DebusCan;
using System.Runtime.InteropServices;
using DebusBasic;

namespace DebusForUds
{
    using CANID = UInt32;
    class DebusDoCAN
    {
        private readonly DebusCAN CANChannel;

        private bool useBrsDiagnostic = false;

        public void setUseBrsDiagnostic(bool b)
        {
            useBrsDiagnostic = b;
        }

        public DebusDoCAN(ref DebusCAN canChn)
        {
            CANChannel = canChn;
            
            FUNCRESULT ret= enableDoCan(true);
            Console.WriteLine("Enable doCAN ret:{0}", ret);
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  EnableDoCanByChn(byte* chnName, byte enable);

        unsafe private FUNCRESULT enableDoCan(bool enable)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            byte v = (byte)(enable ? 1 : 0);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) EnableDoCanByChn(pCSArray, v);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  ClearDoCanConfig(byte* chnName);

        unsafe public FUNCRESULT clearDOCanConfig()
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) ClearDoCanConfig(pCSArray);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  EnableDoCanCanfd(byte* chnName,byte enable,byte dlc);

        unsafe public FUNCRESULT enableCanfdForDoCAN(byte enable, byte dlc)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) EnableDoCanCanfd(pCSArray, enable,dlc);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SetDoCanIds(byte* chnName, CANID reqID, CANID respID);
        unsafe public FUNCRESULT setDoCANIds(CANID reqID, CANID respID)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) SetDoCanIds(pCSArray, reqID, respID);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SetDoCanReqExtId(byte* chnName, byte reqExtID, byte enable);
        unsafe public FUNCRESULT setDoCANExtId(byte reqExtID, byte enable)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) SetDoCanReqExtId(pCSArray, reqExtID, enable);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SetDoCanReqPaddingData(byte* chnName, byte reqPadding, bool enable);
        unsafe public FUNCRESULT setDoCanReqPaddingData(byte reqPadding, bool enable)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) SetDoCanReqPaddingData(pCSArray, reqPadding, enable);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SetDoCanRespExtId(byte* chnName, byte respExtId, byte enable);
        unsafe public FUNCRESULT setDoCanRespExtId(byte respExtId, byte enable)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) SetDoCanRespExtId(pCSArray, respExtId, enable);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SetDoCanFlowControlSTmin(byte* chnName, byte stMin);
        unsafe public FUNCRESULT setDoCanFlowControlSTmin(byte stMin)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) SetDoCanFlowControlSTmin(pCSArray, stMin);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SetDoCanFlowControlBlockSize(byte* chnName, byte blockSize);
        unsafe public FUNCRESULT setDoCanFlowControlBlockSize(byte blockSize)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) SetDoCanFlowControlBlockSize(pCSArray, blockSize);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SetDoCanFlowControlPaddingData(byte* chnName, byte padding, byte enable);
        unsafe public FUNCRESULT setDoCanFlowControlPaddingData(byte padding, byte enable)
        {
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) SetDoCanFlowControlPaddingData(pCSArray, padding, enable);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SendDoCanData(byte* chnName, byte* data, ushort dataLen,byte option, ushort maxTime);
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
                ret = (FUNCRESULT) SendDoCanData(pCSArray, pData, len, useBrs, maxTime);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SendDoCanDataWaitResp(byte* chnName, byte* data, ushort dataLen, byte option, ulong maxSendReqTime, byte needResp, ulong maxRecvRespTime, ulong maxTimeIfNRC78, byte * recvNRC78, byte *respData, ushort *respDataLen);
        unsafe public FUNCRESULT sendDoCanDataWaitResp(byte[] data, ulong maxSendReqTime, byte needResp, ulong maxRecvRespTime, ulong maxTimeIfNRC78, ref byte recvNRC78, ref byte[] respData)
        {
            ushort len = (ushort)data.Length;
            if (len == 0)
                return FUNCRESULT.ERR_FUNCTION_WRONG_PARAMIT;
            ushort respLen = 4096;
            byte[] rx = new byte[respLen];
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            byte useBrs = (byte)(useBrsDiagnostic ? 1 : 0);


            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0], pData = &data[0], pRespData = &rx[0], pRecvNrc78 = &recvNRC78)
            {
                ret = (FUNCRESULT)SendDoCanDataWaitResp(pCSArray, pData, len, useBrs, maxSendReqTime, needResp, maxRecvRespTime, maxTimeIfNRC78, pRecvNrc78, pRespData, &respLen);
            }
            if (ret == FUNCRESULT.SUCCESS)
            {
                respData = rx.Take(len).ToArray();
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  RecvDoCanData(byte* chnName, byte* data, ushort* dataLen, ushort maxTime);
        unsafe public FUNCRESULT recvDoCANData(ref byte[] data, ushort maxTime)
        {
            ushort len = 4096 ;
            string name = CANChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            byte[] rx = new byte[len];
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0], pData = &rx[0])
            {
                ret = (FUNCRESULT) RecvDoCanData(pCSArray, pData, &len, maxTime);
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
        unsafe extern static int  SetRecvDoCanDataCallBack(byte* chnName, CallbackDelegate callback);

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
                ret = (FUNCRESULT) SetRecvDoCanDataCallBack(pCSArray, cb);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  ClearRecvDoCanDataCallBack(byte* chnName);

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
                ret = (FUNCRESULT) ClearRecvDoCanDataCallBack(pCSArray);
            }
            return ret;
        }
    }
}
