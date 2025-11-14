import sys
import os
from pathlib import Path
current_dir = os.path.dirname(os.path.abspath(__file__))
current_dir_path = Path(current_dir)
module_dir = current_dir_path.parent.parent.parent
print(str(module_dir))
sys.path.append(str(module_dir))
sys.path.append(str(module_dir) + "/" + "PythonLib")

# Demo功能：
# 1. 展示发送CAN消息，并使用通道名或者句柄句柄柄方式接收消息。使用一个句柄可以同时接收多个通道的消息，
#    用户可以根据实际需求选择使用哪种方式。
# 2. 初始化库并启动驱动程序
# 3. 打开CAN1、CAN2两个通道，并设置通信参数
# 4. 将CAN1、CAN2绑定到一个句柄上
# 5. 启动使用句柄接收消息的子线程
# 6. 启动发送消息的子线程
# 7. 启动使用通道名接收消息的子线程
# 8. 等待发送和接收完成
# 9. 等待子线程结束
# 10. 关闭CAN1、CAN2，退出库

# 运行条件：
# 1. 连接上鼎煜汽车Wizbus盒子并打开iEngine
# 2. 存在名称为CAN1和CAN2的两个通道，且可互相通信
# 3. 运行环境：Python 3.x（需匹配相关库的版本要求）

from PythonLib.WizbusGlobal import *
from PythonLib.WizbusCAN import *
import threading

# 线程安全的停止标志（初始为未触发状态）
stop_flag = threading.Event()

