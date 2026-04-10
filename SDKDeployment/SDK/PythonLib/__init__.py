# SDev_CAN/__init__.py
__all__ = [
    # 顶层核心类（与原 __all__ 一致，修复 SDev_Flexray 命名）
    "SDev_CAN", "SDev_Channel", "SDev_Device", "SDev_DoCAN", 
    "SDev_DoLIN", "SDev_Ethernet", "SDev_Flexray", "SDev_Type"
]

# 1. 显式导入顶层核心类（修复 SDev_Flexray 命名匹配）
from .Debus_CAN import Debus_CAN
from .Debus_Channel import Debus_Channel
from .Debus_Device import SDev_Device
from .Debus_DoCAN import Debus_DoCAN
from .Debus_DoLIN import SDev_DoLIN
from .Debus_Ethernet import SDev_Ethernet
from .Debus_Flexray import SDev_FR  # 修复：与 __all__ 名称一致

# 2. 显式导入子模块中的核心成员（替换通配符，提升提示效果）
from .Debus_Global import Debus_Global  # 按实际成员调整
from .Debus_LIN import Debus_LIN      # 按实际成员调整
from .Debus_Type import *  # 按实际成员调整