#pragma once

namespace Core {
namespace Constants {

#define STRINGIFY_INTERNAL(x) #x
#define STRINGIFY(x) STRINGIFY_INTERNAL(x)

/// @date: 2026.02.02 change by mahg
/// @brief:version change:1.4.2->1.5.0
/// calcUdsKeyFromSeed 添加了iOptData参数
/// @date: 2026.03.25 change by mahg
/// @brief:升级到1.5.1
/// @date: 2026.03.25 change by mahg
/// @brief:升级到1.5.2:增加了SendMsgExt接口
/// @date: 2026.04.14 change by MAHG
/// @brief:升级到1.5.3:读取socket消息线程改为select 永久堵塞
/// @date: 2026.04.15 change by mahg
/// @brief:1.6.0 :修改devsetting中的wbSetiEngineHighSpeedEnable接口为SetDevDriverWorkMode，默认为高速模式
/// @date: 2026.04.16 change by mag
/// @brief:1.6.1:添加一个修改LIN调度表中数据的接口
/// @date: 2026.04.20 change by mahg
/// @brief:V1.7.0: 修改错误定义，修复一个错误码重复定义的问题，blf log错误改为700开始
/// 删除 set 数据库句柄接口，因为现在支持多种类型数据库，该接口比较难处理
///  dbmanager添加一个删除所有打开的数据库的接口，用于程序退出时给SDK调用
/// 修复了诊断接口中的一个bug，当7f 78和真实回复的数据间隔短时，无法及时收到真实回复数据。
#define APP_VERSION 1.7.0


#define APP_VERSION_STR STRINGIFY(APP_VERSION)


const char * const APP_VERSION_LONG      = APP_VERSION_STR;
const char * const APP_AUTHOR            = "The Dingyu Company Ltd";
const char * const APP_YEAR              = "2028";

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

#ifdef APP_COPY_SETTINGS_FROM_VARIANT
const char * const APP_COPY_SETTINGS_FROM_VARIANT_STR = STRINGIFY(APP_COPY_SETTINGS_FROM_VARIANT);
#else
const char * const APP_COPY_SETTINGS_FROM_VARIANT_STR = "Dingyu";
#endif


#undef APP_VERSION
#undef APP_VERSION_STR
#undef STRINGIFY
#undef STRINGIFY_INTERNAL

} // Constants
} // Core
