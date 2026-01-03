#include "logging/Logger.h"
#include "logging/LoggingManager.h"

#include <ctime>
#include <cstdio>

namespace logging {

Logger::Logger(LogDomain domain,
               const char* level,
               const char* file,
               int line)
    : domain_(domain) {
    formatTime();
    stream_ << " [" << level << "] "
            << file << ":" << line << " ";
}

Logger::~Logger() {
    stream_ << '\n';
    const auto& buf = stream_.buffer();

    // 核心：按 domain 获取 AsyncLogging
    AsyncLogging* logger = LoggingManager::get(domain_);
    if (logger) {
        logger->append(buf.data(), buf.length());
    }
    // else: logging 缺席，静默丢弃
}

void Logger::start() {
    LoggingManager::startAll();
}

void Logger::stop() {
    LoggingManager::stopAll();
}
void Logger::init(LogDomain domain, const std::string& file) {
    LoggingManager::init(domain, file);
}

LoggingMetricsSnapshot Logger::metricsSnapshot() {
    return snapshot(globalMetrics());
}

void Logger::formatTime() {
    char buf[32];
    time_t now = time(nullptr);
    tm tm_time;
    localtime_r(&now, &tm_time);

    std::snprintf(buf, sizeof(buf),
                  "%4d-%02d-%02d %02d:%02d:%02d",
                  tm_time.tm_year + 1900,
                  tm_time.tm_mon + 1,
                  tm_time.tm_mday,
                  tm_time.tm_hour,
                  tm_time.tm_min,
                  tm_time.tm_sec);
    stream_ << buf;
}

} // namespace logging
