#pragma once
#include <cstring>

namespace logging {
template<int SIZE>
class FixedBuffer {
public:
    FixedBuffer() : cur_(data_) {}

    void append(const char* buf, size_t len) {
        if (avail() >= len) {
            memcpy(cur_, buf, len);
            cur_ += len;
        }
    }

    const char* data() const { return data_; }
    size_t length() const { return cur_ - data_; }
    size_t avail() const { return end() - cur_; }

    void reset() { cur_ = data_; }

private:
    const char* end() const { return data_ + sizeof(data_); }

    char data_[SIZE];
    char* cur_;
};
} // namespace logging
