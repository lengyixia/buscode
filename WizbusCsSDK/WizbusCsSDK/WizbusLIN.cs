using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using WizbusBasic;
using System.Runtime.InteropServices;

namespace WizbusLin
{
    enum LinVersion
    {
        Version1_3 = 0,
        Version2_0 = 1
    };
    class WizbusLIN: WizbusChannel
    {
        private bool autoCalcChecksum = true;
        public WizbusLIN(ref string chnName, short buffer):base(ref chnName, buffer)
        {

        }

        public void setAutoCalcChecksum(bool v)
        {
            autoCalcChecksum = v;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetLinBaudrate(byte* chnName,short baudrate);
        /**
        * \brief Set LIN baudrate used for the line .
        * \paramit baudrate: Baudrate to be set,which must be in range(1K,20K),the default baudrate is 19200.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT setLinBaudrate(short baudrate)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetLinBaudrate(pCSArray, baudrate);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetLinVersion(byte* chnName, byte version);

        /**
        * \brief Set LIN version to be used for the line .
        * \paramit version: 0,LIN1.3;1,LIN2.0(default)
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT setLinVersion(LinVersion version)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetLinVersion(pCSArray, (byte)version);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbLinMasterSendHeadWithData(byte* chnName, byte id,byte* data,byte len,byte autoChecksum);

        /**
        * \brief Send one LIN frame(when data is not empty)or LIN head(when data is empty) to the line .In this case,the Wizbus works in master mode.
        * \paramit linId: frame's ID to be send.
        * \paramit data: data to be send,which can be empty.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT linMasterSendData(byte linId, ref byte[] data)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte len = (byte)data.Length;
            byte option = (byte)(autoCalcChecksum?1:0);
            fixed (byte* pCSArray = &nm[0])
            {
                if(len>0)
                {
                    fixed (byte* dt = &data[0])
                    {
                        ret = (CANRESULT)wbLinMasterSendHeadWithData(pCSArray, linId, dt, len, option);
                    }
                }
                else
                    ret = (CANRESULT)wbLinMasterSendHeadWithData(pCSArray, linId, null, len, option);

            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetLinSlaveData(byte* chnName, byte id, byte* data, byte len, byte autoChecksum,byte saveFlag);

        /**
        * \brief Set one LIN frame data for send when master send the head .In this case,the Wizbus works in slave mode.
        * \paramit linId: frame's ID to be matched.
        * \paramit data: data to be send,which must not be empty.
        * \paramit saveFlag: Indicator whether the data can be saved in Wizbus.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT setLinSlaveData(byte linId,ref byte[] data, bool saveFlag)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte len = (byte)data.Length;
            byte option = (byte)(autoCalcChecksum ? 1 : 0);
            byte fg = (byte)(saveFlag ? 1 : 0);
            fixed (byte* pCSArray = &nm[0])
            {
                if(len==0)
                    ret = (CANRESULT)wbSetLinSlaveData(pCSArray, linId, null, len, option, fg);
                else
                {
                    fixed (byte* dt = &data[0])
                    {
                        ret = (CANRESULT)wbSetLinSlaveData(pCSArray, linId, dt, len, option, fg);
                    }
                }

            }
            return ret;
        }
        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbEnableLinSlaveData(byte* chnName, byte id, byte enable, byte saveFlag);

        /**
        * \brief Enable/Disable one response frame in Wizbus.
        * \paramit linId: frame's ID to be matched.
        * \paramit enable: 0:disable,1:enable.
        * \paramit saveFlag: Indicator whether the data can be saved in Wizbus.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT EnableSlaveData(byte linId, bool enable,bool saveFlag)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte en = (byte)(enable ? 1 : 0);
            byte fg = (byte)(saveFlag ? 1 : 0);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbEnableLinSlaveData(pCSArray, linId, en, fg);                
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbClearLinSlaveData(byte* chnName, byte id, byte saveFlag);

        /**
        * \brief Clear the response data by id in Wizbus.
        * \paramit linId: if linId  in [0x00,0x3f] clear one msg,if id =0xff,clear all msg.
        * \paramit saveFlag: Indicator whether the data can be saved in Wizbus.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT clearSlaveData(byte linId, bool saveFlag)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte fg = (byte)(saveFlag ? 1 : 0);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbClearLinSlaveData(pCSArray, linId, fg);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetSlaveIds(byte* chnName, byte* id,byte* idNum, byte saveFlag);

        /**
        * \brief Get all Ids configured in the Wizbus.
        * \paramit ids: A buffer to output the Ids.
        * \paramit saveFlag: Indicator whether the data can be saved in Wizbus.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT getSlaveIds(ref byte[] ids, bool saveFlag)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte fg = (byte)(saveFlag ? 1 : 0);
            byte[] midIds = new byte[16];
            byte length = (byte)midIds.Length;
            fixed (byte* pCSArray = &nm[0],id= &midIds[0])
            {
                ret = (CANRESULT)wbGetSlaveIds(pCSArray, id,&length, fg);
            }

            if (ret == CANRESULT.SUCCESS)
            {
                ids = midIds.Take(length).ToArray();
            }
            return ret;
        }
        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbRecvLinMsg(byte* chnName, byte* flag,byte* id, byte* data,byte* dataLen,byte* checksum, UInt64* time,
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
        unsafe public CANRESULT recvLinMsg(ref byte flag, ref byte linid, ref byte[] data, ref byte checkSum,ref UInt64 time,
           ref short errcode, UInt32 waitTime)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);

            byte[] rxData = new byte[8];
            byte len = (byte)rxData.Length;

            fixed (byte* pCSArray = &nm[0], fg = &flag, id=&linid,dt = &rxData[0],ck=&checkSum)
            {
                fixed (UInt64* tm = &time)
                {
                   fixed (short* err = &errcode)
                   {
                       ret = (CANRESULT)wbRecvLinMsg(pCSArray, fg, id, dt, &len,ck ,tm, err, waitTime);
                   }
                }    

            }
            if (ret == CANRESULT.SUCCESS)
            {
                data = rxData.Take(len).ToArray();
            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbLoadLdfFile(byte* chnName, byte* dbcPath);

        unsafe public CANRESULT loadLdfFile(ref string dbcPath)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] pa = Encoding.UTF8.GetBytes(dbcPath);
            fixed (byte* pCSArray = &nm[0], path = &pa[0])
            {
                ret = (CANRESULT)wbLoadLdfFile(pCSArray, path);
            }
            return ret;

        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbUnLoadLdfFile(byte* chnName, byte* dbcPath);

        unsafe public CANRESULT unloadLdfFile()
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbUnLoadLdfFile(pCSArray, null);
            }
            return ret;
        }



        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbChangeLinSignalRawValue(byte* chnName, byte* frameName, byte* signalName, Int64 rawValue);

        unsafe public CANRESULT ChangeLinSignalRawValue(ref string frameName, ref string siganlName, Int64 rawValue)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0], csi = &si[0])
            {
                ret = (CANRESULT)wbChangeLinSignalRawValue(pCSArray, cfr, csi, rawValue);
            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbChangeLinSignalPhyValue(byte* chnName, byte* frameName, byte* signalName, double phyNalue);

        unsafe public CANRESULT changeLinSignalPhyValue(ref string frameName, ref string siganlName, double phyNalue)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0], csi = &si[0])
            {
                ret = (CANRESULT)wbChangeLinSignalPhyValue(pCSArray, cfr, csi, phyNalue);
            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbLinMasterSendFrameId(byte* chnName, byte* frameName);

        unsafe public CANRESULT linMasterSendFrameId(ref string frameName)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0])
            {
                ret = (CANRESULT)wbLinMasterSendFrameId(pCSArray, cfr);
            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbLinMasterSendFrame(byte* chnName, byte* frameName, byte autoCheckSum);

        unsafe public CANRESULT linMasterSendFrame(ref string frameName, byte autoCheckSum)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0])
            {
                ret = (CANRESULT)wbLinMasterSendFrame(pCSArray,cfr ,autoCheckSum);
            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbLinSlaveSetFrame(byte* chnName, byte* frameName, byte autoCheckSum);

        unsafe public CANRESULT wbLinSlaveSetFrame(ref string frameName, byte autoCheckSum)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0])
            {
                ret = (CANRESULT)wbLinMasterSendFrame(pCSArray, cfr, autoCheckSum);
            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetLinSignalRawValue(byte* chnName, byte* frameName, byte* signalName, UInt64* rawValue);

        unsafe public CANRESULT getLinSignalRawValue(ref string frameName, ref string siganlName, ref UInt64 rawValue)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0], csi = &si[0])
            {
                fixed (UInt64* pi = &rawValue)
                {
                    ret = (CANRESULT)wbGetLinSignalRawValue(pCSArray, cfr, csi, pi);
                }

            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetLinSignalPhyValue(byte* chnName, byte* frameName, byte* signalName, double* phyValue);

        unsafe public CANRESULT getLinSignalPhyValue(ref string frameName, ref string siganlName, ref double phyValue)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0], csi = &si[0])
            {
                fixed (double* v = &phyValue)
                {
                    ret = (CANRESULT)wbGetLinSignalPhyValue(pCSArray, cfr, csi, v);
                }

            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetLinSignalPhyValueFromRaw(byte* chnName, byte* frameName, byte* signalName, byte* rawData, byte* rawDataLen, double* phyValue);

        unsafe public CANRESULT getCanSignalPhyValueFromRaw(ref string frameName, ref string siganlName, ref string rawData, ref double phyValue)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);
            byte[] ra = Encoding.UTF8.GetBytes(rawData);
            byte len = (byte)ra.Length;
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0], csi = &si[0], cra = &si[0])
            {
                fixed (double* v = &phyValue)
                {
                    ret = (CANRESULT)wbGetLinSignalPhyValueFromRaw(pCSArray, cfr, csi, cra, &len, v);
                }

            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetAllLinFrameNames(byte* chnName, byte* msgsName, int* number);

        unsafe public CANRESULT getAllLinFrameNames(ref string[] msgsName)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            int number = 1024;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pe = &doubleArr[0])
            {
                ret = (CANRESULT)wbGetAllLinFrameNames(pCSArray, pe, &number);
            }

            if (ret == CANRESULT.SUCCESS)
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


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetAllLinFrameNamesInEcu(byte* chnName, byte* ecuname, byte* msgsName, int* number, bool getOutputFrame);

        unsafe public CANRESULT wgetAllLinFrameNamesInEcu(ref string ecuName, ref string[] msgsName, bool getOutputFrame)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ecu = Encoding.UTF8.GetBytes(ecuName);
            int number = 1024;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pecu = &ecu[0], pe = &doubleArr[0])
            {
                ret = (CANRESULT)wbGetAllLinFrameNamesInEcu(pCSArray, pecu, pe, &number, getOutputFrame);
            }
            if (ret == CANRESULT.SUCCESS)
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


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetAllLinSignalNames(byte* chnName, byte* signalName, int* number);

        unsafe public CANRESULT getAllLinSignalNames(ref string[] signalNames)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            int number = 2048;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pe = &doubleArr[0])
            {
                ret = (CANRESULT)wbGetAllLinSignalNames(pCSArray, pe, &number);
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
        unsafe extern static int wbGetLinSignalsInFrame(byte* chnName, byte* frameName, byte* signalName, int* number);

        unsafe public CANRESULT getLinSignalsInFrame(ref string frameName, ref string[] signalNames)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fm = Encoding.UTF8.GetBytes(frameName);
            int number = 512;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pf = &fm[0], pe = &doubleArr[0])
            {
                ret = (CANRESULT)wbGetLinSignalsInFrame(pCSArray, pf, pe, &number);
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
