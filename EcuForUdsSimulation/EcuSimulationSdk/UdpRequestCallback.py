import ctypes
import binascii
from EcuSimulation import EcuSimulation
from Global import FrameType
from RequestProcess import is_available_frame_type, is_valid_header, activity_response, diagnostic_response, online_response

# UDP请求帧处理回调函数样例，供用户参考编写自己的回调函数

def udp_request_callback(host_ip: bytes, host_ip_len: int, host_port: int, data, data_len: int):
    print(f"收到UDP请求来自 {host_ip.decode('utf-8')}:{host_port}")
    print(f"请求数据长度: {data_len}")
    request_data=ctypes.string_at(data, data_len)
    print(f"request_data: {request_data.hex()}, length: {data_len}")
    if len(request_data) < 8:
        format_error_str = "02FD000000000100"
        format_error_array = binascii.unhexlify(format_error_str)
        ret = EcuSimulation.send_udp_raw_data(format_error_array)
        print("send ret:", ret)
        print("Frame length wrong:"+request_data.hex())
        return
    
    if  not is_valid_header(request_data):
        format_error_str = "02FD000000000100"
        format_error_array = binascii.unhexlify(format_error_str)
        ret = EcuSimulation.send_udp_raw_data(format_error_array)
        print("Wrong protocol header:"+ request_data.hex())
        return
    
    frame_type = request_data[2:4]
    frame_type_int = int.from_bytes(request_data[2:4],byteorder='big', signed=False)
    if not is_available_frame_type(frame_type):
        unknow_frame_type_str = "02FD000000000101"
        unknow_frame_type_array = binascii.unhexlify(unknow_frame_type_str)
        ret = EcuSimulation.send_udp_raw_data(unknow_frame_type_array)
        print("send ret:", ret)
        print("Unknown frame type:"+ frame_type.hex())
        return

    elif frame_type_int == FrameType.EidType.value:
        request_eid=request_data.right(6)
        if EcuSimulation.get_eid() != request_eid:
            print("Get unknown EID:"+ request_eid.hex())
            return
    
    elif frame_type_int == FrameType.VinType.value:
        if EcuSimulation.get_vin()  != request_data.right(17):
            print("Get unknown VIN:"+ request_data.right(17).hex())
            return
    
    elif frame_type_int == FrameType.NodeType.value:
        response = "02FD400200000003010101"
        resp_array =  binascii.unhexlify(response)
        ret = EcuSimulation.send_udp_raw_data(resp_array)
        print("NodeType send ret:", ret)
        return

    
    elif frame_type_int == FrameType.DiagnosticPowerMode.value:
        response = "02FD40040000000101"
        resp_array =  binascii.unhexlify(response)
        ret = EcuSimulation.send_udp_raw_data(resp_array)
        print("DiagnosticPowerMode send ret:", ret)
        return
    
    response = binascii.unhexlify("02fd000400000020")
    response+=EcuSimulation.get_vin().encode()
    response+=EcuSimulation.get_logic_source_address().to_bytes(2, 'big')
    response+=binascii.unhexlify(EcuSimulation.get_eid().encode())
    response+=binascii.unhexlify(EcuSimulation.get_gid().encode())
    response+=EcuSimulation.get_further_action().to_bytes(1, 'big')
    
    ret= EcuSimulation.send_udp_raw_data(response)
    print("vehicle announce data:", response.hex())
    print("vehicle announce send ret:", ret)
