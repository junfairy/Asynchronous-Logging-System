#pragma once

#include "LogStream.h"
#include "LoggingDomain.h"
#include "LoggingMetrics.h"

namespace logging {

class Logger {
public:
    Logger(LogDomain domain,
           const char* level,
           const char* file,
           int line);
    ~Logger();

    template<typename T>
    Logger& operator<<(const T& v) {
        stream_ << v;
        return *this;
    }

    static LoggingMetricsSnapshot metricsSnapshot();

    /* lifecycle（直接转发给 LoggingManager） */
    static void start();
    static void stop();
    static void init(LogDomain domain, const std::string& logFile);

private:
    void formatTime();

private:
    LogDomain domain_;
    LogStream stream_;
};

} // namespace logging

/* ---------- 日志宏 ---------- */

/* 默认 domain */
#define LOG_INFO  \
  logging::Logger(logging::LogDomain::Core, "INFO",  __FILE__, __LINE__)

#define LOG_ERROR \
  logging::Logger(logging::LogDomain::Core, "ERROR", __FILE__, __LINE__)

#define LOG_WARN  \
  logging::Logger(logging::LogDomain::Core, "WARN",  __FILE__, __LINE__)

/* 指定 domain */
#define LOG_DOMAIN(domain, level) \
  logging::Logger(logging::LogDomain::domain, #level, __FILE__, __LINE__)

#define LOG_CORE  LOG_DOMAIN(Core, INFO)
#define LOG_AUTH  LOG_DOMAIN(Auth, INFO)
#define LOG_RPC   LOG_DOMAIN(Rpc,  INFO)
#define LOG_STORAGE  LOG_DOMAIN(Storage, INFO)
