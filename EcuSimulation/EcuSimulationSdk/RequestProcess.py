import ctypes
from ctypes import c_char_p, c_uint32, c_uint16, c_uint8, c_int, c_int64, CFUNCTYPE, c_int32, c_uint64, POINTER

from EcuSimulation import EcuSimulation
from Global import FrameType

# DOIP帧类型处理函数合集

def header_negative_response(nack_code:bytes):
    negative_response =b"\x02\xfd\x00\x00\x00\x00\x00\x01" + nack_code
    EcuSimulation.send_tcp_raw_data(negative_response)
    if nack_code == b'\x00' or nack_code == b'\x04':
        #EcuSimulation.disconnect_from_host()
       print("Wrong protocol header.")

def is_valid_doip_protocol_version(protocol_version:bytes):
    if protocol_version[0]!=(~protocol_version[1])&0xff:
        print("Invalid DoIP protocol version.")
        header_negative_response(b'\x00')
        return False
    else:
        return True
    
def is_available_frame_type(frame_type: bytes) -> bool:
    frame_type_int = int.from_bytes(frame_type, byteorder='big')
    if  any(frame_type_int == item.value for item in FrameType):
        return True
    else:
        print("Invalid Frame type.")
        header_negative_response(b'\x01')
        return False
    
def is_valid_payload_length(header: bytes):
    payload_length=int.from_bytes(header[4:8], byteorder='big',signed=False)
    if payload_length == len(header) - 8:

        return True
    else:
        print("Invalid Payload length.")
        header_negative_response(b'\x04')
        return False

def is_valid_header(header:bytes):
    if len(header) < 8:
        print("Header length is less than 8 bytes.")
        header_negative_response(b'\x02')
        return False
    
    if not is_valid_doip_protocol_version(header):
        return False
    
    is_valid_frame=is_available_frame_type(header[2:4])
    if not is_valid_frame:
        return False
    
    if not is_valid_payload_length(header):
        return False
    
    return True


def activity_response(request_data):
    request_external_sa=request_data[8:11]
    response=b"\x02\xfd\x00\x06\x00\x00\x00\x00\x09" + request_external_sa
    ecu_ta = EcuSimulation.get_logic_target_address().to_bytes(2, 'big')
    ecu_sa = EcuSimulation.get_logic_source_address().to_bytes(2, 'big')
    response += ecu_sa

    if ecu_ta!=request_external_sa:
        response+=b"\x00\xff\xff\xff\xff"
        EcuSimulation.send_response(response)
    elif ecu_ta==request_external_sa:
        response+=b"\x10\xff\xff\xff\xff"
        EcuSimulation.send_response(response)

def diagnostic_response(request_data):
    frame_type= request_data[2:4]
    request_sa = request_data[8:10]
    request_ta = request_data[10:12]
    ecu_ta = EcuSimulation.get_logic_target_address().to_bytes(2, 'big')
    ecu_sa = EcuSimulation.get_logic_source_address().to_bytes(2, 'big')
    ack_code= b'\x00'  # Default ACK code
    print(f"Request SA: {request_sa.hex()}, Request TA: {request_ta.hex()}")
    print(f"ECU SA: {ecu_sa.hex()}, ECU TA: {ecu_ta.hex()}")
    if int.from_bytes(request_sa, byteorder='big') != int.from_bytes(ecu_ta, byteorder='big'):
        print("Source Address does not match ECU Target Address.")
        ack_code = b'\x02' 
    elif int.from_bytes(request_ta, byteorder='big') != int.from_bytes(ecu_sa, byteorder='big'):
        print("Target Address does not match ECU Source Address.")
        ack_code = b'\x03'

    print(f"Acknowledgment Code: {ack_code.hex()}")
    if(ack_code==b"\x00"):
        diagnostic_data= request_data[12:]

        if EcuSimulation.has_auto_response(diagnostic_data):
            payload=ecu_sa + ecu_ta + ack_code
            payload_len= len(payload).to_bytes(4, 'big')
            positive_response= b"\x02\xfd\x80\x02"+payload_len+payload
            print(f"auto Positive Response: {positive_response.hex()}")
            EcuSimulation.send_response(positive_response)#肯定响应

            uds_data=EcuSimulation.get_auto_response(diagnostic_data)
            payload = ecu_sa + ecu_ta + uds_data
            payload_len = len(payload).to_bytes(4, 'big')
            response = b"\x02\xfd\x80\x01"+payload_len + payload
            print(f"auto Response: {response.hex()}")
            EcuSimulation.send_response(response)#响应数据
        else:
            payload=ecu_sa + ecu_ta + ack_code
            payload_len= len(payload).to_bytes(4, 'big')
            positive_response= b"\x02\xfd\x80\x02"+payload_len+payload
            print(f"Positive Response: {positive_response.hex()}")
            EcuSimulation.send_response(positive_response)#肯定响应

            uds_data = b"\x50\x02"  # response[0] is the length of the response
            payload = ecu_sa + ecu_ta + uds_data
            payload_len = len(payload).to_bytes(4, 'big')
            response = b"\x02\xfd\x80\x01"+payload_len + payload
            print(f"Response: {response.hex()}")
            EcuSimulation.send_response(response)#响应数据

    else:
        payload= ecu_sa + ecu_ta + ack_code
        payload_len = len(payload).to_bytes(4, 'big')
        negative_response = b"\x02\xfd\x80\x03"+ payload_len + payload + ack_code
        print(f"Negative Response: {negative_response.hex()}")
        EcuSimulation.send_response(negative_response)

def online_response(request_data):
    request_external_sa = request_data[8:11]
    
    ecu_ta = EcuSimulation.get_logic_target_address().to_bytes(2, 'big')

    if ecu_ta!=request_external_sa:
        response=b"\x02\xfd\x00\x06\x00\x00\x00\x09\x00\xff\xff\xff\xff"
        EcuSimulation.send_response(response)
    elif ecu_ta==request_external_sa:
        ecu_sa = EcuSimulation.get_logic_source_address().to_bytes(2, 'big')
        response=b"\x02\xFD\x00\x08\x00\x00\x00\x02"+ecu_sa
        EcuSimulation.send_response(response)

def edit_request_data(request_data: bytes):
    payload_length=int.from_bytes(request_data[4:8], byteorder='big',signed=False)
    frame_type= request_data[2:4]
    request_sa = request_data[8:10]
    request_ta = request_data[10:12]
    print(f"Request SA: {request_sa.hex()}, Request TA: {request_ta.hex()}")
    print(f"Frame Type: {frame_type.hex()}, Payload Length: {payload_length}")

    ba = bytearray(request_data)
    ba[8:10] = b'\xee\xff'  # 替换索引8和9的两个字节
    ba[10:12] = b'\xcc\xdd'  # 替换索引10和11的两个字节
    new_request_data = bytes(ba)
    print("original Request Data:", request_data.hex())
    print("Modified Request Data:", new_request_data.hex())
    ret=EcuSimulation.send_tcp_raw_data(new_request_data)
    print("Send modified request data:", ret)
