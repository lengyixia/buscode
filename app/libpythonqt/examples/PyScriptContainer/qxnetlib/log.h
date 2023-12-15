#ifndef LOG_H
#define LOG_H

#ifdef QXNETLIB_STATIC

//#include "qapplogging.h"
#include <QDebug>

#define QLOG_ERROR()        qError()
#define QLOG_WARNING()      qWarning()
#define QLOG_INFO()         qInfo()
#define QLOG_DEBUG()        qDebug()
#define QLOG_TRACE()        qDebug()

#else // QXNETLIB_STATIC
#include "logger.h"
#if 0
#define QLOG_ERROR()        Log(Logger::LogLevel::ErrorLevel)
#define QLOG_WARNING()      Log(Logger::LogLevel::WarnLevel)
#define QLOG_INFO()         Log(Logger::LogLevel::InfoLevel)
#define QLOG_DEBUG()        Log(Logger::LogLevel::DebugLevel)
#define QLOG_TRACE()        Log(Logger::LogLevel::TraceLevel)
#else
#define QLOG_ERROR()        qDebug()
#define QLOG_WARNING()      qDebug()
#define QLOG_INFO()         qDebug()
#define QLOG_DEBUG()        qDebug()
#define QLOG_TRACE()        qDebug()
#endif

#endif // QXNETLIB_STATIC

#endif // LOG_H
