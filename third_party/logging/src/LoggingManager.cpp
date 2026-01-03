#include "logging/LoggingManager.h"

#include <atomic>
#include <mutex>

namespace logging {

namespace {

// 每个 domain 一个 AsyncLogging*
// atomic 只用于“可见性”，不用于复杂同步
std::atomic<AsyncLogging*> g_loggers[static_cast<int>(LogDomain::Count)]{};

// init 阶段的互斥（不在热路径）
std::mutex g_initMutex;

} // anonymous namespace

void LoggingManager::init(LogDomain domain,
                          const std::string& filename) {
    int idx = static_cast<int>(domain);
    if (idx < 0 || idx >= kMaxDomains) {
        return;
    }

    // fast path：已经初始化
    if (g_loggers[idx].load(std::memory_order_acquire)) {
        return;
    }

    // slow path：初始化
    std::lock_guard<std::mutex> lock(g_initMutex);

    // double check
    if (!g_loggers[idx].load(std::memory_order_relaxed)) {
        AsyncLogging* logger = new AsyncLogging(filename);
        g_loggers[idx].store(logger, std::memory_order_release);
    }
}

AsyncLogging* LoggingManager::get(LogDomain domain) {
    int idx = static_cast<int>(domain);
    if (idx < 0 || idx >= kMaxDomains) {
        return nullptr;
    }

    return g_loggers[idx].load(std::memory_order_acquire);
}

void LoggingManager::startAll() {
    for (int i = 0; i < kMaxDomains; ++i) {
        AsyncLogging* logger =
            g_loggers[i].load(std::memory_order_acquire);
        if (logger) {
            logger->start();
        }
    }
}

void LoggingManager::stopAll() {
    for (int i = 0; i < kMaxDomains; ++i) {
        AsyncLogging* logger =
            g_loggers[i].load(std::memory_order_acquire);
        if (logger) {
            logger->stop();
        }
    }
}

} // namespace logging
