import sys
import os
from pathlib import Path
current_dir = os.path.dirname(os.path.abspath(__file__))
current_dir_path = Path(current_dir)
module_dir = current_dir_path.parent.parent.parent
print(str(module_dir))
sys.path.append(str(module_dir))
sys.path.append(str(module_dir) + "/" + "PythonLib")

"""
Demo功能：
1. 展示使用SDeviceLib发送自定义的FlexRay消息
2. 初始化库并启动驱动程序
3. 使能通道fr1
4. 启动接收线程
5. 启动发送线程发送自定义消息
6. 发送完成后结束线程
7. 关闭端口，退出库

运行条件：
1. 连接上鼎煜汽车仿真设备并打开SDeviceManager
2. 有可用的fr1通道（需能自组网的5282盒子）
3. 运行环境：Python 3.x（需安装对应的依赖库）
"""
import threading
from PythonLib.WizbusGlobal import *
from PythonLib.WizbusLin import *

g_sendfinished = threading.Event() # 用于结束接收线程
'''
 * @brief sendData 发送消息线程,发送20帧自定义消息和数据库中的消息
 * @param channelName 通道名称
'''

def send_data(linchn: WizbusLIN):
    
