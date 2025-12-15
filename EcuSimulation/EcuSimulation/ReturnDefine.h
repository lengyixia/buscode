#pragma once
//函数返回类型定义
typedef enum EcuReturn {
    ECU_FAILED=-1,
    ECU_SUCCECUS                = 0,    // 操作成功
    ECU_INVALID_ARGUMENT       = 1,    // 无效参数
    ECU_OUT_OF_MEMORY          = 2,    // 内存不足
    ECU_IO_ERROR              = 3,    // 通用I/O错误
    ECU_NETWORK_UNCONNECTED      = 4,    // 网络故障

    // 文件系统相关错误 (100-199)
    ECU_FILE_NOT_FOUND        = 100,  // 文件不存在
    ECU_FILE_ACCECUS_DENIED    = 101,  // 文件访问被拒绝

    // 网络相关错误 (200-299)
    ECU_NET_TIMEOUT           = 200,  // 网络超时
    ECU_NET_CONN_ABORTED      = 201,  // 连接中断

    ECU_UNKNOWN_ERROR         = 999   // 未知错误
} EcuReturn;
