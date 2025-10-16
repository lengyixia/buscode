using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Runtime.InteropServices;
using System.Threading.Tasks;
using WizbusBasic;

namespace WizbusFlexray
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
    class WizbusFR: WizbusChannel
    {
        byte m_option=0;
        public WizbusFR(ref string chnName, short buffer) : base(ref chnName, buffer)
        {

        }

        public void setFrMsgOption(byte option)
        {
            m_option = option;
        }
        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSendFrMsg(byte* chnName, byte option,ushort slotId,byte offset,byte repetition,byte* data,byte dataLen);

        unsafe public CANRESULT sendFrMsg(ushort slotId,byte offset,byte repetition,ref byte[] data)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte len = (byte)data.Length;
            fixed (byte* pCSArray = &nm[0])
            {
                if (len == 0)
                    ret = (CANRESULT)wbSendFrMsg(pCSArray, m_option, slotId, offset, repetition, null,0);
                else
                {
                    fixed (byte* dt = &data[0])
                    {
                        ret = (CANRESULT)wbSendFrMsg(pCSArray, m_option, slotId, offset, repetition, dt, len);
                    }
                }

            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetFrTimeTriggerMsg(byte* chnName, byte option, ushort slotId, byte offset, byte repetition, byte* data, byte dataLen);

        unsafe public CANRESULT setFrTimeTriggerMsg(ushort slotId, byte offset, byte repetition, ref byte[] data)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte len = (byte)data.Length;
            fixed (byte* pCSArray = &nm[0])
            {
                if (len == 0)
                    ret = (CANRESULT)wbSetFrTimeTriggerMsg(pCSArray, m_option, slotId, offset, repetition, null, 0);
                else
                {
                    fixed (byte* dt = &data[0])
                    {
                        ret = (CANRESULT)wbSetFrTimeTriggerMsg(pCSArray, m_option, slotId, offset, repetition, dt, len);
                    }
                }

            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbEnableFrTimeTriggerMsg(byte* chnName, ushort slotId, byte offset, byte repetition, byte enable);

        unsafe public CANRESULT enableFrTimeTriggerMsg(ushort slotId, byte offset, byte repetition, byte enable)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbEnableFrTimeTriggerMsg(pCSArray, slotId, offset, repetition, enable);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSaveFrTimeTriggerMsg(byte* chnName, ushort slotId, byte offset, byte repetition);

        unsafe public CANRESULT saveFrTimeTriggerMsg(ushort slotId, byte offset, byte repetition)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSaveFrTimeTriggerMsg(pCSArray, slotId, offset, repetition);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbDelFrTimeTriggerMsg(byte* chnName, ushort slotId, byte offset, byte repetition);

        unsafe public CANRESULT delFrTimeTriggerMsg(ushort slotId, byte offset, byte repetition)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbDelFrTimeTriggerMsg(pCSArray, slotId, offset, repetition);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbDelAllFrTimeTriggerMsg(byte* chnName);

        unsafe public CANRESULT delAllFrTimeTriggerMsg()
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbDelAllFrTimeTriggerMsg(pCSArray);
            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbRecvFrMsg(byte* chnName,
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

        unsafe public CANRESULT recvFrMsg(ref byte flag,ref ushort id,ref byte offset,ref byte repetition,ref byte cyclecount,ref byte[] data,ref UInt64 time,
                                       ref ushort errorCode,ref string msgName,UInt32 maxWaitTime)
        {
            CANRESULT ret;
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
                        ret = (CANRESULT)wbRecvFrMsg(pCSArray,pf,pid,po,pr,pc,pd,&len,pt,pe,pn, maxWaitTime);
                    }
                }
            }
            if (ret == CANRESULT.SUCCESS)
            {
                data = rxdata.Take(len).ToArray();
                msgName = System.Text.Encoding.UTF8.GetString(msgnm);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbLoadFibexFile(byte* chnName,byte* fileName);

        unsafe public CANRESULT loadFibexFile(ref string fileName)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fn= Encoding.UTF8.GetBytes(fileName);
            fixed (byte* pCSArray = &nm[0],pf=&fn[0])
            {
                ret = (CANRESULT)wbLoadFibexFile(pCSArray, pf);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbUnloadFibexFile(byte* chnName);

        unsafe public CANRESULT unloadFibexFile()
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbUnloadFibexFile(pCSArray);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetFibexEcuList(byte* chnName,byte* ecus,UInt16 len);

        unsafe public CANRESULT getFibexEcuList(ref string[] ecus)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] data = new byte[4096];
            fixed (byte* pCSArray = &nm[0], pd = &data[0])
            {
                ret = (CANRESULT)wbGetFibexEcuList(pCSArray, pd, 4096);
            }
            if (ret == CANRESULT.SUCCESS)
            { 
                string str = System.Text.Encoding.UTF8.GetString(data);
                ecus = str.Split(',');
                }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbExportEcuParaToFile(byte* chnName, byte* ecuName, byte* fileName);

        unsafe public CANRESULT exportEcuParaToFile(ref string ecuName,ref string fileName)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fe = Encoding.UTF8.GetBytes(ecuName);
            byte[] fn = Encoding.UTF8.GetBytes(fileName);
            fixed (byte* pCSArray = &nm[0], pe = &fe[0],pf=&fn[0])
            {
                ret = (CANRESULT)wbExportEcuParaToFile(pCSArray, pe, pf);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetFrProtocolParaInFibex(byte* chnName, byte* ecuName, ref Fr_ControllerParamit paramit);

        unsafe public CANRESULT getFrProtocolParaInFibex(ref string ecuName, ref Fr_ControllerParamit para)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fe = Encoding.UTF8.GetBytes(ecuName);
            fixed (byte* pCSArray = &nm[0], pe = &fe[0])
            {
                ret = (CANRESULT)wbGetFrProtocolParaInFibex(pCSArray, pe, ref para);
            }
            return ret;
        }
        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbImportEcuParaFromFile(byte* chnName, byte* fileName);

        unsafe public CANRESULT importEcuParaFromFile(ref string fileName)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fe = Encoding.UTF8.GetBytes(fileName);
            fixed (byte* pCSArray = &nm[0], pe = &fe[0])
            {
                ret = (CANRESULT)wbImportEcuParaFromFile(pCSArray, pe);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetFrProtocolPara(byte* chnName, byte* ecuName,byte toSlave);

        unsafe public CANRESULT setFrProtocolPara(ref string ecuName,bool toSlave)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fe = Encoding.UTF8.GetBytes(ecuName);
            byte s = (byte)(toSlave ? 1 : 0);
            fixed (byte* pCSArray = &nm[0], pe = &fe[0])
            {
                ret = (CANRESULT)wbSetFrProtocolPara(pCSArray, pe,s);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetFrProtocolParaExt(byte* chnName,ref Fr_ControllerParamit para, byte* ecuName, byte toSlave);

        unsafe public CANRESULT setFrProtocolParaExt(ref Fr_ControllerParamit para,ref string ecuName, bool toSlave)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fe = Encoding.UTF8.GetBytes(ecuName);
            byte s = (byte)(toSlave ? 1 : 0);
            fixed (byte* pCSArray = &nm[0], pe = &fe[0])
            {
                ret = (CANRESULT)wbSetFrProtocolParaExt(pCSArray,ref para ,pe, s);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetFrSignalRawValue(byte* chnName, byte* frameName,byte* signalName, Int64* value);

        unsafe public CANRESULT getFrSignalRawValue(ref string frameName, ref string signalName, ref Int64 value)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            byte[] fs = Encoding.UTF8.GetBytes(signalName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0],pf=&fs[0])
            {
                fixed(Int64* pi=&value)
                {
                    ret = (CANRESULT)wbGetFrSignalRawValue(pCSArray, pe, pf, pi);
                }              
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbChangeFrSignalRawValue(byte* chnName, byte* frameName, byte* signalName, Int64 value);

        unsafe public CANRESULT changeFrSignalRawValue(ref string frameName, ref string signalName, Int64 value)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            byte[] fs = Encoding.UTF8.GetBytes(signalName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0], pf = &fs[0])
            {
                ret = (CANRESULT)wbChangeFrSignalRawValue(pCSArray, pe, pf, value);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetFrSignalPhyValue(byte* chnName, byte* frameName, byte* signalName, double* value);

        unsafe public CANRESULT getFrSignalPhyValue(ref string frameName, ref string signalName, ref double value)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            byte[] fs = Encoding.UTF8.GetBytes(signalName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0], pf = &fs[0])
            {
                fixed(double* v=&value)
                {
                    ret = (CANRESULT)wbGetFrSignalPhyValue(pCSArray, pe, pf, v);
                }             
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbChangeFrSignalPhyValue(byte* chnName, byte* frameName, byte* signalName, double value);

        unsafe public CANRESULT changeFrSignalPhyValue(ref string frameName, ref string signalName, double value)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            byte[] fs = Encoding.UTF8.GetBytes(signalName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0], pf = &fs[0])
            {
                ret = (CANRESULT)wbChangeFrSignalPhyValue(pCSArray, pe, pf, value);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSendFrFrameOnce(byte* chnName, byte* frameName,byte option);

        unsafe public CANRESULT sendFrFrameOnce(ref string frameName)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0])
            {
                ret = (CANRESULT)wbSendFrFrameOnce(pCSArray, pe,m_option);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbStartSendFrFrame(byte* chnName, byte* frameName, byte option);

        unsafe public CANRESULT startSendFrFrame(ref string frameName)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0])
            {
                ret = (CANRESULT)wbStartSendFrFrame(pCSArray, pe, m_option);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbStopSendFrFrame(byte* chnName, byte* frameName);

        unsafe public CANRESULT stopSendFrFrame(ref string frameName)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0])
            {
                ret = (CANRESULT)wbStopSendFrFrame(pCSArray, pe);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSaveFrFrameToDevice(byte* chnName, byte* frameName);

        unsafe public CANRESULT saveFrFrameToDevice(ref string frameName)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0])
            {
                ret = (CANRESULT)wbSaveFrFrameToDevice(pCSArray, pe);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbDelFrFrameFromDevice(byte* chnName, byte* frameName);

        unsafe public CANRESULT delFrFrameFromDevice(ref string frameName)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0])
            {
                ret = (CANRESULT)wbDelFrFrameFromDevice(pCSArray, pe);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetAllFrFrameNames(byte* chnName, byte* frameName,int* number);

        unsafe public CANRESULT getAllFrFrameNames(ref string[] frameName)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            int number = 1024;
            byte[] doubleArr= new byte[number*120];
            fixed (byte* pCSArray = &nm[0], pe = &doubleArr[0])
            {
                ret = (CANRESULT)wbGetAllFrFrameNames(pCSArray, pe,&number);
            }

            if (ret == CANRESULT.SUCCESS)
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

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetAllFrFrameNamesInEcu(byte* chnName, byte* ecuname,byte* frameName, int* number,bool getOutputFrame);

        unsafe public CANRESULT getAllFrFrameNamesInEcu(ref string ecuName, ref string[] frameNames, bool getOutputFrame)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ecu = Encoding.UTF8.GetBytes(ecuName);
            int number = 1024;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pecu=&ecu[0],pe = &doubleArr[0])
            {
                ret = (CANRESULT)wbGetAllFrFrameNamesInEcu(pCSArray, pecu, pe, &number, getOutputFrame);
            }

            if (ret == CANRESULT.SUCCESS)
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

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetAllFrSignalNames(byte* chnName,byte* signalName, int* number);

        unsafe public CANRESULT getAllFrSignalNames(ref string[] signalNames)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            int number = 2048;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pe = &doubleArr[0])
            {
                ret = (CANRESULT)wbGetAllFrSignalNames(pCSArray,pe, &number);
            }

            if (ret == CANRESULT.SUCCESS)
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

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetFrSignalsInFrame(byte* chnName,byte* frameName, byte* signalName, int* number);

        unsafe public CANRESULT getFrSignalsInFrame(ref string frameName,ref string[]signalNames)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fm = Encoding.UTF8.GetBytes(frameName);
            int number = 512;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0],pf=&fm[0], pe = &doubleArr[0])
            {
                ret = (CANRESULT)wbGetFrSignalsInFrame(pCSArray,pf, pe, &number);
            }

            if (ret == CANRESULT.SUCCESS)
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
