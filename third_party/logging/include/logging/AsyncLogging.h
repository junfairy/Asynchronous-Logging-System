#pragma once

#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "FixedBuffer.h"
#include "LogFile.h"
#include "LoggingMetrics.h"

namespace logging {

class AsyncLogging {
public:
    static constexpr int kBufferSize = 4 * 1024 * 1024; // 4MB
    static constexpr int kFlushInterval = 3;            // seconds

    explicit AsyncLogging(const std::string& filename);
    ~AsyncLogging();

    void append(const char* logline, size_t len);

    void start();
    void stop();

    AsyncLogging(const AsyncLogging&) = delete;
    AsyncLogging& operator=(const AsyncLogging&) = delete;
    

private:
    using Buffer = FixedBuffer<kBufferSize>;
    using BufferPtr = std::unique_ptr<Buffer>;
    using BufferVector = std::vector<BufferPtr>;

    void threadFunc();

private:
    LoggingMetrics& metrics_;

private:
    std::atomic<bool> running_;
    LogFile logfile_;
    std::thread thread_;

    std::mutex mutex_;
    std::condition_variable cond_;

    BufferPtr currentBuffer_;
    BufferPtr nextBuffer_;
    BufferVector buffers_;
};

} // namespace logging
