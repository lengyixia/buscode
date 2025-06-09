from enum import Enum
#定义一些全局常量和枚举类型

#DOIP请求帧类型
class FrameType(Enum):
    DenyType                  = 0x0000
    IdentifyType              = 0x0001
    EidType                   = 0x0002
    VinType                   = 0x0003
    VResponseType             = 0x0004
    ActivityType              = 0x0005
    ActivityResponse          = 0x0006
    OnlineType                = 0x0007
    OnlineResponseType        = 0x0008
    NodeType                  = 0x4001
    DiagnosticPowerMode       = 0x4003
    DiagnosticSessionControl  = 0x8001
    DiagnosticsResponse       = 0x8002
    DiagnosticsDenyResponse   = 0x8003

    def __int__(self):
        return self.value

    def __str__(self):
        return self.name
    
#SDK方法调用返回值定义
class EcuReturn(Enum):
    ECU_FAILED              = -1
    ECU_SUCCECUS            = 0     # 操作成功
    ECU_INVALID_ARGUMENT    = 1     # 无效参数
    ECU_OUT_OF_MEMORY       = 2     # 内存不足
    ECU_IO_ERROR            = 3     # 通用I/O错误
    ECU_NETWORK_UNCONNECTED = 4     # 网络故障

    # 文件系统相关错误 (100-199)
    ECU_FILE_NOT_FOUND      = 100   # 文件不存在
    ECU_FILE_ACCESS_DENIED  = 101   # 文件访问被拒绝

    # 网络相关错误 (200-299)
    ECU_NET_TIMEOUT         = 200   # 网络超时
    ECU_NET_CONN_ABORTED    = 201   # 连接中断

    ECU_UNKNOWN_ERROR       = 999   # 未知错误

    def __int__(self):
        return self.value

    def __str__(self):
        return self.name
    
    