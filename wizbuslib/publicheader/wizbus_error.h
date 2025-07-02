#ifndef WIZBUS_ERROR_H
#define WIZBUS_ERROR_H

//wd_sdk函数操作返回结果定义
#define SUCCESS                              0
#define NO_PORT_FOUND                       -1             //未找到端口（或因端口名输入错误导致查不到端口）
#define PORT_NOT_OPEN                       -2             //端口未打开
#define NO_DEVICE_FOUND                     -3             //未找到设备
#define IENGINE_CONNECT_FAIL                -4             //连接IENGINE失败
#define NO_MESSAGE_RECIEVED                 -5             //在读取消息时，在waittime时间内未收到任何消息
#define DEVICE_NOT_SUPORT                   -6             //下位机不支持此功能
#define LAUCH_IENGINE_FAIL                  -7             //下位机不支持此功能
#define INIT_SPDLOG_FAIL                    -8             //
#define NOT_ENOUGH_MSG_RECV_IN_TIME         -9             //在等待时间内没收取到足够的消息

//ERROR
#define ERR_OPERATE_NOT_MATCH_PROTOCOL      -100              //打开（或操作）端口时，端口和协议不匹配
#define ERR_FUNCTION_WRONG_PARAMIT          -101             //函数参数输入错误,如数据超范围，野指针等
#define ERR_NO_ENOUGH_SPACE                 -102             //函数需要传出数据时，用户预分配空间不足
#define ERR_NO_ENOUGH_MEMORY                -103             //内存不足（系统内存不足，申请内存失败）
#define ERR_DEVICE_RESPONSE_TIMEOUT         -104             //发送命令给下位机时，命令应答超时
#define ERR_DEVICE_EXEC_COMMAND_FAIL        -105             //下位机执行命令出错
#define ERR_DEVICE_RESPONSE_INVALID         -106             //下位机回复的数据格式错误
#define ERR_PARA_NOT_CONFIGURED             -107             //参数未配置
#define ERR_INVALID_HANDLE                  -108            //无效的HANDEL
#define ERR_TOO_MANY_HANDLE_CREATED         -109            //HANDLE 数量过多,最多允许同时创建16个handle
#define ERR_TOO_MANY_FR_MSG                 -110            //当一个Flexray端口fr消息数量超过最大时，返回此错误

#define ERR_BLF_CREATE_FAIL                 -111            //创建blf handle失败
#define ERR_BLF_FRAME_TYPE                  -112            //传入错误的帧类型
#define ERR_BLF_WRITE_FRAME                 -113            //写入blf文件失败
#define ERR_COMPRESSION_FAILED              -114            //压缩ipv6地址失败
#define ERR_DATA_DETRYPT_ERROR              -115            //数据加密校验失败
#define ERR_INDEX_NOT_SUPPORT               -116            //下位机不支持该index

//FR_FIBEX
#define NAME_NOT_FOUND_IN_DATABASE          -120          //在数据库中没找帧/节点名
#define LOAD_DLL_ERROR                      -121             //加载DLL动态库错误
#define GET_DLL_FUNC_ERROR                  -122             //查找DLL中函数错误
#define OPEN_DATABASE_FILE_FAIL                -123          //打开数据库失败
#define DATABASE_NOT_LOADED                    -124          //未加载数据库
#define WRITE_FILE_FAIL                     -125             //写入文件错误
#define DATABASE_PARSE_FAIL                    -126          //文件解析失败
#define VALUE_OVER_RANGE                    -127             //值超出范围
#define DATABASE_ALREADY_LOADED                -128             //端口已经加载数据库
#define SIGNAL_NAME_NOT_FOUND   -129             //信号名没找到

//LIN  Schedule
#define SCHEDULE_NOT_FOUND       -201
#define SCHEDULE_IS_EMPTY       -202

//E2E
#define FRAME_E2E_OPTION_NOT_CONFIG   -301             //E2E参数没配置
#define FRAME_E2ESIG_NAME_NOT_FOUND   -302             //E2E参数没配置
#define FIND_SIGS_TO_CAL_FAIL   -303             //
#define FRAME_ROLLSIG_NAME_NOT_FOUND   -304             //

#endif // WIZBUS_ERROR_H
