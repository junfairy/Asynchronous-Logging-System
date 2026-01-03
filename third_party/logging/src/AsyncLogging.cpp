#include "logging/AsyncLogging.h"

#include <chrono>

namespace logging {

AsyncLogging::AsyncLogging(const std::string& filename)
    : running_(false),
      logfile_(filename),
      metrics_(globalMetrics()),
      currentBuffer_(new Buffer),
      nextBuffer_(new Buffer) {
    currentBuffer_->reset();
    nextBuffer_->reset();
    buffers_.reserve(16);
}

AsyncLogging::~AsyncLogging() {
    if (running_) {
        stop();
    }
}

void AsyncLogging::append(const char* logline, size_t len) {

    metrics_.total_appends.fetch_add(1, std::memory_order_relaxed);
    metrics_.total_bytes.fetch_add(len, std::memory_order_relaxed);

    std::lock_guard<std::mutex> lock(mutex_);
    if (currentBuffer_->avail() > len) {
        currentBuffer_->append(logline, len);
    } else {
        buffers_.push_back(std::move(currentBuffer_));
        
        // 更新最大积压深度（只在增长时 CAS）
        size_t depth = buffers_.size();
        auto old = metrics_.max_buffer_queue_depth.load(std::memory_order_relaxed);
        while (depth > old &&
               !metrics_.max_buffer_queue_depth.compare_exchange_weak(
                   old, depth, std::memory_order_relaxed)) {
        }

        currentBuffer_ = std::move(nextBuffer_);
        if (!currentBuffer_) {
            currentBuffer_.reset(new Buffer);
        }
        currentBuffer_->append(logline, len);
        cond_.notify_one();
    }
}

void AsyncLogging::start() {

    if (running_.exchange(true)) return;
    
    running_ = true;
    thread_ = std::thread(&AsyncLogging::threadFunc, this);
}

void AsyncLogging::stop() {
    running_ = false;
    cond_.notify_one();
    if (thread_.joinable()) {
        thread_.join();
    }
}

void AsyncLogging::threadFunc() {
    BufferPtr newBuffer1(new Buffer);
    BufferPtr newBuffer2(new Buffer);
    BufferVector buffersToWrite;
    buffersToWrite.reserve(16);

    while (running_) {
        {
            std::unique_lock<std::mutex> lock(mutex_);
            if (buffers_.empty()) {
                cond_.wait_for(
                    lock,
                    std::chrono::seconds(kFlushInterval));
            }

            buffers_.push_back(std::move(currentBuffer_));
            currentBuffer_ = std::move(newBuffer1);
            buffersToWrite.swap(buffers_);

            if (!nextBuffer_) {
                nextBuffer_ = std::move(newBuffer2);
            }
        }
        
        // 计算写入字节数
        size_t written_bytes = 0;
        for (const auto& buffer : buffersToWrite) {
            logfile_.append(buffer->data(), buffer->length());
            written_bytes += buffer->length();
        }

        logfile_.flush();

        metrics_.flush_count.fetch_add(1, std::memory_order_relaxed);
        metrics_.flush_bytes.fetch_add(written_bytes, std::memory_order_relaxed);


        if (buffersToWrite.size() > 2) {
            buffersToWrite.resize(2);
        }

        if (!newBuffer1 && !buffersToWrite.empty()) {
            newBuffer1 = std::move(buffersToWrite.back());
            buffersToWrite.pop_back();
            newBuffer1->reset();
        }

        if (!newBuffer2 && !buffersToWrite.empty()) {
            newBuffer2 = std::move(buffersToWrite.back());
            buffersToWrite.pop_back();
            newBuffer2->reset();
        }

        buffersToWrite.clear();
    }
}

} // namespace logging
