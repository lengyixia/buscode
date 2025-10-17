using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Runtime.InteropServices;
using WizbusBasic;
using WizbusLin;

namespace WizbusForUds
{
    enum DoLINWorkMode
    {
        Master =0,
        Slave =1
    }
    class WizbusDoLIN
    {
        private readonly WizbusLIN LinChannel;

        public WizbusDoLIN(ref WizbusLIN linChn, DoLINWorkMode mode,byte Nad)
        {
            LinChannel = linChn;
            enableDoLin(true);

            setDoLinMode(mode, Nad);
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbEnableDoLin(byte* chnName, byte enable);

        unsafe private CANRESULT enableDoLin(bool enable)
        {
            string name = LinChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            CANRESULT ret;
            byte v = (byte)(enable ? 1 : 0);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbEnableDoLin(pCSArray, v);
            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetDoLinMode(byte* chnName, byte mode);
        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetDoLinMasterNad(byte* chnName, byte nad);
        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetDoLinSlaveNad(byte* chnName, byte nad);

        //Set the wizbus DoLIN workmode:Master or slave, master is default.
        unsafe public CANRESULT setDoLinMode(DoLINWorkMode mode,byte nad)
        {
            string name = LinChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            CANRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetDoLinMode(pCSArray,(byte)mode);
                if (ret != CANRESULT.SUCCESS)
                    return ret;
                if (mode == DoLINWorkMode.Master)
                    ret = (CANRESULT)wbSetDoLinMasterNad(pCSArray, nad);
                else
                    ret= (CANRESULT)wbSetDoLinSlaveNad(pCSArray, nad);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetDoLinPadding(byte* chnName, byte enable,byte padding);

        unsafe public CANRESULT setDoLinPadding(byte enable, byte padding)
        {
            string name = LinChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            CANRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetDoLinPadding(pCSArray, enable, padding);
            }
            return ret;
        }
        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetDoLinStMin(byte* chnName, byte stMin);

        unsafe public CANRESULT setDoLinStMin(byte stMin)
        {
            string name = LinChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            CANRESULT ret;
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetDoLinStMin(pCSArray, stMin);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSendDoLinDataExt(byte* chnName, byte* data,ushort dataLen,UInt32 maxTimeBeforeSend3D,byte send3D,ushort send3dDelay,UInt32 maxTimeSend3D);
        unsafe public CANRESULT sendDoLinData(ref byte[] data, UInt32 maxTimeBeforeSend3D,byte needResp, ushort send3dDelay, UInt32 maxTimeSend3D)
        {
            string name = LinChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            ushort len = (ushort)data.Length;
            CANRESULT ret;
            if (len==0)
            {
                return CANRESULT.ERR_FUNCTION_WRONG_PARAMIT;
            }
            else
            {
                fixed (byte* pCSArray = &nm[0], pData = &data[0])
                {
                    ret = (CANRESULT)wbSendDoLinDataExt(pCSArray, pData,len, maxTimeBeforeSend3D, needResp, send3dDelay, maxTimeSend3D);
                }
            }
            
            return ret;
        }
        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbRecvDoLinData(byte* chnName, byte* linId,byte* nad,byte* data,ushort* dataLen,ushort maxWaitTime);
        unsafe public CANRESULT recvDoLinData(ref byte linId,ref byte Nad,ref byte[] data, ushort maxWaitTime)
        {
            ushort len = 4096;
            string name = LinChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);
            byte[] rx = new byte[len];
            CANRESULT ret;
            fixed (byte* pCSArray = &nm[0], pData = &rx[0],pId=&linId,pNad=&Nad)
            {
                ret = (CANRESULT)wbRecvDoLinData(pCSArray, pId,pNad,pData, &len, maxWaitTime);
            }
            if (ret == CANRESULT.SUCCESS)
            {
                data = rx.Take(len).ToArray();
            }
            return ret;
        }


        //rx Diagnostic msg by callback
        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        unsafe public delegate void CallbackDelegate(byte linId,byte Nad,byte* data, ushort datalen, int error);

        [DllImport("wizbus_lib.dll", EntryPoint = "wbSetRecvDoLinDataCallBack", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetRecvDoLinDataCallBack(byte* chnName, CallbackDelegate callback);

        /**
        * \brief Register a callback function to read msgs .
        * \paramit cb: A callback function which defined by the user.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT setRecvDoCanDataCallBack(CallbackDelegate cb)
        {
            CANRESULT ret;
            string name = LinChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);

            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetRecvDoLinDataCallBack(pCSArray, cb);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbClearRecvDoLinDataCallBack(byte* chnName);

        /**
        * \brief Clear the callback for reading msgs .
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT clearRecvDoLinDataCallBack()
        {
            CANRESULT ret;
            string name = LinChannel.getChannelName();
            byte[] nm = Encoding.UTF8.GetBytes(name);

            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbClearRecvDoLinDataCallBack(pCSArray);
            }
            return ret;
        }
    }
}
