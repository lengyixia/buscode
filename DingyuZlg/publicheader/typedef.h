#ifndef TYPEDEF_H
#define TYPEDEF_H
#include <iostream>
#include <map>

#define DEVICE_SERIAL_LEN 16

typedef unsigned char      BYTE;
typedef unsigned int       UINT;
typedef unsigned long      ULONG;
typedef unsigned long long UINT64;
typedef unsigned short     USHORT;
typedef unsigned char      UCHAR;

typedef struct xl_device {
    char serial[DEVICE_SERIAL_LEN];
    std::map<unsigned char,std::string> canChnName;  //can通道名字对应index
    std::map<unsigned char,std::string> linChnName;  //lin通道名字对应index
} xl_device_t;


#define ZLG_FUNC_PARA_ABIT "canfd_abit_baud_rate"
#define ZLG_FUNC_PARA_DBIT "canfd_dbit_baud_rate"
#define ZLG_FUNC_FILTER_MODE "filter_mode"
#define ZLG_FUNC_FILTER_START "filter_start"
#define ZLG_FUNC_FILTER_END "filter_end"
#define ZLG_FUNC_FILTER_ENABLE "filter_ack"      //使能滤波
#define ZLG_FUNC_FILTER_CLEAR "filter_clear"      //清除滤波

#define ZLG_INITERNAL_RESISTANCE "initenal_resistance"      //终端电阻
#define ZLG_AUTO_SEND "auto_send"      //添加周期消息
#define ZLG_AUTO_SEND_CANFD "auto_send_canfd"      //添加周期消息
#define ZLG_APPLY_AUTO_SEND "apply_auto_send"      //添加周期消息
#define ZLG_CLEAR_AUTO_SEND "clear_auto_send"      //添加周期消息

#define ZLG_GET_AVAILABLE_COUNT "get_device_available_tx_count" //获取队列发送可用缓冲
#define ZLG_CLEAR_DELAY_SEND_QUEUE "clear_delay_send_queue" //清空队列发送

#define ZLG_BAUD_RATE "baud_rate"      //波特率
#define ZLG_SET_CN "set_cn" //设置自定义序列号
#define ZLG_GET_CN "get_cn" //获取自定义序列号
#define ZLG_GET_BUSLOAD "get_bus_usage" //获取总线利用率

#define ZLG_PORT "work_port" //设置端口号
#define ZLG_DEVICE_RECV_MERGE "set_device_recv_merge"   //设置合并接收模式
#define ZLG_GET_DEVICE_RECV_MERGE "get_device_recv_merge" //获取合并接收模式状态

#define ZLG_GET_AUTOSEND_COUNT "get_auto_send_can_count" //获取can周期性消息数
#define ZLG_GET_AUTOSEND_DATA "get_auto_send_can_data" //获取can周期性消息数据列表
#define ZLG_GET_AUTOSEND_CANFD_COUNT "get_auto_send_canfd_count" //获取canfd周期性消息数
#define ZLG_GET_AUTOSEND_CANFD_DATA "get_auto_send_canfd_data" //获取can周期性消息数据列表
//尚未实现
#define ZLG_SEND_TYPE "send_type"      //字段定义未知
#define ZLG_BAUDRATE_CUSTOM "baud_rate_custom"      //自定义波特率
#define ZLG_CANFD_STANDARD "canfd_standard"      //0 CANFD ISO   1:CANFD BOSH(博世标准)
#define ZLG_TX_TIMEOUT "tx_timeout" //通道发送超时时间
#define ZLG_IP "ip" //设置ip地址



#endif // TYPEDEF_H
