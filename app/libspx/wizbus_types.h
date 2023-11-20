#ifndef WIZBUS_TYPES_H
#define WIZBUS_TYPES_H

//#include <QtCore/qglobal.h>
#ifndef Q_DECL_EXPORT
#  define Q_DECL_EXPORT     __declspec(dllexport)
#  define Q_DECL_IMPORT     __declspec(dllimport)
#endif

#if defined(SPXLIB_LIBRARY)
#  define WB_SHARED_EXPORT Q_DECL_EXPORT
#else
#  define WB_SHARED_EXPORT Q_DECL_EXPORT
#endif

#define SET_BIT(data, bit) 			(data) = (data)|(1<<(bit))
typedef enum LINE_NUM:unsigned char
{
    LINE_CAN=0 ,
    LINE_LIN=1 ,
    LINE_FLEXRAY=2 ,
    LINE_ETHERNET=3,
    LINE_OTHER=0xff
}LINE_NUM_T;

typedef enum Protocol_T:unsigned char{
    CAN=0xA0,
    ISO15765 =0xA2, //CAN诊断
    LIN=0xA3,
    ETHERNET=0xA4,
    FLEXRAY=0xa5,
    DOLIN=0xa6,   //LIN诊断
    GLOBAL=0xAF,
    UNKNOWN=0Xff
}PROTOCOL_TYPE;

typedef char wb_int8_t;
typedef unsigned char wb_uint8_t;
typedef short wb_int16_t;
typedef unsigned short wb_uint16_t;
typedef int wb_int32_t;                 ///< 32-bit integer
typedef unsigned int wb_uint32_t;       ///< 32-bit unsigned integer
typedef long long wb_int64_t;
typedef unsigned long long wb_uint64_t;
typedef float wb_float32_t;

typedef void (*PortInfoCallBack)(const wb_int8_t*);
typedef void (*DevRawDataCallBack)(const wb_uint8_t*,wb_int16_t len);
typedef PortInfoCallBack DevInfoCallBack;
//接收负载率的回调函数
typedef void (*BusLoadCallBack)(float rate,double time,char* portname);
//读取错误帧的回调函数
typedef void (*BusErrorCallBack)(wb_uint8_t rxnum,wb_uint8_t txnum,wb_uint32_t lostNum,double time,char* portname);
//接收连接状态的回调函数
typedef void (*CommStateCallBack)(bool);
#ifdef _MSC_VER
#define STRNCPY strncpy_s
#else
#define STRNCPY strncpy
#endif



#endif // WIZBUS_TYPES_H
