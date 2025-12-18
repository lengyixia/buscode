#ifndef LOG_H
#define LOG_H

#define SPDLOG_ENABLE

#ifdef SPDLOG_ENABLE
#define SPDLOG_ACTIVE_LEVEL SPDLOG_LEVEL_TRACE
#include "spdlog/spdlog.h"
#include "spdlog/fmt/bin_to_hex.h"
#include "spdlog/sinks/stdout_color_sinks.h" // or "../stdout_sinks.h" if no color needed
#include "spdlog/sinks/basic_file_sink.h"
#include "spdlog/sinks/rotating_file_sink.h"
#include "spdlog/sinks/msvc_sink.h"

//#define LOG_INFO(format, ...)   spdlog::info(format, ##__VA_ARGS__)
#else
#define SPDLOG_ACTIVE_LEVEL SPDLOG_LEVEL_OFF
//#define LOG_INFO(format, ...)
//#define LOG_DEBUG(format, ...)
//#define LOG_TRACE(format, ...)
#endif

#endif // LOG_H
