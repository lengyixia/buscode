using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using SDevBasic;
using System.Runtime.InteropServices;

namespace SDevLin
{
    enum LinVersion
    {
        Version1_3 = 0,
        Version2_0 = 1
    };
    class SDevLIN: SDeviceChannel
    {
        private bool autoCalcChecksum = true;
        public SDevLIN(ref string chnName, short buffer):base(ref chnName, buffer)
        {

        }

        public void setAutoCalcChecksum(bool v)
        {
            autoCalcChecksum = v;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetLinBaudrate(byte* chnName,short baudrate);
        /**
        * \brief Set LIN baudrate used for the line .
        * \paramit baudrate: Baudrate to be set,which must be in range(1K,20K),the default baudrate is 19200.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT setLinBaudrate(short baudrate)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_SetLinBaudrate(pCSArray, baudrate);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetLinVersion(byte* chnName, byte version);

        /**
        * \brief Set LIN version to be used for the line .
        * \paramit version: 0,LIN1.3;1,LIN2.0(default)
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT setLinVersion(LinVersion version)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_SetLinVersion(pCSArray, (byte)version);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_LinMasterSendHeadWithData(byte* chnName, byte id,byte* data,byte len,byte autoChecksum);

        /**
        * \brief Send one LIN frame(when data is not empty)or LIN head(when data is empty) to the line .In this case,the Wizbus works in master mode.
        * \paramit linId: frame's ID to be send.
        * \paramit data: data to be send,which can be empty.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT linMasterSendData(byte linId, ref byte[] data)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte len = (byte)data.Length;
            byte option = (byte)(autoCalcChecksum?1:0);
            fixed (byte* pCSArray = &nm[0])
            {
                if(len>0)
                {
                    fixed (byte* dt = &data[0])
                    {
                        ret = (FUNCRESULT)SDev_LinMasterSendHeadWithData(pCSArray, linId, dt, len, option);
                    }
                }
                else
                    ret = (FUNCRESULT)SDev_LinMasterSendHeadWithData(pCSArray, linId, null, len, option);

            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_SetLinSlaveData(byte* chnName, byte id, byte* data, byte len, byte autoChecksum,byte saveFlag);

        /**
        * \brief Set one LIN frame data for send when master send the head .In this case,the Wizbus works in slave mode.
        * \paramit linId: frame's ID to be matched.
        * \paramit data: data to be send,which must not be empty.
        * \paramit saveFlag: Indicator whether the data can be saved in Wizbus.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT setLinSlaveData(byte linId,ref byte[] data, bool saveFlag)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte len = (byte)data.Length;
            byte option = (byte)(autoCalcChecksum ? 1 : 0);
            byte fg = (byte)(saveFlag ? 1 : 0);
            fixed (byte* pCSArray = &nm[0])
            {
                if(len==0)
                    ret = (FUNCRESULT)SDev_SetLinSlaveData(pCSArray, linId, null, len, option, fg);
                else
                {
                    fixed (byte* dt = &data[0])
                    {
                        ret = (FUNCRESULT)SDev_SetLinSlaveData(pCSArray, linId, dt, len, option, fg);
                    }
                }

            }
            return ret;
        }
        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_EnableLinSlaveData(byte* chnName, byte id, byte enable, byte saveFlag);

        /**
        * \brief Enable/Disable one response frame in Wizbus.
        * \paramit linId: frame's ID to be matched.
        * \paramit enable: 0:disable,1:enable.
        * \paramit saveFlag: Indicator whether the data can be saved in Wizbus.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT EnableSlaveData(byte linId, bool enable,bool saveFlag)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte en = (byte)(enable ? 1 : 0);
            byte fg = (byte)(saveFlag ? 1 : 0);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_EnableLinSlaveData(pCSArray, linId, en, fg);                
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_ClearLinSlaveData(byte* chnName, byte id, byte saveFlag);

        /**
        * \brief Clear the response data by id in Wizbus.
        * \paramit linId: if linId  in [0x00,0x3f] clear one msg,if id =0xff,clear all msg.
        * \paramit saveFlag: Indicator whether the data can be saved in Wizbus.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT clearSlaveData(byte linId, bool saveFlag)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte fg = (byte)(saveFlag ? 1 : 0);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_ClearLinSlaveData(pCSArray, linId, fg);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_GetSlaveIds(byte* chnName, byte* id,byte* idNum, byte saveFlag);

        /**
        * \brief Get all Ids configured in the Wizbus.
        * \paramit ids: A buffer to output the Ids.
        * \paramit saveFlag: Indicator whether the data can be saved in Wizbus.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT getSlaveIds(ref byte[] ids, bool saveFlag)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte fg = (byte)(saveFlag ? 1 : 0);
            byte[] midIds = new byte[16];
            byte length = (byte)midIds.Length;
            fixed (byte* pCSArray = &nm[0],id= &midIds[0])
            {
                ret = (FUNCRESULT)SDev_GetSlaveIds(pCSArray, id,&length, fg);
            }

            if (ret == FUNCRESULT.SUCCESS)
            {
                ids = midIds.Take(length).ToArray();
            }
            return ret;
        }
        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_RecvLinMsg(byte* chnName, byte* flag,byte* id, byte* data,byte* dataLen,byte* checksum, UInt64* time,
            short* errorcode, UInt32 maxWaitTime);

        /**
        * \brief Read one LIN msg from the LIN bus.
        * \paramit flag: bit0:tx/rx indicator(1:tx).bit1:checksum indicator(1:has checksum)
        * \paramit linid: The msg's ID.
        * \paramit data: The msg's data,sometimes it can be empty,such as header revieved but no data revieved.
        * \paramit checkSum: The msg's checksum.
        * \paramit time: Time when the msg is recieved.
        * \paramit errcode: The bus's errorcode when the msg recieved.
        * \paramit waitTime: Max wait time(ms)before one LIN msg recieved.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT recvLinMsg(ref byte flag, ref byte linid, ref byte[] data, ref byte checkSum,ref UInt64 time,
           ref short errcode, UInt32 waitTime)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);

            byte[] rxData = new byte[8];
            byte len = (byte)rxData.Length;

            fixed (byte* pCSArray = &nm[0], fg = &flag, id=&linid,dt = &rxData[0],ck=&checkSum)
            {
                fixed (UInt64* tm = &time)
                {
                   fixed (short* err = &errcode)
                   {
                       ret = (FUNCRESULT)SDev_RecvLinMsg(pCSArray, fg, id, dt, &len,ck ,tm, err, waitTime);
                   }
                }    

            }
            if (ret == FUNCRESULT.SUCCESS)
            {
                data = rxData.Take(len).ToArray();
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_LoadLinDbFile(byte* chnName, byte* dbcPath);

        unsafe public FUNCRESULT loadLdfFile(ref string dbcPath)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] pa = Encoding.UTF8.GetBytes(dbcPath);
            fixed (byte* pCSArray = &nm[0], path = &pa[0])
            {
                ret = (FUNCRESULT)SDev_LoadLinDbFile(pCSArray, path);
            }
            return ret;

        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_UnloadLinDbFile(byte* chnName, byte* dbcPath);

        unsafe public FUNCRESULT unloadLdfFile()
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SDev_UnloadLinDbFile(pCSArray, null);
            }
            return ret;
        }



        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_ChangeLinSignalRawValue(byte* chnName, byte* frameName, byte* signalName, Int64 rawValue);

        unsafe public FUNCRESULT ChangeLinSignalRawValue(ref string frameName, ref string siganlName, Int64 rawValue)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0], csi = &si[0])
            {
                ret = (FUNCRESULT)SDev_ChangeLinSignalRawValue(pCSArray, cfr, csi, rawValue);
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_ChangeLinSignalPhyValue(byte* chnName, byte* frameName, byte* signalName, double phyNalue);

        unsafe public FUNCRESULT changeLinSignalPhyValue(ref string frameName, ref string siganlName, double phyNalue)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0], csi = &si[0])
            {
                ret = (FUNCRESULT)SDev_ChangeLinSignalPhyValue(pCSArray, cfr, csi, phyNalue);
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_LinMasterSendFrameId(byte* chnName, byte* frameName);

        unsafe public FUNCRESULT linMasterSendFrameId(ref string frameName)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0])
            {
                ret = (FUNCRESULT)SDev_LinMasterSendFrameId(pCSArray, cfr);
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_LinMasterSendFrame(byte* chnName, byte* frameName, byte autoCheckSum);

        unsafe public FUNCRESULT linMasterSendFrame(ref string frameName, byte autoCheckSum)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0])
            {
                ret = (FUNCRESULT)SDev_LinMasterSendFrame(pCSArray,cfr ,autoCheckSum);
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_LinSlaveSetFrame(byte* chnName, byte* frameName, byte autoCheckSum);

        unsafe public FUNCRESULT LinSlaveSetFrame(ref string frameName, byte autoCheckSum)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0])
            {
                ret = (FUNCRESULT)SDev_LinSlaveSetFrame(pCSArray, cfr, autoCheckSum);
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_GetLinSignalRawValue(byte* chnName, byte* frameName, byte* signalName, UInt64* rawValue);

        unsafe public FUNCRESULT getLinSignalRawValue(ref string frameName, ref string siganlName, ref UInt64 rawValue)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0], csi = &si[0])
            {
                fixed (UInt64* pi = &rawValue)
                {
                    ret = (FUNCRESULT)SDev_GetLinSignalRawValue(pCSArray, cfr, csi, pi);
                }

            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_GetLinSignalPhyValue(byte* chnName, byte* frameName, byte* signalName, double* phyValue);

        unsafe public FUNCRESULT getLinSignalPhyValue(ref string frameName, ref string siganlName, ref double phyValue)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0], csi = &si[0])
            {
                fixed (double* v = &phyValue)
                {
                    ret = (FUNCRESULT)SDev_GetLinSignalPhyValue(pCSArray, cfr, csi, v);
                }

            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_GetLinSignalPhyValueFromRaw(byte* chnName, byte* frameName, byte* signalName, byte* rawData, byte* rawDataLen, double* phyValue);

        unsafe public FUNCRESULT getLinSignalPhyValueFromRaw(ref string frameName, ref string siganlName, ref string rawData, ref double phyValue)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);
            byte[] ra = Encoding.UTF8.GetBytes(rawData);
            byte len = (byte)ra.Length;
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0], csi = &si[0], cra = &si[0])
            {
                fixed (double* v = &phyValue)
                {
                    ret = (FUNCRESULT)SDev_GetLinSignalPhyValueFromRaw(pCSArray, cfr, csi, cra, &len, v);
                }

            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_GetAllLinFrameNames(byte* chnName, byte* msgsName, int* number);

        unsafe public FUNCRESULT getAllLinFrameNames(ref string[] msgsName)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            int number = 1024;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pe = &doubleArr[0])
            {
                ret = (FUNCRESULT)SDev_GetAllLinFrameNames(pCSArray, pe, &number);
            }

            if (ret == FUNCRESULT.SUCCESS)
            {
                List<string> list = new List<string>();
                for (int i = 0; i < number; i++)
                {
                    list.Add(System.Text.Encoding.UTF8.GetString(doubleArr.Take(120).ToArray()));
                }

                msgsName = list.ToArray();
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_GetAllLinFrameNamesInEcu(byte* chnName, byte* ecuname, byte* msgsName, int* number, bool getOutputFrame);

        unsafe public FUNCRESULT getAllLinFrameNamesInEcu(ref string ecuName, ref string[] msgsName, bool getOutputFrame)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ecu = Encoding.UTF8.GetBytes(ecuName);
            int number = 1024;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pecu = &ecu[0], pe = &doubleArr[0])
            {
                ret = (FUNCRESULT)SDev_GetAllLinFrameNamesInEcu(pCSArray, pecu, pe, &number, getOutputFrame);
            }
            if (ret == FUNCRESULT.SUCCESS)
            {
                List<string> list = new List<string>();
                for (int i = 0; i < number; i++)
                {
                    list.Add(System.Text.Encoding.UTF8.GetString(doubleArr.Take(120).ToArray()));
                }
                msgsName = list.ToArray();
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int SDev_GetAllLinSignalNames(byte* chnName, byte* signalName, int* number);

        unsafe public FUNCRESULT getAllLinSignalNames(ref string[] signalNames)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            int number = 2048;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pe = &doubleArr[0])
            {
                ret = (FUNCRESULT)SDev_GetAllLinSignalNames(pCSArray, pe, &number);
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
        unsafe extern static int SDev_GetLinSignalsInFrame(byte* chnName, byte* frameName, byte* signalName, int* number);

        unsafe public FUNCRESULT getLinSignalsInFrame(ref string frameName, ref string[] signalNames)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fm = Encoding.UTF8.GetBytes(frameName);
            int number = 512;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pf = &fm[0], pe = &doubleArr[0])
            {
                ret = (FUNCRESULT)SDev_GetLinSignalsInFrame(pCSArray, pf, pe, &number);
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
