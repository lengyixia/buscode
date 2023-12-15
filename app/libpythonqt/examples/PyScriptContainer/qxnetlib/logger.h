//
// The application using library should provide an implementation of Logger
// (i.e. a concrete subclass) and register it with the Log class. Their Logger
// impl will implement logging as they see fit.
//
// An example is as following:
//
// class XNLLogger : public Logger
// {
//     void log(LogLevel level, const QString& message);
// };
//
// void XNLLogger::log(LogLevel level, const QString& message)
// {
//     switch (level) {
//         case Logger::LogLevel::TraceLevel:
//             QLOG_ERROR() << message;
//             break;
//         case Logger::LogLevel::DebugLevel:
//             QLOG_DEBUG() << message;
//             break;
//         case Logger::LogLevel::InfoLevel:
//             QLOG_INFO() << message;
//             break;
//         default:
//             break;
//     }
// }
//
// XNLLogger *xnlLogger = new XNLLogger();
// Log::registerLogger(*xnlLogger);
//

#ifndef LOGGER_H
#define LOGGER_H

#include "qxnetlib_global.h"

#include <QDebug>

XNL_BEGIN_NAMESPACE

class Logger
{
public:
    enum LogLevel
    {
        TraceLevel      = 0,
        DebugLevel,
        InfoLevel,
        WarnLevel,
        ErrorLevel,
        FatalLevel,
        OffLevel
    };

    virtual ~Logger();
    virtual void log(LogLevel level, const QString& message) = 0;
};

class Log
{
public:
    Log(Logger::LogLevel level)
        : m_level(level)
        , m_stream(&m_buffer, QIODevice::WriteOnly)
    {}

    ~Log()
    {
        if (m_logger != nullptr) {
            m_logger->log(m_level, m_buffer);
        } else {
            qDebug() << m_buffer;
        }
    }

    static void registerLogger(Logger& logger)
    {
        m_logger = &logger;
    }

    inline Log &operator<<(const QString & t)
    {
        m_stream << t;
        return *this;
    }

private:
    static Logger* m_logger;

    Logger::LogLevel m_level;
    QTextStream m_stream;
    QString m_buffer;
};

XNL_END_NAMESPACE

#endif // LOGGER_H
