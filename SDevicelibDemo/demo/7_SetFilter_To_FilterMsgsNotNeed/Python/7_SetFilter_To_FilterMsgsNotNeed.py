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
# 1. 展示对CAN通道接收到的消息使用ID进行过滤
# 2. 初始化库并启动驱动程序
# 3. 向总线安装消息过滤器
# 4. 清空接收队列
# 5. 接收1000帧消息，从控制台查看是否实现了过滤效果
# 6. 关闭通道，退出库

# 运行条件：
# 1. 连接上鼎煜汽车Wizbus盒子并打开iEngine
# 2. 存在名称为CAN1和CAN2的两个通道，且可互相通信
# 3. 先运行cyclicMessage demo从CAN1发送周期性消息
# 4. CAN和LIN的消息过滤方式一样，以CAN为例
# 5. 运行环境：Python 3.x（需匹配相关库的版本要求）

'''
 * @brief openCanChannel 打开用于诊断的端口并设置总线参数
 * @param channelName 通道名
 * @return 成功返回0，失败返回其他
'''
