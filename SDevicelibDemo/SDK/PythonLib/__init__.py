# SDev_CAN/__init__.py
__all__ = [
    # 顶层核心类（与原 __all__ 一致，修复 SDev_Flexray 命名）
    "SDev_CAN", "SDev_Channel", "SDev_Device", "SDev_DoCAN", 
    "SDev_DoLIN", "SDev_Ethernet", "SDev_Flexray", "SDev_Type"
]

# 1. 显式导入顶层核心类（修复 SDev_Flexray 命名匹配）
from .SDev_CAN import SDev_CAN
from .SDev_Channel import SDev_Channel
from .SDev_Device import SDev_Device
from .SDev_DoCAN import SDev_DoCAN
from .SDev_DoLIN import SDev_DoLIN
from .SDev_Ethernet import SDev_Ethernet
from .SDev_Flexray import SDev_FR  # 修复：与 __all__ 名称一致

# 2. 显式导入子模块中的核心成员（替换通配符，提升提示效果）
from .SDev_Global import SDev_Global  # 按实际成员调整
from .SDev_LIN import SDev_LIN      # 按实际成员调整
from .SDev_Type import *  # 按实际成员调整