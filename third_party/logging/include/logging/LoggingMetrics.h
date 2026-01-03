// include/logging/LoggingMetrics.h
#pragma once
#include <atomic>
#include <cstdint>

namespace logging {

struct LoggingMetrics {
    std::atomic<uint64_t> total_appends{0};
    std::atomic<uint64_t> total_bytes{0};

    std::atomic<uint64_t> dropped_logs{0};
    std::atomic<uint64_t> dropped_bytes{0};

    std::atomic<uint64_t> flush_count{0};
    std::atomic<uint64_t> flush_bytes{0};

    std::atomic<uint64_t> buffer_overruns{0};
    std::atomic<uint64_t> max_buffer_queue_depth{0};
};

inline LoggingMetrics& globalMetrics() {
    static LoggingMetrics* m = new LoggingMetrics();
    return *m;
}

struct LoggingMetricsSnapshot {
    uint64_t total_appends;
    uint64_t total_bytes;
    uint64_t dropped_logs;
    uint64_t dropped_bytes;
    uint64_t flush_count;
    uint64_t flush_bytes;
    uint64_t buffer_overruns;
    uint64_t max_buffer_queue_depth;
};

inline LoggingMetricsSnapshot snapshot(const LoggingMetrics& m) {
    return {
        m.total_appends.load(std::memory_order_relaxed),
        m.total_bytes.load(std::memory_order_relaxed),
        m.dropped_logs.load(std::memory_order_relaxed),
        m.dropped_bytes.load(std::memory_order_relaxed),
        m.flush_count.load(std::memory_order_relaxed),
        m.flush_bytes.load(std::memory_order_relaxed),
        m.buffer_overruns.load(std::memory_order_relaxed),
        m.max_buffer_queue_depth.load(std::memory_order_relaxed),
    };
}

} // namespace logging
