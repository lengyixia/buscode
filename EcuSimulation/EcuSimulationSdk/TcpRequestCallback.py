from EcuSimulation import EcuSimulation
from Global import FrameType
from RequestProcess import *

# DOIP请求帧处理回调函数样例，供用户参考编写自己的回调函数

def tcp_request_callback(data, data_len:ctypes.c_uint64):
    request_data=ctypes.string_at(data, data_len)
    print(f"request_data: {request_data.hex()}, length: {data_len}")
    
    [protocol_version, frame_type, payload_length, source_address, target_address, payload]=EcuSimulation.split_request_frame(request_data)
    source_address = b"\x13\x02"
    target_address = b"\x0E\x81"
    return_frame = EcuSimulation.combine_request_frame([protocol_version, frame_type, payload_length, source_address, target_address, payload])
    print(f"return_frame: {return_frame.hex()}, length: {len(return_frame)}")
    EcuSimulation.send_tcp_raw_data(return_frame)

    edit_request_data(request_data)
    
    if not is_valid_header(request_data):
        return
    
    frame_type = int.from_bytes(request_data[2:4],byteorder='big', signed=False)
    if frame_type==FrameType.ActivityType.value:
        print("Received Activity Response")
        activity_response(request_data)
    elif frame_type == FrameType.DiagnosticSessionControl.value:
        print("Received Diagnostic Session Control")
        diagnostic_response(request_data)
    elif frame_type == FrameType.OnlineType.value:
        print("Received Online Request")
        online_response(request_data)


    
    