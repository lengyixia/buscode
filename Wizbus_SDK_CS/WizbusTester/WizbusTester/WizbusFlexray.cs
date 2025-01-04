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

        unsafe public RESULT sendFrMsg(ushort slotId,byte offset,byte repetition,ref byte[] data)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte len = (byte)data.Length;
            fixed (byte* pCSArray = &nm[0])
            {
                if (len == 0)
                    ret = (RESULT)wbSendFrMsg(pCSArray, m_option, slotId, offset, repetition, null,0);
                else
                {
                    fixed (byte* dt = &data[0])
                    {
                        ret = (RESULT)wbSendFrMsg(pCSArray, m_option, slotId, offset, repetition, dt, len);
                    }
                }

            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetFrTimeTriggerMsg(byte* chnName, byte option, ushort slotId, byte offset, byte repetition, byte* data, byte dataLen);

        unsafe public RESULT setFrTimeTriggerMsg(ushort slotId, byte offset, byte repetition, ref byte[] data)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte len = (byte)data.Length;
            fixed (byte* pCSArray = &nm[0])
            {
                if (len == 0)
                    ret = (RESULT)wbSetFrTimeTriggerMsg(pCSArray, m_option, slotId, offset, repetition, null, 0);
                else
                {
                    fixed (byte* dt = &data[0])
                    {
                        ret = (RESULT)wbSetFrTimeTriggerMsg(pCSArray, m_option, slotId, offset, repetition, dt, len);
                    }
                }

            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbEnableFrTimeTriggerMsg(byte* chnName, ushort slotId, byte offset, byte repetition, byte enable);

        unsafe public RESULT enableFrTimeTriggerMsg(ushort slotId, byte offset, byte repetition, byte enable)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (RESULT)wbEnableFrTimeTriggerMsg(pCSArray, slotId, offset, repetition, enable);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSaveFrTimeTriggerMsg(byte* chnName, ushort slotId, byte offset, byte repetition);

        unsafe public RESULT saveFrTimeTriggerMsg(ushort slotId, byte offset, byte repetition)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (RESULT)wbSaveFrTimeTriggerMsg(pCSArray, slotId, offset, repetition);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbDelFrTimeTriggerMsg(byte* chnName, ushort slotId, byte offset, byte repetition);

        unsafe public RESULT delFrTimeTriggerMsg(ushort slotId, byte offset, byte repetition)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (RESULT)wbDelFrTimeTriggerMsg(pCSArray, slotId, offset, repetition);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbDelAllFrTimeTriggerMsg(byte* chnName);

        unsafe public RESULT delAllFrTimeTriggerMsg()
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (RESULT)wbDelAllFrTimeTriggerMsg(pCSArray);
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

        unsafe public RESULT recvFrMsg(ref byte flag,ref ushort id,ref byte offset,ref byte repetition,ref byte cyclecount,ref byte[] data,ref UInt64 time,
                                       ref ushort errorCode,ref string msgName,UInt32 maxWaitTime)
        {
            RESULT ret;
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
                        ret = (RESULT)wbRecvFrMsg(pCSArray,pf,pid,po,pr,pc,pd,&len,pt,pe,pn, maxWaitTime);
                    }
                }
            }
            if (ret == RESULT.SUCCESS)
            {
                data = rxdata.Take(len).ToArray();
                msgName = System.Text.Encoding.UTF8.GetString(msgnm);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbLoadFibexFile(byte* chnName,byte* fileName);

        unsafe public RESULT loadFibexFile(ref string fileName)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fn= Encoding.UTF8.GetBytes(fileName);
            fixed (byte* pCSArray = &nm[0],pf=&fn[0])
            {
                ret = (RESULT)wbLoadFibexFile(pCSArray, pf);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbUnloadFibexFile(byte* chnName);

        unsafe public RESULT unloadFibexFile()
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (RESULT)wbUnloadFibexFile(pCSArray);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetFibexEcuList(byte* chnName,byte* ecus,UInt16 len);

        unsafe public RESULT getFibexEcuList(ref string[] ecus)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] data = new byte[4096];
            fixed (byte* pCSArray = &nm[0], pd = &data[0])
            {
                ret = (RESULT)wbGetFibexEcuList(pCSArray, pd, 4096);
            }
            if (ret == RESULT.SUCCESS)
            { 
                string str = System.Text.Encoding.UTF8.GetString(data);
                ecus = str.Split(',');
                }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbExportEcuParaToFile(byte* chnName, byte* ecuName, byte* fileName);

        unsafe public RESULT exportEcuParaToFile(ref string ecuName,ref string fileName)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fe = Encoding.UTF8.GetBytes(ecuName);
            byte[] fn = Encoding.UTF8.GetBytes(fileName);
            fixed (byte* pCSArray = &nm[0], pe = &fe[0],pf=&fn[0])
            {
                ret = (RESULT)wbExportEcuParaToFile(pCSArray, pe, pf);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetFrProtocolParaInFibex(byte* chnName, byte* ecuName, ref Fr_ControllerParamit paramit);

        unsafe public RESULT getFrProtocolParaInFibex(ref string ecuName, ref Fr_ControllerParamit para)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fe = Encoding.UTF8.GetBytes(ecuName);
            fixed (byte* pCSArray = &nm[0], pe = &fe[0])
            {
                ret = (RESULT)wbGetFrProtocolParaInFibex(pCSArray, pe, ref para);
            }
            return ret;
        }
        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbImportEcuParaFromFile(byte* chnName, byte* fileName);

        unsafe public RESULT importEcuParaFromFile(ref string fileName)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fe = Encoding.UTF8.GetBytes(fileName);
            fixed (byte* pCSArray = &nm[0], pe = &fe[0])
            {
                ret = (RESULT)wbImportEcuParaFromFile(pCSArray, pe);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetFrProtocolPara(byte* chnName, byte* ecuName,byte toSlave);

        unsafe public RESULT setFrProtocolPara(ref string ecuName,bool toSlave)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fe = Encoding.UTF8.GetBytes(ecuName);
            byte s = (byte)(toSlave ? 1 : 0);
            fixed (byte* pCSArray = &nm[0], pe = &fe[0])
            {
                ret = (RESULT)wbSetFrProtocolPara(pCSArray, pe,s);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetFrProtocolParaExt(byte* chnName,ref Fr_ControllerParamit para, byte* ecuName, byte toSlave);

        unsafe public RESULT setFrProtocolParaExt(ref Fr_ControllerParamit para,ref string ecuName, bool toSlave)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fe = Encoding.UTF8.GetBytes(ecuName);
            byte s = (byte)(toSlave ? 1 : 0);
            fixed (byte* pCSArray = &nm[0], pe = &fe[0])
            {
                ret = (RESULT)wbSetFrProtocolParaExt(pCSArray,ref para ,pe, s);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetFrSignalRawValue(byte* chnName, byte* frameName,byte* signalName, Int64* value);

        unsafe public RESULT getFrSignalRawValue(ref string frameName, ref string signalName, ref Int64 value)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            byte[] fs = Encoding.UTF8.GetBytes(signalName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0],pf=&fs[0])
            {
                fixed(Int64* pi=&value)
                {
                    ret = (RESULT)wbGetFrSignalRawValue(pCSArray, pe, pf, pi);
                }              
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbChangeFrSignalRawValue(byte* chnName, byte* frameName, byte* signalName, Int64 value);

        unsafe public RESULT changeFrSignalRawValue(ref string frameName, ref string signalName, Int64 value)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            byte[] fs = Encoding.UTF8.GetBytes(signalName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0], pf = &fs[0])
            {
                ret = (RESULT)wbChangeFrSignalRawValue(pCSArray, pe, pf, value);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetFrSignalPhyValue(byte* chnName, byte* frameName, byte* signalName, double* value);

        unsafe public RESULT getFrSignalPhyValue(ref string frameName, ref string signalName, ref double value)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            byte[] fs = Encoding.UTF8.GetBytes(signalName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0], pf = &fs[0])
            {
                fixed(double* v=&value)
                {
                    ret = (RESULT)wbGetFrSignalPhyValue(pCSArray, pe, pf, v);
                }             
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbChangeFrSignalPhyValue(byte* chnName, byte* frameName, byte* signalName, double value);

        unsafe public RESULT changeFrSignalPhyValue(ref string frameName, ref string signalName, double value)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            byte[] fs = Encoding.UTF8.GetBytes(signalName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0], pf = &fs[0])
            {
                ret = (RESULT)wbChangeFrSignalPhyValue(pCSArray, pe, pf, value);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSendFrFrameOnce(byte* chnName, byte* frameName,byte option);

        unsafe public RESULT sendFrFrameOnce(ref string frameName)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0])
            {
                ret = (RESULT)wbSendFrFrameOnce(pCSArray, pe,m_option);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbStartSendFrFrame(byte* chnName, byte* frameName, byte option);

        unsafe public RESULT startSendFrFrame(ref string frameName)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0])
            {
                ret = (RESULT)wbStartSendFrFrame(pCSArray, pe, m_option);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbStopSendFrFrame(byte* chnName, byte* frameName);

        unsafe public RESULT stopSendFrFrame(ref string frameName)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0])
            {
                ret = (RESULT)wbStopSendFrFrame(pCSArray, pe);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSaveFrFrameToDevice(byte* chnName, byte* frameName);

        unsafe public RESULT saveFrFrameToDevice(ref string frameName)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0])
            {
                ret = (RESULT)wbSaveFrFrameToDevice(pCSArray, pe);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbDelFrFrameFromDevice(byte* chnName, byte* frameName);

        unsafe public RESULT delFrFrameFromDevice(ref string frameName)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ff = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], pe = &ff[0])
            {
                ret = (RESULT)wbDelFrFrameFromDevice(pCSArray, pe);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetAllFrFrameNames(byte* chnName, byte* frameName,int* number);

        unsafe public RESULT getAllFrFrameNames(ref string[] frameName)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            int number = 1024;
            byte[] doubleArr= new byte[number*120];
            fixed (byte* pCSArray = &nm[0], pe = &doubleArr[0])
            {
                ret = (RESULT)wbGetAllFrFrameNames(pCSArray, pe,&number);
            }

            if (ret == RESULT.SUCCESS)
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

        unsafe public RESULT getAllFrFrameNamesInEcu(ref string ecuName, ref string[] frameNames, bool getOutputFrame)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ecu = Encoding.UTF8.GetBytes(ecuName);
            int number = 1024;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pecu=&ecu[0],pe = &doubleArr[0])
            {
                ret = (RESULT)wbGetAllFrFrameNamesInEcu(pCSArray, pecu, pe, &number, getOutputFrame);
            }

            if (ret == RESULT.SUCCESS)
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

        unsafe public RESULT getAllFrSignalNames(ref string[] signalNames)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            int number = 2048;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pe = &doubleArr[0])
            {
                ret = (RESULT)wbGetAllFrSignalNames(pCSArray,pe, &number);
            }

            if (ret == RESULT.SUCCESS)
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

        unsafe public RESULT getFrSignalsInFrame(ref string frameName,ref string[]signalNames)
        {
            RESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fm = Encoding.UTF8.GetBytes(frameName);
            int number = 512;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0],pf=&fm[0], pe = &doubleArr[0])
            {
                ret = (RESULT)wbGetFrSignalsInFrame(pCSArray,pf, pe, &number);
            }

            if (ret == RESULT.SUCCESS)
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
