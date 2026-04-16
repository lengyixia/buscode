#pragma once

namespace Core {
namespace Constants {

#define STRINGIFY_INTERNAL(x) #x
#define STRINGIFY(x) STRINGIFY_INTERNAL(x)


#define APP_VERSION 1.3.2
/// @date: 2026.02.05 change by mahg
/// @brief:版本变更，修复一个退出时可能导致崩溃，导致有残留问题
/// 优化upgrade界面显示
/// @date: 2026.02.27 change by mahg
/// @brief:版本由V1.1.15升级到V1.2.0,添加IO板卡管理功能
/// @date: 2026.03.16 change by mahg
/// @brief:版本由1.2.0升级到1.2.1，添加A2B管理功能，优化UserClientManager中的MsgExiste
/// 修改TryGetMsg为GetUserMsgMaked，为智能指针添加删除器，在智能指针使用完毕后自动把指针添加到队列中（不删除内存）
/// 在CANConnManager中也添加一个内存buffer，实现向上的队列和向下的队列分离，避免多线程竞争
/// @date: 2026.03.19 change by mahg
/// @brief:版本由1.2.1升级到V1.2.2,修复设备插拔时会导致崩溃的bug
/// @date: 2026.03.24 change by mahg
/// @brief:版本由1.2.2升级为1.2.3：解决客户提的接收数据延迟的问题
/// @date: 2026.03.24 change by mahg
/// @brief:版本由1.2.3升级为1.2.4：xinlix USB 中下发数据的周期由10ms改为2ms，缩短数据延迟
/// 修复升级界面，箭头显示错误的问题
/// @date: 2026.03.24 change by mahg
/// @brief:版本由1.2.4升级为1.3.0：和SDK通信由QTcpSocket改用系统socket接口，服务器也改为用socket实现
/// @date: 2026.04.15 change by mahg
/// @brief:版本由1.3.0升级为1.3.1：canconnection.h77行默认为高速模式，由用户手动关闭高速模式
/// @date: 2026.04.16 change by mahg
/// @brief:1.3.1->1.3.2:修复发送诊断时，SDK收不到普通数据的问题，devclient 类recDevData Map同一个key重复insert
#define APP_VERSION_STR STRINGIFY(APP_VERSION)


const char * const APP_VERSION_LONG      = APP_VERSION_STR;
const char * const APP_AUTHOR            = "The Dingyu Company Ltd";
const char * const APP_YEAR              = "2024";

#ifdef APP_VERSION_DESCRIPTION
const char * const APP_VERSION_DESCRIPTION_STR = STRINGIFY(APP_VERSION_DESCRIPTION);
#else
const char * const APP_VERSION_DESCRIPTION_STR = "";
#endif

#ifdef APP_REVISION
const char * const APP_REVISION_STR      = STRINGIFY(APP_REVISION);
#else
const char * const APP_REVISION_STR      = "";
#endif

// changes the path where the settings are saved to
#ifdef APP_SETTINGSVARIANT
const char * const APP_SETTINGSVARIANT_STR      = STRINGIFY(APP_SETTINGSVARIANT);
#else
const char * const APP_SETTINGSVARIANT_STR      = "DyProject";
#endif


#undef APP_VERSION
#undef APP_VERSION_STR
#undef STRINGIFY
#undef STRINGIFY_INTERNAL

} // Constants
} // Core
