/*@author:
 *This file contains interfaces for CAN data transmission and CAN bus settings.
 */
using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;
using System.Xml.Linq;

namespace DebusBasic
{
    using CANID = UInt32;
    enum BusType : byte
    {
        BusCAN = 0,
        BusLIN = 1,
        BusFLEXRAY = 2,
        BusETHERNET = 3,
        BusOTHER = 0xff
    }

    [StructLayout(LayoutKind.Explicit)]
    struct LINID
    {
        [FieldOffset(0)]
        public byte linId;
        [FieldOffset(1)]
        public byte reserved1;
        [FieldOffset(2)]
        public short reserved2;
    }

    [StructLayout(LayoutKind.Explicit)]
    struct MsgID
    {
        [FieldOffset(0)]
        public CANID canId;
        [FieldOffset(0)]
        public LINID linId;
        [FieldOffset(0)]
        public UInt32 msgId;
    }

    [StructLayout(LayoutKind.Sequential)]
    struct TimeStamp
    {
        public UInt32 utcTime;
        public ushort ms;
        public ushort us;
    }

    [StructLayout(LayoutKind.Explicit)]
    struct TSP
    {
        [FieldOffset(0)]
        public TimeStamp timeStamp;
        [FieldOffset(0)]
        public UInt64 time;
    }

    [StructLayout(LayoutKind.Sequential)]
    struct CanMsgOption
    {
        public byte option;    //bit7=0：canstd;=1:CANFD,bit6=1:brs;=0:no brs
        public byte frameType;//keep 0，not used
    }

    [StructLayout(LayoutKind.Sequential)]
    struct LinMsgOption
    {
        public byte option; //bit0: 1:auto cal checksum
        public byte reserved;
    }

    [StructLayout(LayoutKind.Explicit)]
    struct MsgOption
    {
        [FieldOffset(0)]
        public CanMsgOption canMsgOption;
        [FieldOffset(0)]
        public LinMsgOption linMsgOption;
    }

    [StructLayout(LayoutKind.Sequential)]
    struct ErrorCode
    {
        public byte module;
        public byte code;
    }
    [StructLayout(LayoutKind.Explicit)]

    struct tagErrorCode
    {
        [FieldOffset(0)]
        public ErrorCode code;
        [FieldOffset(0)]
        public short codeRaw;
    }



    [StructLayout(LayoutKind.Sequential)]
     struct RxMsg
    {
        public MsgID msgId;
        public ushort dataLen;
        [MarshalAs(UnmanagedType.ByValArray, SizeConst = 256)]
        public byte[] data;
        public ErrorCode errCode;
        public TSP timeStamp;
        public MsgOption msgOption;
        public byte isTx;
        [MarshalAs(UnmanagedType.ByValArray, SizeConst = 20)]
        public byte[] chnName;
        [MarshalAs(UnmanagedType.ByValArray, SizeConst = 120)]
        public byte[] frameName;
        public BusType protocol;
    }

    [StructLayout(LayoutKind.Sequential)]
    unsafe struct TxMsg
    {
        public MsgID msgId;
        public ushort dataLen;
        public byte* data;
        public MsgOption msgOption;
    }

    [StructLayout(LayoutKind.Sequential)]
    struct SamplePoint
    {
        public UInt64 baudrate;
        public float sample;
        public byte  pro_seg;
        public byte phase_seg1;
        public byte phase_seg2;
        public byte preDivider;
        public byte rJumpwidth;
    }
    enum DirectFilter : byte
    {
        Both=0,
        OnlyTx,
        OnlyRx
    }

    enum IdFilterType:byte
    {
        NoIdFilter=0,
        IdSegment,
        IdMask,
        IdList
    }

    enum IdFilterMode:byte
    {
        white=0,
        black
    }

    enum ProtocolFilter:byte
    {
        CanAndCanfd,
        OnlyCan,
        OnlyCanfd
    }

    [StructLayout(LayoutKind.Sequential)]
    unsafe struct MsgFilter
    {
        public DirectFilter direction;//0:both,1:only tx,2:only recv
        public IdFilterType filterType;//0:no id filter,1:filter by id range,2:filter by id mask,3:filter by id list
        public IdFilterMode filterMode;//0:while ,1:black
        public ProtocolFilter protocol; //0:both can and canfd,1:can,2:canfd
        public MsgID* msgIdList; //at least 2 elements
        UInt32 msgIdLen; //element number
        [MarshalAs(UnmanagedType.ByValArray, SizeConst = 4)]
        public UInt32[] reserved; //reserved,not used
    }

    enum FUNCRESULT
    {
        SUCCESS = 0,
        NO_PORT_FOUND = -1,
        PORT_NOT_OPEN = -2,
        NO_DEVICE_FOUND = -3,
        IENGINE_CONNECT_FAIL = -4,
        NO_MESSAGE_RECIEVED = -5,
        DEVICE_NOT_SUPORT = -6,

        ERR_OPERATE_NOT_MATCH_PROTOCOL = -100,
        ERR_FUNCTION_WRONG_PARAMIT = -101,
        ERR_NO_ENOUGH_SPACE = -102,
        ERR_NO_ENOUGH_MEMORY = -103,
        ERR_DEVICE_RESPONSE_TIMEOUT = -104,
        ERR_DEVICE_EXEC_COMMAND_FAIL = -105,
        ERR_DEVICE_RESPONSE_INVALID = -106,

        ERR_TOO_MANY_FR_MSG =       -110,
        NAME_NOT_FOUND_IN_FIBEX     =        -120  ,           //在FIBEX数据库中没找帧/信号名
        LOAD_DLL_ERROR              =        -121,             //加载DLL动态库错误
        GET_DLL_FUNC_ERROR          =        -122,             //查找DLL中函数错误
        OPEN_FIBEX_FILE_FAIL        =        -123,             //打开FIBEX数据库失败
        FIBEX_NOT_LOADED            =        -124,             //未加载FIBEX数据库
        WRITE_FILE_FAIL             =        -125,             //写入文件错误
        FIBEX_PARSE_FAIL            =        -126,             //FIBEX文件解析失败
        VALUE_OVER_RANGE            =        -127,             //值超出范围
        FIBEX_ALREADY_LOADED        =        -128,             //端口已经加载数据库
    }

    enum ProtocolType
    {
        CAN,
        LIN,
        FLEXRAY,
        ETHERNET
    }


    class DebusGlobal
    {
        public DebusGlobal() { }

        public static bool startSDevManagerAsSevice = true;


        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        /**
        * Initialize the library, which must be called before starting to use the library function, otherwise the programe will report an error.
        * \paramit none.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe extern static int DebusLibInitExt(byte* iEgninePath, bool asService);
        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        /**
        * Initialize the library, which must be called before starting to use the library function, otherwise the programe will report an error.
        * \paramit none.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe extern static int getDebusDllPath(byte* dllPath, ushort len);
        unsafe public static FUNCRESULT LibInit()
        {
            byte[] dllpath = new byte[512];
            fixed (byte* pCSArray = &dllpath[0])
            {
                getDebusDllPath(pCSArray, 512);
            }
            string dllpathstr = System.Text.Encoding.UTF8.GetString(dllpath).Trim('\0');

            string iEnginePath = dllpathstr + "\\..\\..\\iEngine_Pro\\iEngine_Pro.exe";
            FUNCRESULT ret;
            byte[] bytes = Encoding.UTF8.GetBytes(iEnginePath);
            fixed (byte* pCSArray = &bytes[0])
            {
                ret = (FUNCRESULT)DebusLibInitExt(pCSArray, startSDevManagerAsSevice);
            }
            return ret;
        }
        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]

        /**
        * Exit the library, which will release the resource used,call this function before the programme closed.
        * \paramit none.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe extern static int DebusLibExit();

        unsafe public static FUNCRESULT LibExit()
        {
            return (FUNCRESULT)DebusLibExit();
        }

        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]


        unsafe extern static int GetLibVersion(byte* version, short len);

        /**
       * \brief check the lib version.
       * \paramit none.
       * \return a string which contain the version.
       * */
        unsafe public static string getLibVersion()
        {
            byte[] version = new byte[128];
            fixed (byte* pCSArray = &version[0])
            {
                GetLibVersion(pCSArray, 128);
            }
            string str = System.Text.Encoding.UTF8.GetString(version);
            return str;
        }

        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int GetCanChns(byte* chn, short len);
        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int GetLinChns(byte* chn, short len);
        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int GetFrChns(byte* chn, short len);
        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int GetEthChns(byte* chn, short len);
        /**
      * \brief Get the channels by the ProtocolType.
      * \paramit type: protocol type,which is defined in enum ProtocolType.
      * \paramit chns: a ref string[] which will output the founded channels.
      * \return Function execution result，see RESULT defined.
      * */
        unsafe public static FUNCRESULT getAvaliableChannel(ProtocolType type, ref string[] chns)
        {
            short len = 2048;
            byte[] arr = new byte[len];
            FUNCRESULT ret;
            fixed (byte* pCSArray = &arr[0])
            {
                switch (type)
                {
                    case ProtocolType.CAN:
                        ret = (FUNCRESULT)GetCanChns(pCSArray, len);
                        break;
                    case ProtocolType.LIN:
                        ret = (FUNCRESULT)GetLinChns(pCSArray, len);
                        break;
                    case ProtocolType.FLEXRAY:
                        ret = (FUNCRESULT)GetFrChns(pCSArray, len);
                        break;
                    case ProtocolType.ETHERNET:
                        ret = (FUNCRESULT)GetEthChns(pCSArray, len);
                        break;

                    default:
                        ret = FUNCRESULT.NO_PORT_FOUND;
                        break;
                }
            }
            if (ret == FUNCRESULT.SUCCESS)
            {
                string str = System.Text.Encoding.UTF8.GetString(arr);
                chns = str.Split(',');
            }
            return ret;
        }

        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int GetDevNames(byte* devName, short len);

        //Get all devices's names connected.
        unsafe public static FUNCRESULT getDeviceNames(ref string[] deviceList)
        {
            short len = 2048;
            byte[] arr = new byte[len];
            FUNCRESULT ret;
            fixed (byte* pCSArray = &arr[0])
            {
                ret = (FUNCRESULT)GetDevNames(pCSArray, len);
            }
            if (ret == FUNCRESULT.SUCCESS)
            {
                string str = System.Text.Encoding.UTF8.GetString(arr);
                deviceList = str.Split(',');
            }
            return ret;
        }



        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int RebootDevice(byte* devName);

        //Reboot the device by device name.
        unsafe public static FUNCRESULT rebootDevice(ref string name)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(name);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT)RebootDevice(pCSArray);
            }

            return ret;
        }

        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        private static extern unsafe int calcUdsKeyFromSeed(
            byte* dllPath,
            byte* seed,
            ushort seedLen,
            uint accType,
            sbyte* iPvariantData,
            sbyte* iOptData,
            int* calRet,
            byte* keyBuffer,
            ushort keyBufferLen,
            ushort* actrualkeyLen
    );

        unsafe public static FUNCRESULT CalcUdsKeyFromSeed(
            string dllPath,
            byte[] seed,
            uint accType,
            sbyte[] ipVariantData,
            sbyte[] iOptData,
            ref int calRet,
            ref byte[] keyBuffer)
        {
            byte[] dllBytes = Encoding.UTF8.GetBytes(dllPath);
            ushort seedLength = (ushort)seed.Length;
            ushort keyBufLen = (ushort)keyBuffer.Length;
            ushort actualKeyLen = 0;

            fixed (byte* pdllArray = &dllBytes[0])
            fixed (byte* pSeedArray = &seed[0])
            fixed (sbyte* pipVariantArray = &ipVariantData[0])
            fixed (sbyte* piOptArray = &iOptData[0])
            fixed (byte* pKeyBuffer = &keyBuffer[0])
            fixed (int* pCalRet = &calRet)
            {
                // 调用DLL，栈上变量直接传地址，不需要fixed！！！
                int rawRet = calcUdsKeyFromSeed(
                    pdllArray,
                    pSeedArray,
                    seedLength,
                    accType,
                    pipVariantArray,
                    piOptArray,
                    pCalRet,        // 直接取地址
                    pKeyBuffer,
                    keyBufLen,
                    &actualKeyLen   // 直接取地址
                );

                if ((FUNCRESULT)rawRet == FUNCRESULT.SUCCESS)
                {
                    // 把真实长度的数据返回给调用方
                    keyBuffer = keyBuffer.Take(actualKeyLen).ToArray();
                }

                return (FUNCRESULT)rawRet;
            }
        }
    }
        class DebusChannel
    {
        protected string channelName;
        readonly short bufferSize;

        //construct function
        public DebusChannel(ref string chnName,short buffer)
        {
            channelName = chnName;
            bufferSize = buffer;
        }

        public string getChannelName()
        {
            return channelName;
        }

        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  OpenChn(byte* chnName, short bufferNumber);

        /**
        * \brief Open a channel by name and set the max rx msg buffer.
        * \paramit name: the channel's name which will be open.
        * \paramit bufferLen: set the max buffer len ,recommend 5000.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe private FUNCRESULT openChannel(ref string name, short bufferLen)
        {
            Console.WriteLine("open channel:{0}", name);
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(name);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) OpenChn(pCSArray, bufferLen);
            }
            return ret;
        }

        /**
        * \brief Open the channel and start recieve.
        * \return Function execution result，see RESULT defined.
        * */
        public FUNCRESULT open()
        {
            FUNCRESULT ret;
            ret=openChannel(ref channelName, bufferSize);
            setRecieveEnabled(true);
            return ret;
        }

        /**
        * \brief Close the channel.
        * \return Function execution result，see RESULT defined.
        * */
        public FUNCRESULT close()
        {
            return closeChannel(ref channelName);
        }

        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  EnableRecvByChn(byte* chnName, bool enable);

        /**
        * \brief enable/disable recieve msg by this channel,when false msgs recieved by this channel will be ignored.
        * \paramit enable: true :recieve,false:ignore.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT setRecieveEnabled(bool enable)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) EnableRecvByChn(pCSArray, enable);
            }
            return ret;
        }

        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  GetDeviceNameByChn(byte* chnName, byte* devName, short len);

        //Get the device name which the channel belongs to.
        unsafe public  FUNCRESULT getDeviceName(ref string devcieName)
        {
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            short len = 20;
            byte[] devName = new byte[len];
            FUNCRESULT ret;
            fixed (byte* pCSArray = &nm[0], pdev = &devName[0])
            {
                ret = (FUNCRESULT) GetDeviceNameByChn(pCSArray, pdev, len);
            }
            if (ret == FUNCRESULT.SUCCESS)
            {
                devcieName = System.Text.Encoding.UTF8.GetString(devName);
            }
            return ret;
        }

        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  CloseChn(byte* chnName);

        /**
        * \brief close the channel named name.
        * \paramit name: the channel's name which will be closed.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe private FUNCRESULT closeChannel(ref string name)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(name);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) CloseChn(pCSArray);
            }
            return ret;
        }

        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SetRecvFilterParamit(byte* chnName, byte direction, byte filterType, byte filterMode, MsgID* idList, UInt32 idLen, byte protocol);

        /**
        * \brief set the channel's filter for recieving msg,the last setting will be used.
        * \paramit direction: 0:only recv,1:only tx,2:both
        * \paramit filterType: 0:filter by id range,1:filter by id mask,2:filter by id list
        * \paramit filterMode: 0:while ,1:black
        * \paramit idList: the ids.When filterType==0,the first is start id,the second is end id.
        * When filterType==1,the first id id plate,the second is id mask.When filterType==2,ids to be checked.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT setFilter(byte direction, byte filterType, byte filterMode, MsgID[] idList, byte protocol)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            UInt32 idLen = (UInt32)idList.Length;
            fixed (byte* pCSArray = &nm[0])
            {
                if(idLen==0)
                    ret= (FUNCRESULT) SetRecvFilterParamit(pCSArray, direction, filterType, filterMode, null, idLen, protocol);
                else
                {
                    fixed (MsgID* id = &idList[0])
                    {
                        ret = (FUNCRESULT) SetRecvFilterParamit(pCSArray, direction, filterType, filterMode, id, idLen, protocol);
                    }
                }
            }
            return ret;
        }

        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  ClearRecvFilter(byte* chnName);

        /**
        * \brief Clear the filter used by the channel.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT clearFilter()
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) ClearRecvFilter(pCSArray);
            }
            return ret;
        }

        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  ClearRecvQueue(byte* chnName);

        /**
        * \brief Clear the msgs in recieve buffer.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT clearRecvQueue()
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) ClearRecvQueue(pCSArray);
            }
            return ret;
        }

        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  GetMsgNumInRecvQueue(byte* chnName, UInt32* number);

        /**
        * \brief Get the msgs's number to be read in recieve buffer.
        * \paramit number: output the msg's count.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT getMsgNumberInRxQueue(ref UInt32 number)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                fixed (UInt32* num = &number)
                {
                    ret = (FUNCRESULT) GetMsgNumInRecvQueue(pCSArray, num);
                }
                    
            }
            return ret;
        }

        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SendMsg(byte* chnName, TxMsg* msg);

        /**
        * \brief Send one frame .
        * \paramit msg: msg to send,which defined the msg's id and msg's data and option. the msg can be CAN msg or LIN msg,which determined by the channel type.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT sendMsg(ref TxMsg msg)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
               fixed(TxMsg* txMsg=&msg)
                {
                    ret = (FUNCRESULT) SendMsg(pCSArray, txMsg);
                }
               
            }
            return ret;
        }


        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  RecvMsg(byte* chnName, IntPtr msg,short* msgNum, UInt32 maxWaitTime);


        /**
        * \brief Try to read N frame from line.N is element number in the array msgs.
        * \paramit msgs: buffer to output the msgs read from the line.
        * \paramit maxWaitTime: max wait time(ms) before the buffer is full.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT recvMsg(ref RxMsg[] msgs, UInt32 maxWaitTime)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            short len = (short)msgs.Length;
            if (len == 0)
                return FUNCRESULT.ERR_NO_ENOUGH_SPACE;

            IntPtr pt = Marshal.AllocHGlobal(Marshal.SizeOf(typeof(RxMsg)) * len);

            fixed (byte* pCSArray = &nm[0])
            {
                 ret = (FUNCRESULT) RecvMsg(pCSArray, pt, &len, maxWaitTime);
            }
            if (ret == FUNCRESULT.SUCCESS)
            {

                for (int i = 0; i < len; i++)
                {
                    IntPtr ptr = (IntPtr)((IntPtr)pt + i * Marshal.SizeOf(typeof(RxMsg)));
                    msgs[i] = (RxMsg)Marshal.PtrToStructure(ptr, typeof(RxMsg));
                }
                Array.Resize<RxMsg>(ref msgs, len);
            }
            Marshal.FreeHGlobal(pt);
            return ret;
        }


        //rxmsg by callback
        [UnmanagedFunctionPointer(CallingConvention.Cdecl)]
        public delegate void CallbackDelegate(ref RxMsg msg);

        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SetMsgRecvCallBack(byte* chnName,CallbackDelegate callback);

        /**
        * \brief Register a callback function to read msgs .
        * \paramit cb: A callback function which defined by the user.
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT setMsgRecvCallback(CallbackDelegate cb)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);

            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) SetMsgRecvCallBack(pCSArray, cb);
            }
            return ret;
        }

        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  ClearMsgRecvCallBack(byte* chnName);

        /**
        * \brief Clear the callback for reading msgs .
        * \return Function execution result，see RESULT defined.
        * */
        unsafe public FUNCRESULT clearMsgRecvCallback()
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);

            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) ClearMsgRecvCallBack(pCSArray);
            }
            return ret;
        }
        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  SetCycleMsgInHw(byte* chnName,short index,ushort cycle,ushort delay, TxMsg* msg);

        //Set cycle msg in hardware,the msg can be saved in hardware.
        unsafe public FUNCRESULT setCycleMsgInHw(short index,ushort cycle,ushort delay,ref TxMsg msg)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                fixed (TxMsg* txMsg = &msg)
                {
                    ret = (FUNCRESULT) SetCycleMsgInHw(pCSArray, index, cycle, delay, txMsg);
                }                   
            }
            return ret;
        }

 
        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  EnableCycleMsgInHw(byte* chnName, short index);

        //Set cycle msg in hardware enable or not.
        //When index<0,enable/disable all
        unsafe public FUNCRESULT setCycleMsgEnabled(short index)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
               ret = (FUNCRESULT) EnableCycleMsgInHw(pCSArray, index);
            }
            return ret;
        }

        [DllImport("DeBusComLib.dll", CallingConvention = CallingConvention.Cdecl)]
        unsafe extern static int  DelCycleMsgInHw(byte* chnName, short index);

        //Delete a cycle msg in hardware by index.
        //When index<0, delete all.
        unsafe public FUNCRESULT delCycleMsgInHw(short index)
        {
            FUNCRESULT ret;
            byte[] nm = Encoding.UTF8.GetBytes(channelName);
            fixed (byte* pCSArray = &nm[0])
            {
                ret = (FUNCRESULT) DelCycleMsgInHw(pCSArray, index);
            }
            return ret;
        }

    }
}