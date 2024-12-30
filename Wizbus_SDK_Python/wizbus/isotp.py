import RespError
from Wizbus import *
import time



load_dll(r'.\wizbus_lib.dll')
LibInit()
GetAvaliableChns()
#GetAllPortSupportDoCan()
# time.sleep(0.1)
OpenChannel("CAN1",300)
OpenChannel("CAN3",300)

a=EnableDoCanByChn("CAN1",1)
a1=EnableDoCanByChn("CAN3",1)
print(a,"EnableDoCanByChn")

b=EnableDoCanCanfd("CAN1",1)
print(b,"EnableDoCanCanfd")

#
# # c=wbClearDoCanConfig("CAN1")
# # print(c)
#
# e=SetDoCanIds("CAN1",0x14,0x12)
# print(e,"SetDoCanIds")
#
# f=SetDoCanFlowControlId("CAN1",0x12)
# print(f)
#
# g=SetDoCanReqExtId("CAN1",0x13,1)
# print(g)
#
#
# h=SetDoCanReqPaddingData("CAN1",0x23,1)
# print(h,"padding")
#
#
# i = SetDoCanRespExtId("CAN1",0x13,1)
# print(i)
#
#
# j=SetDoCanFlowControlExtId("CAN1",0x24,1)
# print(j)
#
#
# k =SetDoCanFlowControlSTmin("CAN1",200)
# print(k)
#
#
# l = SetDoCanFlowControlBlockSize("CAN1",0)
# print(l)
#
#
# m = SetDoCanFlowControlPaddingData("CAN1",0x45,1)
# print(m,"m")




time.sleep(0.1)
o=SendDoCanData("CAN1",b'\x99\x12\x56',0)


# p=RecvDoCanData("CAN3")
# print(p)




LibExit()