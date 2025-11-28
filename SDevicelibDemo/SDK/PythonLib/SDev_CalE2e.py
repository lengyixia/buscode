from ctypes import *
import ctypes

class CalCrc8:
    def __init__(self,poly:c_int8,endXor:c_int8):
        self.poly=poly
        self.endXor=endXor
    def calculateCrc8(self,data:list,start:c_int8):
         lenth=len(data)
         for i in range(lenth):
            start ^= data[i]
            for j in range(8):
                if (start & 0x80) != 0 :
                    start <<= 1
                    start ^= self.poly
                else:
                    start <<= 1
        
         start ^= self.endXor
         return c_int8(start)

class CalCrc16:
    def __init__(self,poly:c_int16,endXor:c_int16):
        self.poly=poly
        self.endXor=endXor 
        
    def calculateCrc16(self,data:list,start:c_int16):
         lenth=len(data)
         for i in range(lenth):
            start ^= (data[i]<<8)
            for j in range(8):
                if (start & 0x8000) != 0 :
                    start=(start<<1)^self.poly
                else:
                    start <<= 1
         start ^= self.endXor
         return c_int16(start)

E2E_NONE = 0
E2E_CRC8 = 1
E2E_CRC16 = 2; #e2e-DataID
E2E_XOR = 3
E2E_P01 = 4;#e2e-DataID
E2E_P01_01 = 5;#e2e-DataID  
E2E_P01_02 = 6;#e2e-DataID  
E2E_P01_03 = 7  
E2E_P01_04 = 8
E2E_P01_05 = 9 
E2E_P01_06 = 10  
E2E_P01_07 = 11 
E2E_P01_08 = 12 
E2E_P01_09 = 13  
E2E_P01_10 = 14  
MSG_E2E_CFG_NULL = 0
DataID_H = 0
DataID_L = 0


class CAN_MSG_E2E_TX_ST(Structure):
    _fields_ = [
        ("PROJ_E2E_TYPE", c_uint8),
        ("DataID_H", c_uint8),
        ("DataID_L", c_uint8),
        ("PROJ_E2E_CFG", c_uint8),
    ]
    def __init__(self, tp,dh,dl,cfg) -> None:
        self.PROJ_E2E_TYPE=tp
        self.DataID_H=dh
        self.DataID_L=dl
        self.PROJ_E2E_CFG=cfg

MsgCfgMap={
            "MSG_CONFIG_TX_ENUM_START":CAN_MSG_E2E_TX_ST(E2E_NONE,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
    
            "C_IPB_APBSysSt":CAN_MSG_E2E_TX_ST(E2E_CRC8,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "TX_C_IPB_Accel":CAN_MSG_E2E_TX_ST(E2E_CRC8,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "C_IPB_CylinderPressure2":CAN_MSG_E2E_TX_ST(E2E_CRC8,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "C_IPB_EPB_APB_ROPP1":CAN_MSG_E2E_TX_ST(E2E_CRC8,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "C_IPB_LDCU_FTorqCtrl":CAN_MSG_E2E_TX_ST(E2E_CRC8,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "C_IPB_LDCU_RTorqCtrl":CAN_MSG_E2E_TX_ST(E2E_CRC8,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "C_IPB_SpdEdges":CAN_MSG_E2E_TX_ST(E2E_CRC8,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "C_IPB_SpdInfoF":CAN_MSG_E2E_TX_ST(E2E_CRC8,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "C_IPB_SpdInfoR":CAN_MSG_E2E_TX_ST(E2E_CRC8,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "TX_C_IPB_SysSt":CAN_MSG_E2E_TX_ST(E2E_CRC8,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "C_IPB_SysSt1":CAN_MSG_E2E_TX_ST(E2E_CRC8,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "C_IPB_SysSt2":CAN_MSG_E2E_TX_ST(E2E_CRC8,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "C_LDCU_IPB_FaxleRegen":CAN_MSG_E2E_TX_ST(E2E_CRC8,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "C_LDCU_RTorqInfo":CAN_MSG_E2E_TX_ST(E2E_CRC8,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "C_LDCU_IPB_RaxleRegen":CAN_MSG_E2E_TX_ST(E2E_CRC8,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),

            "C_EPS_MotorInfo":CAN_MSG_E2E_TX_ST(E2E_P01_01,   0x01,       0xB1,        MSG_E2E_CFG_NULL),
            "C_EPS_SASInfo_E2E":CAN_MSG_E2E_TX_ST(E2E_P01_02,   0x03,       0x11,        MSG_E2E_CFG_NULL),
            "C_EPS_Sys":CAN_MSG_E2E_TX_ST(E2E_P01_03,   0x00,       0xB1,        MSG_E2E_CFG_NULL),
            "C_IPB_SpdInfo_E2E":CAN_MSG_E2E_TX_ST(E2E_P01_04,   0x06,      0x21,        MSG_E2E_CFG_NULL),
            "C_IPB_SysSt_E2E":CAN_MSG_E2E_TX_ST(E2E_P01_05,   0x06,       0xA1,        MSG_E2E_CFG_NULL),
            "C_LDCU_FTorqInfo":CAN_MSG_E2E_TX_ST(E2E_P01_06,   0x07,       0x01,        MSG_E2E_CFG_NULL),
            "C_RDCU_APBSysSt":CAN_MSG_E2E_TX_ST(E2E_P01_07,   0x03,       0xb1,        MSG_E2E_CFG_NULL),
            "C_RDCU_IPB_APB_ROPP":CAN_MSG_E2E_TX_ST(E2E_P01_08,   0x08,       0x11,        MSG_E2E_CFG_NULL),

            "C_IPB_AccelOffset":CAN_MSG_E2E_TX_ST(E2E_XOR,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "C_LDCU_SysSt":CAN_MSG_E2E_TX_ST(E2E_XOR,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "C_SRS_SysSt":CAN_MSG_E2E_TX_ST(E2E_XOR,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "I_LDCU_BodySysSt1":CAN_MSG_E2E_TX_ST(E2E_XOR,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "I_LDCU_CycleEventCtrl":CAN_MSG_E2E_TX_ST(E2E_XOR,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "I_LDCU_PowerSt":CAN_MSG_E2E_TX_ST(E2E_XOR,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "I_LDCU_XpilotInfo":CAN_MSG_E2E_TX_ST(E2E_XOR,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "I_RDCU_BodySysSt1":CAN_MSG_E2E_TX_ST(E2E_XOR,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "I_TBOX_XPU_APSt":CAN_MSG_E2E_TX_ST(E2E_XOR,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "C_EPS_SASInfo":CAN_MSG_E2E_TX_ST(E2E_XOR,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
           

            "I_CDCU_InvolvingSafety_Ctrl":CAN_MSG_E2E_TX_ST(E2E_CRC16, DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "I_CDCU_LDCU_Ctrl":CAN_MSG_E2E_TX_ST(E2E_CRC16, DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "I_CDCU_RDCU_BodyCtrl":CAN_MSG_E2E_TX_ST(E2E_CRC16, DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "I_CDCU_XPU_APAActive":CAN_MSG_E2E_TX_ST(E2E_CRC16, DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),
            "I_LDCU_PowerReq":CAN_MSG_E2E_TX_ST(E2E_CRC16, DataID_H,   DataID_L,    MSG_E2E_CFG_NULL),

            }

def calcE2eCallback(frameName:c_char_p,canid:c_uint32,rollingCount:c_int32,data:POINTER(c_char),datalen:c_uint32):

    #此处可以根据帧名称或者CAN ID判断   
    name=frameName.decode('utf-8')
    cfg=MsgCfgMap.get(name,CAN_MSG_E2E_TX_ST(E2E_NONE,  DataID_H,   DataID_L,    MSG_E2E_CFG_NULL))
    if cfg.PROJ_E2E_TYPE==E2E_NONE:
        return
    arr_type = ctypes.c_int8 * datalen
    arr = ctypes.cast(data, ctypes.POINTER(arr_type)).contents

    #更新 rolling counter-------------------
    # print("Name",name,"rolling:",rollingCount,"datalen:",datalen,"E2ETYPE:",cfg.PROJ_E2E_TYPE)
    if cfg.PROJ_E2E_TYPE==E2E_CRC8 \
        or cfg.PROJ_E2E_TYPE==E2E_P01_01 \
        or cfg.PROJ_E2E_TYPE==E2E_P01_02 \
        or cfg.PROJ_E2E_TYPE==E2E_P01_03 \
        or cfg.PROJ_E2E_TYPE==E2E_P01_04 \
        or cfg.PROJ_E2E_TYPE==E2E_P01_05 \
        or cfg.PROJ_E2E_TYPE==E2E_P01_05 \
        or cfg.PROJ_E2E_TYPE==E2E_P01_06 \
        or cfg.PROJ_E2E_TYPE==E2E_P01_07 \
        or cfg.PROJ_E2E_TYPE==E2E_P01_08 \
        or cfg.PROJ_E2E_TYPE==E2E_XOR  :
        if name=="C_EPS_SASInfo" or name== "C_IPB_SpdInfo" :
            arr[14]=(arr[14]&c_int8(0xf0))|(rollingCount&0x000f)
        elif name=="C_IPB_SysSt" :
            arr[10]=(arr[10]&0xf0)|(rollingCount&0x000f)
        elif name=="I_LDCU_CycleEventCtrl" :
            pass
        else:
            arr[6]=(arr[6]&0xf0)|(rollingCount&0x000f)
    elif cfg.PROJ_E2E_TYPE==E2E_CRC16:
        if name=="I_CDCU_RDCU_BodyCtrl":
            arr[14]=rollingCount&0x00ff
        else:
            arr[10]=rollingCount&0x00ff       
    #-----------------------------------------------------

    #计算并更新CRC ++++++++++++++++++++++++++++++++++++++++++++++

    if cfg.PROJ_E2E_TYPE==E2E_CRC8 :
        srcdata=list()
        for i in range(7):
           srcdata.append(arr[i])
        crc=PROJ_CHK_SAE_J1850_0x1D(srcdata)
        arr[7]=crc
    if cfg.PROJ_E2E_TYPE==E2E_XOR:
        ret = 0       
        for i in range(datalen-1):
          ret=ret+arr[i]
        ret=ret ^ 0xff  
        crcposition=datalen-1 #CAPL中此值固定为7
        arr[crcposition]=ret

    if cfg.PROJ_E2E_TYPE==E2E_P01_01: 
        srcdata=list()
        if (arr[6]&0xf)%2==0 :
           srcdata.append(cfg.DataID_L)
        else:
           srcdata.append(cfg.DataID_H) 
        srcdata.append(arr[0]>>1)
        srcdata.append((arr[0]<<7)|(arr[1]>>1))
        srcdata.append((arr[1]&0x1)|(arr[2]>>6))
        srcdata.append((arr[3]>>6)|(arr[2]<<2))
        srcdata.append(arr[6]&0xf)
        crc=PROJ_CHK_SAE_J1850_0x1D(srcdata)
        arr[7]=crc
    if cfg.PROJ_E2E_TYPE==E2E_P01_02: 
        srcdata=list()
        if (arr[14]&0xf)%2==0 :
           srcdata.append(cfg.DataID_L)
        else:
           srcdata.append(cfg.DataID_H) 
        srcdata.append(arr[0]>>7&0x1)
        srcdata.append(arr[0]>>6&0x1)
        srcdata.append(arr[0]>>5&0x1)
        srcdata.append(arr[0]&0xf)
        srcdata.append(arr[1])
        srcdata.append(arr[2])
        srcdata.append(arr[3]>>6&0x3)
        srcdata.append((arr[3]<<2)|(arr[4]>>6))
        srcdata.append((arr[4]<<1&0x7f)|(arr[5]>>7))
        srcdata.append((arr[6]>>7)|(arr[5]<<1))
        srcdata.append(arr[11]>>5)
        srcdata.append(arr[14])
        crc=PROJ_CHK_SAE_J1850_0x1D(srcdata)
        arr[15]=crc

    if cfg.PROJ_E2E_TYPE==E2E_P01_03: 
        srcdata=list()
        if (arr[6]&0xf)%2==0 :
           srcdata.append(cfg.DataID_L)
        else:
           srcdata.append(cfg.DataID_H) 
        srcdata.append(arr[0]>>7&0x1)
        srcdata.append(arr[0]>>6&0x1)
        srcdata.append(arr[0]>>3&0x7)
        srcdata.append(arr[0]&0x7)
        srcdata.append(arr[1])
        srcdata.append(arr[2])
        srcdata.append(arr[3]>>4&0x7)
        srcdata.append((arr[3]<<4)|(arr[4]>>4))
        srcdata.append(arr[3]>>7&0x1)
        srcdata.append(arr[4]>>1&0x7)
        srcdata.append((arr[4]<<7)|(arr[5]>>1))
        srcdata.append(arr[5]&0x1)
        srcdata.append(arr[6]>>6&0x3)
        srcdata.append(arr[6]>>5&0x1)
        srcdata.append(arr[6]>>4&0x1)
        srcdata.append(arr[6]&0xf)
        crc=PROJ_CHK_SAE_J1850_0x1D(srcdata)
        arr[7]=crc

    if cfg.PROJ_E2E_TYPE==E2E_P01_04: 
        srcdata=list()
        if (arr[14]&0xf)%2==0 :
           srcdata.append(cfg.DataID_L)
        else:
           srcdata.append(cfg.DataID_H) 
        srcdata.append(arr[0]>>1)
        srcdata.append(arr[0]<<7|arr[1]>>1)
        srcdata.append(arr[1]&0x1)
        srcdata.append(arr[2]>>1)
        srcdata.append(arr[2]<<7|arr[3]>>1)
        srcdata.append(arr[3]&0x1)
        srcdata.append(arr[4]>>1)
        srcdata.append((arr[4]<<7)|(arr[5]>>1))
        srcdata.append(arr[6]>>4)
        srcdata.append(arr[7]>>1)
        srcdata.append((arr[7]<<7)|(arr[8]>>1))
        srcdata.append(arr[8]&0x1)
        srcdata.append(arr[9]>>1)
        srcdata.append((arr[9]<<7)|(arr[10]>>1))
        srcdata.append(arr[10]&0x1)
        srcdata.append(arr[14])
        crc=PROJ_CHK_SAE_J1850_0x1D(srcdata)
        arr[15]=crc
    
    if cfg.PROJ_E2E_TYPE==E2E_P01_05: 
        srcdata=list()
        if (arr[10]&0xf)%2==0 :
           srcdata.append(cfg.DataID_L)
        else:
           srcdata.append(cfg.DataID_H) 
        srcdata.append(arr[0]>>7&0x1)
        srcdata.append(arr[0]>>6&0x1)
        srcdata.append(arr[0]>>5&0x1)
        srcdata.append(arr[0]>>4&0x1)
        srcdata.append(arr[0]>>3&0x1)
        srcdata.append(arr[0]>>2&0x1)
        srcdata.append(arr[0]>>1&0x1)
        srcdata.append(arr[0]&0x1)
        srcdata.append(arr[1]>>7&0x1)
        srcdata.append(arr[1]>>6&0x1)
        srcdata.append(arr[1]>>5&0x1)
        srcdata.append(arr[1]>>4&0x1)
        srcdata.append(arr[1]&0xf)
        srcdata.append(arr[2])
        srcdata.append(arr[3]>>4)
        srcdata.append(arr[4]>>4|arr[3]<<4)
        srcdata.append(arr[4]>>3&0x1)
        srcdata.append(arr[4]>>2&0x1)
        srcdata.append((arr[5]<<6)|(arr[4]>>2)&0xf)
        srcdata.append(arr[6]>>6|arr[5]<<2)
        srcdata.append(arr[6]>>5&0x1)
        srcdata.append(arr[6]>>3&0x3)
        srcdata.append(arr[6]>>2&0x1)
        srcdata.append(arr[6]&0x3)
        srcdata.append(arr[7]>>7&0x1)
        srcdata.append(arr[7]>>5&0x3)
        srcdata.append(arr[7]>>4&0x1)
        srcdata.append(arr[7]>>2&0x3)
        srcdata.append(arr[7]&0x3)
        srcdata.append(arr[8]>>7&0x1)
        srcdata.append(arr[10])
        crc=PROJ_CHK_SAE_J1850_0x1D(srcdata)
        arr[11]=crc

    if cfg.PROJ_E2E_TYPE==E2E_P01_06: 
        srcdata=list()
        if (arr[6]&0xf)%2==0 :
           srcdata.append(cfg.DataID_L)
        else:
           srcdata.append(cfg.DataID_H) 
        srcdata.append(arr[2]&0xf)
        srcdata.append(arr[3])
        srcdata.append(arr[6])
        crc=PROJ_CHK_SAE_J1850_0x1D(srcdata)
        arr[7]=crc

    if cfg.PROJ_E2E_TYPE==E2E_P01_07: 
        srcdata=list()
        if (arr[6]&0xf)%2==0 :
           srcdata.append(cfg.DataID_L)
        else:
           srcdata.append(cfg.DataID_H) 
        srcdata.append(arr[0]&0x3)
        srcdata.append(arr[6])
        crc=PROJ_CHK_SAE_J1850_0x1D(srcdata)
        arr[7]=crc

    if cfg.PROJ_E2E_TYPE==E2E_P01_08: 
        srcdata=list()
        if (arr[6]&0xf)%2==0 :
           srcdata.append(cfg.DataID_L)
        else:
           srcdata.append(cfg.DataID_H) 
        srcdata.append(arr[2])
        srcdata.append(arr[6]>>6)
        srcdata.append(arr[6]&0xf)
        crc=PROJ_CHK_SAE_J1850_0x1D(srcdata)
        arr[7]=crc

    if cfg.PROJ_E2E_TYPE==E2E_CRC16: 
        srcdata=list()
        for i in range(len(arr)-5):
          srcdata.append(arr[i])  
        crc=Crc_CalculateCRC16(srcdata)
        arr[len(arr)-5]=crc.value>>8
        arr[len(arr)-4]=crc.value&0xff

    #+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

CanCalcE2eCb  = CFUNCTYPE(None,c_char_p,c_uint32,c_int32,POINTER(c_char),c_uint32)

def PROJ_CHK_SAE_J1850_0x1D(data:list) :
    calcrc=CalCrc8(0x1d,0xff)
    return calcrc.calculateCrc8(data,0xff)

def Crc_CalculateCRC16(data:list):
    crc16=CalCrc16(0x1021,0x0)
    return crc16.calculateCrc16(data,0xffff)

#
def CalcE2EToData(frameName:c_char_p,canid:c_uint32,rollingCount:c_int32,data:bytearray):
    ptr, length = data.buffer_info()
    c_data = (ctypes.c_uint8 * length).from_address(ptr)
    calcE2eCallback(frameName,canid,rollingCount,c_data,length)
