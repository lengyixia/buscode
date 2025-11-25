using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Runtime.InteropServices;
using System.Threading.Tasks;
using SDevBasic;

namespace SDevFlexray
{
    [StructLayout(LayoutKind.Sequential)]
    struct fr_ClusterParameters
    {
    byte gColdstartAttempts;
    byte gdActionPointOffset;
    byte gdCASRxLowMax;
    byte gdDynamicSlotIdlePhase;
    byte gdMinislot;
    byte gdMinislotActionPointOffset;
    ushort gdStaticSlot;
    byte gdSymbolWindow;
    byte gdTSSTransmitter;
    byte gdWakeupSymbolRxIdle;
    byte gdWakeupSymbolRxLow;
    ushort gdWakeupSymbolRxWindow;
    byte gdWakeupSymbolTxIdle;
    byte gdWakeupSymbolTxLow;
    byte gListenNoise;
    byte gMaxWithoutClockCorrectionFatal;
    byte gMaxWithoutClockCorrectionPassive;
    byte gPayloadLengthStatic;
    byte gSyncNodeMax;
    byte gNetworkManagementVectorLength;
    ushort gMacroPerCycle;
    ushort gNumberOfMinislots;
    ushort gNumberOfStaticSlots;
    ushort gOffsetCorrectionStart;
    [MarshalAs(UnmanagedType.ByValArray, SizeConst = 2)]
     byte[] _Reserved;
}

 struct fr_NodeParameters
    {
    byte pAllowHaltDueToClock;
    byte pAllowPassiveToActive;
    ushort pdAcceptedStartupRange;
    byte pClusterDriftDamping;
    byte pDecodingCorrection;
    byte pDelayCompensation_A;
    byte pDelayCompensation_B;
    UInt32 pdListenTimeout;
    byte pExternOffsetCorrection;
    byte pExternRateCorrection;
    ushort pKeySlotId;
    byte pKeySlotUsedForStartup;
    byte pKeySlotUsedForSync;
    ushort pLatestTx;
    byte pMacroInitialOffset_A;
    byte pMacroInitialOffset_B;
    byte pMicroInitialOffset_A;
    byte pMicroInitialOffset_B;
    UInt32 pMicroPerCycle;
    ushort pOffsetCorrectionOut;
    ushort pRateCorrectionOut;
    byte pSingleSlotEnabled;
    byte pWakeupChannel;
    byte pWakeupPattern;
    byte pPayloadLengthDynMax;
    ushort _HeaderCrcForKeySlot;
    [MarshalAs(UnmanagedType.ByValArray, SizeConst = 2)]
    byte[] _Reserved;
    } ;

 struct Fr_ControllerParamit
    {
    fr_ClusterParameters frClusterPara;
    fr_NodeParameters frNodePara;
};
    class SDevFlexray: SDeviceChannel
    {
        byte m_option=0;
        public SDevFlexray(ref string chnName, short buffer) : base(ref chnName, buffer)
        {

        }

        public void setFrMsgOption(byte option)
        {
            m_option = option;
        }
        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SendFrMsg(byte* chnName, byte option,ushort slotId,byte offset,byte repetition,byte* data,byte dataLen);

        unsafe public FUNCRESULT sendFrMsg(ushort slotId,byte offset,byte repetition,ref byte[] data)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte len = (byte)data.Length;
            fixed (byte* pCSArray = &nm[0])
            {
                if (len == 0)
                    ret = (FUNCRESULT)SDev_SendFrMsg(pCSArray, m_option, slotId, offset, repetition, null,0);
                else
                {
                    fixed (byte* dt = &data[0])
                    {
                        ret = (FUNCRESULT)SDev_SendFrMsg(pCSArray, m_option, slotId, offset, repetition, dt, len);
                    }
                }

            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetFrTimeTriggerMsg(byte* chnName, byte option, ushort slotId, byte offset, byte repetition, byte* data, byte dataLen);

        unsafe public FUNCRESULT setFrTimeTriggerMsg(ushort slotId, byte offset, byte repetition, ref byte[] data)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte len = (byte)data.Length;
            fixed (byte* pCSArray = &nm[0])
            {
                if (len == 0)
                    ret = (FUNCRESULT)SDev_SetFrTimeTriggerMsg(pCSArray, m_option, slotId, offset, repetition, null, 0);
                else
                {
                    fixed (byte* dt = &data[0])
                    {
                        ret = (FUNCRESULT)SDev_SetFrTimeTriggerMsg(pCSArray, m_option, slotId, offset, repetition, dt, len);
                    }
                }

            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_EnableFrTimeTriggerMsg(byte* chnName, ushort slotId, byte offset, byte repetition, byte enable);

        unsafe public FUNCRESULT enableFrTimeTriggerMsg(ushort slotId, byte offset, byte repetition, byte enable)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_EnableFrTimeTriggerMsg(pCSArray, slotId, offset, repetition, enable);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SaveFrTimeTriggerMsg(byte* chnName, ushort slotId, byte offset, byte repetition);

        unsafe public FUNCRESULT saveFrTimeTriggerMsg(ushort slotId, byte offset, byte repetition)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_SaveFrTimeTriggerMsg(pCSArray, slotId, offset, repetition);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_DelFrTimeTriggerMsg(byte* chnName, ushort slotId, byte offset, byte repetition);

        unsafe public FUNCRESULT delFrTimeTriggerMsg(ushort slotId, byte offset, byte repetition)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_DelFrTimeTriggerMsg(pCSArray, slotId, offset, repetition);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_DelAllFrTimeTriggerMsg(byte* chnName);

        unsafe public FUNCRESULT delAllFrTimeTriggerMsg()
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_DelAllFrTimeTriggerMsg(pCSArray);
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_RecvFrMsg(byte* chnName,
                                             byte* flag,
                                             ushort* id,
                                             byte* offset,
                                             byte* repetition,
                                             byte* cycleCount,
                                             byte* data,
                                             byte* dataLen,
                                             UInt64* timeStamp,
                                             ushort* errorCode,
                                             byte* msgName,
                                             UInt32 maxWaitTime);

        unsafe public FUNCRESULT recvFrMsg(ref byte flag,ref ushort id,ref byte offset,ref byte repetition,ref byte cyclecount,ref byte[] data,ref UInt64 time,
                                       ref ushort errorCode,ref string msgName,UInt32 maxWaitTime)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte len = 255;
            byte[] rxdata = new byte[len];

            byte[] msgnm = new byte[120];
            
            fixed (byte* pCSArray = &nm[0],pf=&flag,po=&offset,pr=&repetition,pc=&cyclecount,pd=&rxdata[0],pn=&msgnm[0])
            {
                fixed(ushort* pid=&id,pe=&errorCode)
                {
                    fixed (UInt64* pt = &time)
                    {
                        ret = (FUNCRESULT)SDev_RecvFrMsg(pCSArray,pf,pid,po,pr,pc,pd,&len,pt,pe,pn, maxWaitTime);
                    }
                }
            }
            if (ret == FUNCRESULT.SUCCESS)
            {
                data = rxdata.Take(len).ToArray();
                msgName = System.Text.Encoding.UTF8.GetString(msgnm);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_LoadFrDbFile(byte* chnName,byte* fileName);

        unsafe public FUNCRESULT loadFrDatabaseFile(ref string fileName)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fn= Encoding.UTF8.GetBytes(fileName);
            fixed (byte* pCSArray = &nm[0],pf=&fn[0])
            {
                ret = (FUNCRESULT)SDev_LoadFrDbFile(pCSArray, pf);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_UnloadFibexFile(byte* chnName);

        unsafe public FUNCRESULT unloadFrDatabaseFile()
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_UnloadFibexFile(pCSArray);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_GetFrEcuListInDb(byte* chnName,byte* ecus,UInt16 len);

        unsafe public FUNCRESULT getEcuListInDb(ref string[] ecus)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] data = new byte[4096];
            fixed (byte* pCSArray = &nm[0], pd = &data[0])
            {
                ret = (FUNCRESULT)SDev_GetFrEcuListInDb(pCSArray, pd, 4096);
            }
            if (ret == FUNCRESULT.SUCCESS)
            { 
                string str = System.Text.Encoding.UTF8.GetString(data);
                ecus = str.Split(',');
                }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_ExportEcuParaToFile(byte* chnName, byte* ecuName, byte* fileName);

        unsafe public FUNCRESULT exportEcuParaToFile(ref string ecuName,ref string fileName)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fe = Encoding.UTF8.GetBytes(ecuName);
            byte[] fn = Encoding.UTF8.GetBytes(fileName);
            fixed (byte* pCSArray = &nm[0], pe = &fe[0],pf=&fn[0])
            {
                ret = (FUNCRESULT)SDev_ExportEcuParaToFile(pCSArray, pe, pf);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_GetFrProtocolParaInDb(byte* chnName, byte* ecuName, ref Fr_ControllerParamit paramit);

        unsafe public FUNCRESULT getFrProtocolParaInFibex(ref string ecuName, ref Fr_ControllerParamit para)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fe = Encoding.UTF8.GetBytes(ecuName);
            fixed (byte* pCSArray = &nm[0], pe = &fe[0])
            {
                ret = (FUNCRESULT)SDev_GetFrProtocolParaInDb(pCSArray, pe, ref para);
            }
            return ret;
        }
        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_ImportEcuParaFromFile(byte* chnName, byte* fileName);

        unsafe public FUNCRESULT importEcuParaFromFile(ref string fileName)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fe = Encoding.UTF8.GetBytes(fileName);
            fixed (byte* pCSArray = &nm[0], pe = &fe[0])
            {
                ret = (FUNCRESULT)SDev_ImportEcuParaFromFile(pCSArray, pe);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetFrProtocolPara(byte* chnName, byte* ecuName,byte toSlave);

        unsafe public FUNCRESULT setFrProtocolPara(ref string ecuName,bool toSlave)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fe = Encoding.UTF8.GetBytes(ecuName);
            byte s = (byte)(toSlave ? 1 : 0);
            fixed (byte* pCSArray = &nm[0], pe = &fe[0])
            {
                ret = (FUNCRESULT)SDev_SetFrProtocolPara(pCSArray, pe,s);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetFrProtocolParaExt(byte* chnName,ref Fr_ControllerParamit para, byte* ecuName, byte toSlave);

        unsafe public FUNCRESULT setFrProtocolParaExt(ref Fr_ControllerParamit para,ref string ecuName, bool toSlave)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fe = Encoding.UTF8.GetBytes(ecuName);
            byte s = (byte)(toSlave ? 1 : 0);
            fixed (byte* pCSArray = &nm[0], pe = &fe[0])
            {
                ret = (FUNCRESULT)SDev_SetFrProtocolParaExt(pCSArray,ref para ,pe, s);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_GetFrSignalRawValue(byte* chnName, byte* frameName,byte* signalName, Int64* value);

        unsafe public FUNCRESULT getFrSignalRawValue(ref string frameName, ref string signalName, ref Int64 value)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            byte[] fs = Encoding.UTF8.GetBytes(signalName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0],pf=&fs[0])
            {
                fixed(Int64* pi=&value)
                {
                    ret = (FUNCRESULT)SDev_GetFrSignalRawValue(pCSArray, pe, pf, pi);
                }              
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_ChangeFrSignalRawValue(byte* chnName, byte* frameName, byte* signalName, Int64 value);

        unsafe public FUNCRESULT changeFrSignalRawValue(ref string frameName, ref string signalName, Int64 value)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            byte[] fs = Encoding.UTF8.GetBytes(signalName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0], pf = &fs[0])
            {
                ret = (FUNCRESULT)SDev_ChangeFrSignalRawValue(pCSArray, pe, pf, value);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_GetFrSignalPhyValue(byte* chnName, byte* frameName, byte* signalName, double* value);

        unsafe public FUNCRESULT getFrSignalPhyValue(ref string frameName, ref string signalName, ref double value)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            byte[] fs = Encoding.UTF8.GetBytes(signalName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0], pf = &fs[0])
            {
                fixed(double* v=&value)
                {
                    ret = (FUNCRESULT)SDev_GetFrSignalPhyValue(pCSArray, pe, pf, v);
                }             
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_ChangeFrSignalPhyValue(byte* chnName, byte* frameName, byte* signalName, double value);

        unsafe public FUNCRESULT changeFrSignalPhyValue(ref string frameName, ref string signalName, double value)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            byte[] fs = Encoding.UTF8.GetBytes(signalName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0], pf = &fs[0])
            {
                ret = (FUNCRESULT)SDev_ChangeFrSignalPhyValue(pCSArray, pe, pf, value);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SendFrFrameOnce(byte* chnName, byte* frameName,byte option);

        unsafe public FUNCRESULT sendFrFrameOnce(ref string frameName)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0])
            {
                ret = (FUNCRESULT)SDev_SendFrFrameOnce(pCSArray, pe,m_option);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_StartSendFrFrame(byte* chnName, byte* frameName, byte option);

        unsafe public FUNCRESULT startSendFrFrame(ref string frameName)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0])
            {
                ret = (FUNCRESULT)SDev_StartSendFrFrame(pCSArray, pe, m_option);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_StopSendFrFrame(byte* chnName, byte* frameName);

        unsafe public FUNCRESULT stopSendFrFrame(ref string frameName)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0])
            {
                ret = (FUNCRESULT)SDev_StopSendFrFrame(pCSArray, pe);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SaveFrFrameToDevice(byte* chnName, byte* frameName);

        unsafe public FUNCRESULT saveFrFrameToDevice(ref string frameName)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0])
            {
                ret = (FUNCRESULT)SDev_SaveFrFrameToDevice(pCSArray, pe);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_DelFrFrameFromDevice(byte* chnName, byte* frameName);

        unsafe public FUNCRESULT delFrFrameFromDevice(ref string frameName)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0])
            {
                ret = (FUNCRESULT)SDev_DelFrFrameFromDevice(pCSArray, pe);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_GetAllFrFrameNames(byte* chnName, byte* frameName,int* number);

        unsafe public FUNCRESULT getAllFrFrameNames(ref string[] frameName)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            int number = 1024;
            byte[] doubleArr= new byte[number*120];
            fixed (byte* pCSArray = &nm[0], pe = &doubleArr[0])
            {
                ret = (FUNCRESULT)SDev_GetAllFrFrameNames(pCSArray, pe,&number);
            }

            if (ret == FUNCRESULT.SUCCESS)
            {
                List<string> list=new List<string>();
                for(int i=0;i<number;i++)
                {
                    list.Add(System.Text.Encoding.UTF8.GetString(doubleArr.Take(120).ToArray()));
                }

                frameName = list.ToArray();
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_GetAllFrFrameNamesInEcu(byte* chnName, byte* ecuname,byte* frameName, int* number,bool getOutputFrame);

        unsafe public FUNCRESULT getAllFrFrameNamesInEcu(ref string ecuName, ref string[] frameNames, bool getOutputFrame)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ecu = Encoding.UTF8.GetBytes(ecuName);
            int number = 1024;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pecu=&ecu[0],pe = &doubleArr[0])
            {
                ret = (FUNCRESULT)SDev_GetAllFrFrameNamesInEcu(pCSArray, pecu, pe, &number, getOutputFrame);
            }

            if (ret == FUNCRESULT.SUCCESS)
            {
                List<string> list = new List<string>();
                for (int i = 0; i < number; i++)
                {
                    list.Add(System.Text.Encoding.UTF8.GetString(doubleArr.Take(120).ToArray()));
                }

                frameNames = list.ToArray();
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_GetAllFrSignalNames(byte* chnName,byte* signalName, int* number);

        unsafe public FUNCRESULT getAllFrSignalNames(ref string[] signalNames)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            int number = 2048;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pe = &doubleArr[0])
            {
                ret = (FUNCRESULT)SDev_GetAllFrSignalNames(pCSArray,pe, &number);
            }

            if (ret == FUNCRESULT.SUCCESS)
            {
                List<string> list = new List<string>();
                for (int i = 0; i < number; i++)
                {
                    list.Add(System.Text.Encoding.UTF8.GetString(doubleArr.Take(120).ToArray()));
                }

                signalNames = list.ToArray();
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_GetFrSignalsInFrame(byte* chnName,byte* frameName, byte* signalName, int* number);

        unsafe public FUNCRESULT getFrSignalsInFrame(ref string frameName,ref string[]signalNames)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fm = Encoding.UTF8.GetBytes(frameName);
            int number = 512;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0],pf=&fm[0], pe = &doubleArr[0])
            {
                ret = (FUNCRESULT)SDev_GetFrSignalsInFrame(pCSArray,pf, pe, &number);
            }

            if (ret == FUNCRESULT.SUCCESS)
            {
                List<string> list = new List<string>();
                for (int i = 0; i < number; i++)
                {
                    list.Add(System.Text.Encoding.UTF8.GetString(doubleArr.Take(120).ToArray()));
                }

                signalNames = list.ToArray();
            }
            return ret;
        }
    }
}
