using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Runtime.InteropServices;
using SDevBasic;
using SDevLin;

namespace SDevForUds
{
    enum DoLINWorkMode
    {
        Master =0,
        Slave =1
    }
    class SDevDoLIN
    {
        private readonly SDevLIN LinChannel;

        public SDevDoLIN(ref SDevLIN linChn, DoLINWorkMode mode,byte Nad)
        {
            LinChannel = linChn;
            enableDoLin(true);

            setDoLinMode(mode, Nad);
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_EnableDoLin(byte* chnName, byte enable);

        unsafe private FUNCRESULT enableDoLin(bool enable)
        {
            string name = LinChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            byte v = (byte)(enable ? 1 : 0);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_EnableDoLin(pCSArray, v);
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetDoLinMode(byte* chnName, byte mode);
        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetDoLinMasterNad(byte* chnName, byte nad);
        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetDoLinSlaveNad(byte* chnName, byte nad);

        //Set the wizbus DoLIN workmode:Master or slave, master is default.
        unsafe public FUNCRESULT setDoLinMode(DoLINWorkMode mode,byte nad)
        {
            string name = LinChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_SetDoLinMode(pCSArray,(byte)mode);
                if (ret != FUNCRESULT.SUCCESS)
                    return ret;
                if (mode == DoLINWorkMode.Master)
                    ret = (FUNCRESULT)SDev_SetDoLinMasterNad(pCSArray, nad);
                else
                    ret= (FUNCRESULT)SDev_SetDoLinSlaveNad(pCSArray, nad);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetDoLinPadding(byte* chnName, byte enable,byte padding);

        unsafe public FUNCRESULT setDoLinPadding(byte enable, byte padding)
        {
            string name = LinChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_SetDoLinPadding(pCSArray, enable, padding);
            }
            return ret;
        }
        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetDoLinStMin(byte* chnName, byte stMin);

        unsafe public FUNCRESULT setDoLinStMin(byte stMin)
        {
            string name = LinChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_SetDoLinStMin(pCSArray, stMin);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SendDoLinDataExt(byte* chnName, byte* data,ushort dataLen,UInt32 maxTimeBeforeSend3D,byte send3D,ushort send3dDelay,UInt32 maxTimeSend3D);
        unsafe public FUNCRESULT sendDoLinData(ref byte[] data, UInt32 maxTimeBeforeSend3D,byte needResp, ushort send3dDelay, UInt32 maxTimeSend3D)
        {
            string name = LinChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            ushort len = (ushort)data.Length;
            FUNCRESULT ret;
            if (len==0)
            {
                return FUNCRESULT.ERR_FUNCTION_WRONG_PARAMIT;
            }
            else
            {
                fixed (byte* pCSArray = &nm[0], pData = &data[0])
                {
                    ret = (FUNCRESULT)SDev_SendDoLinDataExt(pCSArray, pData,len, maxTimeBeforeSend3D, needResp, send3dDelay, maxTimeSend3D);
                }
            }
            
            return ret;
        }
        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_RecvDoLinData(byte* chnName, byte* linId,byte* nad,byte* data,ushort* dataLen,ushort maxWaitTime);
        unsafe public FUNCRESULT recvDoLinData(ref byte linId,ref byte Nad,ref byte[] data, ushort maxWaitTime)
        {
            ushort len = 4096;
            string name = LinChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            byte[] rx = new byte[len];
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0], pData = &rx[0],pId=&linId,pNad=&Nad)
            {
                ret = (FUNCRESULT)SDev_RecvDoLinData(pCSArray, pId,pNad,pData, &len, maxWaitTime);
            }
            if (ret == FUNCRESULT.SUCCESS)
            {
                data = rx.Take(len).ToArray();
            }
            return ret;
        }


        //rx Diagnostic msg by callback
        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        unsafe public delegate void CallbackDelegate(byte linId,byte Nad,byte* data, ushort datalen, int error);

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetRecvDoLinDataCallBack(byte* chnName, CallbackDelegate callback);

        /**
        * \brief Register a callback function to read msgs .
        * \paramit cb: A callback function which defined by the user.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT setRecvDoCanDataCallBack(CallbackDelegate cb)
        {
            FUNCRESULT ret;
            string name = LinChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);

            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_SetRecvDoLinDataCallBack(pCSArray, cb);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_ClearRecvDoLinDataCallBack(byte* chnName);

        /**
        * \brief Clear the callback for reading msgs .
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT clearRecvDoLinDataCallBack()
        {
            FUNCRESULT ret;
            string name = LinChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);

            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_ClearRecvDoLinDataCallBack(pCSArray);
            }
            return ret;
        }
    }
}
