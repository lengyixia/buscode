#ifndef WIZBUS_ERROR_H
#define WIZBUS_ERROR_H

//wd_sdk函数操作返回结果定义
#define WIZBUS_NO_ERROR                 0
#define PORT_NOT_MATCH_PROTOCOL         -1              //打开（或操作）端口时，端口和协议不匹配
#define PORT_NOT_OPEN                   -2              //端口未打开
#define FUNCTION_INPUT_PARAMIT_ERROR    -3              //函数参数输入错误
#define NO_ENOUGH_SPACE                 -4              //接收数据数组空间不足
#define PORT_NOT_FOUND                  -5              //端口不存在(端口名错误)
#define NO_ENOUGH_MEMORY                -6              //内存不足（系统内存不足，申请内存失败）
#define IENGINE_NOT_CONNECT             -7              //未连接到IENGINE
#define NO_MESSAGE_RECV_IN_WAIT_TIME    -8              //在读取消息时，在waittime时间内未收到任何消息
#define INVALID_COMMAND                 -9              //无效的命令
#define COMMAND_RESPONSE_TIMEOUT        -10             //发送命令给下位机时，命令应答超时
#define PORT_ALREADY_OPEN               -11             //端口不能重复打开
#define UNKNOWN_PROTOCOL                -12             //未知的协议
#define IENGINE_NOT_OPEN                -13             //IENGINE 软件未打开
#define NO_VALID_PORT_FIND_ONLINE       -14             //未发现任何可用端口
#define DEVICE_EXEC_COMMAND_ERROR       -15             //下位机执行命令出错
#define RESPONSE_TOO_SHORT              -16             //命令执行结果回复太短
#define DEVICE_RESPONSE_DATA_NOT_MATCH  -17             //下位机回复数据不匹配
#define DEVICE_RESPONSE_DATA_NOT_ENOUGH -18            //下位机回复数据字节数不足
#define PARA_NOT_CONFIGURED             -19            //参数没设定
#define INVALID_HANDLE                  -20            //无效的HANDEL
#define TOO_MANY_HANDLE                 -21            //HANDLE 数量过多
#define DEVICE_NOT_FOUND                -22            //设备不存在

#endif // WIZBUS_ERROR_H
