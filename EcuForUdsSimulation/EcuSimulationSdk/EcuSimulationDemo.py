import ctypes
from ctypes import c_char_p, c_uint32, c_uint16, c_uint8, c_int, c_int64, CFUNCTYPE, POINTER
import time
import msvcrt  # For Windows keyboard input

from EcuSimulation import EcuSimulation
from TcpRequestCallback import tcp_request_callback
from UdpRequestCallback import udp_request_callback


def set_ecu_parameters():
    ret=EcuSimulation.set_logic_source_address(0x1301)
    current_source_address = EcuSimulation.get_logic_source_address()
    print("Current SA:",current_source_address)
    
    ret=EcuSimulation.set_logic_target_address(0x0E80)
    current_target_address = EcuSimulation.get_logic_target_address()
    print("Current TA:",current_target_address)
    
    ret=EcuSimulation.set_eid("112233445566")
    current_eid = EcuSimulation.get_eid()
    print("Current EID:", current_eid)
    
    EcuSimulation.set_gid("AABBCCDDEEFF")
    current_gid = EcuSimulation.get_gid()
    print("Current GID:", current_gid)
    
    EcuSimulation.set_vin("VIN12345678901234")
    current_vin = EcuSimulation.get_vin()
    print("Current VIN:", current_vin)
    
    EcuSimulation.set_further_action(0x00)
    current_fa=EcuSimulation.get_further_action()
    print("Current Further Action:", current_fa)
    
    ret=EcuSimulation.set_tcp_bind("192.168.99.100", 0)
    print("TCP Bind Result:", ret)
    ret=EcuSimulation.set_udp_bind("192.168.99.100", 7777)
    print("UDP Bind Result:", ret)
    
    ret=EcuSimulation.set_tcp_request_callback(tcp_request_callback)
    print("TCP Request Callback Set:", ret)
    ret=EcuSimulation.set_udp_request_callback(udp_request_callback)
    print("UDP Request Callback Set:", ret)
    
    ret=EcuSimulation.set_udp_host("192.168.99.100", 13400)
    print("UDP Host Set:", ret)
    #EcuSimulation.set_udp_host("198.18.36.1", 13400)
    #EcuSimulation.connect_to_host("198.18.36.1", 13400)
    #EcuSimulation.connect_to_host_by_timer("198.18.36.1", 13400,2,3)

def example_function():
    test_data = b"\x02\xF1\x80\x03\x00\x00\x00\x05"
    ret=EcuSimulation.send_tcp_raw_data(test_data)
    print("example_function:", ret)

def example_function_2():
    test_data = b"\x02\xF1"
    ret=EcuSimulation.send_tcp_raw_data(test_data)
    print("example_function_2:", ret)

    udp_raw_data = b"\x02\xF1\x80\x03\x00\x00\x00\x06\x11\x22\x33\x44"
    ret=EcuSimulation.send_udp_raw_data(udp_raw_data)
    print("Send UDP Raw Data:", ret)

if __name__ == "__main__":
    dll_path = r".\libEcuSimulation.dll"
    EcuSimulation.load_dll(dll_path)
    EcuSimulation.ecu_init()
    set_ecu_parameters()
    
    timer=None

    while True:
        if msvcrt.kbhit():  # Check if a key was pressed
            key = msvcrt.getch().decode('utf-8').lower()
            if key == 'a':
                response_data = b"\x02\xF1\x80\x03\x00\x00\x00\x06\x11\x22\x33\x44"
                ret=EcuSimulation.send_response(response_data)
                print(ret)

            if key == 'c':
                #ret=EcuSimulation.connect_to_host_by_timer("198.18.36.1", 13400)
                ret=EcuSimulation.connect_to_host_by_timer("192.168.99.100", 13400)
                if ret:
                    timer = EcuSimulation.start_timer(example_function, excution_time=0, period=1)

            if key == 'v':
                ret=EcuSimulation.send_vehicle_announce()
                print("Send Vehicle Announce:", ret)

            if key == 'u':
                udp_raw_data = b"\x02\xF1\x80\x03\x00\x00\x00\x06\x11\x22\x33\x44"
                ret=EcuSimulation.send_udp_raw_data(udp_raw_data)
                print("Send UDP Raw Data:", ret)

            if key == 't':
                test_data = b"\x02\xF1\x80\x03\x00\x00\x00\x05"
                ret=EcuSimulation.send_tcp_raw_data(test_data)
                print(ret)

            if key == 's':
                EcuSimulation.stop_timer(timer)

            if key == 'q':
                break
        time.sleep(0.1)  # Small delay to reduce CPU usage
    
    EcuSimulation.disconnect_from_host()
    EcuSimulation.ecu_exit()