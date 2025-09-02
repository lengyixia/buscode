using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Threading;
using WizbusCan;
using WizbusBasic;
using Resolver;
using WizbusLin;
using WizbusForUds;
using WizbusFlexray;

namespace WizbusTest
{
    class WizbusDemo
    {
        static
            void rxMsgCb(ref RxMsg msg)
        {
            Console.WriteLine("Recieve data:id:{0},flag:{1},time:{2},errcode:{3},data:{4}", msg.msgId.canId, msg.msgOption.canMsgOption.option, msg.timeStamp.time, msg.errCode, BitConverter.ToString(msg.data, 0, msg.dataLen));
        }
        static void Main(string[] args)
        {
            //init the lib
            WizbusGlobal.LibInit();

            //get the lib version
            var version = WizbusGlobal.getLibVersion();
            Console.WriteLine(version);


            //*************Demos for CAN***************
            //get the CAN channels 
            string[] channels = { };
            var ret = WizbusGlobal.getAvaliableChannel(ProtocolType.CAN, ref channels);
            foreach (var chn in channels)
                Console.WriteLine(chn);

            //Open the first channel founded
            if (channels.Length > 0)
            {
                string chn = channels[0];
                WizbusCAN canChannel = new WizbusCAN(ref chn, 2000);

                //open CAN channel
                ret = canChannel.open();
                Console.WriteLine(ret);

                /*
                * 从这里开始注释之前的测试代码
                * 
               // demo recieve type 1: recieve by Callback
               //canChannel.setMsgRecvCallback(rxMsgCb);
               //send can msg
               byte[] data = { 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88 };

               for(int i=0;i<100;i++)
               {
                   UInt32 id = 0x100+(UInt32)i;
                   canChannel.sendCanMsg(id, ref data, 0);
                   Console.WriteLine("Send can data,id:{0},data:{1}", id, BitConverter.ToString(data));
                   Thread.Sleep(10);
               }

               // Demo recieve type 2: recieve msgs by array one time
               //RxMsg[] rxMsg = new RxMsg[1000];
               //ret = canChannel.recvMsg(ref rxMsg, 1000);
               //if(ret== RESULT.SUCCESS)
               //{
               //    foreach(RxMsg msg in rxMsg)
               //    {
               //        Console.WriteLine("Recieve data:id:{0},flag:{1},time:{2},errcode:{3},data:{4}", msg.msgId.canId, msg.msgOption.canMsgOption.option, msg.timeStamp.time, msg.errCode, BitConverter.ToString(msg.data,0,msg.dataLen));
               //    }
               //}
               //else
               //    Console.WriteLine("Read fail!{0}", ret);

               // Demo recieve type 3: recieve single frame one time
               //var times = 0;
               //while (times<100)
               //{
               //    times = times + 1;
               //    byte flag=0;
               //    UInt32 id=0;
               //    var rxData = new byte[255];
               //    UInt64 time=0;
               //    short errorcode=0;
               //    ret= canChannel.recvCanMsg(ref flag, ref id, ref rxData, ref time, ref errorcode, 100);
               //    if (ret == RESULT.SUCCESS)
               //    {
               //        Console.WriteLine("Recieve data:id:{0},flag:{1},time:{2},errcode:{3},data:{4}", id, flag, time, errorcode, BitConverter.ToString(rxData));
               //    }
               //    else
               //        Console.WriteLine("Read fail!{0}", ret);

               //    Thread.Sleep(100);
               //}


               //Resolver demo
               DyResolver resolver =new DyResolver(ref canChannel);
               resolver.setResolverParameter(-20000, 50, 75);
               Console.Write("setResolverParameter");
               Console.ReadLine();
               resolver.setFaultInjection(50, 50, 175);
               Console.Write("setFaultInjection");
               Console.ReadLine();
               resolver.setTempOutput(2500, 1000);
               Console.Write("setTempOutput");
               Console.ReadLine();
               resolver.setElectricalAngle(125);
               Console.Write("setElectricalAngle");
               Console.ReadLine();
               resolver.setAcceleration(70);
               Console.Write("setAcceleration");
               Console.ReadLine();


               //DoCAN Diagnostic demo Part
               WizbusDoCAN wizbusDoCAN=new WizbusDoCAN(ref canChannel);
               //Set the ids for diagnostic
               wizbusDoCAN.setDoCANIds(0x100, 0x200);
               //wizbusDoCAN.enableCanfdForDoCAN(1, 8);
               byte[] diagnosticData = { 0x10, 0x03 };
               //Send request
               ret=wizbusDoCAN.sendDoCanData(ref diagnosticData, 1000);
               Console.WriteLine("write ret:{0}",ret);
               //read response data
               ret = wizbusDoCAN.recvDoCANData(ref diagnosticData, 1000);
               if (ret == RESULT.SUCCESS)
               {
                   Console.WriteLine("Recv diagnostic data:{0}", BitConverter.ToString(diagnosticData));
               }
               else
               {
                   Console.WriteLine("Recv diagnostic data fail:{0}", ret);
               }

               //Close channel
               canChannel.close();
           }
           //*********************************************

           //===============Demos for LIN=================
           string[] LinChannels = { };
           ret = WizbusGlobal.getAvaliableChannel(ProtocolType.LIN, ref LinChannels);
           foreach (var chn in LinChannels)
               Console.WriteLine(chn);
           if (LinChannels.Length > 0)
           {
               string chnLin = LinChannels[0];
               WizbusLIN linChannel = new WizbusLIN(ref chnLin, 2000);
               linChannel.open();
               //set baudrate (optional)
               linChannel.setLinBaudrate(19200);
               //set linversion (optional)
               linChannel.setLinVersion(LinVersion.Version2_0);

               byte[] data = { 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88 };
               //Send ID and data
               linChannel.linMasterSendData(0x10,ref data);


               //Send id and recieve slave's data
               Thread.Sleep(20);
               byte[] data2 = { };
               linChannel.linMasterSendData(0x20, ref data2);

               //Recieve LIN data
               //note:User can also recv LIN msg by recvMsg function or callback function like CAN channel!
               byte flag =0, linId=0, checkSum=0;
               byte[] rxData = new byte[8];
               TSP time=new TSP { };
               short ErrCode = 0;


               var recvTimes = 0;
               while (recvTimes++ < 10)
               {
                   ret=linChannel.recvLinMsg(ref flag, ref linId, ref rxData, ref checkSum, ref time.time, ref ErrCode, 500);
                   if (ret == RESULT.SUCCESS)
                   {
                       tagErrorCode err=new tagErrorCode { };
                       err.codeRaw = ErrCode;
                       Console.WriteLine("Recieve lin data:id:{0},flag:{1},time:{2},errcode:{3},module:{4},data:{5}", linId, flag, time,err.code.code,err.code.module, BitConverter.ToString(rxData));

                   }
                   else Console.WriteLine("Result:{0}", ret);
               }

               //DoLIN diagnostic demo part
               WizbusDoLIN wizbusDoLin = new WizbusDoLIN(ref linChannel, DoLINWorkMode.Master, 0x20);
               //Send doLin diagnostic data
               byte[] diagnosticData = { 0x10, 0x03 };
               ret=wizbusDoLin.sendDoLinData(ref diagnosticData, 1000, 1, 10, 1000);
               Console.WriteLine("write ret:{0}", ret);
               //Recv response data
               byte id = new byte();
               byte nad=new byte();
               ret=wizbusDoLin.recvDoLinData(ref id, ref nad, ref diagnosticData, 1000);
               if (ret == RESULT.SUCCESS)
               {
                   Console.WriteLine("Recv diagnostic data:{0}", BitConverter.ToString(diagnosticData));
               }
               else
               {
                   Console.WriteLine("Recv diagnostic data fail:{0}", ret);
               }

               //close LIN channel
               linChannel.close();
           }


           //Flexray Demo
           string[] FrChannels = { };

           ret = WizbusGlobal.getAvaliableChannel(ProtocolType.FLEXRAY, ref FrChannels);
           foreach (var chn in FrChannels)
               Console.WriteLine(chn);
           if (FrChannels.Length > 0)
           {
               string chnFr = FrChannels[0];
               WizbusFR frChannel = new WizbusFR(ref chnFr, 2000);
               frChannel.open();
               byte[] data = { 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
                       0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};
               frChannel.sendFrMsg(0x2a, 0x0, 0x1, ref data);

               byte flag=0, offset=0, repetition=0, cyclecount=0;
               byte[] rxdata= { };
               ushort id=0,errCode=0;
               UInt64 time=0;
               string name="";
               ret=frChannel.recvFrMsg(ref flag, ref id, ref offset, ref repetition, ref cyclecount, ref rxdata, ref time, ref errCode, ref name, 1000);
               if (ret == RESULT.SUCCESS)
               {
                  // Console.WriteLine("Recv fr data:id:{0},offset:{1},repetition:{2},cycleCount:{3}", BitConverter.ToString(diagnosticData));
               }

           }

           */
                string path = "C:/Users/wangjian/Desktop/arxml/arxml/8775.dbc";
                ret = canChannel.loadDbcFile(ref path);
                Console.WriteLine("load：" + ret);

                //getDbcEculist
                string[] ecu = new string[100];
                ret=canChannel.getDbcEculist(ref ecu);
                Console.WriteLine("ecu: " + ret);
                for(int i=0;i<ecu.Length;i++)
                {
                    Console.WriteLine("eculist: " + ecu[i]);
                }

                //getAllCanFrameNames
                string[] frameName = new string[100];
                ret=canChannel.getAllCanFrameNames(ref frameName);
                Console.WriteLine("frameName: " + ret);
                for (int i = 0; i < frameName.Length; i++)
                {
                    Console.WriteLine("frameName: " + frameName[i]);
                }

                //getAllCanSignalNames
                string[] singnlName = new string[1000];
                ret=canChannel.getAllCanSignalNames(ref singnlName);
                Console.WriteLine("singnlName: " + ret);
                for (int i = 0; i < singnlName.Length; i++)
                {
                    Console.WriteLine("singnlName: " + singnlName[i]);
                }
                string frame = "ECU_AD01"; 
                string singnl = "ECU_ADVolt05_mV";
                string singnl2 = "ECU_ADVolt04_mV";
                long rawValue = 2;
                string rawdata = "0";
                double phyvalue = 3.0;
                canChannel.ChangeCanSignalRawValue(ref frame, ref singnl, 2);
                Console.WriteLine("ChangeCanSignalRawValue: " + ret);

                canChannel.changeCanSignalPhyValue(ref frame, ref singnl2, 3);
                Console.WriteLine("changeCanSignalPhyValue: " + ret);


                string[] singnalinframe = new string[100];
                ret=canChannel.getCanSignalsInFrame(ref frame, ref singnalinframe);
                Console.WriteLine("getCanSignalsInFrame: " + ret);
                for (int i = 0; i < singnalinframe.Length; i++)
                {
                    Console.WriteLine("singnalinframe: " + singnalinframe[i]);
                }

               // string s = singnalinframe[0];
                ret =canChannel.getCanSignalRawValue(ref frame, ref singnl,  ref rawValue);
                Console.WriteLine("getCanSignalRawValue: " + ret+"res:"+rawValue);

                ret = canChannel.getCanSignalPhyValue(ref frame, ref singnl2, ref phyvalue);
                Console.WriteLine("getCanSignalPhyValue: " + ret + "res:" +  phyvalue);

                ret=canChannel.sendCanFrame(ref frame, ref singnl,0);
                Console.WriteLine("sendCanFrame: " + ret);

                ret = canChannel.getCanSignalPhyValueFromRaw(ref frame, ref singnl2, ref rawdata, ref phyvalue);
                //=============================================
                WizbusGlobal.wbLibExit();
                Console.ReadLine();
            }
        }
    }
}
