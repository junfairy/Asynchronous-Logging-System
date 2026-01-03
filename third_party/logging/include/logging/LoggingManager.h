#pragma once

#include <string>

#include "AsyncLogging.h"
#include "LoggingDomain.h"

namespace logging {

/**
 * LoggingManager
 *
 * 职责：
 *  - 管理多个 AsyncLogging 实例
 *  - 提供 domain -> AsyncLogging 的 O(1) 查找
 *  - 统一启动 / 停止
 *
 * 设计原则：
 *  - fast path 无锁
 *  - 允许日志系统“缺席”
 *  - 不参与 metrics（metrics 是进程级）
 */
class LoggingManager {
public:
    // 初始化某个 domain 的日志文件（只生效一次）
    static void init(LogDomain domain, const std::string& filename);

    // 获取 domain 对应的 AsyncLogging（可能返回 nullptr）
    static AsyncLogging* get(LogDomain domain);

    // 启动所有已初始化的 AsyncLogging
    static void startAll();

    // 停止所有 AsyncLogging
    static void stopAll();

private:
    static constexpr int kMaxDomains =
        static_cast<int>(LogDomain::Count);
};

} // namespace logging
