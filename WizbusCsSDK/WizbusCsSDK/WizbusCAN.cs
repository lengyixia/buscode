using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Runtime.InteropServices;
using WizbusBasic;

namespace WizbusCan
{
    enum CanBaudrate : UInt64
    {
        //Baudrate used for arbit and databit can used
        BAUDRATE_100K = 100000,   //100k
        BAUDRATE_125K = 125000,   //125k
        BAUDRATE_160K = 160000,   //160k
        BAUDRATE_200K = 200000,   //200k
        BAUDRATE_250K = 250000,   //250k
        BAUDRATE_400K = 400000,   //400k
        BAUDRATE_500K = 500000,   //500k
        BAUDRATE_800K = 800000,   //800k
        BAUDRATE_1000K = 1000000,   //1M

        //Baudrate only used for canfd dtatabit
        BAUDRATE_1250K = 1250000,   //1.25M
        BAUDRATE_1600K = 1600000,   //1.6M
        BAUDRATE_2000K = 2000000,   //2.0M
        BAUDRATE_2500K = 2500000,   //2.5M
        BAUDRATE_4000K = 4000000,   //4.0M
        BAUDRATE_5000K = 5000000,   //5.0M
    };

    class WizbusCAN : WizbusChannel
    {
        public WizbusCAN(ref string chnName, short buffer) : base(ref chnName, buffer)
        {

        }
        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetCanBaudrate(byte* chnName, UInt64 baudrate);

        /**
        * \brief Set CAN arbit baudrate for the bus .
        * \paramit baudrate: CanBaudrate to be set.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT setCanBaudrate(CanBaudrate baudrate)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetCanBaudrate(pCSArray, (UInt64)baudrate);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetCanfdOption(byte* chnName, byte fdEnable,byte brsEnable);

        /**
        * \brief Enable/Disable CAN FD for the channel.A CAN channel must enable CAN FD before sending CAN FD frame.
        * \paramit fdEnable: 1,enable,0:disable.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT setCanfdEnable(byte fdEnable)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetCanfdOption(pCSArray, fdEnable,0);
            }
            return ret;
        }
        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetCanDataBaudrate(byte* chnName, UInt64 baudrate);

        /**
        * \brief Set CAN FD databit baudrate for the bus .
        * \paramit baudrate: CanBaudrate to be set.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT setCanDataBaudrate(UInt64 baudrate)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetCanDataBaudrate(pCSArray, baudrate);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetCanWorkMode(byte* chnName, byte mode);

        /**
        * \brief: Set the operating mode of the CAN port .
        * \paramit mode: 0,normal mode(default),1:listen only mode.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT setCanWorkMode(byte mode)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetCanWorkMode(pCSArray, mode);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetCanTxQueueType(byte* chnName, byte type);

        /**
        * \brief: Set the transceiver transmission type for the CAN port .
        * \paramit type: 0 turbo mode(default),1:fifo mode.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT setCanTxQueueType(byte type)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbSetCanTxQueueType(pCSArray, type);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbEnableCanResistor(byte* chnName, byte enable);

        /**
        * \brief: Enable/Disable the inline 120Ω terminal resistor for this channel.
        * \paramit enable: 0 disable,1:enable(default).
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT setCanResistorState(byte enable)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbEnableCanResistor(pCSArray, enable);
            }
            return ret;
        }
        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetCanSamplePointList(byte* chnName, UInt64 baudrate, SamplePoint* sampleList, ushort* listLen, byte isDataField);

        /**
        * \brief: Get current sample point list by baudrate.
        * \paramit baudrate: Baudrate to be check.
        * \paramit sampleList: A buffer to output the sample point list.
        * \paramit isDataFiled: Indicator if get the arbit paramit or datafield paramit(CAN FD).
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT getCanSamplePoint(UInt64 baudrate, ref SamplePoint[] sampleList, bool isDataFiled)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            SamplePoint[] mid = new SamplePoint[128];
            ushort len = (ushort)mid.Length;
            byte isdt = (byte)(isDataFiled ? 1 : 0);
            fixed (byte* pCSArray = &nm[0])
            {
                fixed(SamplePoint* s=&mid[0])
                {
                    ret = (CANRESULT)wbGetCanSamplePointList(pCSArray,baudrate,s,&len,isdt);
                }
            }
            if(ret== CANRESULT.SUCCESS)
            {
                sampleList = mid.Take(len).ToArray();
            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSetCanSamplePoint(byte* chnName, SamplePoint* sample, byte option, byte isDataField);


        /**
        * \brief: Set user-defined sampling points for the CAN channel.
        * \paramit sample: The sample value to be set and used.
        * \paramit isDataFiled: Indicator if set the arbit paramit or datafield paramit(CAN FD).
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT setCanSamplePoint(ref SamplePoint sample,bool isDataField)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte isDt = (byte)(isDataField ? 1 : 0);
            fixed (byte* pCSArray = &nm[0])
            {
                fixed(SamplePoint* s=&sample)
                {
                    ret = (CANRESULT)wbSetCanSamplePoint(pCSArray, s, 1, isDt);

                }
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSendCanDataMsg(byte* chnName, UInt32 canid, byte* data, byte dataLen, byte option);


        /**
        * \brief Send a CAN msg to CAN bus.
        * \paramit canid: The can msg's ID.
        * \paramit data: The data which will be send.
        * \paramit option: Bit7=0：canstd;=1:CANFD,bit6=1:brs;=0:no brs.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT sendCanMsg(UInt32 canid, ref byte[] data, byte option)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte len = (byte)data.Length;
            fixed (byte* pCSArray = &nm[0])
            {
                if(len==0)
                    ret = (CANRESULT)wbSendCanDataMsg(pCSArray, canid, null, len, option);
                else
                {
                    fixed (byte* dt = &data[0])
                    {
                        ret = (CANRESULT)wbSendCanDataMsg(pCSArray, canid, dt, len, option);
                    }
                }
                
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbRecvCanMsg(byte* chnName, byte* flag, UInt32* id, byte* data, byte* datalen, UInt64* time,
            short* errorcode, UInt32 maxWaitTime);

        /**
        * \brief Read a msg from the buffer.
        * \paramit flag: output:bit7：canfd indicator，bit6: brs indicator,bit0：tx/rx indicator.
        * \paramit canid: output msg's ID.
        * \paramit data: output:the msg's data.
        * \paramit time: output:the msg's time,which can be analysised by type TSP.
        * \paramit errcode: output:error state for this msg,0:no error.
        * \paramit waitTime: input:max read time before one msg recieved.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public CANRESULT recvCanMsg(ref byte flag, ref UInt32 canid, ref byte[] data, ref UInt64 time,
            ref short errcode, UInt32 waitTime)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);

            byte len = 255;
            byte[] rx = new byte[len];

            fixed (byte* pCSArray = &nm[0], fg = &flag, bf = &rx[0])
            {
                fixed (UInt32* id = &canid)
                {
                    fixed (UInt64* tm = &time)
                    {
                        fixed (short* ed = &errcode)
                        {
                            ret = (CANRESULT)wbRecvCanMsg(pCSArray, fg, id, bf, &len, tm, ed, waitTime);
                        }
                    }
                }

            }
            if (ret == CANRESULT.SUCCESS)
            {
                data = rx.Take(len).ToArray();
            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static  int wbLoadDbcFile(byte* chnName,byte* dbcPath);

        unsafe public CANRESULT loadDbcFile(ref string  dbcPath)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] pa = Encoding.UTF8.GetBytes(dbcPath);
            fixed (byte* pCSArray = &nm[0] , path = &pa[0])
            {
                 ret = (CANRESULT)wbLoadDbcFile(pCSArray,path);
            }
            return ret;

        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbUnloadDbcFile(byte* chnName, byte* dbcPath);

        unsafe public CANRESULT unloadDbcFile()
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (CANRESULT)wbUnloadDbcFile(pCSArray, null);
            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetDbcEcuList(byte* chnName,byte* ecuName, UInt16 listLen);

        unsafe public CANRESULT getDbcEculist(ref string[] ecuName)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ecu = new byte[4096];
            fixed (byte* pCSArray = &nm[0],rx=&ecu[0])
            {
                ret = (CANRESULT)wbGetDbcEcuList(pCSArray, rx, 4096);
            }
            if (ret == CANRESULT.SUCCESS)
            {
                string str = System.Text.Encoding.UTF8.GetString(ecu);
                ecuName = str.Split(',');
            }
            return ret;
        }




        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbChangeCanSignalRawValue(byte* chnName, byte* frameName, byte* signalName , Int64 rawValue);

        unsafe public CANRESULT ChangeCanSignalRawValue(ref string frameName,ref string siganlName,Int64 rawValue)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);
            fixed (byte* pCSArray = &nm[0],cfr=&fr[0],csi=&si[0])
            {
                ret = (CANRESULT)wbChangeCanSignalRawValue(pCSArray, cfr, csi, rawValue);
            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbChangeCanSignalPhyValue(byte* chnName, byte* frameName, byte* signalName, double phyNalue);

        unsafe public CANRESULT changeCanSignalPhyValue(ref string frameName, ref string siganlName, double phyNalue)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0], csi = &si[0])
            {
                ret = (CANRESULT)wbChangeCanSignalPhyValue(pCSArray, cfr, csi, phyNalue);
            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbSendCanFrame(byte* chnName, byte* frameName, byte option);

        unsafe public CANRESULT sendCanFrame(ref string frameName, byte option)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0])
            {
                ret = (CANRESULT)wbSendCanFrame(pCSArray, cfr, option);
            }
            return ret;
        }

        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetCanSignalRawValue(byte* chnName, byte* frameName, byte* signalName, Int64* rawValue);

        unsafe public CANRESULT getCanSignalRawValue(ref string frameName, ref string siganlName,  ref Int64 rawValue)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0], csi = &si[0])
            {
                fixed (Int64* pi = &rawValue)
                {
                    ret = (CANRESULT)wbGetCanSignalRawValue(pCSArray, cfr, csi, pi);
                }
                   
            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetCanSignalPhyValue(byte* chnName, byte* frameName, byte* signalName, double* phyValue);

        unsafe public CANRESULT getCanSignalPhyValue(ref string frameName, ref string siganlName, ref double phyValue)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);   
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0], csi = &si[0])
            {
                fixed (double* v = &phyValue)
                {
                    ret = (CANRESULT)wbGetCanSignalPhyValue(pCSArray, cfr, csi,v);
                }
            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetCanSignalPhyValueFromRaw(byte* chnName, byte* frameName, byte* signalName, byte* rawData,byte* rawDataLen,double* phyValue);

        unsafe public CANRESULT getCanSignalPhyValueFromRaw(ref string frameName, ref string siganlName,  ref string rawData, ref double phyValue)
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
                    ret = (CANRESULT)wbGetCanSignalPhyValueFromRaw(pCSArray, cfr, csi,cra,&len,v);
                }

            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetAllCanFrameNames(byte* chnName, byte* msgsName, int* number);

        unsafe public CANRESULT getAllCanFrameNames(ref string[] msgsName)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            int number = 1024;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pe = &doubleArr[0])
            {
                ret = (CANRESULT)wbGetAllCanFrameNames(pCSArray, pe, &number);
            }

            if (ret == CANRESULT.SUCCESS)
            {
                List<string> list = new List<string>();
                list.Add(System.Text.Encoding.UTF8.GetString(doubleArr.Take(number*120).ToArray()));   
                msgsName = list.ToArray();
            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetAllCanFrameNamesInEcu(byte* chnName, byte* ecuname, byte* msgsName, int* number, bool getOutputFrame);

        unsafe public CANRESULT getAllCanFrameNamesInEcu(ref string ecuName, ref string[] msgsName, bool getOutputFrame)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ecu = Encoding.UTF8.GetBytes(ecuName);
            int number = 1024;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pecu = &ecu[0], pe = &doubleArr[0])
            {
                ret = (CANRESULT)wbGetAllCanFrameNamesInEcu(pCSArray, pecu, pe, &number, getOutputFrame);
            }
            if (ret == CANRESULT.SUCCESS)
            {
                List<string> list = new List<string>();
                list.Add(System.Text.Encoding.UTF8.GetString(doubleArr.Take(number*120).ToArray()));
                msgsName = list.ToArray();
            }
            return ret;
        }


        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetAllCanSignalNames(byte* chnName, byte* signalName, int* number);

        unsafe public CANRESULT getAllCanSignalNames(ref string[] signalNames)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            int number = 2048;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pe = &doubleArr[0])
            {
                ret = (CANRESULT)wbGetAllCanSignalNames(pCSArray, pe, &number);
            }

            if (ret == CANRESULT.SUCCESS)
            {
                List<string> list = new List<string>();
                list.Add(System.Text.Encoding.UTF8.GetString(doubleArr.Take(number*120).ToArray()));
                signalNames = list.ToArray();
            }
            return ret;
        }



        [DllImport("wizbus_lib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int wbGetCanSignalsInFrame(byte* chnName, byte* frameName, byte* signalName, int* number);

        unsafe public CANRESULT getCanSignalsInFrame(ref string frameName, ref string[] signalNames)
        {
            CANRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fm = Encoding.UTF8.GetBytes(frameName);
            int number = 512;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pf = &fm[0], pe = &doubleArr[0])
            {
                ret = (CANRESULT)wbGetCanSignalsInFrame(pCSArray, pf, pe, &number);
            }

            if (ret == CANRESULT.SUCCESS)
            {
                List<string> list = new List<string>();
                list.Add(System.Text.Encoding.UTF8.GetString(doubleArr.Take(number*120).ToArray()));
                signalNames = list.ToArray();
            }
            return ret;
        }


    }
}
