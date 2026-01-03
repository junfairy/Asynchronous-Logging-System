#include <iostream>
#include <thread>
#include <vector>
#include <chrono>

#include "logging/Logger.h"
#include "logging/LoggingDomain.h"

using namespace logging;

void simulateWork(int id) {
    for (int i = 0; i < 5; ++i) {
        LOG_CORE << "worker=" << id << " processing step=" << i;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

int main() {
    /* ---------- 1. 初始化日志系统（每个 domain 一个文件） ---------- */

    Logger::init(LogDomain::Core,     "core.log");
    Logger::init(LogDomain::Auth,     "auth.log");
    Logger::init(LogDomain::Storage,  "storage.log");
    Logger::init(LogDomain::Rpc,      "rpc.log");

    Logger::start();

    std::cout << "Logging system started\n";

    /* ---------- 2. 主线程日志 ---------- */

    LOG_CORE << "system booting...";
    LOG_AUTH << "auth subsystem initialized";
    LOG_STORAGE << "storage mount success";
    LOG_RPC << "rpc server listening on port " << 8080;

    /* ---------- 3. 多线程日志 ---------- */

    std::vector<std::thread> workers;
    for (int i = 0; i < 4; ++i) {
        workers.emplace_back(simulateWork, i);
    }

    for (auto& t : workers) {
        t.join();
    }

    /* ---------- 4. 错误 / 警告日志 ---------- */

    LOG_WARN << "disk usage is high";
    LOG_ERROR << "rpc timeout detected";

    /* ---------- 5. 停止日志系统（非常重要） ---------- */

    Logger::stop();

    std::cout << "Logging system stopped\n";

    /* ---------- 6. 打印 logging metrics ---------- */

    auto metrics = Logger::metricsSnapshot();

    std::cerr << "[logging metrics]"
              << " appends=" << metrics.total_appends
              << " bytes=" << metrics.total_bytes
              << " dropped=" << metrics.dropped_logs
              << " backlog_max=" << metrics.max_buffer_queue_depth
              << std::endl;

    return 0;
}
