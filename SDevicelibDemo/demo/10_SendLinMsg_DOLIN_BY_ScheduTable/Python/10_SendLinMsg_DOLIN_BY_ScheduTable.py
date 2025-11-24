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
1. 展示发送和接受ldf数据库中的LIN消息
2. 初始化库并启动驱动程序
3. 打开lin1 lin3两个通道，并设置通信参数
4. 使能两个通道接收消息
5. 加载数据库到两个通道，并设置通信参数
6. 将数据库中的消息使用master发送报头和slave发送数据的模式收发，循环收发一遍数据库中所有消息
7. 将数据库中的消息使用master发送报头和数据的模式，循环收发一边数据库中所有消息
8. 卸载通道上加载好的数据库
9. 关闭lin1 lin3 退出库

运行条件：
1. 连接上鼎煜汽车仿真设备并打开SDeviceManager
2. 有名称为lin1和lin3的两个通道且可互相通信
3. 运行环境：Python 3.x（需安装对应的依赖库）
"""
import threading
from PythonLib.SDev_LIN import *

g_sendfinished = threading.Event() # 用于结束接收线程
'''
 * @brief sendData 发送消息线程,发送20帧自定义消息和数据库中的消息
 * @param channelName 通道名称
'''

def openandconfigure_linchannel(name_list: [])
