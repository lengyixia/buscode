using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Runtime.InteropServices;
using DebusBasic;

namespace DebusCan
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

    class DebusCAN : DebusChannel
    {
        public DebusCAN(ref string chnName, short buffer) : base(ref chnName, buffer)
        {

        }
        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SetCanBaudrate(byte* chnName, UInt64 baudrate);

        /**
        * \brief Set CAN arbit baudrate for the bus .
        * \paramit baudrate: CanBaudrate to be set.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT setCanBaudrate(CanBaudrate baudrate)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) SetCanBaudrate(pCSArray, (UInt64)baudrate);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SetCanfdOption(byte* chnName, byte fdEnable,byte brsEnable);

        /**
        * \brief Enable/Disable CAN FD for the channel.A CAN channel must enable CAN FD before sending CAN FD frame.
        * \paramit fdEnable: 1,enable,0:disable.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT setCanfdEnable(byte fdEnable)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) SetCanfdOption(pCSArray, fdEnable,0);
            }
            return ret;
        }

        unsafe public FUNCRESULT setCanfdOption(byte fdEnable, byte brsEnable)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)SetCanfdOption(pCSArray, fdEnable, brsEnable);
            }
            return ret;
        }
        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SetCanDataBaudrate(byte* chnName, UInt64 baudrate);

        /**
        * \brief Set CAN FD databit baudrate for the bus .
        * \paramit baudrate: CanBaudrate to be set.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT setCanDataBaudrate(UInt64 baudrate)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) SetCanDataBaudrate(pCSArray, baudrate);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SetCanWorkMode(byte* chnName, byte mode);

        /**
        * \brief: Set the operating mode of the CAN port .
        * \paramit mode: 0,normal mode(default),1:listen only mode.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT setCanWorkMode(byte mode)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) SetCanWorkMode(pCSArray, mode);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SetCanTxQueueType(byte* chnName, byte type);

        /**
        * \brief: Set the transceiver transmission type for the CAN port .
        * \paramit type: 0 turbo mode(default),1:fifo mode.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT setCanTxQueueType(byte type)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) SetCanTxQueueType(pCSArray, type);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  EnableCanResistor(byte* chnName, byte enable);

        /**
        * \brief: Enable/Disable the inline 120Ω terminal resistor for this channel.
        * \paramit enable: 0 disable,1:enable(default).
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT setCanResistorState(byte enable)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) EnableCanResistor(pCSArray, enable);
            }
            return ret;
        }
        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  GetCanSamplePointList(byte* chnName, UInt64 baudrate, SamplePoint* sampleList, ushort* listLen, byte isDataField);

        /**
        * \brief: Get current sample point list by baudrate.
        * \paramit baudrate: Baudrate to be check.
        * \paramit sampleList: A buffer to output the sample point list.
        * \paramit isDataFiled: Indicator if get the arbit paramit or datafield paramit(CAN FD).
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT getCanSamplePoint(UInt64 baudrate, ref SamplePoint[] sampleList, bool isDataFiled)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            SamplePoint[] mid = new SamplePoint[128];
            ushort len = (ushort)mid.Length;
            byte isdt = (byte)(isDataFiled ? 1 : 0);
            fixed (byte* pCSArray = &nm[0])
            {
                fixed(SamplePoint* s=&mid[0])
                {
                    ret = (FUNCRESULT) GetCanSamplePointList(pCSArray,baudrate,s,&len,isdt);
                }
            }
            if(ret== FUNCRESULT.SUCCESS)
            {
                sampleList = mid.Take(len).ToArray();
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SetCanSamplePoint(byte* chnName, SamplePoint* sample, byte option, byte isDataField);


        /**
        * \brief: Set user-defined sampling points for the CAN channel.
        * \paramit sample: The sample value to be set and used.
        * \paramit isDataFiled: Indicator if set the arbit paramit or datafield paramit(CAN FD).
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT setCanSamplePoint(ref SamplePoint sample,bool isDataField)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte isDt = (byte)(isDataField ? 1 : 0);
            fixed (byte* pCSArray = &nm[0])
            {
                fixed(SamplePoint* s=&sample)
                {
                    ret = (FUNCRESULT) SetCanSamplePoint(pCSArray, s, 1, isDt);

                }
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SendCanDataMsg(byte* chnName, UInt32 canid, byte* data, byte dataLen, byte option);


        /**
        * \brief Send a CAN msg to CAN bus.
        * \paramit canid: The can msg's ID.
        * \paramit data: The data which will be send.
        * \paramit option: Bit7=0：canstd;=1:CANFD,bit6=1:brs;=0:no brs.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT sendCanMsg(UInt32 canid, ref byte[] data, byte option)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte len = (byte)data.Length;
            fixed (byte* pCSArray = &nm[0])
            {
                if(len==0)
                    ret = (FUNCRESULT) SendCanDataMsg(pCSArray, canid, null, len, option);
                else
                {
                    fixed (byte* dt = &data[0])
                    {
                        ret = (FUNCRESULT) SendCanDataMsg(pCSArray, canid, dt, len, option);
                    }
                }
                
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  RecvCanMsg(byte* chnName, byte* flag, UInt32* id, byte* data, byte* datalen, UInt64* time,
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
        unsafe public FUNCRESULT recvCanMsg(ref byte flag, ref UInt32 canid, ref byte[] data, ref UInt64 time,
            ref short errcode, UInt32 waitTime)
        {
            FUNCRESULT ret;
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
                            ret = (FUNCRESULT) RecvCanMsg(pCSArray, fg, id, bf, &len, tm, ed, waitTime);
                        }
                    }
                }

            }
            if (ret == FUNCRESULT.SUCCESS)
            {
                data = rx.Take(len).ToArray();
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static  int  LoadCanDbFile(byte* chnName,byte* dbcPath);

        unsafe public FUNCRESULT loadDbcFile(ref string  dbcPath)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] pa = Encoding.UTF8.GetBytes(dbcPath);
            fixed (byte* pCSArray = &nm[0] , path = &pa[0])
            {
                 ret = (FUNCRESULT) LoadCanDbFile(pCSArray,path);
            }
            return ret;

        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  UnloadCanDbFile(byte* chnName, byte* dbcPath);

        unsafe public FUNCRESULT unloadDbcFile()
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) UnloadCanDbFile(pCSArray, null);
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  GetCanEcuListInDb(byte* chnName,byte* ecuName, UInt16 listLen);

        unsafe public FUNCRESULT getEculistInDb(ref string[] ecuName)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ecu = new byte[4096];
            fixed (byte* pCSArray = &nm[0],rx=&ecu[0])
            {
                ret = (FUNCRESULT) GetCanEcuListInDb(pCSArray, rx, 4096);
            }
            if (ret == FUNCRESULT.SUCCESS)
            {
                string str = System.Text.Encoding.UTF8.GetString(ecu);
                ecuName = str.Split(',');
            }
            return ret;
        }




        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  ChangeCanSignalRawValue(byte* chnName, byte* frameName, byte* signalName , Int64 rawValue);

        unsafe public FUNCRESULT ChangeCanSignalRawValue(ref string frameName,ref string siganlName,Int64 rawValue)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);
            fixed (byte* pCSArray = &nm[0],cfr=&fr[0],csi=&si[0])
            {
                ret = (FUNCRESULT) ChangeCanSignalRawValue(pCSArray, cfr, csi, rawValue);
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  ChangeCanSignalPhyValue(byte* chnName, byte* frameName, byte* signalName, double phyNalue);

        unsafe public FUNCRESULT changeCanSignalPhyValue(ref string frameName, ref string siganlName, double phyNalue)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0], csi = &si[0])
            {
                ret = (FUNCRESULT) ChangeCanSignalPhyValue(pCSArray, cfr, csi, phyNalue);
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SendCanFrame(byte* chnName, byte* frameName, byte option);

        unsafe public FUNCRESULT sendCanFrame(ref string frameName, byte option)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0])
            {
                ret = (FUNCRESULT) SendCanFrame(pCSArray, cfr, option);
            }
            return ret;
        }

        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  GetCanSignalRawValue(byte* chnName, byte* frameName, byte* signalName, Int64* rawValue);

        unsafe public FUNCRESULT getCanSignalRawValue(ref string frameName, ref string siganlName,  ref Int64 rawValue)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0], csi = &si[0])
            {
                fixed (Int64* pi = &rawValue)
                {
                    ret = (FUNCRESULT) GetCanSignalRawValue(pCSArray, cfr, csi, pi);
                }
                   
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  GetCanSignalPhyValue(byte* chnName, byte* frameName, byte* signalName, double* phyValue);

        unsafe public FUNCRESULT getCanSignalPhyValue(ref string frameName, ref string siganlName, ref double phyValue)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fr = Encoding.UTF8.GetBytes(frameName);
            byte[] si = Encoding.UTF8.GetBytes(siganlName);   
            fixed (byte* pCSArray = &nm[0], cfr = &fr[0], csi = &si[0])
            {
                fixed (double* v = &phyValue)
                {
                    ret = (FUNCRESULT) GetCanSignalPhyValue(pCSArray, cfr, csi,v);
                }
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  GetCanSignalPhyValueFromRaw(byte* chnName, byte* frameName, byte* signalName, byte* rawData,byte* rawDataLen,double* phyValue);

        unsafe public FUNCRESULT getCanSignalPhyValueFromRaw(ref string frameName, ref string siganlName,  ref string rawData, ref double phyValue)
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
                    ret = (FUNCRESULT) GetCanSignalPhyValueFromRaw(pCSArray, cfr, csi,cra,&len,v);
                }

            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  GetAllCanFrameNames(byte* chnName, byte* msgsName, int* number);

        unsafe public FUNCRESULT getAllCanFrameNames(ref string[] msgsName)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            int number = 1024;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pe = &doubleArr[0])
            {
                ret = (FUNCRESULT) GetAllCanFrameNames(pCSArray, pe, &number);
            }

            if (ret == FUNCRESULT.SUCCESS)
            {
                List<string> list = new List<string>();
                list.Add(System.Text.Encoding.UTF8.GetString(doubleArr.Take(number*120).ToArray()));   
                msgsName = list.ToArray();
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  GetAllCanFrameNamesInEcu(byte* chnName, byte* ecuname, byte* msgsName, int* number, bool getOutputFrame);

        unsafe public FUNCRESULT getAllCanFrameNamesInEcu(ref string ecuName, ref string[] msgsName, bool getOutputFrame)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] ecu = Encoding.UTF8.GetBytes(ecuName);
            int number = 1024;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pecu = &ecu[0], pe = &doubleArr[0])
            {
                ret = (FUNCRESULT) GetAllCanFrameNamesInEcu(pCSArray, pecu, pe, &number, getOutputFrame);
            }
            if (ret == FUNCRESULT.SUCCESS)
            {
                List<string> list = new List<string>();
                list.Add(System.Text.Encoding.UTF8.GetString(doubleArr.Take(number*120).ToArray()));
                msgsName = list.ToArray();
            }
            return ret;
        }


        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  GetAllCanSignalNames(byte* chnName, byte* signalName, int* number);

        unsafe public FUNCRESULT getAllCanSignalNames(ref string[] signalNames)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            int number = 2048;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pe = &doubleArr[0])
            {
                ret = (FUNCRESULT) GetAllCanSignalNames(pCSArray, pe, &number);
            }

            if (ret == FUNCRESULT.SUCCESS)
            {
                List<string> list = new List<string>();
                list.Add(System.Text.Encoding.UTF8.GetString(doubleArr.Take(number*120).ToArray()));
                signalNames = list.ToArray();
            }
            return ret;
        }



        [DllImport("SDeviceLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  GetCanSignalsInFrame(byte* chnName, byte* frameName, byte* signalName, int* number);

        unsafe public FUNCRESULT getCanSignalsInFrame(ref string frameName, ref string[] signalNames)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            byte[] fm = Encoding.UTF8.GetBytes(frameName);
            int number = 512;
            byte[] doubleArr = new byte[number * 120];
            fixed (byte* pCSArray = &nm[0], pf = &fm[0], pe = &doubleArr[0])
            {
                ret = (FUNCRESULT) GetCanSignalsInFrame(pCSArray, pf, pe, &number);
            }

            if (ret == FUNCRESULT.SUCCESS)
            {
                List<string> list = new List<string>();
                list.Add(System.Text.Encoding.UTF8.GetString(doubleArr.Take(number*120).ToArray()));
                signalNames = list.ToArray();
            }
            return ret;
        }


    }
}
