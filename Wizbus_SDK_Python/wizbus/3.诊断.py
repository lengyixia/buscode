from Wizbus import *
import time
from threading import Thread


#"CAN1"发送诊数据
def send(object,data):
        o=SendDoCanData(object,data,0)
        print(o,"SendDoCanData111111")


def send2(object, data):
    o = SendDoCanData(object, data, 0)
    print(o, "SendDoCanData222222")


#“CAN3”回复诊断
# def receiveCAN3(maxwaittime):
#     try:
#         time.sleep(0.1)
#         resp= RecvDoCanData("CAN3", maxwaittime)
#         print(resp,"recrecrecrecrec")
#         if resp == 0:
#             SendDoCanData("CAN3",b'\x12\x12\x12',0)
#     except ValueError as v:
#         print("No message received")

def receive2(object,maxwaittime):
    time.sleep(0.1)
    resp = RecvDoCanData(object, maxwaittime)
    print(resp, "recrecrecrecrec22222")




def receive(object,maxwaittime):
    time.sleep(0.2)
    resp = RecvDoCanData(object, maxwaittime)
    print(resp, "recrecrecrecrec1111")



    # if resp == 0:
    #     SendDoCanData("CAN3", b'\x12\x12\x12', 0)
    #
    #
    #
    #
    #     time.sleep(0.1)
    #     resp = RecvDoCanData("CAN1", maxwaittime)


if __name__ == '__main__':

    load_dll(r'.\wizbus_lib.dll')
    LibInit()
    time.sleep(0.01)
    GetAvaliableCanChns()
    OpenChannel("CAN1",300)
    OpenChannel("CAN3",300)

    #开启“CAN1”诊断
    a = EnableDoCanByChn("CAN1",1)
    a2 = EnableDoCanByChn("CAN3",1)
    print(a,a2,"EnableDoCanByChn")


    #开启“CAN1” canfd功能
    b=EnableDoCanCanfd("CAN1",0)
    b2=EnableDoCanCanfd("CAN3",0)
    print(b,"EnableDoCanCanfd")

    #设置“CAN1”上的requestid=0x14,responseid=0x12
    c=SetDoCanIds("CAN1",0x14,0x12)
    c2=SetDoCanIds("CAN3",0x12,0x14)
    print(c,c2,"SetDoCanIds")

    # #设置发送给前端的Flow Control ID = 0x12
    # d=SetDoCanFlowControlId("CAN1",0x12)
    # print(d,"SetDoCanFlowControlId")
    #
    # #设置定发送请求时扩展ID = 0x13 ，但是不启用
    # e=SetDoCanReqExtId("CAN1",0x13,0)
    # print(e,"SetDoCanReqExtId")
    #
    # #每帧不足 8字节部分填充的值 = 0x23,但是不启用
    # f=SetDoCanReqPaddingData("CAN1",0x23,0)
    # print(f,"SetDoCanReqPaddingData")
    #
    # #回复时external id = 0x13,不启用
    # i = SetDoCanRespExtId("CAN1",0x13,0)
    # print(i,"SetDoCanRespExtId")
    #
    # #设置Flow control时候external id = 0x24,不启用
    # j=SetDoCanFlowControlExtId("CAN1",0x24,0)
    # print(j,"SetDoCanFlowControlExtId")
    #
    # #设置发送Flow control时最小间隔时间字段填充的值 = 200
    # k =SetDoCanFlowControlSTmin("CAN1",200)
    # print(k,"SetDoCanFlowControlSTmin")
    #
    # #设置发送Flow control时，blocksize值 = 0,告诉对方没有流控帧了
    # l = SetDoCanFlowControlBlockSize("CAN1",0)
    # print(l,"SetDoCanFlowControlBlockSize")
    #
    # #设置发送Flow control时，不足8字节部分填充的数据 = 0x45,不开启
    # m = SetDoCanFlowControlPaddingData("CAN1",0x45,0)
    # print(m,"SetDoCanFlowControlPaddingData")
    #
    # #设定当tester以连续帧下发大数据时，被检测设备上传流控帧的id
    # n = SetDoCanFlowControlRecvId("CAN1",0x12)
    # print(n,"SetDoCanFlowControlRecvId")
    # p=RecvDoCanData("CAN3",300)
    # print(p,"RecvDoCanData")

    data = b'\x11\x22\x33\x44\x55\x66'
    maxwaittime = 300

    send = Thread(target=send, kwargs={"object":"CAN1","data": data})
    receive= Thread(target=receive, kwargs={"object":"CAN3","maxwaittime": 300})


    send2 = Thread(target=send2, kwargs={"object": "CAN3", "data": data})
    receive2 = Thread(target=receive2, kwargs={"object": "CAN1", "maxwaittime": 300})


    send.start()
    receive.start()
    time.sleep(0.1)
    send2.start()
    receive2.start()

    LibExit()
    # send = Thread(target=send, kwargs={"object":"CAN3","data": data})
    # receive= Thread(target=receive, kwargs={"object":"CAN1","maxwaittime": 300})
    #
    #
    # send.start()
    # receive.start()


