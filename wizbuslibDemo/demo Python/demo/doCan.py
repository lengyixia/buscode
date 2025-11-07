import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusDoCAN import *
from WizbusGlobal import *
import threading
import time

#"CAN1"发送诊数据
def send_docan_data(do_can1,data):
    ret=do_can1.sendDoCanDataWaitResp(data,len(data),0,1000,True,3000,5000)
    print("sendDoCanDataWaitResp:",ret[0])
    if ret[0] == RESULT.SUCCESS.value:
        print("response data:",ret[1].hex())
        print("response data length:",ret[2])
    else:
        print("no response or error")
    return ret

class PeriodicTask:
    def __init__(self, interval=5.0, function=None, *args, **kwargs):
        self.interval = interval
        self.function = function
        self.args = args
        self.kwargs = kwargs
        self.current_timer = None
        self.is_running = False
        
    def _periodic_task(self):
        if not self.is_running:
            return
        if self.function:
            try:
                self.function(*self.args, **self.kwargs)
            except Exception as e:
                print(f"任务执行异常: {e}")
        else:
            print(f"周期性任务执行 at {time.strftime('%H:%M:%S')}")

        if self.is_running:
            self.current_timer = threading.Timer(self.interval, self._periodic_task)
            self.current_timer.start()
    
    def start(self):
        if not self.is_running:
            self.is_running = True
            print("启动周期性任务...")
            self._periodic_task()
    
    def stop(self):
        if self.is_running:
            self.is_running = False
            if self.current_timer:
                self.current_timer.cancel()
            print("周期性任务已停止")

ret=WizbusGlobal.LibInit(r"lib/Dll_x64/wizbus_lib.dll")
print("LibInit",ret)

channel = []
ret=WizbusGlobal.getAvaliableChannel(Protocol.BusCAN,channel)
print("getAvaliableChannel",ret)
print("channel",channel)

can1=WizbusCAN("CAN1",2000)#//假设获取到的通道名中有CAN1通道
ret=can1.open()
print("open",ret)
ret=can1.setRecieveEanbled()
print("setRecieveEanbled",ret)
ret=can1.setCanBaudrate(CanBaudrate.BAUDRATE_500000.value)
print("setCanBaudrate",ret)
ret=can1.setCanfdEnable(True)
print("setCanfdEnable",ret)
ret=can1.setCanDataBaudrate(CanFdBaudrate.BAUDRATE_2000000.value)
print("setCanDataBaudrate",ret)
#设置采样点，可选
sampleList=[]
ret=can1.getCanSamplePoint(CanBaudrate.BAUDRATE_500000.value,sampleList,False)
print("getCanSamplePoint",ret)
print("sampleList.length",len(sampleList))
if len(sampleList)>0:
    sampleList[0].baudrate =CanBaudrate.BAUDRATE_500000.value #500k
    sampleList[0].sample = 87.5
    ret=can1.setCanSamplePoint(sampleList[0],0)
    print("setCanSamplePoint",ret)

###########检查总线是否通路，发送一千帧消息，然后检测是否有错误帧，如果没有错误帧则总线连接正常#######################
for i in range(1000):
    can1.sendCanMsg(0x11,b'\x01\x02\x03\x04\x05\x06\x07\x08',0x00)
    if i%100==0:
        time.sleep(1)

for i in range(1000):
    flag = c_uint8()
    id = c_uint32(33)
    dataArray= bytearray(b'')
    timeStamp = c_uint64()
    errcode = c_uint16()
    ret=can1.recvCanMsg(flag,id,dataArray,timeStamp,errcode,3000)
    print("recvCanMsg",ret)
    if errcode.value ==0:
        print("error frame detected,check your bus connection!")
        exit(0)

do_can1=WizbusDoCAN(can1)
ret=do_can1.enableCanfdForDoCAN(False,64)
print("enableCanfdForDoCAN",ret)
ret=do_can1.setDoCanIds(0x1,0x2)
print("setDoCanIds",ret)
ret=do_can1.setDoCanReqExtId(0x11,False)
print("setDoCanReqExtId",ret)
ret=do_can1.setDoCanRespExtId(0x22,False)
print("setDoCanRespExtId",ret)
ret=do_can1.setDoCanReqPaddingData(0xcc,False)
print("setDoCanReqPaddingData",ret)
ret=do_can1.setDoCanFlowControlSTmin(0)
print("setDoCanFlowControlSTmin",ret)
ret=do_can1.setDoCanFlowControlBlockSize(0xff)
print("setDoCanFlowControlBlockSize",ret)
ret=do_can1.setDoCanFlowControlPaddingData(0xcc,False)
print("setDoCanFlowControlPaddingData",ret)
if send_docan_data(do_can1,b"\x10\x03")[0]==RESULT.OK:
    print("send_docan_data initial request success")
    tester_present_task = PeriodicTask(interval=1.0, function=send_docan_data, do_can1=do_can1, data=b"\x3E\x00")
    tester_present_task.start()
    print("send_docan_data initial request success")

    for i in range(100):
        ret=send_docan_data(do_can1,b"\x19\x03\x08")
        if ret[0]==RESULT.OK:
            print("send_docan_data success")
            print("response data:",ret[1])
            print("response data length:",ret[2])
        else:   
            print("send_docan_data failed:",ret[0])
        time.sleep(1)
    tester_present_task.stop()
else:
    print("send_docan_data initial request failed")
do_can1.clearDoCanConfig()
ret=can1.close()
print("close",ret)
ret=WizbusGlobal.LibExit()
print("LibExit",ret)
